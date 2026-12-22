#pragma once
#include "Transport.h"

/**
 * @brief Воздушный транспорт для авиадоставки грузов.
 */
class AirTransport : public Transport {
public:
    /**
     * @brief Конструктор воздушного судна.
     * @param model               Модель воздушного судна (например, "Ил-76ТД-90ВД").
     * @param registrationNumber  Бортовой номер (например, "RA-76950").
     * @param capacityTons        Грузоподъемность в тоннах.
     * @param averageSpeedKmh     Крейсерская скорость (км/ч).
     * @param costPerKm           Тариф за километр полета (руб/км).
     * @param maxAltitudeMeters   Максимальная высота полета (потолок, м).
     * @param flightRangeKm       Практическая дальность полета (км).
     * @param assignedRoute       Маршрут назначения.
     */
    AirTransport(const std::string& model,
                 const std::string& registrationNumber,
                 const double capacityTons,
                 const double averageSpeedKmh,
                 const double costPerKm,
                 const int maxAltitudeMeters,
                 const int flightRangeKm,
                 const std::string& assignedRoute = "");

    /**
     * @brief Возвращает максимальную высоту полета (м).
     * @return Максимальная высота полета в метрах.
     */
    int GetMaxAltitudeMeters() const noexcept;

    /**
     * @brief Устанавливает максимальную высоту полета (м).
     * @param maxAltitudeMeters Новая максимальная высота полета (м).
     */
    void SetMaxAltitudeMeters(const int maxAltitudeMeters) noexcept;

    /**
     * @brief Возвращает дальность полета (км).
     * @return Практическая дальность полета в километрах.
     */
    int GetFlightRangeKm() const noexcept;

    /**
     * @brief Устанавливает дальность полета (км).
     * @param flightRangeKm Новая дальность полета (км).
     */
    void SetFlightRangeKm(const int flightRangeKm) noexcept;

    /**
     * @brief Возвращает вид транспорта.
     * @return Значение TransportType::Air.
     */
    TransportType GetType() const noexcept override;

    /**
     * @brief Возвращает название вида транспорта.
     * @return Строка "Воздушный (самолет)".
     */
    std::string GetTypeName() const override;

protected:
    /**
     * @brief Возвращает строку со специфичными характеристиками воздушного судна.
     * @return Строка с максимальной высотой и дальностью полета.
     */
    std::string GetSpecificInfo() const override;

private:
    /**
     * @brief Максимальная высота полета (потолок) в метрах
     */
    int maxAltitudeMeters_;

    /**
     * @brief Практическая дальность полета в километрах
     */
    int flightRangeKm_;
};
