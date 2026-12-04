#include "TransportCompany.h"
#include "FormatUtils.h"
#include <algorithm>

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

void TransportCompany::AddTransport(Transport* const transport) {
    if (transport) {
        fleet_.push_back(transport);
    }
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

const Route* TransportCompany::FindRoute(const std::string& routeName) const {
    for (const auto& r : routes_) {
        if (FormatUtils::EqualsIgnoreCase(r.GetName(), routeName)) {
            return &r;
        }
    }
    return nullptr;
}

std::vector<Transport*> TransportCompany::GetVehiclesOnRoute(const std::string& routeName) const {
    std::vector<Transport*> result;
    for (auto* const v : fleet_) {
        if (v && v->IsAssignedToRoute(routeName)) {
            result.push_back(v);
        }
    }
    return result;
}

const std::vector<Transport*>& TransportCompany::GetAllVehicles() const noexcept {
    return fleet_;
}

std::vector<TransportType> TransportCompany::GetTravelVariantsForRoute(const std::string& routeName) const {
    const Route* r = FindRoute(routeName);
    if (!r) {
        return {};
    }
    return r->GetSupportedTransportTypes();
}

std::string TransportCompany::GetTravelVariantsString(const std::string& routeName) const {
    const Route* r = FindRoute(routeName);
    if (!r) {
        return "Маршрут \"" + routeName + "\" не найден";
    }
    return r->GetVariantsString();
}

Transport* TransportCompany::FindRepresentativeVehicle(const std::string& routeName, const TransportType type) const {
    for (auto* const v : fleet_) {
        if (v && v->GetType() == type && v->IsAssignedToRoute(routeName)) {
            return v;
        }
    }
    for (auto* const v : fleet_) {
        if (v && v->GetType() == type) {
            return v;
        }
    }
    return nullptr;
}

CostCalculationResult TransportCompany::CalculateShippingCost(const std::string& routeName,
                                                            const TransportType transportType,
                                                            const double cargoWeightTons,
                                                            const std::string& clientName) const {
    const Client* c = FindClient(clientName);
    const bool isReg = c ? c->IsRegular() : false;
    const double discount = c ? c->GetDiscountPercent() : 0.0;
    return CalculateShippingCost(routeName, transportType, cargoWeightTons, isReg, discount);
}

CostCalculationResult TransportCompany::CalculateShippingCost(const std::string& routeName,
                                                            const TransportType transportType,
                                                            const double cargoWeightTons,
                                                            const char* const clientName) const {
    return CalculateShippingCost(routeName, transportType, cargoWeightTons, std::string(clientName ? clientName : ""));
}

CostCalculationResult TransportCompany::CalculateShippingCostForClient(const std::string& routeName,
                                                                      const TransportType transportType,
                                                                      const double cargoWeightTons,
                                                                      const std::string& clientName) const {
    return CalculateShippingCost(routeName, transportType, cargoWeightTons, clientName);
}

CostCalculationResult TransportCompany::CalculateShippingCost(const std::string& routeName,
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

    const Route* route = FindRoute(routeName);
    if (!route) {
        res.explanation = "Маршрут \"" + routeName + "\" не найден в реестре компании.";
        return res;
    }

    res.distanceKm = route->GetDistanceKm();
    res.baseRoutePrice = route->GetBasePrice();

    if (!route->SupportsTransportType(transportType)) {
        res.explanation = "Вид транспорта \"" + TransportTypeHelper::ToString(transportType) +
                          "\" не поддерживается на маршруте \"" + routeName + "\".";
        return res;
    }

    Transport* vehicle = FindRepresentativeVehicle(routeName, transportType);
    if (!vehicle) {
        res.explanation = "В компании отсутствует транспорт вида \"" +
                          TransportTypeHelper::ToString(transportType) + "\".";
        return res;
    }

    res.transportTariffCost = vehicle->CalculateCost(res.distanceKm, cargoWeightTons);

    res.subtotal = res.baseRoutePrice + res.transportTariffCost;

    if (res.isRegularClient && res.discountPercent > 0.0) {
        res.discountAmount = res.subtotal * (res.discountPercent / 100.0);
    } else {
        res.discountAmount = 0.0;
    }

    res.finalCost = res.subtotal - res.discountAmount;

    res.explanation = "Расчет стоимости доставки по маршруту \"" + routeName + "\":\n";
    res.explanation += "  Вид транспорта:        " + TransportTypeHelper::ToString(transportType) + "\n";
    res.explanation += "  Используемое ТС:       " + vehicle->GetModel() + "\n";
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

    const Route* r = FindRoute(routeName);
    summary.distanceKm = r ? r->GetDistanceKm() : 0.0;

    for (const auto& sh : shipments_) {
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

const Client* TransportCompany::FindClient(const std::string& clientName) const {
    for (const auto& c : clients_) {
        if (FormatUtils::EqualsIgnoreCase(c.GetName(), clientName)) {
            return &c;
        }
    }
    return nullptr;
}

const std::vector<Shipment>& TransportCompany::GetAllShipments() const noexcept {
    return shipments_;
}
