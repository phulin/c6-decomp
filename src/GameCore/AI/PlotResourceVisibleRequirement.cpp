#include "GameCore/AI/PlotResourceVisibleRequirement.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Manager.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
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

    const auto& visibility = Context::Globals::GetMap()->GetPlayerVisibility();
    return visibility.GetRevealedResourceType(analysis.Player->GetID(), analysis.Plot->GetIndex()) !=
           static_cast<GameCore::ResourceTypes>(0);
}

} // namespace GameCore::AI
