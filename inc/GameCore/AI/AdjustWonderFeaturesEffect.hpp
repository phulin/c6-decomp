#pragma once

#include "Libraries.hpp"

namespace GameCore::AI { struct GameModifierAnalysis; }

#include "GameCore/AI/AiMapChanges.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"
#include "GameCore/BuildingTypes.hpp"
#include "GameCore/FeatureTypes.hpp"
#include "GameEffects/ArgumentList.hpp"

namespace GameCore::AI {

class AdjustWonderFeaturesEffect : public GameCore::AI::GameEffectAnalysis {
    struct WonderFeatureData;
    struct WonderFeatureData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        GameCore::BuildingTypes m_building;
        GameCore::FeatureTypes m_feature;
    };
public:
    // XP2 declaration 0x20d08d0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20d09a0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI
