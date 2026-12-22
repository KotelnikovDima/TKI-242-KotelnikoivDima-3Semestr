#pragma once
#include <string>

/**
 * @brief Вспомогательные функции форматирования чисел и сравнения строк.
 */
namespace FormatUtils {

    /**
     * @brief Форматирует дробное число с двумя знаками после точки (например, 1250.5 -> "1250.50").
     * @param value Значение для форматирования.
     * @return Строка с числом.
     */
    std::string FormatMoney(const double value);

    /**
     * @brief Форматирует дробное число с заданной точностью.
     * @param value Числовое значение.
     * @param precision Число знаков после запятой (по умолчанию 2).
     * @return Строка с числом.
     */
    std::string FormatDecimal(const double value, const int precision = 2);

    /**
     * @brief Регистронезависимое сравнение двух строк в кодировке UTF-8.
     *        Корректно работает как с латиницей, так и с кириллицей (А-Я, Ё).
     * @param a Первая строка.
     * @param b Вторая строка.
     * @return true, если строки равны без учета регистра.
     */
    bool EqualsIgnoreCase(const std::string& a, const std::string& b);

    /**
     * @brief Приводит строку в кодировке UTF-8 к нижнему регистру.
     * @param s Входная строка.
     * @return Строка в нижнем регистре.
     */
    std::string ToLower(const std::string& s);

}
