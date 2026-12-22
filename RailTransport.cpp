#include "RailTransport.h"
#include "FormatUtils.h"

RailTransport::RailTransport(const std::string& model,
                             const std::string& registrationNumber,
                             const double capacityTons,
                             const double averageSpeedKmh,
                             const double costPerKm,
                             const std::string& locomotiveType,
                             const int carriageCount,
                             const std::string& assignedRoute)
    : Transport(model, registrationNumber, capacityTons, averageSpeedKmh, costPerKm, assignedRoute),
      locomotiveType_(locomotiveType),
      carriageCount_(carriageCount) {
}

const std::string& RailTransport::GetLocomotiveType() const noexcept {
    return locomotiveType_;
}

void RailTransport::SetLocomotiveType(const std::string& locomotiveType) {
    locomotiveType_ = locomotiveType;
}

int RailTransport::GetCarriageCount() const noexcept {
    return carriageCount_;
}

void RailTransport::SetCarriageCount(const int carriageCount) noexcept {
    carriageCount_ = carriageCount;
}

TransportType RailTransport::GetType() const noexcept {
    return TransportType::Rail;
}

std::string RailTransport::GetTypeName() const {
    return "Железнодорожный (поезд)";
}

std::string RailTransport::GetSpecificInfo() const {
    return "тяга: " + locomotiveType_ + ", вагонов: " + std::to_string(carriageCount_);
}
