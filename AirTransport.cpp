#include "AirTransport.h"
#include "FormatUtils.h"

AirTransport::AirTransport(const std::string& model,
                           const std::string& registrationNumber,
                           const double capacityTons,
                           const double averageSpeedKmh,
                           const double costPerKm,
                           const int maxAltitudeMeters,
                           const int flightRangeKm,
                           const std::string& assignedRoute)
    : Transport(model, registrationNumber, capacityTons, averageSpeedKmh, costPerKm, assignedRoute),
      maxAltitudeMeters_(maxAltitudeMeters),
      flightRangeKm_(flightRangeKm) {
}

int AirTransport::GetMaxAltitudeMeters() const noexcept {
    return maxAltitudeMeters_;
}

void AirTransport::SetMaxAltitudeMeters(const int maxAltitudeMeters) noexcept {
    maxAltitudeMeters_ = maxAltitudeMeters;
}

int AirTransport::GetFlightRangeKm() const noexcept {
    return flightRangeKm_;
}

void AirTransport::SetFlightRangeKm(const int flightRangeKm) noexcept {
    flightRangeKm_ = flightRangeKm;
}

TransportType AirTransport::GetType() const noexcept {
    return TransportType::Air;
}

std::string AirTransport::GetTypeName() const {
    return "Воздушный (самолет)";
}

std::string AirTransport::GetSpecificInfo() const {
    return "макс. высота: " + std::to_string(maxAltitudeMeters_) + " м, дальность: " +
           std::to_string(flightRangeKm_) + " км";
}
