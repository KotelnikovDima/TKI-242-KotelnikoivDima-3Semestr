#pragma once
#include "Transport.h"

/**
 * @brief Морской транспорт для океанских и морских грузоперевозок.
 */
class SeaTransport : public Transport {
public:
    /**
     * @brief Конструктор морского судна.
     * @param model               Название судна (например, "Atlantic Navigator").
     * @param registrationNumber  Номер IMO / флаг (например, "IMO 9458214").
     * @param capacityTons        Дедвейт/грузоподъемность в тоннах.
     * @param averageSpeedKmh     Скорость хода в км/ч.
     * @param costPerKm           Тариф за километр перехода (руб/км).
     * @param vesselType          Тип морского судна ("Контейнеровоз", "Балкер", "Сухогруз").
     * @param maxDraftMeters      Максимальная осадка в метрах.
     * @param assignedRoute       Маршрут назначения.
     */
    SeaTransport(const std::string& model,
                 const std::string& registrationNumber,
                 const double capacityTons,
                 const double averageSpeedKmh,
                 const double costPerKm,
                 const std::string& vesselType,
                 const double maxDraftMeters,
                 const std::string& assignedRoute = "");

    /** @brief Возвращает тип морского судна. */
    const std::string& GetVesselType() const noexcept;

    /** @brief Устанавливает тип морского судна. */
    void SetVesselType(const std::string& vesselType);

    /** @brief Возвращает осадку судна в метрах. */
    double GetMaxDraftMeters() const noexcept;

    /** @brief Устанавливает осадку судна в метрах. */
    void SetMaxDraftMeters(const double maxDraftMeters) noexcept;

    TransportType GetType() const noexcept override;
    std::string GetTypeName() const override;

protected:
    std::string GetSpecificInfo() const override;

private:
    /**
     * @brief Тип морского судна (контейнеровоз, танкер, сухогруз и т.д.)
     */
    std::string vesselType_;

    /**
     * @brief Максимальная осадка судна в метрах
     */
    double maxDraftMeters_;
};
