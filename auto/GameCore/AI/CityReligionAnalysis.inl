#pragma once
#include "GameCore/AI/CityReligionAnalysis.hpp"
#include "AutoVariableString.hpp"
namespace GameCore::AI {
inline AutoVariableString CityReligionAnalysis::toString() const {
    AutoVariableString text;
    text.reserve(0x40);
    text.sprintf("City %d %d %d At: %i,%i (%i,%i), Priority: %i, Str Needed: %i, %s converted",
        CityId.GetOwner(), CityId.GetType(), CityId.GetID(), Location.x, Location.y,
        ReachableLocation.x, ReachableLocation.y, ConversionScore.AsInt(),
        StrengthNeededForMajority.AsInt(), (AlreadyConverted ? "Is" : "Not"));
    return text;
}
}
