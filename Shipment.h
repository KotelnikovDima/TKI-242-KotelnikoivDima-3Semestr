#pragma once
#include <string>
#include "Cargo.h"
#include "Date.h"
#include "TransportType.h"

/**
 * @brief Запись о выполненной перевозке партии груза по маршруту.
 */
class Shipment {
public:
    /**
     * @brief Конструктор рейса перевозки.
     * @param shipmentId      Идентификатор рейса.
     * @param clientName      Наименование клиента.
     * @param routeName       Название маршрута.
     * @param distanceKm      Расстояние маршрута в км.
     * @param cargo           Перевезенный груз.
     * @param transportType   Вид транспорта, которым осуществлялась перевозка.
     * @param transportModel  Модель транспортного средства.
     * @param date            Дата выполнения перевозки.
     * @param finalCost       Итоговая стоимость услуг с учетом скидки.
     * @param discountApplied Размер предоставленной скидки (руб).
     */
    explicit Shipment(const std::string& shipmentId = "",
             const std::string& clientName = "",
             const std::string& routeName = "",
             const double distanceKm = 0.0,
             const Cargo& cargo = Cargo(),
             const TransportType transportType = TransportType::Road,
             const std::string& transportModel = "",
             const Date& date = Date(2026, 1, 1),
             const double finalCost = 0.0,
             const double discountApplied = 0.0);

    /**
     * @brief Возвращает идентификатор перевозки.
     * @return Константная ссылка на идентификатор рейса.
     */
    const std::string& GetShipmentId() const noexcept;

    /**
     * @brief Возвращает имя клиента.
     * @return Константная ссылка на имя клиента.
     */
    const std::string& GetClientName() const noexcept;

    /**
     * @brief Возвращает название маршрута.
     * @return Константная ссылка на название маршрута.
     */
    const std::string& GetRouteName() const noexcept;

    /**
     * @brief Возвращает расстояние перевозки в км.
     * @return Дистанция перевозки (км).
     */
    double GetDistanceKm() const noexcept;

    /**
     * @brief Возвращает перевезенный груз.
     * @return Константная ссылка на объект Cargo.
     */
    const Cargo& GetCargo() const noexcept;

    /**
     * @brief Возвращает вид транспорта.
     * @return Значение перечисления TransportType.
     */
    TransportType GetTransportType() const noexcept;

    /**
     * @brief Возвращает модель транспортного средства.
     * @return Константная ссылка на строку с моделью ТС.
     */
    const std::string& GetTransportModel() const noexcept;

    /**
     * @brief Возвращает дату перевозки.
     * @return Константная ссылка на объект Date.
     */
    const Date& GetDate() const noexcept;

    /**
     * @brief Возвращает итоговую стоимость услуги (руб).
     * @return Итоговая стоимость (руб).
     */
    double GetFinalCost() const noexcept;

    /**
     * @brief Возвращает предоставленную скидку (руб).
     * @return Сумма скидки (руб).
     */
    double GetDiscountApplied() const noexcept;

    /**
     * @brief Грузооборот рейса в тонно-километрах (т·км = вес в тоннах * расстояние в км).
     * @return Грузооборот в т·км.
     */
    double GetCargoTurnoverTkm() const noexcept;

    /**
     * @brief Возвращает информацию о перевозке.
     * @return Строка с параметрами рейса.
     */
    std::string GetInfo() const;

private:
    /**
     * @brief Идентификатор рейса перевозки
     */
    std::string shipmentId_;

    /**
     * @brief Наименование клиента
     */
    std::string clientName_;

    /**
     * @brief Название маршрута перевозки
     */
    std::string routeName_;

    /**
     * @brief Протяженность маршрута в км
     */
    double distanceKm_;

    /**
     * @brief Параметры перевезенного груза
     */
    Cargo cargo_;

    /**
     * @brief Вид транспорта перевозки
     */
    TransportType transportType_;

    /**
     * @brief Модель транспортного средства
     */
    std::string transportModel_;

    /**
     * @brief Дата выполнения перевозки
     */
    Date date_;

    /**
     * @brief Итоговая стоимость услуг с учетом скидки (руб)
     */
    double finalCost_;

    /**
     * @brief Предоставленная скидка (руб)
     */
    double discountApplied_;
};
