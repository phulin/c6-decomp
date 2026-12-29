#pragma once
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
namespace GameCore::City {
inline AutoVariableString FeatureOverride::toString() const {
    AutoVariableString text;
    text.reserve(0x20);
    text.sprintf("eDistrict=%i, eFeature=%i", eDistrict, eFeature);
    return text;
}
}
