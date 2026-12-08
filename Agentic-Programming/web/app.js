/* Little Steps frontend integration. */

(() => {
    "use strict";

    const dateInput = document.querySelector("#planner-date");
    const progressBar = document.querySelector("#task-progress-bar");
    const progressText = document.querySelector("#task-progress-text");
    const saveStatus = document.querySelector("#preview-status");
    const MAX_TASK_TEXT = 1000;

    class ApiError extends Error {
        constructor(message, status) {
            super(message);
            this.name = "ApiError";
            this.status = status;
        }
    }

    const state = {
        date: "",
        record: null,
        loadToken: 0,
        changeGeneration: 0,
        saveTimer: null,
        saveChain: Promise.resolve(true),
        saveRequestStarted: false,
        persistedRevision: 0,
        dirty: false,
        saving: false,
        loading: false,
        lastSaveSucceeded: true
    };

    function localToday() {
        const today = new Date();
        today.setMinutes(today.getMinutes() - today.getTimezoneOffset());
        return today.toISOString().slice(0, 10);
    }

    function isValidDate(value) {
        if (!/^\d{4}-\d{2}-\d{2}$/.test(value)) return false;
        const [year, month, day] = value.split("-").map(Number);
        const candidate = new Date(Date.UTC(year, month - 1, day));
        return candidate.getUTCFullYear() === year &&
            candidate.getUTCMonth() === month - 1 &&
            candidate.getUTCDate() === day;
    }

    function clone(value) {
        return JSON.parse(JSON.stringify(value));
    }

    function emptyRecord(date) {
        return {
            date,
            morningCheckIn: {
                medicationTaken: false,
                hydrationChecked: false,
                nutritionChecked: false,
                movementChecked: false,
                positiveMindsetChecked: false
            },
            topThreePriorities: ["", "", ""],
            mustDoToday: [],
            tasks: [],
            nextTaskId: 1,
            quickWins: [],
            habitTracker: {
                waterCups: 0,
                walkingCompleted: false,
                stretchingCompleted: false,
                workoutCompleted: false,
                additionalActivity: { description: "", completed: false }
            },
            journal: {
                brainDump: "",
                wentWell: "",
                improvementsTomorrow: "",
                accomplishments: "",
                tomorrowPriorities: ""
            },
            revision: 0
        };
    }

    function isObject(value) {
        return value !== null && typeof value === "object" && !Array.isArray(value);
    }

    function validateSnapshot(data, date) {
        if (!isObject(data) || data.date !== date || !Number.isSafeInteger(data.revision) ||
            data.revision < 0 || !isObject(data.morningCheckIn) ||
            !Array.isArray(data.topThreePriorities) || data.topThreePriorities.length !== 3 ||
            !Array.isArray(data.mustDoToday) || !Array.isArray(data.tasks) ||
            !Number.isSafeInteger(data.nextTaskId) || data.nextTaskId < 1 ||
            !Array.isArray(data.quickWins) || !isObject(data.habitTracker) ||
            !isObject(data.habitTracker.additionalActivity) || !isObject(data.journal)) {
            return false;
        }

        const morningFields = [
            "medicationTaken", "hydrationChecked", "nutritionChecked",
            "movementChecked", "positiveMindsetChecked"
        ];
        if (!morningFields.every((field) => typeof data.morningCheckIn[field] === "boolean")) {
            return false;
        }
        if (!data.topThreePriorities.every((value) => typeof value === "string")) {
            return false;
        }

        const validChecklist = (item) => isObject(item) &&
            typeof item.description === "string" && item.description.trim().length > 0 &&
            typeof item.completed === "boolean";
        if (!data.mustDoToday.every(validChecklist) || !data.quickWins.every(validChecklist)) {
            return false;
        }

        const taskIds = new Set();
        for (const task of data.tasks) {
            if (!isObject(task) || !Number.isSafeInteger(task.id) || task.id < 1 ||
                taskIds.has(task.id) || typeof task.description !== "string" ||
                task.description.trim().length === 0 || typeof task.completed !== "boolean") {
                return false;
            }
            taskIds.add(task.id);
        }
        if (data.nextTaskId <= Math.max(0, ...taskIds)) return false;

        const tracker = data.habitTracker;
        if (!Number.isSafeInteger(tracker.waterCups) || tracker.waterCups < 0 ||
            tracker.waterCups > 8 || typeof tracker.walkingCompleted !== "boolean" ||
            typeof tracker.stretchingCompleted !== "boolean" ||
            typeof tracker.workoutCompleted !== "boolean" ||
            typeof tracker.additionalActivity.description !== "string" ||
            (tracker.additionalActivity.description.length > 0 &&
                tracker.additionalActivity.description.trim().length === 0) ||
            typeof tracker.additionalActivity.completed !== "boolean") {
            return false;
        }

        return ["brainDump", "wentWell", "improvementsTomorrow",
            "accomplishments", "tomorrowPriorities"]
            .every((field) => typeof data.journal[field] === "string");
    }

    function normalizeRecord(data, date) {
        const defaults = emptyRecord(date);
        return {
            date,
            morningCheckIn: { ...defaults.morningCheckIn, ...data.morningCheckIn },
            revision: data.revision,
            topThreePriorities: [...data.topThreePriorities],
            mustDoToday: data.mustDoToday.map((item) => ({ ...item })),
            tasks: data.tasks.map((task) => ({ ...task })),
            nextTaskId: data.nextTaskId,
            quickWins: data.quickWins.map((item) => ({ ...item })),
            habitTracker: {
                ...data.habitTracker,
                additionalActivity: { ...data.habitTracker.additionalActivity }
            },
            journal: { ...data.journal }
        };
    }

    function endpoint(date) {
        return `/api/day?date=${encodeURIComponent(date)}`;
    }

    async function request(path, options = {}) {
        let response;
        try {
            response = await fetch(path, options);
        } catch (error) {
            throw new ApiError("The local planner server could not be reached.", 0);
        }

        let body = null;
        try {
            body = await response.json();
        } catch (error) {
            body = null;
        }

        if (!response.ok) {
            throw new ApiError(body?.error || `The server returned HTTP ${response.status}.`, response.status);
        }

        return body;
    }

    function setStatus(message, kind = "") {
        saveStatus.textContent = message;
        saveStatus.dataset.state = kind;
    }

    function setControlsDisabled(disabled) {
        document.querySelectorAll("input, textarea, button").forEach((control) => {
            control.disabled = disabled;
        });
    }

    function updateProgress() {
        const tasks = state.record?.tasks || [];
        const completed = tasks.filter((task) => task.completed).length;
        const percentage = tasks.length === 0 ? 0 : Math.round((completed / tasks.length) * 100);
        progressBar.style.width = `${percentage}%`;
        progressText.value = `${percentage}%`;
    }

    function renderChecklist(list, items, kind) {
        list.replaceChildren();
        items.forEach((item, index) => {
            const row = document.createElement("li");
            row.className = "item-row";
            row.dataset.kind = kind;
            row.dataset.index = String(index);
            if (kind === "task") row.dataset.taskId = String(item.id);

            const label = document.createElement("label");
            label.className = "check-row";
            const checkbox = document.createElement("input");
            checkbox.type = "checkbox";
            checkbox.checked = item.completed;
            checkbox.setAttribute("data-progress", "");
            const text = document.createElement("span");
            text.textContent = item.description;
            label.append(checkbox, text);

            const deleteButton = document.createElement("button");
            deleteButton.className = "icon-button delete-item";
            deleteButton.type = "button";
            deleteButton.setAttribute("aria-label", `Delete ${kind === "task" ? "task" : "item"}`);
            deleteButton.textContent = "×";
            row.append(label, deleteButton);
            list.appendChild(row);
        });
    }

    function renderRecord(record) {
        document.querySelectorAll("[data-api-field]").forEach((checkbox) => {
            checkbox.checked = Boolean(record.morningCheckIn[checkbox.dataset.apiField]);
        });

        document.querySelectorAll("[data-priority-index]").forEach((input) => {
            input.value = record.topThreePriorities[Number(input.dataset.priorityIndex)] || "";
        });

        renderChecklist(document.querySelector("[data-list='must-do-list']"), record.mustDoToday, "must-do");
        renderChecklist(document.querySelector("[data-list='task-list']"), record.tasks, "task");
        renderChecklist(document.querySelector("[data-list='quick-wins-list']"), record.quickWins, "quick-win");

        document.querySelectorAll("[data-movement-field]").forEach((checkbox) => {
            checkbox.checked = Boolean(record.habitTracker[checkbox.dataset.movementField]);
        });
        document.querySelector("[data-movement-additional]").value =
            record.habitTracker.additionalActivity.description;

        document.querySelectorAll("[data-journal-field]").forEach((field) => {
            field.value = record.journal[field.dataset.journalField] || "";
        });
        updateProgress();
    }

    function recordForSaving() {
        const snapshot = clone(state.record);
        delete snapshot.date;
        return snapshot;
    }

    function errorText(error) {
        if (error instanceof ApiError) return error.message;
        return error instanceof Error && error.message
            ? error.message
            : "The change could not be saved.";
    }

    function queueSave() {
        if (!state.record || !state.date || !state.dirty) return state.saveChain;

        if (state.record.revision <= state.persistedRevision) {
            state.dirty = false;
            state.saving = false;
            state.lastSaveSucceeded = true;
            setStatus("Saved", "saved");
            return state.saveChain;
        }

        const date = state.date;
        const snapshot = recordForSaving();
        const generation = state.changeGeneration;
        state.dirty = false;
        state.saving = true;
        state.lastSaveSucceeded = false;
        setStatus("Saving…", "saving");

        const saveOperation = state.saveChain.then(async () => {
            state.saveRequestStarted = true;
            try {
                const savedData = await request(endpoint(date), {
                    method: "PUT",
                    headers: { "Content-Type": "application/json" },
                    body: JSON.stringify(snapshot),
                    keepalive: true
                });
                if (!validateSnapshot(savedData, date) ||
                    savedData.revision !== snapshot.revision) {
                    throw new ApiError(
                        "The server returned an invalid saved planner snapshot.",
                        502
                    );
                }
                state.persistedRevision = Math.max(
                    state.persistedRevision, savedData.revision);
                if (state.date === date && state.changeGeneration === generation) {
                    state.record = normalizeRecord(savedData, date);
                    state.saving = false;
                    state.lastSaveSucceeded = true;
                    setStatus("Saved", "saved");
                }
                return true;
            } catch (error) {
                const isLatestChange = state.date === date &&
                    state.changeGeneration === generation;
                if (isLatestChange) {
                    state.dirty = true;
                    state.saving = false;
                    state.lastSaveSucceeded = false;
                    const statusLabel = error instanceof ApiError && error.status === 409
                        ? "Save conflict"
                        : "Save failed";
                    setStatus(`${statusLabel} · ${errorText(error)} Your changes remain here.`, "failed");
                }
                return false;
            } finally {
                state.saveRequestStarted = false;
            }
        });

        state.saveChain = saveOperation.catch(() => false);
        return saveOperation;
    }

    function markDirty() {
        if (!state.record || !Number.isSafeInteger(state.record.revision) ||
            state.record.revision >= Number.MAX_SAFE_INTEGER) {
            setStatus("Save failed · the planner revision limit was reached.", "failed");
            return;
        }
        state.record.revision += 1;
        state.changeGeneration += 1;
        state.dirty = true;
        state.lastSaveSucceeded = false;
        setStatus("Saving…", "saving");
        window.clearTimeout(state.saveTimer);
        state.saveTimer = window.setTimeout(queueSave, 350);
    }

    async function flushSaves() {
        window.clearTimeout(state.saveTimer);
        state.saveTimer = null;
        if (state.dirty) queueSave();
        const result = await state.saveChain;
        return result && !state.dirty && state.lastSaveSucceeded;
    }

    async function loadDate(date) {
        const token = ++state.loadToken;
        state.loading = true;
        setControlsDisabled(true);
        setStatus("Loading…", "saving");
        try {
            const data = await request(endpoint(date));
            if (!validateSnapshot(data, date)) {
                throw new ApiError(
                    "The server returned an invalid planner snapshot; saved information was left untouched.",
                    502
                );
            }
            if (token !== state.loadToken || dateInput.value !== date) return false;
            state.date = date;
            state.record = normalizeRecord(data, date);
            state.persistedRevision = state.record.revision;
            state.dirty = false;
            state.lastSaveSucceeded = true;
            renderRecord(state.record);
            setStatus("Saved", "saved");
            return true;
        } catch (error) {
            if (token === state.loadToken) setStatus(`Load failed · ${errorText(error)}`, "failed");
            return false;
        } finally {
            if (token === state.loadToken) {
                state.loading = false;
                setControlsDisabled(false);
            }
        }
    }

    async function changeDate() {
        const nextDate = dateInput.value;
        const previousDate = state.date;
        if (!isValidDate(nextDate)) {
            dateInput.value = previousDate;
            setStatus("Choose a valid calendar date.", "failed");
            return;
        }

        if (!(await flushSaves())) {
            dateInput.value = previousDate;
            setStatus("Save failed · your current date was kept so nothing is lost.", "failed");
            return;
        }

        const loaded = await loadDate(nextDate);
        if (!loaded) dateInput.value = previousDate;
    }

    function updateListItem(kind, index, completed, taskId) {
        if (kind === "task") {
            const task = state.record.tasks.find((item) => item.id === taskId);
            if (task) task.completed = completed;
        } else {
            const collection = kind === "must-do" ? state.record.mustDoToday : state.record.quickWins;
            if (collection[index]) collection[index].completed = completed;
        }
        updateProgress();
        markDirty();
    }

    function handleListChange(event) {
        if (event.target.type !== "checkbox") return;
        const row = event.target.closest(".item-row");
        if (!row) return;
        updateListItem(row.dataset.kind, Number(row.dataset.index), event.target.checked,
            Number(row.dataset.taskId));
    }

    function handleListDelete(event) {
        const button = event.target.closest(".delete-item");
        if (!button) return;
        const row = button.closest(".item-row");
        const kind = row.dataset.kind;
        if (kind === "task") {
            state.record.tasks = state.record.tasks.filter((task) => task.id !== Number(row.dataset.taskId));
        } else {
            const collection = kind === "must-do" ? state.record.mustDoToday : state.record.quickWins;
            collection.splice(Number(row.dataset.index), 1);
        }
        renderRecord(state.record);
        markDirty();
    }

    function addItem(form) {
        const input = form.querySelector("input");
        const text = input.value.trim();
        if (!text || text.length > MAX_TASK_TEXT) {
            input.setCustomValidity(text.length > MAX_TASK_TEXT ? "Please use 1,000 characters or fewer." : "Please enter a description.");
            input.reportValidity();
            input.setCustomValidity("");
            return;
        }

        const target = form.dataset.listTarget;
        if (target === "task-list") {
            state.record.tasks.push({ id: state.record.nextTaskId, description: text, completed: false });
            state.record.nextTaskId += 1;
        } else if (target === "must-do-list") {
            state.record.mustDoToday.push({ description: text, completed: false });
        } else {
            state.record.quickWins.push({ description: text, completed: false });
        }
        input.value = "";
        renderRecord(state.record);
        markDirty();
    }

    function bindEvents() {
        document.querySelectorAll("[data-list]").forEach((list) => {
            list.addEventListener("change", handleListChange);
            list.addEventListener("click", handleListDelete);
        });

        document.querySelectorAll(".add-item-form").forEach((form) => {
            form.addEventListener("submit", (event) => {
                event.preventDefault();
                addItem(form);
            });
        });

        document.querySelectorAll("[data-api-field]").forEach((checkbox) => {
            checkbox.addEventListener("change", () => {
                state.record.morningCheckIn[checkbox.dataset.apiField] = checkbox.checked;
                markDirty();
            });
        });

        document.querySelectorAll("[data-movement-field]").forEach((checkbox) => {
            checkbox.addEventListener("change", () => {
                state.record.habitTracker[checkbox.dataset.movementField] = checkbox.checked;
                markDirty();
            });
        });

        document.querySelectorAll("[data-priority-index]").forEach((input) => {
            input.addEventListener("input", () => {
                state.record.topThreePriorities[Number(input.dataset.priorityIndex)] = input.value;
                markDirty();
            });
        });

        document.querySelectorAll("[data-journal-field]").forEach((field) => {
            field.addEventListener("input", () => {
                state.record.journal[field.dataset.journalField] = field.value;
                markDirty();
            });
        });

        document.querySelector("[data-movement-additional]").addEventListener("input", (event) => {
            state.record.habitTracker.additionalActivity.description = event.target.value;
            markDirty();
        });

        dateInput.addEventListener("change", changeDate);
    }

    window.addEventListener("beforeunload", () => {
        if (!state.record || (!state.dirty &&
            !(state.saving && !state.saveRequestStarted))) return;
        const snapshot = recordForSaving();
        // The server accepts only strictly newer revisions, so this keepalive
        // request cannot overwrite a newer save that wins the race.
        fetch(endpoint(state.date), {
            method: "PUT",
            headers: { "Content-Type": "application/json" },
            body: JSON.stringify(snapshot),
            keepalive: true
        }).catch(() => { /* The page is closing; the visible state remains local. */ });
    });

    dateInput.value = localToday();
    state.date = dateInput.value;
    state.record = emptyRecord(state.date);
    bindEvents();
    renderRecord(state.record);
    loadDate(dateInput.value);
})();
