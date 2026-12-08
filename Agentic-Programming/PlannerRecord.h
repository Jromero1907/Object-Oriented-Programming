#ifndef PLANNER_RECORD_H
#define PLANNER_RECORD_H

#include "TaskManager.h"

#include <array>
#include <cstdint>
#include <string>
#include <vector>

struct ChecklistItem {
    std::string description;
    bool completed = false;
};

class MorningCheckIn {
public:
    bool medicationTaken() const;
    bool hydrationChecked() const;
    bool nutritionChecked() const;
    bool movementChecked() const;
    bool positiveMindsetChecked() const;

    void setMedicationTaken(bool checked);
    void setHydrationChecked(bool checked);
    void setNutritionChecked(bool checked);
    void setMovementChecked(bool checked);
    void setPositiveMindsetChecked(bool checked);

private:
    bool medicationTaken_ = false;
    bool hydrationChecked_ = false;
    bool nutritionChecked_ = false;
    bool movementChecked_ = false;
    bool positiveMindsetChecked_ = false;
};

class HabitTracker {
public:
    int waterCups() const;
    bool setWaterCups(int cups);

    bool walkingCompleted() const;
    bool stretchingCompleted() const;
    bool workoutCompleted() const;
    const ChecklistItem& additionalActivity() const;

    void setWalkingCompleted(bool completed);
    void setStretchingCompleted(bool completed);
    void setWorkoutCompleted(bool completed);
    void setAdditionalActivity(const ChecklistItem& activity);

private:
    int waterCups_ = 0;
    bool walkingCompleted_ = false;
    bool stretchingCompleted_ = false;
    bool workoutCompleted_ = false;
    ChecklistItem additionalActivity_;
};

class Journal {
public:
    const std::string& brainDump() const;
    const std::string& wentWell() const;
    const std::string& improvementsTomorrow() const;
    const std::string& accomplishments() const;
    const std::string& tomorrowPriorities() const;

    void setBrainDump(const std::string& text);
    void setWentWell(const std::string& text);
    void setImprovementsTomorrow(const std::string& text);
    void setAccomplishments(const std::string& text);
    void setTomorrowPriorities(const std::string& text);

private:
    std::string brainDump_;
    std::string wentWell_;
    std::string improvementsTomorrow_;
    std::string accomplishments_;
    std::string tomorrowPriorities_;
};

class PlannerRecord {
public:
    explicit PlannerRecord(const std::string& dateValue = "");

    const std::string& date() const;
    void setDate(const std::string& dateValue);
    std::uint64_t revision() const;
    void setRevision(std::uint64_t revisionValue);
    void incrementRevision();

    MorningCheckIn& morningCheckIn();
    const MorningCheckIn& morningCheckIn() const;

    std::array<std::string, 3>& topThreePriorities();
    const std::array<std::string, 3>& topThreePriorities() const;

    std::vector<ChecklistItem>& mustDoToday();
    const std::vector<ChecklistItem>& mustDoToday() const;

    TaskManager& tasks();
    const TaskManager& tasks() const;

    std::vector<ChecklistItem>& quickWins();
    const std::vector<ChecklistItem>& quickWins() const;

    HabitTracker& habitTracker();
    const HabitTracker& habitTracker() const;

    Journal& journal();
    const Journal& journal() const;

private:
    std::string date_;
    std::uint64_t revision_ = 0;
    MorningCheckIn morningCheckIn_;
    std::array<std::string, 3> topThreePriorities_;
    std::vector<ChecklistItem> mustDoToday_;
    TaskManager tasks_;
    std::vector<ChecklistItem> quickWins_;
    HabitTracker habitTracker_;
    Journal journal_;
};

#endif  // PLANNER_RECORD_H
