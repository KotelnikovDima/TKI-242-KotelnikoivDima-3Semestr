#pragma once
#include <string>

/**
 * @brief Вид транспорта (способ доставки груза).
 */
enum class TransportType {
    Air,    ///< Воздушный транспорт (авиаперевозка)
    Road,   ///< Автомобильный транспорт (автоперевозка грузовиками)
    Rail,   ///< Железнодорожный транспорт (ж/д перевозка)
    Sea,    ///< Морской транспорт (морские грузовые суда)
    River   ///< Речной транспорт (речные суда, баржи)
};

/**
 * @brief Вспомогательные функции для перечисления TransportType.
 */
namespace TransportTypeHelper {
    /**
     * @brief Возвращает русское название вида транспорта.
     * @param type Вид транспорта.
     * @return Строка с названием вида транспорта.
     */
    inline std::string ToString(const TransportType type) {
        switch (type) {
        case TransportType::Air:   return "Воздушный (самолет)";
        case TransportType::Road:  return "Автомобильный (грузовик)";
        case TransportType::Rail:  return "Железнодорожный (поезд)";
        case TransportType::Sea:   return "Морской (морское судно)";
        case TransportType::River: return "Речной (речное судно/баржа)";
        }
        return "Неизвестный транспорт";
    }
}
