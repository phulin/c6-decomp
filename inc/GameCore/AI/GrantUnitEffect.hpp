#pragma once

#include "Libraries.hpp"

namespace GameCore::AI { struct GameModifierAnalysis; }

#include "GameCore/AI/AiMapChanges.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"
#include "GameCore/UnitTypes.hpp"
#include "GameEffects/ArgumentList.hpp"

namespace GameCore::AI {

class GrantUnitEffect : public GameCore::AI::GameEffectAnalysis {
    struct GrantUnitData;
    struct GrantUnitData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_amount;
        GameCore::UnitTypes m_unit;
    };
public:
    // XP2 declaration 0x20d6420
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20d6560
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI
