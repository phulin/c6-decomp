#include "GameCore/AI/HasDenouncedRequirement.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.hpp"
#include "au/GameCore/AI/HasDenouncedRequirement.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20ef550
GameRequirementAnalysis::DataPtr HasDenouncedRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20ef560
bool HasDenouncedRequirement::MeetsRequirement(GameModifierAnalysis& analysis, DataPtr, AiMapChanges&) const {
    if (!analysis.Player || analysis.Opponent == static_cast<PlayerTypes>(-1)) return false;
    return analysis.Player->GetDiplomacy().HasDenounced(analysis.Opponent);
}

} // namespace GameCore::AI
