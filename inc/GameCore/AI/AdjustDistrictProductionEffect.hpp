#pragma once

#include "Libraries.hpp"

namespace GameCore::AI { struct GameModifierAnalysis; }

#include "GameCore/AI/AiMapChanges.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"
#include "GameCore/DistrictTypes.hpp"
#include "GameEffects/ArgumentList.hpp"

namespace GameCore::AI {

class AdjustDistrictProductionEffect : public GameCore::AI::GameEffectAnalysis {
    struct DistrictProductionData;
    struct DistrictProductionData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        GameCore::DistrictTypes DistrictType;
        int ProductionModifier;
    };
public:
    // XP2 declaration 0x20d85d0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20d8700
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI
