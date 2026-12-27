#include "GameCore/AI/HasDelegationRequirement.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.hpp"
#include "au/GameCore/AI/HasDelegationRequirement.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20ef340
GameRequirementAnalysis::DataPtr HasDelegationRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20ef350
bool HasDelegationRequirement::MeetsRequirement(GameModifierAnalysis& analysis, DataPtr, AiMapChanges&) const {
    if (!analysis.Player || analysis.Opponent == static_cast<PlayerTypes>(-1)) return false;
    return analysis.Player->GetDiplomacy().HasDelegationAt(analysis.Opponent);
}

} // namespace GameCore::AI
