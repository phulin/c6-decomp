#pragma once
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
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
