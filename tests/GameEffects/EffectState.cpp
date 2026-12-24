#include "FixedPointT.inl"
#include "GameEffects/Effects/AdjustPlayerValidBuilding.hpp"
#include "GameEffects/Effects/TooltippedTrackedValue.hpp"

#include <cassert>
#include <string_view>

int main() {
    using namespace GameEffects::Effects;
    assert(std::string_view(AdjustPlayerValidBuilding::GetTypeName()) == "EFFECT_ADJUST_PLAYER_VALID_BUILDING");

    // XP2 leaves the divisor to Initialize. Static storage supplies a zero
    // divisor so GetChangeAmount must normalize it before the division.
    static TooltippedTrackedValue value;
    assert(value.GetChangeAmount() == GameCore::FixedPoint(0));
    assert(value.GetChangeAmount().GetRaw() == 0);
}
