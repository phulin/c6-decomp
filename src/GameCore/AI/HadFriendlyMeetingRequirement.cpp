#include "GameCore/AI/HadFriendlyMeetingRequirement.hpp"

#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Player/Instance.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20ef300
GameRequirementAnalysis::DataPtr HadFriendlyMeetingRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20ef310
bool HadFriendlyMeetingRequirement::MeetsRequirement(GameModifierAnalysis& analysis, DataPtr, AiMapChanges&) const {
    if (!analysis.Player || analysis.Opponent == PlayerTypes{-1}) return false;
    const auto* diplomacy = analysis.Player->GetDiplomacy();
    return diplomacy && diplomacy->HadFriendlyMeeting(int(analysis.Opponent));
}

} // namespace GameCore::AI
