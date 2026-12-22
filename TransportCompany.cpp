#include "TransportCompany.h"
#include "FormatUtils.h"
#include <algorithm>

namespace {
    template <typename T>
    void FilterVehiclesByRoute(const std::vector<T>& source,
                               const std::string& routeName,
                               std::vector<T>& outVehicles) {
        outVehicles.clear();
        for (const T& v : source) {
            if (v.IsAssignedToRoute(routeName)) {
                outVehicles.push_back(v);
            }
        }
    }

    template <typename T>
    bool CalculateTariffInFleet(const std::vector<T>& source,
                                const std::string& routeName,
                                const double distanceKm,
                                const double cargoWeightTons,
                                double& outCost,
                                std::string& outModel) {
        for (const T& v : source) {
            if (v.IsAssignedToRoute(routeName)) {
                outCost = v.CalculateCost(distanceKm, cargoWeightTons);
                outModel = v.GetModel();
                return true;
            }
        }
        if (!source.empty()) {
            outCost = source.front().CalculateCost(distanceKm, cargoWeightTons);
            outModel = source.front().GetModel();
            return true;
        }
        return false;
    }
}

CostCalculationResult::CostCalculationResult()
    : routeName(""),
      transportType(TransportType::Road),
      distanceKm(0.0),
      cargoWeightTons(0.0),
      baseRoutePrice(0.0),
      transportTariffCost(0.0),
      subtotal(0.0),
      isRegularClient(false),
      discountPercent(0.0),
      discountAmount(0.0),
      finalCost(0.0),
      explanation("") {
}

RouteTurnoverSummary::RouteTurnoverSummary()
    : routeName(""),
      distanceKm(0.0),
      totalShipmentsCount(0),
      totalWeightTons(0.0),
      totalTurnoverTkm(0.0),
      totalRevenue(0.0) {
}

std::string RouteTurnoverSummary::GetSummaryInfo() const {
    std::string result = "Маршрут: \"" + routeName + "\" (" +
                         FormatUtils::FormatDecimal(distanceKm, 0) + " км)\n";
    result += "  Выполненных рейсов: " + std::to_string(totalShipmentsCount) + "\n";
    result += "  Перевезено грузов:   " + FormatUtils::FormatDecimal(totalWeightTons, 2) + " т\n";
    result += "  Грузооборот:         " + FormatUtils::FormatDecimal(totalTurnoverTkm, 1) + " т·км\n";
    result += "  Общая выручка:       " + FormatUtils::FormatMoney(totalRevenue) + " руб.";
    return result;
}

TransportCompany::TransportCompany(const std::string& name)
    : name_(name) {
}

const std::string& TransportCompany::GetName() const noexcept {
    return name_;
}

void TransportCompany::AddRoute(const Route& route) {
    for (size_t i = 0; i < routes_.size(); ++i) {
        if (FormatUtils::EqualsIgnoreCase(routes_[i].GetName(), route.GetName())) {
            routes_[i] = route;
            return;
        }
    }
    routes_.push_back(route);
}

void TransportCompany::AddTransport(const AirTransport& transport) {
    airFleet_.push_back(transport);
}

void TransportCompany::AddTransport(const RoadTransport& transport) {
    roadFleet_.push_back(transport);
}

void TransportCompany::AddTransport(const RailTransport& transport) {
    railFleet_.push_back(transport);
}

void TransportCompany::AddTransport(const SeaTransport& transport) {
    seaFleet_.push_back(transport);
}

void TransportCompany::AddTransport(const RiverTransport& transport) {
    riverFleet_.push_back(transport);
}

void TransportCompany::RegisterClient(const Client& client) {
    for (size_t i = 0; i < clients_.size(); ++i) {
        if (FormatUtils::EqualsIgnoreCase(clients_[i].GetName(), client.GetName())) {
            clients_[i] = client;
            return;
        }
    }
    clients_.push_back(client);
}

void TransportCompany::RegisterShipment(const Shipment& shipment) {
    shipments_.push_back(shipment);
}

const std::vector<Route>& TransportCompany::GetRoutes() const noexcept {
    return routes_;
}

bool TransportCompany::FindRoute(const std::string& routeName, Route& found) const {
    for (const Route& r : routes_) {
        if (FormatUtils::EqualsIgnoreCase(r.GetName(), routeName)) {
            found = r;
            return true;
        }
    }
    return false;
}

