#pragma once
#include <string>

/**
 * @brief Календарная дата (год/месяц/день).
 */
class Date {
public:
    /**
     * @brief Создаёт дату по числовым компонентам.
     * @param year  Год.
     * @param month Номер месяца, 1-12.
     * @param day   День месяца; должен быть допустимым для указанного месяца/года.
     * @throws std::invalid_argument если month или day вне допустимого диапазона.
     */
    explicit Date(const int year = 2026, const int month = 1, const int day = 1);

    /**
     * @brief Разбирает дату из строки в формате "ГГГГ-ММ-ДД".
     * @param isoDate Строка с датой, например "2026-09-16".
     * @return Разобранная дата (Date).
     * @throws std::invalid_argument если строка некорректна.
     */
    static Date Parse(const std::string& isoDate);

    /**
     * @brief Возвращает календарный год.
     * @return Год.
     */
    int GetYear() const noexcept;

    /**
     * @brief Возвращает номер месяца (1-12).
     * @return Номер месяца.
     */
    int GetMonth() const noexcept;

    /**
     * @brief Возвращает день месяца.
     * @return День месяца.
     */
    int GetDay() const noexcept;

    /**
     * @brief Форматирует дату как "ГГГГ-ММ-ДД" (месяц и день с ведущим нулём).
     * @return Строка с датой.
     */
    std::string ToString() const;

    /**
     * @brief Преобразует дату в номер дня относительно фиксированной эпохи.
     * @return Знаковое количество дней.
     */
    long ToDayNumber() const noexcept;

    /**
     * @brief Вычисляет разницу в днях: (other - this).
     * @param other Дата для сравнения.
     * @return Разница в днях.
     */
    long DaysUntil(const Date& other) const noexcept;

    /**
     * @brief Проверяет, является ли год високосным.
     * @param year Календарный год.
     * @return true, если год високосный; иначе false.
     */
    static bool IsLeapYear(const int year) noexcept;

    /**
     * @brief Возвращает количество дней в указанном месяце года.
     * @param year  Календарный год.
     * @param month Номер месяца (1-12).
     * @return Количество дней в месяце (либо 0 при некорректном месяце).
     */
    static int DaysInMonth(const int year, const int month) noexcept;

    /**
     * @brief Оператор сравнения на равенство.
     * @param other Дата для сравнения.
     * @return true, если даты совпадают; иначе false.
     */
    bool operator==(const Date& other) const noexcept;

    /**
     * @brief Оператор сравнения на неравенство.
     * @param other Дата для сравнения.
     * @return true, если даты различаются; иначе false.
     */
    bool operator!=(const Date& other) const noexcept;

    /**
     * @brief Оператор "меньше".
     * @param other Дата для сравнения.
     * @return true, если текущая дата раньше other; иначе false.
     */
    bool operator<(const Date& other) const noexcept;

    /**
     * @brief Оператор "меньше или равно".
     * @param other Дата для сравнения.
     * @return true, если текущая дата не позже other; иначе false.
     */
    bool operator<=(const Date& other) const noexcept;

    /**
     * @brief Оператор "больше".
     * @param other Дата для сравнения.
     * @return true, если текущая дата позже other; иначе false.
     */
    bool operator>(const Date& other) const noexcept;

    /**
     * @brief Оператор "больше или равно".
     * @param other Дата для сравнения.
     * @return true, если текущая дата не раньше other; иначе false.
     */
    bool operator>=(const Date& other) const noexcept;

private:
    /**
     * @brief Календарный год
     */
    int year_;

    /**
     * @brief Номер месяца (1-12)
     */
    int month_;

    /**
     * @brief День месяца
     */
    int day_;

    /**
     * @brief Проверяет корректность даты.
     * @param year Год.
     * @param month Месяц.
     * @param day День.
     * @throws std::invalid_argument если дата некорректна.
     */
    static void Validate(const int year, const int month, const int day);
};
