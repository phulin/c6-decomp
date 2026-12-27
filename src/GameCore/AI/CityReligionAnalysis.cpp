#include "GameCore/Player/ComponentIDAccess.inl"
#include "FixedPointT.inl"
#include "AutoVariableString.hpp"
#include "GameCore/AI/CityReligionAnalysis.hpp"
#include "au/GameCore/AI/CityReligionAnalysis.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x2172040
AutoVariableString CityReligionAnalysis::toString() const {
    AutoVariableString text;
    text.reserve(0x40);
    text.sprintf("City %d %d %d At: %i,%i (%i,%i), Priority: %i, Str Needed: %i, %s converted",
        CityId.GetOwner(), CityId.GetType(), CityId.GetID(), Location.x, Location.y,
        ReachableLocation.x, ReachableLocation.y, ConversionScore.AsInt(),
        StrengthNeededForMajority.AsInt(), (AlreadyConverted ? "Is" : "Not"));
    return text;
}

} // namespace GameCore::AI

// Linux XP2 RVA 0x2171ff0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::CityReligionAnalysis & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
