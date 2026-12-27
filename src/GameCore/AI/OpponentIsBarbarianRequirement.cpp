#include "GameCore/AI/OpponentIsBarbarianRequirement.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Player/Instance.hpp"
#include "au/GameCore/AI/OpponentIsBarbarianRequirement.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20efa40
GameRequirementAnalysis::DataPtr OpponentIsBarbarianRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20efa50
bool OpponentIsBarbarianRequirement::MeetsRequirement(
    GameModifierAnalysis& analysis, DataPtr, AiMapChanges&) const {
    if (analysis.Opponent == GameCore::PlayerTypes::NO_PLAYER) return true;
    return GameCore::Context::Globals::GetPlayer(analysis.Opponent).IsBarbarian();
}

} // namespace GameCore::AI
