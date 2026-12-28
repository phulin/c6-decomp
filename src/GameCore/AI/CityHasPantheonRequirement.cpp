#include "GameCore/AI/CityHasPantheonRequirement.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "au/GameCore/AI/CityHasPantheonRequirement.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20eefd0
GameRequirementAnalysis::DataPtr CityHasPantheonRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20eefe0
bool CityHasPantheonRequirement::MeetsRequirement(GameModifierAnalysis& analysis, DataPtr, AiMapChanges&) const {
    if (analysis.City && analysis.Player) return analysis.City->GetOwner() == analysis.Player->GetID();
    return false;
}

} // namespace GameCore::AI
