#include "Transport.h"
#include "FormatUtils.h"
#include <cmath>

Transport::Transport(const std::string& model,
                     const std::string& registrationNumber,
                     const double capacityTons,
                     const double averageSpeedKmh,
                     const double costPerKm,
                     const std::string& assignedRoute)
    : model_(model),
      registrationNumber_(registrationNumber),
      capacityTons_(capacityTons),
      averageSpeedKmh_(averageSpeedKmh),
      costPerKm_(costPerKm),
      assignedRoute_(assignedRoute) {
}

const std::string& Transport::GetModel() const noexcept {
    return model_;
}

const std::string& Transport::GetRegistrationNumber() const noexcept {
    return registrationNumber_;
}

double Transport::GetCapacityTons() const noexcept {
    return capacityTons_;
}

double Transport::GetAverageSpeedKmh() const noexcept {
    return averageSpeedKmh_;
}

double Transport::GetCostPerKm() const noexcept {
    return costPerKm_;
}

const std::string& Transport::GetAssignedRoute() const noexcept {
    return assignedRoute_;
}

void Transport::AssignRoute(const std::string& routeName) {
    assignedRoute_ = routeName;
}

void Transport::UnassignRoute() noexcept {
    assignedRoute_.clear();
}

bool Transport::IsAssignedToRoute(const std::string& routeName) const {
    if (assignedRoute_.empty() || routeName.empty()) {
        return false;
    }
    return FormatUtils::EqualsIgnoreCase(assignedRoute_, routeName);
}

bool Transport::IsInReserve() const noexcept {
    return assignedRoute_.empty();
}

double Transport::CalculateCost(const double distanceKm, const double cargoWeightTons) const {
    if (distanceKm <= 0.0) {
        return 0.0;
    }
    const double baseTripCost = distanceKm * costPerKm_;

    if (cargoWeightTons > capacityTons_ && capacityTons_ > 0.0) {
        const double tripsNeeded = std::ceil(cargoWeightTons / capacityTons_);
        return baseTripCost * tripsNeeded;
    }

    return baseTripCost;
}

double Transport::CalculateDeliveryTimeHours(const double distanceKm) const {
    if (distanceKm <= 0.0 || averageSpeedKmh_ <= 0.0) {
        return 0.0;
    }
    return distanceKm / averageSpeedKmh_;
}

double Transport::CalculateTripCost(const double distanceKm) const {
    if (distanceKm <= 0.0) {
        return 0.0;
    }
    return distanceKm * costPerKm_;
}

std::string Transport::GetInfo() const {
    std::string result = GetTypeName() + " \"" + model_ + "\" [" + registrationNumber_ + "] | ";
    result += "г/п: " + FormatUtils::FormatDecimal(capacityTons_, 1) + " т | ";
    result += "скорость: " + FormatUtils::FormatDecimal(averageSpeedKmh_, 0) + " км/ч | ";
    result += "тариф: " + FormatUtils::FormatMoney(costPerKm_) + " руб/км | ";

    if (IsInReserve()) {
        result += "статус: В резерве";
    } else {
        result += "маршрут: \"" + assignedRoute_ + "\"";
    }

    const std::string specific = GetSpecificInfo();
    if (!specific.empty()) {
        result += " | " + specific;
    }

    return result;
}
