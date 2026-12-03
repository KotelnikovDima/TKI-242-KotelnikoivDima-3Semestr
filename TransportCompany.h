#pragma once
#include <string>
#include <vector>
#include "Cargo.h"
#include "Client.h"
#include "Route.h"
#include "Shipment.h"
#include "Transport.h"
#include "TransportType.h"

/**
 * @brief Результат расчета стоимости перевозки с детализацией скидки.
 */
struct CostCalculationResult {
    /** @brief Название маршрута */
    std::string routeName;

    /** @brief Выбранный вид транспорта */
    TransportType transportType;

    /** @brief Протяженность маршрута (км) */
    double distanceKm;

    /** @brief Масса груза (т) */
    double cargoWeightTons;

    /** @brief Базовый тариф маршрута (руб.) */
    double baseRoutePrice;

    /** @brief Стоимость пробега транспортного средства (руб.) */
    double transportTariffCost;

    /** @brief Предварительная сумма до применения скидки (руб.) */
    double subtotal;

    /** @brief Признак постоянного клиента */
    bool isRegularClient;

    /** @brief Размер скидки (в процентах) */
    double discountPercent;

    /** @brief Сумма предоставленной скидки (руб.) */
    double discountAmount;

    /** @brief Итоговая стоимость перевозки к оплате (руб.) */
    double finalCost;

    /** @brief Текстовое пояснение с детализацией расчета */
    std::string explanation;

    /** @brief Конструктор по умолчанию, инициализирующий все поля */
    CostCalculationResult();
};

/**
 * @brief Сводка по грузообороту для указанного маршрута.
 */
struct RouteTurnoverSummary {
    /** @brief Название маршрута */
    std::string routeName;

    /** @brief Протяженность маршрута (км) */
    double distanceKm;

    /** @brief Количество выполненных рейсов по маршруту */
    size_t totalShipmentsCount;

    /** @brief Суммарный тоннаж перевезенных грузов (т) */
    double totalWeightTons;

    /** @brief Суммарный грузооборот (т·км) */
    double totalTurnoverTkm;

    /** @brief Общая выручка по маршруту (руб.) */
    double totalRevenue;

    /** @brief Список выполненных рейсов по маршруту */
    std::vector<Shipment> shipments;

    /** @brief Конструктор по умолчанию, инициализирующий все поля */
    RouteTurnoverSummary();

    /**
     * @brief Формирует текстовую сводку по грузообороту маршрута.
     * @return Строка со статистикой маршрута.
     */
    std::string GetSummaryInfo() const;
};

/**
 * @brief Класс транспортной компании для управления маршрутами, транспортом, клиентами и перевозками.
 */
class TransportCompany {
public:
    /**
     * @brief Создает компанию с заданным названием.
     * @param name Название компании.
     */
    explicit TransportCompany(const std::string& name);

    /** @brief Возвращает название компании. */
    const std::string& GetName() const noexcept;

    /** @brief Добавляет обслуживаемый маршрут. */
    void AddRoute(const Route& route);

    /** @brief Добавляет транспортное средство в парк компании. */
    void AddTransport(Transport* const transport);

    /** @brief Регистрирует клиента в базе. */
    void RegisterClient(const Client& client);

    /** @brief Регистрирует выполненный рейс в журнале. */
    void RegisterShipment(const Shipment& shipment);

    /** @brief Возвращает все обслуживаемые компанией маршруты. */
    const std::vector<Route>& GetRoutes() const noexcept;

    /** @brief Ищет маршрут по названию (регистронезависимо). */
    const Route* FindRoute(const std::string& routeName) const;

    /**
     * @brief Возвращает список транспорта, занятого на указанном маршруте.
     * @param routeName Название маршрута.
     * @return Вектор указателей на ТС, закрепленные за этим маршрутом.
     */
    std::vector<Transport*> GetVehiclesOnRoute(const std::string& routeName) const;

    /** @brief Возвращает весь парк транспортных средств компании. */
    const std::vector<Transport*>& GetAllVehicles() const noexcept;

    /**
     * @brief Возвращает список поддерживаемых вариантов проезда/доставки по маршруту.
     * @param routeName Название маршрута.
     * @return Список видов транспорта (TransportType).
     */
    std::vector<TransportType> GetTravelVariantsForRoute(const std::string& routeName) const;

    /**
     * @brief Возвращает строку с описанием вариантов проезда по маршруту.
     * @param routeName Название маршрута.
     * @return Строка со списком доступных видов транспорта.
     */
    std::string GetTravelVariantsString(const std::string& routeName) const;

    /**
     * @brief Рассчитывает стоимость перевозки для зарегистрированного клиента.
     * @param routeName      Название маршрута.
     * @param transportType  Вид транспорта.
     * @param cargoWeightTons Вес груза в тоннах.
     * @param clientName     Имя/наименование клиента (скидка определяется по клиенту).
     * @return Структура с детализацией расчета и скидки.
     */
    CostCalculationResult CalculateShippingCost(const std::string& routeName,
                                                const TransportType transportType,
                                                const double cargoWeightTons,
                                                const std::string& clientName) const;

    /** @brief Перегрузка для строковых литералов во избежание неявного приведения к bool. */
    CostCalculationResult CalculateShippingCost(const std::string& routeName,
                                                const TransportType transportType,
                                                const double cargoWeightTons,
                                                const char* const clientName) const;

    /**
     * @brief Расчет стоимости для клиента по имени.
     */
    CostCalculationResult CalculateShippingCostForClient(const std::string& routeName,
                                                         const TransportType transportType,
                                                         const double cargoWeightTons,
                                                         const std::string& clientName) const;

    /**
     * @brief Рассчитывает стоимость перевозки с явным указанием признака постоянного клиента.
     * @param routeName       Название маршрута.
     * @param transportType   Вид транспорта.
     * @param cargoWeightTons  Вес груза в тоннах.
     * @param isRegularClient Признак постоянного клиента.
     * @param discountPercent Размер скидки в процентах.
     * @return Структура с детализацией расчета и скидки.
     */
    CostCalculationResult CalculateShippingCost(const std::string& routeName,
                                                const TransportType transportType,
                                                const double cargoWeightTons,
                                                const bool isRegularClient,
                                                const double discountPercent = 10.0) const;

    /**
     * @brief Рассчитывает грузооборот и статистику перевозок по данному маршруту.
     * @param routeName Название маршрута.
     * @return Сводка по грузообороту (тонны, тонно-километры, количество рейсов, сумма).
     */
    RouteTurnoverSummary GetCargoTurnoverForRoute(const std::string& routeName) const;

    /** @brief Ищет клиента по имени. */
    const Client* FindClient(const std::string& clientName) const;

    /** @brief Возвращает журнал всех выполненных рейсов. */
    const std::vector<Shipment>& GetAllShipments() const noexcept;

private:
    /**
     * @brief Название транспортной компании
     */
    std::string name_;

    /**
     * @brief Реестр обслуживаемых маршрутов
     */
    std::vector<Route> routes_;

    /**
     * @brief Парк транспортных средств компании
     */
    std::vector<Transport*> fleet_;

    /**
     * @brief База зарегистрированных клиентов
     */
    std::vector<Client> clients_;

    /**
     * @brief Журнал выполненных рейсов и перевозок
     */
    std::vector<Shipment> shipments_;

    /**
     * @brief Находит подходящее ТС указанного типа на маршруте или в компании для оценки тарифа.
     * @param routeName Название маршрута.
     * @param type Вид транспорта.
     * @return Указатель на ТС либо nullptr.
     */
    Transport* FindRepresentativeVehicle(const std::string& routeName, const TransportType type) const;
};
