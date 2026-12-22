#include "RiverTransport.h"
#include "FormatUtils.h"

RiverTransport::RiverTransport(const std::string& model,
                               const std::string& registrationNumber,
                               const double capacityTons,
                               const double averageSpeedKmh,
                               const double costPerKm,
                               const std::string& basinType,
                               const bool isSelfPropelled,
                               const std::string& assignedRoute)
    : Transport(model, registrationNumber, capacityTons, averageSpeedKmh, costPerKm, assignedRoute),
      basinType_(basinType),
      isSelfPropelled_(isSelfPropelled) {
}

const std::string& RiverTransport::GetBasinType() const noexcept {
    return basinType_;
}

void RiverTransport::SetBasinType(const std::string& basinType) {
    basinType_ = basinType;
}

bool RiverTransport::IsSelfPropelled() const noexcept {
    return isSelfPropelled_;
}

void RiverTransport::SetSelfPropelled(const bool isSelfPropelled) noexcept {
    isSelfPropelled_ = isSelfPropelled;
}

TransportType RiverTransport::GetType() const noexcept {
    return TransportType::River;
}

std::string RiverTransport::GetTypeName() const {
    return "Речной (судно/баржа)";
}

std::string RiverTransport::GetSpecificInfo() const {
    std::string propulsion = isSelfPropelled_ ? "самоходное" : "буксируемое / баржа";
    return "бассейн: " + basinType_ + ", тип: " + propulsion;
}
