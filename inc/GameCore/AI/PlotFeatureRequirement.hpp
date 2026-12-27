#pragma once

#include "Libraries.hpp"

namespace GameCore::AI { struct GameModifierAnalysis; }

#include "GameCore/AI/AiMapChanges.hpp"
#include "GameCore/AI/GameRequirementAnalysis.hpp"
#include "GameCore/FeatureTypes.hpp"
#include "GameEffects/ArgumentList.hpp"
#include "GameEffects/Arguments.hpp"

namespace GameCore::AI {

class PlotFeatureRequirement : public GameCore::AI::GameRequirementAnalysis {
    struct FeatureData;
    struct FeatureData : public GameCore::AI::GameRequirementAnalysis::AnalysisData {
        GameCore::FeatureTypes m_feature;
    };
public:
    // XP2 declaration 0x20f0550
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;
    // XP2 declaration 0x20f0690
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;
    // XP2 declaration 0x20f06d0
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr clone(GameCore::AI::GameRequirementAnalysis::DataPtr data) const;
};

} // namespace GameCore::AI
