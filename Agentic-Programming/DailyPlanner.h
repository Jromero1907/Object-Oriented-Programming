#ifndef DAILY_PLANNER_H
#define DAILY_PLANNER_H

#include "DataStorage.h"

#include <cstddef>
#include <map>
#include <mutex>
#include <string>

class DailyPlanner {
public:
    explicit DailyPlanner(DataStorage& storage);

    StorageLoadResult load();
    bool save() const;
    StorageLoadResult lastLoadResult() const;

    PlannerRecord* getOrCreateDate(const std::string& date);
    const PlannerRecord* findDate(const std::string& date) const;
    bool copyRecord(const std::string& date, PlannerRecord& record) const;
    bool replaceRecord(const std::string& date, const PlannerRecord& record);

    bool setMorningCheckIn(const std::string& date,
                           const MorningCheckIn& checkIn);
    bool setMorningField(const std::string& date, const std::string& field,
                         bool checked);
    bool setPriority(const std::string& date, std::size_t index,
                     const std::string& priority);

    bool addMustDoItem(const std::string& date,
                       const std::string& description);
    bool setMustDoCompleted(const std::string& date, std::size_t index,
                            bool completed);
    bool removeMustDoItem(const std::string& date, std::size_t index);

    int addTask(const std::string& date, const std::string& description);
    bool completeTask(const std::string& date, int taskId);
    bool setTaskCompleted(const std::string& date, int taskId,
                          bool completed);
    bool deleteTask(const std::string& date, int taskId);

    bool addQuickWin(const std::string& date, const std::string& description);
    bool setQuickWinCompleted(const std::string& date, std::size_t index,
                              bool completed);
    bool removeQuickWin(const std::string& date, std::size_t index);

    bool setWaterCups(const std::string& date, int cups);
    bool setMovementField(const std::string& date, const std::string& field,
                          bool completed);
    bool setAdditionalActivity(const std::string& date,
                               const ChecklistItem& activity);
    bool setMovement(const std::string& date, bool walking,
                     bool stretching, bool workout,
                     const ChecklistItem& additionalActivity);
    bool setJournal(const std::string& date, const Journal& journal);
    bool setJournalField(const std::string& date, const std::string& field,
                         const std::string& text);

private:
    PlannerRecord* mutableRecord(const std::string& date);

    DataStorage& storage_;
    std::map<std::string, PlannerRecord> records_;
    StorageLoadResult lastLoadResult_;
    bool loaded_ = false;
    mutable std::mutex mutex_;
};

#endif  // DAILY_PLANNER_H
