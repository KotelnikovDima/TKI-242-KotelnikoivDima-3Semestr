#pragma once
#include "Transport.h"

/**
 * @brief Железнодорожный транспорт для магистральных перевозок.
 */
class RailTransport : public Transport {
public:
    /**
     * @brief Конструктор железнодорожного состава.
     * @param model               Модель локомотива (например, "2ЭС6 Синара").
     * @param registrationNumber  Номер локомотива (например, "2ЭС6-114").
     * @param capacityTons        Грузоподъемность состава в тоннах.
     * @param averageSpeedKmh     Средняя скорость (км/ч).
     * @param costPerKm           Тариф за километр пробега (руб/км).
     * @param locomotiveType      Тип тяги (например, "Электровоз", "Тепловоз").
     * @param carriageCount       Количество вагонов в составе.
     * @param assignedRoute       Маршрут назначения.
     */
    RailTransport(const std::string& model,
                  const std::string& registrationNumber,
                  const double capacityTons,
                  const double averageSpeedKmh,
                  const double costPerKm,
                  const std::string& locomotiveType,
                  const int carriageCount,
                  const std::string& assignedRoute = "");

    /**
     * @brief Возвращает тип тяги (электровоз / тепловоз).
     * @return Константная ссылка на строку с типом тяги.
     */
    const std::string& GetLocomotiveType() const noexcept;

    /**
     * @brief Устанавливает тип тяги.
     * @param locomotiveType Новый тип тяги локомотива.
     */
    void SetLocomotiveType(const std::string& locomotiveType);

    /**
     * @brief Возвращает число вагонов в составе.
     * @return Количество вагонов.
     */
    int GetCarriageCount() const noexcept;

    /**
     * @brief Устанавливает число вагонов.
     * @param carriageCount Новое количество вагонов в составе.
     */
    void SetCarriageCount(const int carriageCount) noexcept;

    /**
     * @brief Возвращает вид транспорта.
     * @return Значение TransportType::Rail.
     */
    TransportType GetType() const noexcept override;

    /**
     * @brief Возвращает название вида транспорта.
     * @return Строка "Железнодорожный (поезд)".
     */
    std::string GetTypeName() const override;

protected:
    /**
     * @brief Возвращает строку со специфичными характеристиками железнодорожного состава.
     * @return Строка с типом тяги и количеством вагонов.
     */
    std::string GetSpecificInfo() const override;

private:
    /**
     * @brief Тип тяги поезда (электровоз, тепловоз)
     */
    std::string locomotiveType_;

    /**
     * @brief Количество вагонов в составе
     */
    int carriageCount_;
};
