#pragma once

#include "Libraries.hpp"

namespace GameCore::AI { struct GameModifierAnalysis; }

#include "GameCore/AI/AiMapChanges.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"
#include "GameEffects/ArgumentList.hpp"

namespace GameCore::AI {

class AdjustPillageImprovementModEffect : public GameCore::AI::GameEffectAnalysis {
    struct PillageModData;
    struct PillageModData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_Amount;
    };
public:
    // XP2 declaration 0x20dacf0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20dade0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI
