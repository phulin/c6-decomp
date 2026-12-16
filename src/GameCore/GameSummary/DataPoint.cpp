#include "GameCore/GameSummary/DataPoint.hpp"

namespace GameCore::GameSummary {

// Linux XP2 RVA 0x2a29eb0
DataPoint::DataPoint(const GameCore::GameSummary::DataPoint &) = default;

// Linux XP2 RVA 0x2d355f0
int DataPoint::AdjustValue(int v) {
    if (ValueNumeric) v = int(unsigned(ValueNumeric.Get()) + unsigned(v));
    ValueNumeric.Assign(v);
    return ValueNumeric.Get();
}

// Linux XP2 RVA 0x2d37320
DataPoint::DataPoint() = default;

// Linux XP2 RVA 0x2d38830
GameCore::GameSummary::DataPoint & DataPoint::operator=(GameCore::GameSummary::DataPoint &&) = default;

} // namespace GameCore::GameSummary
