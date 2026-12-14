#ifndef VISIT_H
#define VISIT_H

#include <iomanip>
#include <sstream>
#include <string>

// Structure to represent a calendar date (DD/MM/YYYY)
struct Date {
    int day;
    int month;
    int year;
};

// Structure to represent a single medical consultation/visit
struct Visit {
    Date visitDate;
    std::string diagnosis;
    std::string medicines;
    double feePaid;
};

// Checks whether a year is a leap year
inline bool isLeapYear(int year) {
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

// Validates that a Date has valid year, month, and day values
inline bool isValidDate(const Date& date) {
    if (date.year < 1900 || date.year > 2100) {
        return false;
    }
    if (date.month < 1 || date.month > 12) {
        return false;
    }

    int daysInMonth[] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
    if (date.month == 2 && isLeapYear(date.year)) {
        daysInMonth[1] = 29;
    }

    return date.day >= 1 && date.day <= daysInMonth[date.month - 1];
}

// Formats a Date structure as DD/MM/YYYY string
inline std::string formatDate(const Date& date) {
    std::ostringstream oss;
    oss << std::setfill('0')
        << std::setw(2) << date.day << "/"
        << std::setw(2) << date.month << "/"
        << std::setw(4) << date.year;
    return oss.str();
}

#endif // VISIT_H
