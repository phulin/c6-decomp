#pragma once

#include "Libraries.hpp"

namespace GameCore::AI { struct GameModifierAnalysis; }

#include "GameCore/AI/AiMapChanges.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"
#include "GameCore/WMDTypes.hpp"
#include "GameEffects/ArgumentList.hpp"

namespace GameCore::AI {

class AdjustWmdCountEffect : public GameCore::AI::GameEffectAnalysis {
    struct WmdData;
    struct WmdData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_amount;
        GameCore::WMDTypes m_bombType;
    };
public:
    // XP2 declaration 0x20d0450
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20d0580
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI
