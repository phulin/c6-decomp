#include <cmath>

namespace Math {

// Linux Civ6 VA 0x3c09358
float round(float value) {
    return value >= 0.0f ? std::floor(value + 0.5f) : std::ceil(value - 0.5f);
}

} // namespace Math
