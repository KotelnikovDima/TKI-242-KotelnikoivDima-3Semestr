#pragma once
#include "Transport.h"

/**
 * @brief Автомобильный транспорт для грузоперевозок автодорогами.
 */
class RoadTransport : public Transport {
public:
    /**
     * @brief Конструктор грузового автомобиля.
     * @param model               Марка и модель (например, "Scania R500").
     * @param registrationNumber  Госномер (например, "А100ВЕ77").
     * @param capacityTons        Грузоподъемность в тоннах.
     * @param averageSpeedKmh     Средняя скорость (км/ч).
     * @param costPerKm           Тариф за километр пробега (руб/км).
     * @param trailerType         Тип прицепа / полуприцепа (например, "Рефрижератор", "Тент-штора").
     * @param axleCount           Количество осей автопоезда.
     * @param assignedRoute       Маршрут назначения.
     */
    RoadTransport(const std::string& model,
                  const std::string& registrationNumber,
                  const double capacityTons,
                  const double averageSpeedKmh,
                  const double costPerKm,
                  const std::string& trailerType,
                  const int axleCount,
                  const std::string& assignedRoute = "");

    /** @brief Возвращает тип кузова/полуприцепа. */
    const std::string& GetTrailerType() const noexcept;

    /** @brief Устанавливает тип кузова/полуприцепа. */
    void SetTrailerType(const std::string& trailerType);

    /** @brief Возвращает количество осей. */
    int GetAxleCount() const noexcept;

    /** @brief Устанавливает количество осей. */
    void SetAxleCount(const int axleCount) noexcept;

    TransportType GetType() const noexcept override;
    std::string GetTypeName() const override;

protected:
    std::string GetSpecificInfo() const override;

private:
    /**
     * @brief Тип кузова или полуприцепа (тент, рефрижератор и т.д.)
     */
    std::string trailerType_;

    /**
     * @brief Количество осей автопоезда
     */
    int axleCount_;
};
