#pragma once

#include "Libraries.hpp"

namespace GameCore::AI { struct GameModifierAnalysis; }

#include "GameCore/AI/AiMapChanges.hpp"
#include "GameCore/AI/GameRequirementAnalysis.hpp"
#include "GameCore/ImprovementTypes.hpp"
#include "GameEffects/ArgumentList.hpp"
#include "GameEffects/Arguments.hpp"

namespace GameCore::AI {

class PlotAdjacentToImprovementRequirement : public GameCore::AI::GameRequirementAnalysis {
    struct AdjacentImprovementData;
    struct AdjacentImprovementData : public GameCore::AI::GameRequirementAnalysis::AnalysisData {
        GameCore::ImprovementTypes m_improvement;
    };
public:
    // XP2 declaration 0x20ede00
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;
    // XP2 declaration 0x20edf40
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;
    // XP2 declaration 0x20ee060
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr clone(GameCore::AI::GameRequirementAnalysis::DataPtr data) const;
};

} // namespace GameCore::AI
