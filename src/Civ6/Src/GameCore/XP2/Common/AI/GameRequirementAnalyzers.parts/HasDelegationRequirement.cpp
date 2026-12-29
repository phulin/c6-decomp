#include "Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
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
