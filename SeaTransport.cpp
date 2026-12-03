#include "SeaTransport.h"
#include "FormatUtils.h"

SeaTransport::SeaTransport(const std::string& model,
                           const std::string& registrationNumber,
                           const double capacityTons,
                           const double averageSpeedKmh,
                           const double costPerKm,
                           const std::string& vesselType,
                           const double maxDraftMeters,
                           const std::string& assignedRoute)
    : Transport(model, registrationNumber, capacityTons, averageSpeedKmh, costPerKm, assignedRoute),
      vesselType_(vesselType),
      maxDraftMeters_(maxDraftMeters) {
}

const std::string& SeaTransport::GetVesselType() const noexcept {
    return vesselType_;
}

void SeaTransport::SetVesselType(const std::string& vesselType) {
    vesselType_ = vesselType;
}

double SeaTransport::GetMaxDraftMeters() const noexcept {
    return maxDraftMeters_;
}

void SeaTransport::SetMaxDraftMeters(const double maxDraftMeters) noexcept {
    maxDraftMeters_ = maxDraftMeters;
}

TransportType SeaTransport::GetType() const noexcept {
    return TransportType::Sea;
}

std::string SeaTransport::GetTypeName() const {
    return "Морской (судно/контейнеровоз)";
}

std::string SeaTransport::GetSpecificInfo() const {
    return "тип судна: " + vesselType_ + ", осадка: " +
           FormatUtils::FormatDecimal(maxDraftMeters_, 1) + " м";
}
