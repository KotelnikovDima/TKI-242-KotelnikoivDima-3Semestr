#include "Cargo.h"
#include "FormatUtils.h"

Cargo::Cargo(const std::string& description,
             const double weightTons,
             const double volumeM3,
             const bool isFragile)
    : description_(description),
      weightTons_(weightTons),
      volumeM3_(volumeM3),
      isFragile_(isFragile) {
}

const std::string& Cargo::GetDescription() const noexcept {
    return description_;
}

double Cargo::GetWeightTons() const noexcept {
    return weightTons_;
}

double Cargo::GetVolumeM3() const noexcept {
    return volumeM3_;
}

bool Cargo::IsFragile() const noexcept {
    return isFragile_;
}

double Cargo::CalculateDensity() const noexcept {
    if (volumeM3_ <= 0.0) {
        return 0.0;
    }
    return weightTons_ / volumeM3_;
}

std::string Cargo::GetInfo() const {
    std::string result = "\"" + description_ + "\", масса: " +
                         FormatUtils::FormatDecimal(weightTons_, 2) + " т, объем: " +
                         FormatUtils::FormatDecimal(volumeM3_, 1) + " м3";
    if (isFragile_) {
        result += " [Хрупкий груз]";
    }
    return result;
}
