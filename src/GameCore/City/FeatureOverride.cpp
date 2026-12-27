#include "AutoVariableString.hpp"
#include "GameCore/City/FeatureOverride.hpp"
#include "au/GameCore/City/FeatureOverride.cpp.h"

namespace GameCore::City {

// Linux XP2 RVA 0x2860840
AutoVariableString FeatureOverride::toString() const {
    AutoVariableString text;
    text.reserve(0x20);
    text.sprintf("eDistrict=%i, eFeature=%i", eDistrict, eFeature);
    return text;
}

} // namespace GameCore::City

// Linux XP2 RVA 0x285e200
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::City::FeatureOverride & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