void TransportCompany::GetVehiclesOnRoute(const std::string& routeName, std::vector<AirTransport>& outVehicles) const {
    FilterVehiclesByRoute(airFleet_, routeName, outVehicles);
}

void TransportCompany::GetVehiclesOnRoute(const std::string& routeName, std::vector<RoadTransport>& outVehicles) const {
    FilterVehiclesByRoute(roadFleet_, routeName, outVehicles);
}

void TransportCompany::GetVehiclesOnRoute(const std::string& routeName, std::vector<RailTransport>& outVehicles) const {
    FilterVehiclesByRoute(railFleet_, routeName, outVehicles);
}

void TransportCompany::GetVehiclesOnRoute(const std::string& routeName, std::vector<SeaTransport>& outVehicles) const {
    FilterVehiclesByRoute(seaFleet_, routeName, outVehicles);
}

void TransportCompany::GetVehiclesOnRoute(const std::string& routeName, std::vector<RiverTransport>& outVehicles) const {
    FilterVehiclesByRoute(riverFleet_, routeName, outVehicles);
}

const std::vector<AirTransport>& TransportCompany::GetAirVehicles() const noexcept {
    return airFleet_;
}

const std::vector<RoadTransport>& TransportCompany::GetRoadVehicles() const noexcept {
    return roadFleet_;
}

const std::vector<RailTransport>& TransportCompany::GetRailVehicles() const noexcept {
    return railFleet_;
}

const std::vector<SeaTransport>& TransportCompany::GetSeaVehicles() const noexcept {
    return seaFleet_;
}

const std::vector<RiverTransport>& TransportCompany::GetRiverVehicles() const noexcept {
    return riverFleet_;
}

std::vector<TransportType> TransportCompany::GetTravelVariantsForRoute(const std::string& routeName) const {
    Route r;
    if (!FindRoute(routeName, r)) {
        return {};
    }
    return r.GetSupportedTransportTypes();
}

std::string TransportCompany::GetTravelVariantsString(const std::string& routeName) const {
    Route r;
    if (!FindRoute(routeName, r)) {
        return "Маршрут \"" + routeName + "\" не найден";
    }
    return r.GetVariantsString();
}

bool TransportCompany::CalculateVehicleTariff(const std::string& routeName,
                                              const TransportType type,
                                              const double distanceKm,
                                              const double cargoWeightTons,
                                              double& outCost,
                                              std::string& outModel) const {
    switch (type) {
    case TransportType::Air:   return CalculateTariffInFleet(airFleet_, routeName, distanceKm, cargoWeightTons, outCost, outModel);
    case TransportType::Road:  return CalculateTariffInFleet(roadFleet_, routeName, distanceKm, cargoWeightTons, outCost, outModel);
    case TransportType::Rail:  return CalculateTariffInFleet(railFleet_, routeName, distanceKm, cargoWeightTons, outCost, outModel);
    case TransportType::Sea:   return CalculateTariffInFleet(seaFleet_, routeName, distanceKm, cargoWeightTons, outCost, outModel);
    case TransportType::River: return CalculateTariffInFleet(riverFleet_, routeName, distanceKm, cargoWeightTons, outCost, outModel);
    }
    return false;
}

CostCalculationResult TransportCompany::CalculateShippingCost(const std::string& routeName,
                                                            const TransportType transportType,
                                                            const double cargoWeightTons,
                                                            const std::string& clientName) const {
    Client c;
    const bool found = FindClient(clientName, c);
    const bool isReg = found ? c.IsRegular() : false;
    const double discount = found ? c.GetDiscountPercent() : 0.0;
    return CalculateShippingCostWithDiscount(routeName, transportType, cargoWeightTons, isReg, discount);
}

CostCalculationResult TransportCompany::CalculateShippingCostForClient(const std::string& routeName,
                                                                      const TransportType transportType,
                                                                      const double cargoWeightTons,
                                                                      const std::string& clientName) const {
    return CalculateShippingCost(routeName, transportType, cargoWeightTons, clientName);
}

