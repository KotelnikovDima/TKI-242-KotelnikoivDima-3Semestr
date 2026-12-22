#include "RoadTransport.h"
#include "FormatUtils.h"

RoadTransport::RoadTransport(const std::string& model,
                             const std::string& registrationNumber,
                             const double capacityTons,
                             const double averageSpeedKmh,
                             const double costPerKm,
                             const std::string& trailerType,
                             const int axleCount,
                             const std::string& assignedRoute)
    : Transport(model, registrationNumber, capacityTons, averageSpeedKmh, costPerKm, assignedRoute),
      trailerType_(trailerType),
      axleCount_(axleCount) {
}

const std::string& RoadTransport::GetTrailerType() const noexcept {
    return trailerType_;
}

void RoadTransport::SetTrailerType(const std::string& trailerType) {
    trailerType_ = trailerType;
}

int RoadTransport::GetAxleCount() const noexcept {
    return axleCount_;
}

void RoadTransport::SetAxleCount(const int axleCount) noexcept {
    axleCount_ = axleCount;
}

TransportType RoadTransport::GetType() const noexcept {
    return TransportType::Road;
}

std::string RoadTransport::GetTypeName() const {
    return "Автомобильный (грузовой)";
}

std::string RoadTransport::GetSpecificInfo() const {
    return "тип кузова: " + trailerType_ + ", число осей: " + std::to_string(axleCount_);
}
