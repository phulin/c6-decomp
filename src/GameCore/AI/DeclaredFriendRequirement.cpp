#include "GameCore/AI/DeclaredFriendRequirement.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.hpp"
#include "au/GameCore/AI/DeclaredFriendRequirement.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20ef2c0
GameRequirementAnalysis::DataPtr DeclaredFriendRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20ef2d0
bool DeclaredFriendRequirement::MeetsRequirement(GameModifierAnalysis& analysis, DataPtr, AiMapChanges&) const {
    if (!analysis.Player || analysis.Opponent == static_cast<PlayerTypes>(-1)) return false;
    return analysis.Player->GetDiplomacy().HasDeclaredFriendship(analysis.Opponent);
}

} // namespace GameCore::AI