CostCalculationResult TransportCompany::CalculateShippingCostWithDiscount(const std::string& routeName,
                                                                          const TransportType transportType,
                                                                          const double cargoWeightTons,
                                                                          const bool isRegularClient,
                                                                          const double discountPercent) const {
    CostCalculationResult res;
    res.routeName = routeName;
    res.transportType = transportType;
    res.cargoWeightTons = cargoWeightTons;
    res.isRegularClient = isRegularClient;
    res.discountPercent = isRegularClient ? std::max(0.0, std::min(100.0, discountPercent)) : 0.0;

    Route route;
    if (!FindRoute(routeName, route)) {
        res.explanation = "Маршрут \"" + routeName + "\" не найден в реестре компании.";
        return res;
    }

    res.distanceKm = route.GetDistanceKm();
    res.baseRoutePrice = route.GetBasePrice();

    if (!route.SupportsTransportType(transportType)) {
        res.explanation = "Вид транспорта \"" + TransportTypeHelper::ToString(transportType) +
                          "\" не поддерживается на маршруте \"" + routeName + "\".";
        return res;
    }

    std::string vehicleModel;
    if (!CalculateVehicleTariff(routeName, transportType, res.distanceKm, cargoWeightTons, res.transportTariffCost, vehicleModel)) {
        res.explanation = "В компании отсутствует транспорт вида \"" +
                          TransportTypeHelper::ToString(transportType) + "\".";
        return res;
    }

    res.subtotal = res.baseRoutePrice + res.transportTariffCost;

    if (res.isRegularClient && res.discountPercent > 0.0) {
        res.discountAmount = res.subtotal * (res.discountPercent / 100.0);
    } else {
        res.discountAmount = 0.0;
    }

    res.finalCost = res.subtotal - res.discountAmount;

    res.explanation = "Расчет стоимости доставки по маршруту \"" + routeName + "\":\n";
    res.explanation += "  Вид транспорта:        " + TransportTypeHelper::ToString(transportType) + "\n";
    res.explanation += "  Используемое ТС:       " + vehicleModel + "\n";
    res.explanation += "  Расстояние перевозки:  " + FormatUtils::FormatDecimal(res.distanceKm, 0) + " км\n";
    res.explanation += "  Вес груза:             " + FormatUtils::FormatDecimal(cargoWeightTons, 2) + " т\n";
    res.explanation += "  Базовый тариф маршрута: " + FormatUtils::FormatMoney(res.baseRoutePrice) + " руб.\n";
    res.explanation += "  Тариф за пробег ТС:    " + FormatUtils::FormatMoney(res.transportTariffCost) + " руб.\n";
    res.explanation += "  Сумма без скидки:      " + FormatUtils::FormatMoney(res.subtotal) + " руб.\n";
    if (res.isRegularClient) {
        res.explanation += "  Скидка постоянного клиента (" +
                           FormatUtils::FormatDecimal(res.discountPercent, 1) + "%): -" +
                           FormatUtils::FormatMoney(res.discountAmount) + " руб.\n";
    }
    res.explanation += "  ИТОГО К ОПЛАТЕ:        " + FormatUtils::FormatMoney(res.finalCost) + " руб.";

    return res;
}

RouteTurnoverSummary TransportCompany::GetCargoTurnoverForRoute(const std::string& routeName) const {
    RouteTurnoverSummary summary;
    summary.routeName = routeName;

    Route r;
    summary.distanceKm = FindRoute(routeName, r) ? r.GetDistanceKm() : 0.0;

    for (const Shipment& sh : shipments_) {
        if (FormatUtils::EqualsIgnoreCase(sh.GetRouteName(), routeName)) {
            summary.shipments.push_back(sh);
            summary.totalWeightTons += sh.GetCargo().GetWeightTons();
            summary.totalTurnoverTkm += sh.GetCargoTurnoverTkm();
            summary.totalRevenue += sh.GetFinalCost();
        }
    }
    summary.totalShipmentsCount = summary.shipments.size();

    return summary;
}

bool TransportCompany::FindClient(const std::string& clientName, Client& found) const {
    for (const Client& c : clients_) {
        if (FormatUtils::EqualsIgnoreCase(c.GetName(), clientName)) {
            found = c;
            return true;
        }
    }
    return false;
}

const std::vector<Shipment>& TransportCompany::GetAllShipments() const noexcept {
    return shipments_;
}
