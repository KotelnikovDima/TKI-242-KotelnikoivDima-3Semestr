#include "Date.h"
#include <stdexcept>

Date::Date(const int year, const int month, const int day)
    : year_(year),
      month_(month),
      day_(day) {
    Validate(year, month, day);
}

Date Date::Parse(const std::string& isoDate) {
    if (isoDate.size() != 10 || isoDate[4] != '-' || isoDate[7] != '-') {
        throw std::invalid_argument("Некорректный формат даты: ожидается ГГГГ-ММ-ДД");
    }

    try {
        const int y = std::stoi(isoDate.substr(0, 4));
        const int m = std::stoi(isoDate.substr(5, 2));
        const int d = std::stoi(isoDate.substr(8, 2));
        return Date(y, m, d);
    } catch (...) {
        throw std::invalid_argument("Ошибка парсинга компонентов даты: " + isoDate);
    }
}

int Date::GetYear() const noexcept {
    return year_;
}

int Date::GetMonth() const noexcept {
    return month_;
}

int Date::GetDay() const noexcept {
    return day_;
}

std::string Date::ToString() const {
    std::string y = std::to_string(year_);
    while (y.size() < 4) y = "0" + y;

    std::string m = std::to_string(month_);
    if (m.size() < 2) m = "0" + m;

    std::string d = std::to_string(day_);
    if (d.size() < 2) d = "0" + d;

    return y + "-" + m + "-" + d;
}

bool Date::IsLeapYear(const int year) noexcept {
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

int Date::DaysInMonth(const int year, const int month) noexcept {
    switch (month) {
    case 1: case 3: case 5: case 7: case 8: case 10: case 12:
        return 31;
    case 4: case 6: case 9: case 11:
        return 30;
    case 2:
        return IsLeapYear(year) ? 29 : 28;
    default:
        return 0;
    }
}

void Date::Validate(const int year, const int month, const int day) {
    if (month < 1 || month > 12) {
        throw std::invalid_argument("Номер месяца должен лежать в диапазоне 1..12");
    }
    const int maxDays = DaysInMonth(year, month);
    if (day < 1 || day > maxDays) {
        throw std::invalid_argument("День месяца выходит за допустимый диапазон");
    }
}

long Date::ToDayNumber() const noexcept {
    const long y = year_ - (month_ <= 2 ? 1 : 0);
    const long m = month_ <= 2 ? month_ + 12 : month_;
    const long d = day_;
    return 365L * y + y / 4 - y / 100 + y / 400 + (153L * (m - 3) + 2) / 5 + d - 307L;
}

long Date::DaysUntil(const Date& other) const noexcept {
    return other.ToDayNumber() - ToDayNumber();
}

bool Date::operator==(const Date& other) const noexcept {
    return year_ == other.year_ && month_ == other.month_ && day_ == other.day_;
}

bool Date::operator!=(const Date& other) const noexcept {
    return !(*this == other);
}

bool Date::operator<(const Date& other) const noexcept {
    if (year_ != other.year_) return year_ < other.year_;
    if (month_ != other.month_) return month_ < other.month_;
    return day_ < other.day_;
}

bool Date::operator<=(const Date& other) const noexcept {
    return *this < other || *this == other;
}

bool Date::operator>(const Date& other) const noexcept {
    return !(*this <= other);
}

bool Date::operator>=(const Date& other) const noexcept {
    return !(*this < other);
}
