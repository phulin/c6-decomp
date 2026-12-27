#include "GameCore/AI/HadFriendlyMeetingRequirement.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.hpp"
#include "au/GameCore/AI/HadFriendlyMeetingRequirement.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20ef300
GameRequirementAnalysis::DataPtr HadFriendlyMeetingRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20ef310
bool HadFriendlyMeetingRequirement::MeetsRequirement(GameModifierAnalysis& analysis, DataPtr, AiMapChanges&) const {
    if (!analysis.Player || analysis.Opponent == static_cast<PlayerTypes>(-1)) return false;
    return analysis.Player->GetDiplomacy().HadFriendlyMeeting(analysis.Opponent);
}

} // namespace GameCore::AI
