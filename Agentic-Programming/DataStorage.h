#ifndef DATA_STORAGE_H
#define DATA_STORAGE_H

#include "PlannerRecord.h"

#include <nlohmann/json.hpp>

#include <map>
#include <string>

enum class StorageLoadStatus {
    Loaded,
    Missing,
    Corrupt,
    Error
};

struct StorageLoadResult {
    StorageLoadStatus status = StorageLoadStatus::Error;
    std::string message;

    bool mayCreateNewFile() const;
};

class DataStorage {
public:
    explicit DataStorage(const std::string& filePath);

    StorageLoadResult load(
        std::map<std::string, PlannerRecord>& records) const;
    bool save(const std::map<std::string, PlannerRecord>& records) const;

    static nlohmann::json serializeRecord(const PlannerRecord& record);
    static bool deserializeRecord(const std::string& date,
                                  const nlohmann::json& value,
                                  PlannerRecord& record);
    static bool validateRecord(const std::string& date,
                               const PlannerRecord& record);

    const std::string& filePath() const;

private:
    std::string filePath_;
};

#endif  // DATA_STORAGE_H
