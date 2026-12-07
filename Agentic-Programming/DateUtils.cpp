#include "DateUtils.h"

#include <cctype>

namespace {

bool isLeapYear(int year) {
    return (year % 400 == 0) || (year % 4 == 0 && year % 100 != 0);
}

int daysInMonth(int year, int month) {
    static const int days[] = {
        31, 28, 31, 30, 31, 30,
        31, 31, 30, 31, 30, 31
    };

    if (month == 2 && isLeapYear(year)) {
        return 29;
    }

    return days[month - 1];
}

bool isDigitAt(const std::string& date, std::size_t index) {
    return index < date.size() &&
           std::isdigit(static_cast<unsigned char>(date[index])) != 0;
}

}  // namespace

namespace DateUtils {

bool isValidDate(const std::string& date) {
    if (date.size() != 10 || date[4] != '-' || date[7] != '-') {
        return false;
    }

    for (std::size_t index = 0; index < date.size(); ++index) {
        if (index == 4 || index == 7) {
            continue;
        }

        if (!isDigitAt(date, index)) {
            return false;
        }
    }

    const int year = std::stoi(date.substr(0, 4));
    const int month = std::stoi(date.substr(5, 2));
    const int day = std::stoi(date.substr(8, 2));

    return year >= 1 && month >= 1 && month <= 12 && day >= 1 &&
           day <= daysInMonth(year, month);
}

}  // namespace DateUtils
