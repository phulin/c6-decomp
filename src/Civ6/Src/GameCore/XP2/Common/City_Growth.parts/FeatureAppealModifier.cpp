#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "au/GameCore/City/FeatureAppealModifier.cpp.h"

namespace GameCore::City {

} // namespace GameCore::City

// Linux XP2 RVA 0x288c2e0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::City::FeatureAppealModifier & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
