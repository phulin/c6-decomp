#include "Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "au/GameCore/AI/PlotIsCoastRequirement.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20f1170
GameRequirementAnalysis::DataPtr PlotIsCoastRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20f1180
bool PlotIsCoastRequirement::MeetsRequirement(GameModifierAnalysis& analysis, DataPtr, AiMapChanges&) const {
    return analysis.Plot && analysis.Plot->IsShallowWater();
}

} // namespace GameCore::AI

#include "au/GameCore/AI/PlotIsHillsRequirement.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20f11a0
GameRequirementAnalysis::DataPtr PlotIsHillsRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20f11b0
bool PlotIsHillsRequirement::MeetsRequirement(GameModifierAnalysis& analysis, DataPtr, AiMapChanges&) const {
    return analysis.Plot && analysis.Plot->IsHills();
}

} // namespace GameCore::AI

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "au/GameCore/AI/PlotResourceVisibleRequirement.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20f1b10
GameRequirementAnalysis::DataPtr PlotResourceVisibleRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20f1b20
bool PlotResourceVisibleRequirement::MeetsRequirement(
    GameModifierAnalysis& analysis, DataPtr, AiMapChanges&) const {
    if (!analysis.Plot || !analysis.Player) return false;

    return Context::Globals::GetMap()->GetPlayerVisibility().GetRevealedResourceType(analysis.Player->GetID(), analysis.Plot->GetIndex()) !=
           static_cast<GameCore::ResourceTypes>(0);
}

} // namespace GameCore::AI
