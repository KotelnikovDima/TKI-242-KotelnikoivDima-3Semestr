#include "FormatUtils.h"
#include <cmath>
#include <cstdint>

namespace FormatUtils {

    std::string FormatDecimal(const double value, const int precision) {
        if (std::isnan(value)) return "NaN";
        if (std::isinf(value)) return value > 0 ? "Inf" : "-Inf";

        const bool negative = value < 0.0;
        double absVal = std::abs(value);

        double factor = 1.0;
        for (int i = 0; i < precision; ++i) {
            factor *= 10.0;
        }

        const auto roundedTotal = static_cast<uint64_t>(std::round(absVal * factor));
        const auto integerPart = roundedTotal / static_cast<uint64_t>(factor);
        const auto fractionalPart = roundedTotal % static_cast<uint64_t>(factor);

        std::string result;
        if (negative && (integerPart > 0 || fractionalPart > 0)) {
            result += "-";
        }
        result += std::to_string(integerPart);

        if (precision > 0) {
            result += ".";
            std::string fracStr = std::to_string(fractionalPart);
            while (static_cast<int>(fracStr.size()) < precision) {
                fracStr = "0" + fracStr;
            }
            result += fracStr;
        }

        return result;
    }

    std::string FormatMoney(const double value) {
        return FormatDecimal(value, 2);
    }

    std::string ToLower(const std::string& s) {
        std::string result;
        result.reserve(s.size());

        for (size_t i = 0; i < s.size(); ++i) {
            const auto c = static_cast<unsigned char>(s[i]);

            if (c >= 'A' && c <= 'Z') {
                result += static_cast<char>(c + ('a' - 'A'));
                continue;
            }

            if (c == 0xD0 && i + 1 < s.size()) {
                const auto next = static_cast<unsigned char>(s[i + 1]);
                if (next >= 0x90 && next <= 0x9F) {
                    result += static_cast<char>(0xD0);
                    result += static_cast<char>(next + 0x20);
                    ++i;
                    continue;
                }
                if (next >= 0xA0 && next <= 0xAF) {
                    result += static_cast<char>(0xD1);
                    result += static_cast<char>(next - 0x20);
                    ++i;
                    continue;
                }
                if (next == 0x81) {
                    result += static_cast<char>(0xD1);
                    result += static_cast<char>(0x91);
                    ++i;
                    continue;
                }
            }

            result += s[i];
        }

        return result;
    }

    bool EqualsIgnoreCase(const std::string& a, const std::string& b) {
        return ToLower(a) == ToLower(b);
    }

}
