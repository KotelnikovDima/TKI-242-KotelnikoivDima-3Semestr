#include "Shipment.h"
#include "FormatUtils.h"

Shipment::Shipment(const std::string& shipmentId,
                   const std::string& clientName,
                   const std::string& routeName,
                   const double distanceKm,
                   const Cargo& cargo,
                   const TransportType transportType,
                   const std::string& transportModel,
                   const Date& date,
                   const double finalCost,
                   const double discountApplied)
    : shipmentId_(shipmentId),
      clientName_(clientName),
      routeName_(routeName),
      distanceKm_(distanceKm),
      cargo_(cargo),
      transportType_(transportType),
      transportModel_(transportModel),
      date_(date),
      finalCost_(finalCost),
      discountApplied_(discountApplied) {
}

const std::string& Shipment::GetShipmentId() const noexcept {
    return shipmentId_;
}

const std::string& Shipment::GetClientName() const noexcept {
    return clientName_;
}

const std::string& Shipment::GetRouteName() const noexcept {
    return routeName_;
}

double Shipment::GetDistanceKm() const noexcept {
    return distanceKm_;
}

const Cargo& Shipment::GetCargo() const noexcept {
    return cargo_;
}

TransportType Shipment::GetTransportType() const noexcept {
    return transportType_;
}

const std::string& Shipment::GetTransportModel() const noexcept {
    return transportModel_;
}

const Date& Shipment::GetDate() const noexcept {
    return date_;
}

double Shipment::GetFinalCost() const noexcept {
    return finalCost_;
}

double Shipment::GetDiscountApplied() const noexcept {
    return discountApplied_;
}

double Shipment::GetCargoTurnoverTkm() const noexcept {
    return cargo_.GetWeightTons() * distanceKm_;
}

std::string Shipment::GetInfo() const {
    return "[" + shipmentId_ + "] " + date_.ToString() + " | маршрут: \"" + routeName_ + "\" (" +
           FormatUtils::FormatDecimal(distanceKm_, 0) + " км) | " +
           "клиент: \"" + clientName_ + "\" | " +
           "груз: " + cargo_.GetInfo() + " | " +
           "ТС: " + transportModel_ + " (" + TransportTypeHelper::ToString(transportType_) + ") | " +
           "грузооборот: " + FormatUtils::FormatDecimal(GetCargoTurnoverTkm(), 1) + " т·км | " +
           "стоимость: " + FormatUtils::FormatMoney(finalCost_) + " руб. " +
           "(скидка: " + FormatUtils::FormatMoney(discountApplied_) + " руб.)";
}
