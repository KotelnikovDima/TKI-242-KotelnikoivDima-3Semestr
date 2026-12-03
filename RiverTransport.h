#pragma once
#include "Transport.h"

/**
 * @brief Речной транспорт для перевозок по внутренним водным путям.
 */
class RiverTransport : public Transport {
public:
    /**
     * @brief Конструктор речного судна / баржи.
     * @param model               Название / проект судна (например, "Волго-Дон 5050").
     * @param registrationNumber  Номер в речном регистре (например, "Р-08-112").
     * @param capacityTons        Грузоподъемность в тоннах.
     * @param averageSpeedKmh     Скорость движения (км/ч).
     * @param costPerKm           Тариф за километр пути (руб/км).
     * @param basinType           Тип бассейна / класс реки (например, "Волго-Балтийский бассейн", "О / М").
     * @param isSelfPropelled     true - самоходное речное судно, false - несамоходная баржа.
     * @param assignedRoute       Маршрут назначения.
     */
    RiverTransport(const std::string& model,
                   const std::string& registrationNumber,
                   const double capacityTons,
                   const double averageSpeedKmh,
                   const double costPerKm,
                   const std::string& basinType,
                   const bool isSelfPropelled,
                   const std::string& assignedRoute = "");

    /** @brief Возвращает тип бассейна речного регистра. */
    const std::string& GetBasinType() const noexcept;

    /** @brief Устанавливает тип бассейна. */
    void SetBasinType(const std::string& basinType);

    /** @brief Является ли судно самоходным. */
    bool IsSelfPropelled() const noexcept;

    /** @brief Устанавливает признак самоходности. */
    void SetSelfPropelled(const bool isSelfPropelled) noexcept;

    TransportType GetType() const noexcept override;
    std::string GetTypeName() const override;

protected:
    std::string GetSpecificInfo() const override;

private:
    /**
     * @brief Бассейн речного регистра / класс реки
     */
    std::string basinType_;

    /**
     * @brief true - самоходное судно, false - несамоходная баржа
     */
    bool isSelfPropelled_;
};
