#include "Route.h"
#include "FormatUtils.h"
#include <algorithm>

Route::Route()
    : name_(""),
      origin_(""),
      destination_(""),
      distanceKm_(0.0),
      basePrice_(0.0),
      supportedTransportTypes_() {
}

Route::Route(const std::string& name,
             const std::string& origin,
             const std::string& destination,
             const double distanceKm,
             const double basePrice,
             const std::vector<TransportType>& supportedTransportTypes)
    : name_(name),
      origin_(origin),
      destination_(destination),
      distanceKm_(distanceKm),
      basePrice_(basePrice),
      supportedTransportTypes_(supportedTransportTypes) {
}

const std::string& Route::GetName() const noexcept {
    return name_;
}

const std::string& Route::GetOrigin() const noexcept {
    return origin_;
}

const std::string& Route::GetDestination() const noexcept {
    return destination_;
}

double Route::GetDistanceKm() const noexcept {
    return distanceKm_;
}

double Route::GetBasePrice() const noexcept {
    return basePrice_;
}

const std::vector<TransportType>& Route::GetSupportedTransportTypes() const noexcept {
    return supportedTransportTypes_;
}

bool Route::SupportsTransportType(const TransportType type) const noexcept {
    for (const TransportType t : supportedTransportTypes_) {
        if (t == type) {
            return true;
        }
    }
    return false;
}

void Route::AddSupportedTransportType(const TransportType type) {
    if (!SupportsTransportType(type)) {
        supportedTransportTypes_.push_back(type);
    }
}

void Route::RemoveSupportedTransportType(const TransportType type) {
    supportedTransportTypes_.erase(
        std::remove(supportedTransportTypes_.begin(), supportedTransportTypes_.end(), type),
        supportedTransportTypes_.end());
}

std::string Route::GetVariantsString() const {
    if (supportedTransportTypes_.empty()) {
        return "нет доступных вариантов";
    }

    std::string result;
    for (size_t i = 0; i < supportedTransportTypes_.size(); ++i) {
        if (i > 0) {
            result += ", ";
        }
        result += TransportTypeHelper::ToString(supportedTransportTypes_[i]);
    }
    return result;
}

std::string Route::GetInfo() const {
    return "\"" + name_ + "\" (" + origin_ + " -> " + destination_ + ") | " +
           FormatUtils::FormatDecimal(distanceKm_, 0) + " км | " +
           "базовая цена: " + FormatUtils::FormatMoney(basePrice_) + " руб. | " +
           "варианты: " + GetVariantsString();
}
