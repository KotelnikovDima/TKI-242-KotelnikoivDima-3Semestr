#pragma once
#include <string>

/**
 * @brief Описывает партию груза для перевозки.
 */
class Cargo {
public:
    /**
     * @brief Конструктор груза.
     * @param description Описание груза (например, "Промышленное оборудование").
     * @param weightTons  Масса груза в тоннах.
     * @param volumeM3    Объем груза в кубических метрах.
     * @param isFragile   Признак хрупкого груза.
     */
    explicit Cargo(const std::string& description = "",
                   const double weightTons = 0.0,
                   const double volumeM3 = 0.0,
                   const bool isFragile = false);

    /**
     * @brief Возвращает описание груза.
     * @return Константная ссылка на строку с описанием груза.
     */
    const std::string& GetDescription() const noexcept;

    /**
     * @brief Возвращает массу груза в тоннах.
     * @return Масса груза (т).
     */
    double GetWeightTons() const noexcept;

    /**
     * @brief Возвращает объем груза в м3.
     * @return Объем груза (м3).
     */
    double GetVolumeM3() const noexcept;

    /**
     * @brief Проверяет, является ли груз хрупким.
     * @return true, если груз хрупкий; иначе false.
     */
    bool IsFragile() const noexcept;

    /**
     * @brief Вычисляет плотность груза (тонн / м3).
     * @return Плотность в т/м3, либо 0.0 если объем равен нулю.
     */
    double CalculateDensity() const noexcept;

    /**
     * @brief Возвращает текстовое описание груза.
     * @return Строка с параметрами груза.
     */
    std::string GetInfo() const;

private:
    /**
     * @brief Описание груза
     */
    std::string description_;

    /**
     * @brief Масса груза в тоннах
     */
    double weightTons_;

    /**
     * @brief Объем груза в кубических метрах
     */
    double volumeM3_;

    /**
     * @brief Признак хрупкости груза
     */
    bool isFragile_;
};
