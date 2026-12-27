#pragma once

#include "Libraries.hpp"

namespace GameCore::AI { struct GameModifierAnalysis; }

#include "GameCore/AI/AiMapChanges.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"
#include "GameCore/YieldTypes.hpp"
#include "GameEffects/ArgumentList.hpp"

namespace GameCore::AI {

class AdjustCityTradeYieldPerDestStrategicInternational : public GameCore::AI::GameEffectAnalysis {
    struct CityTradeYieldChangeData;
    struct CityTradeYieldChangeData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        GameCore::YieldTypes m_YieldType;
        int m_Amount;
    };
public:
    // XP2 declaration 0x20d83d0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20d8500
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI
