#pragma once

#include "Libraries.hpp"

namespace GameCore::AI { struct GameModifierAnalysis; }

#include "GameCore/AI/AiMapChanges.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"
#include "GameEffects/ArgumentList.hpp"

namespace GameCore::AI {

class AdjustPlayerWarWearinessModEffect : public GameCore::AI::GameEffectAnalysis {
    struct WarWearinessData;
    struct WarWearinessData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        bool m_Halved;
        int m_Amount;
    };
public:
    // XP2 declaration 0x20db8c0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20dba60
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI
