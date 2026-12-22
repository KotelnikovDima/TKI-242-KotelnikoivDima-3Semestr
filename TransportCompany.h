#pragma once
#include <string>
#include <vector>
#include "AirTransport.h"
#include "Cargo.h"
#include "Client.h"
#include "RailTransport.h"
#include "RiverTransport.h"
#include "RoadTransport.h"
#include "Route.h"
#include "SeaTransport.h"
#include "Shipment.h"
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

    /**
     * @brief Возвращает название компании.
     * @return Константная ссылка на название компании.
     */
    const std::string& GetName() const noexcept;

    /**
     * @brief Добавляет обслуживаемый маршрут.
     * @param route Маршрут для добавления (если маршрут с таким именем уже есть, он обновляется).
     */
    void AddRoute(const Route& route);

    /**
     * @brief Добавляет воздушный транспорт в парк компании.
     * @param transport Объект воздушного транспорта.
     */
    void AddTransport(const AirTransport& transport);

    /**
     * @brief Добавляет автомобильный транспорт в парк компании.
     * @param transport Объект автомобильного транспорта.
     */
    void AddTransport(const RoadTransport& transport);

    /**
     * @brief Добавляет железнодорожный транспорт в парк компании.
     * @param transport Объект железнодорожного транспорта.
     */
    void AddTransport(const RailTransport& transport);

    /**
     * @brief Добавляет морской транспорт в парк компании.
     * @param transport Объект морского транспорта.
     */
    void AddTransport(const SeaTransport& transport);

    /**
     * @brief Добавляет речной транспорт в парк компании.
     * @param transport Объект речного транспорта.
     */
    void AddTransport(const RiverTransport& transport);

    /**
     * @brief Регистрирует клиента в базе.
     * @param client Объект клиента.
     */
    void RegisterClient(const Client& client);

    /**
     * @brief Регистрирует выполненный рейс в журнале.
     * @param shipment Объект выполненной перевозки.
     */
    void RegisterShipment(const Shipment& shipment);

    /**
     * @brief Возвращает все обслуживаемые компанией маршруты.
     * @return Константная ссылка на вектор маршрутов.
     */
    const std::vector<Route>& GetRoutes() const noexcept;

    /**
     * @brief Ищет маршрут по названию (регистронезависимо).
     * @param routeName Название маршрута.
     * @param found     Объект, в который записывается найденный маршрут.
     * @return true, если маршрут найден; иначе false.
     */
    bool FindRoute(const std::string& routeName, Route& found) const;

    /**
     * @brief Получает воздушный транспорт, занятый на указанном маршруте.
     * @param routeName   Название маршрута.
     * @param outVehicles Вектор, в который записывается найденный транспорт (предварительно очищается).
     */
    void GetVehiclesOnRoute(const std::string& routeName, std::vector<AirTransport>& outVehicles) const;

    /**
     * @brief Получает автомобильный транспорт, занятый на указанном маршруте.
     * @param routeName   Название маршрута.
     * @param outVehicles Вектор, в который записывается найденный транспорт (предварительно очищается).
     */
    void GetVehiclesOnRoute(const std::string& routeName, std::vector<RoadTransport>& outVehicles) const;

    /**
     * @brief Получает железнодорожный транспорт, занятый на указанном маршруте.
     * @param routeName   Название маршрута.
     * @param outVehicles Вектор, в который записывается найденный транспорт (предварительно очищается).
     */
    void GetVehiclesOnRoute(const std::string& routeName, std::vector<RailTransport>& outVehicles) const;

    /**
     * @brief Получает морской транспорт, занятый на указанном маршруте.
     * @param routeName   Название маршрута.
     * @param outVehicles Вектор, в который записывается найденный транспорт (предварительно очищается).
     */
    void GetVehiclesOnRoute(const std::string& routeName, std::vector<SeaTransport>& outVehicles) const;

    /**
     * @brief Получает речной транспорт, занятый на указанном маршруте.
     * @param routeName   Название маршрута.
     * @param outVehicles Вектор, в который записывается найденный транспорт (предварительно очищается).
     */
    void GetVehiclesOnRoute(const std::string& routeName, std::vector<RiverTransport>& outVehicles) const;

    /**
     * @brief Возвращает весь воздушный транспорт компании.
     * @return Константная ссылка на вектор воздушного транспорта.
     */
    const std::vector<AirTransport>& GetAirVehicles() const noexcept;

    /**
     * @brief Возвращает весь автомобильный транспорт компании.
     * @return Константная ссылка на вектор автомобильного транспорта.
     */
    const std::vector<RoadTransport>& GetRoadVehicles() const noexcept;

    /**
     * @brief Возвращает весь железнодорожный транспорт компании.
     * @return Константная ссылка на вектор железнодорожного транспорта.
     */
    const std::vector<RailTransport>& GetRailVehicles() const noexcept;

    /**
     * @brief Возвращает весь морской транспорт компании.
     * @return Константная ссылка на вектор морского транспорта.
     */
    const std::vector<SeaTransport>& GetSeaVehicles() const noexcept;

    /**
     * @brief Возвращает весь речной транспорт компании.
     * @return Константная ссылка на вектор речного транспорта.
     */
    const std::vector<RiverTransport>& GetRiverVehicles() const noexcept;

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

    /**
     * @brief Расчет стоимости перевозки для клиента по имени.
     * @param routeName       Название маршрута.
     * @param transportType   Вид транспорта.
     * @param cargoWeightTons Вес груза в тоннах.
     * @param clientName      Имя/наименование клиента.
     * @return Структура с детализацией расчета и скидки.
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
    CostCalculationResult CalculateShippingCostWithDiscount(const std::string& routeName,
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

    /**
     * @brief Ищет клиента по имени (регистронезависимо).
     * @param clientName Имя/наименование клиента.
     * @param found      Объект, в который записывается найденный клиент.
     * @return true, если клиент найден; иначе false.
     */
    bool FindClient(const std::string& clientName, Client& found) const;

    /**
     * @brief Возвращает журнал всех выполненных рейсов.
     * @return Константная ссылка на вектор выполненных перевозок.
     */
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
     * @brief Парк воздушного транспорта компании
     */
    std::vector<AirTransport> airFleet_;

    /**
     * @brief Парк автомобильного транспорта компании
     */
    std::vector<RoadTransport> roadFleet_;

    /**
     * @brief Парк железнодорожного транспорта компании
     */
    std::vector<RailTransport> railFleet_;

    /**
     * @brief Парк морского транспорта компании
     */
    std::vector<SeaTransport> seaFleet_;

    /**
     * @brief Парк речного транспорта компании
     */
    std::vector<RiverTransport> riverFleet_;

    /**
     * @brief База зарегистрированных клиентов
     */
    std::vector<Client> clients_;

    /**
     * @brief Журнал выполненных рейсов и перевозок
     */
    std::vector<Shipment> shipments_;

    /**
     * @brief Рассчитывает тарифную стоимость и модель подходящего ТС указанного типа.
     * @param routeName       Название маршрута.
     * @param type            Вид транспорта.
     * @param distanceKm      Расстояние перевозки (км).
     * @param cargoWeightTons Вес груза (тонны).
     * @param outCost         Выходной параметр: рассчитанная стоимость пробега ТС.
     * @param outModel        Выходной параметр: модель выбранного ТС.
     * @return true, если подходящее ТС найдено; иначе false.
     */
    bool CalculateVehicleTariff(const std::string& routeName,
                                const TransportType type,
                                const double distanceKm,
                                const double cargoWeightTons,
                                double& outCost,
                                std::string& outModel) const;
};
