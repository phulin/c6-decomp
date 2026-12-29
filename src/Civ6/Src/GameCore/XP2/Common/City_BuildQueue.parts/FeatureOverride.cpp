#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "au/GameCore/City/FeatureOverride.cpp.h"

namespace GameCore::City {

} // namespace GameCore::City

// Linux XP2 RVA 0x285e200
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::City::FeatureOverride & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
