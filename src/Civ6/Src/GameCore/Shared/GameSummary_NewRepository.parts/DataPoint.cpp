#include "Civ6/Src/GameCore/Shared/GameSummary_NewRepository.h"
#include "au/GameCore/GameSummary/DataPoint.cpp.h"

namespace GameCore::GameSummary {

// Linux XP2 RVA 0x2d355f0
int DataPoint::AdjustValue(int v) {
    if (ValueNumeric) {
        const int &numericValue = ValueNumeric.Get();
        const int adjustedValue = int(unsigned(numericValue) + unsigned(v));
        ValueNumeric.Assign(adjustedValue);
    } else {
        ValueNumeric.Assign(v);
    }
    return ValueNumeric.Get();
}

} // namespace GameCore::GameSummary
