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

    /**
     * @brief Возвращает тип бассейна речного регистра.
     * @return Константная ссылка на строку с названием бассейна.
     */
    const std::string& GetBasinType() const noexcept;

    /**
     * @brief Устанавливает тип бассейна.
     * @param basinType Новое название бассейна.
     */
    void SetBasinType(const std::string& basinType);

    /**
     * @brief Проверяет, является ли судно самоходным.
     * @return true, если судно самоходное; false, если несамоходная баржа.
     */
    bool IsSelfPropelled() const noexcept;

    /**
     * @brief Устанавливает признак самоходности.
     * @param isSelfPropelled true для самоходного судна, false для баржи.
     */
    void SetSelfPropelled(const bool isSelfPropelled) noexcept;

    /**
     * @brief Возвращает вид транспорта.
     * @return Значение TransportType::River.
     */
    TransportType GetType() const noexcept override;

    /**
     * @brief Возвращает название вида транспорта.
     * @return Строка "Речной (судно/баржа)".
     */
    std::string GetTypeName() const override;

protected:
    /**
     * @brief Возвращает строку со специфичными характеристиками речного судна.
     * @return Строка с бассейном и признаком самоходности.
     */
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
