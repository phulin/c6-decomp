#pragma once
#include "GameCore/City/FeatureOverride.hpp"
#include "AutoVariableString.hpp"
namespace GameCore::City {
inline AutoVariableString FeatureOverride::toString() const {
    AutoVariableString text;
    text.reserve(0x20);
    text.sprintf("eDistrict=%i, eFeature=%i", eDistrict, eFeature);
    return text;
}
}
