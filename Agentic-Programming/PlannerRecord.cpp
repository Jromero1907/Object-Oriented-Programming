#include "PlannerRecord.h"

#include <limits>

bool MorningCheckIn::medicationTaken() const {
    return medicationTaken_;
}

bool MorningCheckIn::hydrationChecked() const {
    return hydrationChecked_;
}

bool MorningCheckIn::nutritionChecked() const {
    return nutritionChecked_;
}

bool MorningCheckIn::movementChecked() const {
    return movementChecked_;
}

bool MorningCheckIn::positiveMindsetChecked() const {
    return positiveMindsetChecked_;
}

void MorningCheckIn::setMedicationTaken(bool checked) {
    medicationTaken_ = checked;
}

void MorningCheckIn::setHydrationChecked(bool checked) {
    hydrationChecked_ = checked;
}

void MorningCheckIn::setNutritionChecked(bool checked) {
    nutritionChecked_ = checked;
}

void MorningCheckIn::setMovementChecked(bool checked) {
    movementChecked_ = checked;
}

void MorningCheckIn::setPositiveMindsetChecked(bool checked) {
    positiveMindsetChecked_ = checked;
}

int HabitTracker::waterCups() const {
    return waterCups_;
}

bool HabitTracker::setWaterCups(int cups) {
    if (cups < 0 || cups > 8) {
        return false;
    }

    waterCups_ = cups;
    return true;
}

bool HabitTracker::walkingCompleted() const {
    return walkingCompleted_;
}

bool HabitTracker::stretchingCompleted() const {
    return stretchingCompleted_;
}

bool HabitTracker::workoutCompleted() const {
    return workoutCompleted_;
}

const ChecklistItem& HabitTracker::additionalActivity() const {
    return additionalActivity_;
}

void HabitTracker::setWalkingCompleted(bool completed) {
    walkingCompleted_ = completed;
}

void HabitTracker::setStretchingCompleted(bool completed) {
    stretchingCompleted_ = completed;
}

void HabitTracker::setWorkoutCompleted(bool completed) {
    workoutCompleted_ = completed;
}

void HabitTracker::setAdditionalActivity(const ChecklistItem& activity) {
    additionalActivity_ = activity;
}

const std::string& Journal::brainDump() const {
    return brainDump_;
}

const std::string& Journal::wentWell() const {
    return wentWell_;
}

const std::string& Journal::improvementsTomorrow() const {
    return improvementsTomorrow_;
}

const std::string& Journal::accomplishments() const {
    return accomplishments_;
}

const std::string& Journal::tomorrowPriorities() const {
    return tomorrowPriorities_;
}

void Journal::setBrainDump(const std::string& text) {
    brainDump_ = text;
}

void Journal::setWentWell(const std::string& text) {
    wentWell_ = text;
}

void Journal::setImprovementsTomorrow(const std::string& text) {
    improvementsTomorrow_ = text;
}

void Journal::setAccomplishments(const std::string& text) {
    accomplishments_ = text;
}

void Journal::setTomorrowPriorities(const std::string& text) {
    tomorrowPriorities_ = text;
}

PlannerRecord::PlannerRecord(const std::string& dateValue)
    : date_(dateValue) {}

const std::string& PlannerRecord::date() const {
    return date_;
}

void PlannerRecord::setDate(const std::string& dateValue) {
    date_ = dateValue;
}

std::uint64_t PlannerRecord::revision() const {
    return revision_;
}

void PlannerRecord::setRevision(std::uint64_t revisionValue) {
    revision_ = revisionValue;
}

void PlannerRecord::incrementRevision() {
    if (revision_ < std::numeric_limits<std::uint64_t>::max()) {
        ++revision_;
    }
}

MorningCheckIn& PlannerRecord::morningCheckIn() {
    return morningCheckIn_;
}

const MorningCheckIn& PlannerRecord::morningCheckIn() const {
    return morningCheckIn_;
}

std::array<std::string, 3>& PlannerRecord::topThreePriorities() {
    return topThreePriorities_;
}

const std::array<std::string, 3>& PlannerRecord::topThreePriorities() const {
    return topThreePriorities_;
}

std::vector<ChecklistItem>& PlannerRecord::mustDoToday() {
    return mustDoToday_;
}

const std::vector<ChecklistItem>& PlannerRecord::mustDoToday() const {
    return mustDoToday_;
}

TaskManager& PlannerRecord::tasks() {
    return tasks_;
}

const TaskManager& PlannerRecord::tasks() const {
    return tasks_;
}

std::vector<ChecklistItem>& PlannerRecord::quickWins() {
    return quickWins_;
}

const std::vector<ChecklistItem>& PlannerRecord::quickWins() const {
    return quickWins_;
}

HabitTracker& PlannerRecord::habitTracker() {
    return habitTracker_;
}

const HabitTracker& PlannerRecord::habitTracker() const {
    return habitTracker_;
}

Journal& PlannerRecord::journal() {
    return journal_;
}

const Journal& PlannerRecord::journal() const {
    return journal_;
}
