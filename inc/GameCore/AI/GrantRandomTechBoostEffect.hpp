#pragma once

#include "Libraries.hpp"

namespace GameCore::AI { struct GameModifierAnalysis; }

#include "GameCore/AI/AiMapChanges.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"
#include "GameCore/EraTypes.hpp"
#include "GameEffects/ArgumentList.hpp"

namespace GameCore::AI {

class GrantRandomTechBoostEffect : public GameCore::AI::GameEffectAnalysis {
    struct BoostData;
    struct BoostData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_amount;
        GameCore::EraTypes m_startEra;
        GameCore::EraTypes m_endEra;
    };
public:
    // XP2 declaration 0x20d59c0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20d5b40
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI
