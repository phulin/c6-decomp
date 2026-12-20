#include "GameCore/GameSummary/DataPoint.hpp"

namespace GameCore::GameSummary {

// Linux XP2 RVA 0x2d355f0
int DataPoint::AdjustValue(int v) {
    if (ValueNumeric) v = int(unsigned(ValueNumeric.Get()) + unsigned(v));
    ValueNumeric.Assign(v);
    return ValueNumeric.Get();
}

} // namespace GameCore::GameSummary
