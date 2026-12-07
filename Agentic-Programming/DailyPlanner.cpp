#include "DailyPlanner.h"

#include "DateUtils.h"

#include <algorithm>
#include <cctype>

namespace {

bool isWhitespaceOnly(const std::string& text) {
    if (text.empty()) {
        return true;
    }

    return std::all_of(
        text.begin(), text.end(), [](unsigned char character) {
            return std::isspace(character) != 0;
        });
}

bool isValidChecklistDescription(const std::string& description) {
    return !isWhitespaceOnly(description);
}

}  // namespace

DailyPlanner::DailyPlanner(DataStorage& storage)
    : storage_(storage) {}

StorageLoadResult DailyPlanner::load() {
    std::lock_guard<std::mutex> lock(mutex_);
    const StorageLoadResult result = storage_.load(records_);
    lastLoadResult_ = result;
    loaded_ = result.mayCreateNewFile();
    return result;
}

bool DailyPlanner::save() const {
    std::lock_guard<std::mutex> lock(mutex_);
    if (!loaded_) {
        return false;
    }

    return storage_.save(records_);
}

StorageLoadResult DailyPlanner::lastLoadResult() const {
    std::lock_guard<std::mutex> lock(mutex_);
    return lastLoadResult_;
}

PlannerRecord* DailyPlanner::getOrCreateDate(const std::string& date) {
    std::lock_guard<std::mutex> lock(mutex_);
    if (!loaded_ || !DateUtils::isValidDate(date)) {
        return nullptr;
    }

    auto [iterator, inserted] = records_.try_emplace(date, date);
    (void)inserted;
    return &iterator->second;
}

const PlannerRecord* DailyPlanner::findDate(const std::string& date) const {
    std::lock_guard<std::mutex> lock(mutex_);
    if (!loaded_ || !DateUtils::isValidDate(date)) {
        return nullptr;
    }

    const auto iterator = records_.find(date);
    if (iterator == records_.end()) {
        return nullptr;
    }

    return &iterator->second;
}

bool DailyPlanner::copyRecord(const std::string& date,
                              PlannerRecord& record) const {
    std::lock_guard<std::mutex> lock(mutex_);
    if (!loaded_ || !DateUtils::isValidDate(date)) {
        return false;
    }

    const auto iterator = records_.find(date);
    if (iterator == records_.end()) {
        return false;
    }

    record = iterator->second;
    return true;
}

bool DailyPlanner::replaceRecord(const std::string& date,
                                 const PlannerRecord& record) {
    std::lock_guard<std::mutex> lock(mutex_);
    if (!loaded_ || !DataStorage::validateRecord(date, record)) {
        return false;
    }

    records_[date] = record;
    return true;
}

PlannerRecord* DailyPlanner::mutableRecord(const std::string& date) {
    return getOrCreateDate(date);
}

bool DailyPlanner::setMorningCheckIn(const std::string& date,
                                     const MorningCheckIn& checkIn) {
    std::lock_guard<std::mutex> lock(mutex_);
    PlannerRecord* record = mutableRecord(date);
    if (record == nullptr) {
        return false;
    }

    record->morningCheckIn() = checkIn;
    return true;
}

bool DailyPlanner::setMorningField(const std::string& date,
                                   const std::string& field, bool checked) {
    std::lock_guard<std::mutex> lock(mutex_);
    PlannerRecord* record = mutableRecord(date);
    if (record == nullptr) {
        return false;
    }

    MorningCheckIn& morning = record->morningCheckIn();
    if (field == "medicationTaken") {
        morning.setMedicationTaken(checked);
    } else if (field == "hydrationChecked") {
        morning.setHydrationChecked(checked);
    } else if (field == "nutritionChecked") {
        morning.setNutritionChecked(checked);
    } else if (field == "movementChecked") {
        morning.setMovementChecked(checked);
    } else if (field == "positiveMindsetChecked") {
        morning.setPositiveMindsetChecked(checked);
    } else {
        return false;
    }

    return true;
}

bool DailyPlanner::setPriority(const std::string& date, std::size_t index,
                               const std::string& priority) {
    std::lock_guard<std::mutex> lock(mutex_);
    PlannerRecord* record = mutableRecord(date);
    if (record == nullptr || index >= record->topThreePriorities().size()) {
        return false;
    }

    record->topThreePriorities()[index] = priority;
    return true;
}

bool DailyPlanner::addMustDoItem(const std::string& date,
                                 const std::string& description) {
    std::lock_guard<std::mutex> lock(mutex_);
    PlannerRecord* record = mutableRecord(date);
    if (record == nullptr || !isValidChecklistDescription(description)) {
        return false;
    }

    record->mustDoToday().push_back({description, false});
    return true;
}

bool DailyPlanner::setMustDoCompleted(const std::string& date,
                                      std::size_t index, bool completed) {
    std::lock_guard<std::mutex> lock(mutex_);
    PlannerRecord* record = mutableRecord(date);
    if (record == nullptr || index >= record->mustDoToday().size()) {
        return false;
    }

    record->mustDoToday()[index].completed = completed;
    return true;
}

bool DailyPlanner::removeMustDoItem(const std::string& date,
                                    std::size_t index) {
    std::lock_guard<std::mutex> lock(mutex_);
    PlannerRecord* record = mutableRecord(date);
    if (record == nullptr || index >= record->mustDoToday().size()) {
        return false;
    }

    record->mustDoToday().erase(record->mustDoToday().begin() +
                                static_cast<std::ptrdiff_t>(index));
    return true;
}

