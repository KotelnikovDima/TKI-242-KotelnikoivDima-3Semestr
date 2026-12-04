#pragma once
#include <string>
#include <vector>
#include "TransportType.h"

/**
 * @brief Описывает обслуживаемый компанией маршрут доставки грузов.
 */
class Route {
public:
    /**
     * @brief Конструктор маршрута.
     * @param name                   Название маршрута (например, "Москва - Санкт-Петербург").
     * @param origin                 Пункт отправления.
     * @param destination            Пункт назначения.
     * @param distanceKm             Протяженность маршрута в километрах.
     * @param basePrice              Базовая цена перевозки на данном маршруте (руб).
     * @param supportedTransportTypes Варианты проезда/доставки по данному маршруту.
     */
    Route(const std::string& name,
          const std::string& origin,
          const std::string& destination,
          const double distanceKm,
          const double basePrice,
          const std::vector<TransportType>& supportedTransportTypes);

    /** @brief Возвращает название маршрута. */
    const std::string& GetName() const noexcept;

    /** @brief Возвращает пункт отправления. */
    const std::string& GetOrigin() const noexcept;

    /** @brief Возвращает пункт назначения. */
    const std::string& GetDestination() const noexcept;

    /** @brief Возвращает расстояние маршрута в километрах. */
    double GetDistanceKm() const noexcept;

    /** @brief Возвращает базовую цену перевозки по маршруту (руб). */
    double GetBasePrice() const noexcept;

    /** @brief Возвращает список поддерживаемых вариантов проезда/доставки. */
    const std::vector<TransportType>& GetSupportedTransportTypes() const noexcept;

    /** @brief Проверяет, доступен ли указанный вид транспорта на маршруте. */
    bool SupportsTransportType(const TransportType type) const noexcept;

    /** @brief Добавляет вариант проезда/доставки. */
    void AddSupportedTransportType(const TransportType type);

    /** @brief Удаляет вариант проезда/доставки. */
    void RemoveSupportedTransportType(const TransportType type);

    /**
     * @brief Возвращает текстовое перечисление доступных вариантов проезда (Задание 3).
     * @return Строка с перечислением (например, "Автомобильный, Железнодорожный, Воздушный").
     */
    std::string GetVariantsString() const;

    /**
     * @brief Формирует подробную информацию о маршруте и его цене (Задание 1).
     * @return Строка с параметрами маршрута.
     */
    std::string GetInfo() const;

private:
    /**
     * @brief Название маршрута
     */
    std::string name_;

    /**
     * @brief Пункт отправления
     */
    std::string origin_;

    /**
     * @brief Пункт назначения
     */
    std::string destination_;

    /**
     * @brief Протяженность маршрута в километрах
     */
    double distanceKm_;

    /**
     * @brief Базовая стоимость перевозки по маршруту (руб)
     */
    double basePrice_;

    /**
     * @brief Поддерживаемые варианты транспорта для доставки
     */
    std::vector<TransportType> supportedTransportTypes_;
};
