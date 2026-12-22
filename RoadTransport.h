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

    /**
     * @brief Возвращает тип кузова/полуприцепа.
     * @return Константная ссылка на строку с типом кузова/полуприцепа.
     */
    const std::string& GetTrailerType() const noexcept;

    /**
     * @brief Устанавливает тип кузова/полуприцепа.
     * @param trailerType Новый тип кузова/полуприцепа.
     */
    void SetTrailerType(const std::string& trailerType);

    /**
     * @brief Возвращает количество осей.
     * @return Число осей автопоезда.
     */
    int GetAxleCount() const noexcept;

    /**
     * @brief Устанавливает количество осей.
     * @param axleCount Новое количество осей автопоезда.
     */
    void SetAxleCount(const int axleCount) noexcept;

    /**
     * @brief Возвращает вид транспорта.
     * @return Значение TransportType::Road.
     */
    TransportType GetType() const noexcept override;

    /**
     * @brief Возвращает название вида транспорта.
     * @return Строка "Автомобильный (грузовой)".
     */
    std::string GetTypeName() const override;

protected:
    /**
     * @brief Возвращает строку со специфичными характеристиками грузового автомобиля.
     * @return Строка с типом кузова и числом осей.
     */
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
