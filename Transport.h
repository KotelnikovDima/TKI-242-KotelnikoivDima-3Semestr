#pragma once
#include <string>
#include "TransportType.h"

/**
 * @brief Базовый абстрактный класс транспортного средства компании.
 */
class Transport {
public:
    /**
     * @brief Конструктор базового транспортного средства.
     * @param model               Модель/марка ТС.
     * @param registrationNumber  Регистрационный или бортовой номер.
     * @param capacityTons        Грузоподъемность в тоннах.
     * @param averageSpeedKmh     Средняя скорость движения (км/ч).
     * @param costPerKm           Тариф за километр пробега (руб/км).
     * @param assignedRoute       Назначенный маршрут (если есть).
     */
    Transport(const std::string& model,
              const std::string& registrationNumber,
              const double capacityTons,
              const double averageSpeedKmh,
              const double costPerKm,
              const std::string& assignedRoute = "");

    /** @brief Виртуальный деструктор. */
    virtual ~Transport() = default;

    /**
     * @brief Возвращает модель/марку транспортного средства.
     * @return Константная ссылка на название модели.
     */
    const std::string& GetModel() const noexcept;

    /**
     * @brief Возвращает регистрационный/бортовой номер.
     * @return Константная ссылка на номер ТС.
     */
    const std::string& GetRegistrationNumber() const noexcept;

    /**
     * @brief Возвращает максимальную грузоподъемность в тоннах.
     * @return Грузоподъемность (т).
     */
    double GetCapacityTons() const noexcept;

    /**
     * @brief Возвращает среднюю скорость в км/ч.
     * @return Средняя скорость (км/ч).
     */
    double GetAverageSpeedKmh() const noexcept;

    /**
     * @brief Возвращает стоимость одного километра пробега (руб/км).
     * @return Тариф за километр (руб/км).
     */
    double GetCostPerKm() const noexcept;

    /**
     * @brief Возвращает название маршрута, на котором занят транспорт.
     * @return Константная ссылка на название маршрута (или пустая строка, если в резерве).
     */
    const std::string& GetAssignedRoute() const noexcept;

    /**
     * @brief Назначает транспорт на маршрут.
     * @param routeName Название маршрута.
     */
    void AssignRoute(const std::string& routeName);

    /**
     * @brief Снимает транспорт с маршрута (переводит в резерв).
     */
    void UnassignRoute() noexcept;

    /**
     * @brief Проверяет, закреплен ли транспорт за указанным маршрутом.
     * @param routeName Название маршрута для проверки.
     * @return true, если транспорт закреплен за маршрутом; иначе false.
     */
    bool IsAssignedToRoute(const std::string& routeName) const;

    /**
     * @brief Проверяет, находится ли транспорт в резерве.
     * @return true, если транспорт не назначен ни на один маршрут; иначе false.
     */
    bool IsInReserve() const noexcept;

    /**
     * @brief Рассчитывает стоимость рейса для перевозки заданного веса груза на заданное расстояние.
     * @param distanceKm       Расстояние перевозки (км).
     * @param cargoWeightTons  Вес груза (тонны).
     * @return Расчетная стоимость перевозки (руб).
     */
    virtual double CalculateCost(const double distanceKm, const double cargoWeightTons) const;

    /**
     * @brief Рассчитывает время доставки в часах.
     * @param distanceKm Расстояние перевозки (км).
     * @return Время в часах.
     */
    double CalculateDeliveryTimeHours(const double distanceKm) const;

    /**
     * @brief Рассчитывает тарифную стоимость рейса (расстояние * тариф за км).
     * @param distanceKm Расстояние перевозки (км).
     * @return Стоимость по километражу (руб).
     */
    double CalculateTripCost(const double distanceKm) const;

    /**
     * @brief Возвращает enum вида транспорта.
     * @return Значение перечисления TransportType.
     */
    virtual TransportType GetType() const noexcept = 0;

    /**
     * @brief Возвращает название вида транспорта.
     * @return Строка с названием вида транспорта.
     */
    virtual std::string GetTypeName() const = 0;

    /**
     * @brief Формирует подробную строку с описанием ТС (полиморфный вывод).
     * @return Однострочное описание объекта.
     */
    virtual std::string GetInfo() const;

protected:
    /**
     * @brief Возвращает специфичную информацию для конкретного подтипа транспорта.
     * @return Описание специфичных характеристик.
     */
    virtual std::string GetSpecificInfo() const = 0;

private:
    /**
     * @brief Модель или марка транспортного средства
     */
    std::string model_;

    /**
     * @brief Регистрационный или бортовой номер
     */
    std::string registrationNumber_;

    /**
     * @brief Грузоподъемность в тоннах
     */
    double capacityTons_;

    /**
     * @brief Средняя скорость движения в км/ч
     */
    double averageSpeedKmh_;

    /**
     * @brief Базовый тариф за километр (руб/км)
     */
    double costPerKm_;

    /**
     * @brief Название закрепленного маршрута (пусто, если в резерве)
     */
    std::string assignedRoute_;
};
