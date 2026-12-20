#include "GameCore/AI/DeclaredFriendRequirement.hpp"

#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/Diplomatic.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Player/Instance.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20ef2c0
GameRequirementAnalysis::DataPtr DeclaredFriendRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20ef2d0
bool DeclaredFriendRequirement::MeetsRequirement(GameModifierAnalysis& analysis, DataPtr, AiMapChanges&) const {
    if (!analysis.Player || analysis.Opponent == PlayerTypes{-1}) return false;
    const auto* diplomacy = analysis.Player->GetDiplomacy();
    const auto* relations = analysis.Player->game ? DiplomaticRelationsFor(*analysis.Player) : nullptr;
    return diplomacy && relations && diplomacy->HasDeclaredFriendship(int(analysis.Opponent), *relations);
}

} // namespace GameCore::AI
