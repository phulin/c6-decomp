#include "GameCore/AI/PlotAdjacentToOwnerRequirement.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/BehaviorTree/BehaviorTree.hpp"
#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/BehaviorTree/Manager.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Instance.inl"
#include "GameCore/Unit/IInstance.hpp"
#include "au/GameCore/AI/PlotAdjacentToOwnerRequirement.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20ee0b0
GameRequirementAnalysis::DataPtr PlotAdjacentToOwnerRequirement::InitializeData(
    const GameEffects::Arguments&, const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20ee0c0
bool PlotAdjacentToOwnerRequirement::MeetsRequirement(
    GameModifierAnalysis& analysis, DataPtr, AiMapChanges&) const {
    if (analysis.Player && analysis.Unit) {
        if (analysis.Unit1 != static_cast<GameCore::UnitTypes>(-1)) {
            const auto& units = analysis.Player->GetUnits();
            for (const auto& unit : units) {
                if (unit.GetType() == analysis.Unit1 && unit.GetAiController() == -1) {
                    return false;
                }
            }
        }

        if (analysis.Unit->GetAiController() != -1) {
            const auto* controllingTree = analysis.Player->GetBehaviorTreeManager().FindById(
                analysis.Unit->GetAiController());
            if (controllingTree && controllingTree->GetOperation()) return true;
        }
    }
    return analysis.Player != nullptr;
}

} // namespace GameCore::AI
