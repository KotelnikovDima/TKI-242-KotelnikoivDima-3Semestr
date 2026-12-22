#include "Client.h"
#include "FormatUtils.h"
#include <algorithm>

Client::Client()
    : name_(""),
      phone_(""),
      isRegular_(false),
      discountPercent_(0.0) {
}

Client::Client(const std::string& name,
               const std::string& phone,
               const bool isRegular,
               const double discountPercent)
    : name_(name),
      phone_(phone),
      isRegular_(isRegular),
      discountPercent_(std::max(0.0, std::min(100.0, discountPercent))) {
}

const std::string& Client::GetName() const noexcept {
    return name_;
}

const std::string& Client::GetPhone() const noexcept {
    return phone_;
}

void Client::SetPhone(const std::string& phone) {
    phone_ = phone;
}

bool Client::IsRegular() const noexcept {
    return isRegular_;
}

double Client::GetDiscountPercent() const noexcept {
    return discountPercent_;
}

void Client::SetRegular(const bool regular, const double discountPercent) noexcept {
    isRegular_ = regular;
    if (regular) {
        discountPercent_ = std::max(0.0, std::min(100.0, discountPercent));
    } else {
        discountPercent_ = 0.0;
    }
}

std::string Client::GetInfo() const {
    std::string result = "\"" + name_ + "\" (тел: " + phone_ + ") - ";
    if (isRegular_) {
        result += "Постоянный клиент (персональная скидка: " +
                  FormatUtils::FormatDecimal(discountPercent_, 1) + "%)";
    } else {
        result += "Базовый тариф (без скидки)";
    }
    return result;
}