int DailyPlanner::addTask(const std::string& date,
                          const std::string& description) {
    std::lock_guard<std::mutex> lock(mutex_);
    PlannerRecord* record = mutableRecord(date);
    if (record == nullptr) {
        return -1;
    }

    return record->tasks().addTask(description);
}

bool DailyPlanner::completeTask(const std::string& date, int taskId) {
    std::lock_guard<std::mutex> lock(mutex_);
    PlannerRecord* record = mutableRecord(date);
    return record != nullptr && record->tasks().completeTask(taskId);
}

bool DailyPlanner::setTaskCompleted(const std::string& date, int taskId,
                                    bool completed) {
    std::lock_guard<std::mutex> lock(mutex_);
    PlannerRecord* record = mutableRecord(date);
    if (record == nullptr) {
        return false;
    }

    if (completed) {
        return record->tasks().setTaskCompleted(taskId, true);
    }

    return record->tasks().setTaskCompleted(taskId, false);
}

bool DailyPlanner::deleteTask(const std::string& date, int taskId) {
    std::lock_guard<std::mutex> lock(mutex_);
    PlannerRecord* record = mutableRecord(date);
    return record != nullptr && record->tasks().deleteTask(taskId);
}

bool DailyPlanner::addQuickWin(const std::string& date,
                               const std::string& description) {
    std::lock_guard<std::mutex> lock(mutex_);
    PlannerRecord* record = mutableRecord(date);
    if (record == nullptr || !isValidChecklistDescription(description)) {
        return false;
    }

    record->quickWins().push_back({description, false});
    return true;
}

bool DailyPlanner::setQuickWinCompleted(const std::string& date,
                                        std::size_t index, bool completed) {
    std::lock_guard<std::mutex> lock(mutex_);
    PlannerRecord* record = mutableRecord(date);
    if (record == nullptr || index >= record->quickWins().size()) {
        return false;
    }

    record->quickWins()[index].completed = completed;
    return true;
}

bool DailyPlanner::removeQuickWin(const std::string& date,
                                  std::size_t index) {
    std::lock_guard<std::mutex> lock(mutex_);
    PlannerRecord* record = mutableRecord(date);
    if (record == nullptr || index >= record->quickWins().size()) {
        return false;
    }

    record->quickWins().erase(record->quickWins().begin() +
                              static_cast<std::ptrdiff_t>(index));
    return true;
}

bool DailyPlanner::setWaterCups(const std::string& date, int cups) {
    std::lock_guard<std::mutex> lock(mutex_);
    PlannerRecord* record = mutableRecord(date);
    return record != nullptr && record->habitTracker().setWaterCups(cups);
}

bool DailyPlanner::setMovementField(const std::string& date,
                                    const std::string& field,
                                    bool completed) {
    std::lock_guard<std::mutex> lock(mutex_);
    PlannerRecord* record = mutableRecord(date);
    if (record == nullptr) {
        return false;
    }

    HabitTracker& habits = record->habitTracker();
    if (field == "walkingCompleted") {
        habits.setWalkingCompleted(completed);
    } else if (field == "stretchingCompleted") {
        habits.setStretchingCompleted(completed);
    } else if (field == "workoutCompleted") {
        habits.setWorkoutCompleted(completed);
    } else {
        return false;
    }

    return true;
}

bool DailyPlanner::setAdditionalActivity(const std::string& date,
                                         const ChecklistItem& activity) {
    std::lock_guard<std::mutex> lock(mutex_);
    PlannerRecord* record = mutableRecord(date);
    if (record == nullptr ||
        (!activity.description.empty() &&
         !isValidChecklistDescription(activity.description))) {
        return false;
    }

    record->habitTracker().setAdditionalActivity(activity);
    return true;
}

bool DailyPlanner::setMovement(const std::string& date, bool walking,
                               bool stretching, bool workout,
                               const ChecklistItem& additionalActivity) {
    std::lock_guard<std::mutex> lock(mutex_);
    PlannerRecord* record = mutableRecord(date);
    if (record == nullptr ||
        (!additionalActivity.description.empty() &&
         !isValidChecklistDescription(additionalActivity.description))) {
        return false;
    }

    record->habitTracker().setWalkingCompleted(walking);
    record->habitTracker().setStretchingCompleted(stretching);
    record->habitTracker().setWorkoutCompleted(workout);
    record->habitTracker().setAdditionalActivity(additionalActivity);
    return true;
}

bool DailyPlanner::setJournal(const std::string& date,
                              const Journal& journal) {
    std::lock_guard<std::mutex> lock(mutex_);
    PlannerRecord* record = mutableRecord(date);
    if (record == nullptr) {
        return false;
    }

    record->journal() = journal;
    return true;
}

bool DailyPlanner::setJournalField(const std::string& date,
                                   const std::string& field,
                                   const std::string& text) {
    std::lock_guard<std::mutex> lock(mutex_);
    PlannerRecord* record = mutableRecord(date);
    if (record == nullptr) {
        return false;
    }

    Journal& journal = record->journal();
    if (field == "brainDump") {
        journal.setBrainDump(text);
    } else if (field == "wentWell") {
        journal.setWentWell(text);
    } else if (field == "improvementsTomorrow") {
        journal.setImprovementsTomorrow(text);
    } else if (field == "accomplishments") {
        journal.setAccomplishments(text);
    } else if (field == "tomorrowPriorities") {
        journal.setTomorrowPriorities(text);
    } else {
        return false;
    }

    return true;
}
