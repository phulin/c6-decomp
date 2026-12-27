#include "GameCore/AI/PlayerAtPeaceRequirement.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.hpp"
#include "au/GameCore/AI/PlayerAtPeaceRequirement.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20f0000
GameRequirementAnalysis::DataPtr PlayerAtPeaceRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20f0010
bool PlayerAtPeaceRequirement::MeetsRequirement(GameModifierAnalysis& analysis, DataPtr, AiMapChanges&) const {
    if (!analysis.Player || analysis.Opponent == static_cast<PlayerTypes>(-1)) return false;
    return !analysis.Player->GetDiplomacy().IsAtWarWith(analysis.Opponent);
}

} // namespace GameCore::AI
