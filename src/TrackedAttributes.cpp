#include "TrackedAttributes.hpp"

namespace Simulation {

std::int32_t TrackedValue::Value() const noexcept {
    auto value = total_q8;
    if (maximum_q8) value = std::min(value, *maximum_q8);
    if (minimum_q8) value = std::max(value, *minimum_q8);
    return value;
}

std::int32_t GameAttribute::ApplyModifier(std::int32_t amount, std::int32_t percent) noexcept {
    const auto change = std::int64_t{amount} * percent / (100 * 256);
    return static_cast<std::int32_t>(amount + change);
}

std::int32_t GameAttribute::Value() const noexcept {
    return ApplyModifier(base.Value(), modifier.Value());
}

} // namespace Simulation
