#pragma once

#include "Libraries.hpp"

namespace GameCore::AI { struct GameModifierAnalysis; }

#include "GameCore/AI/AiMapChanges.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"
#include "GameCore/GreatPersonClassTypes.hpp"
#include "GameEffects/ArgumentList.hpp"

namespace GameCore::AI {

class GrantGreatPersonEffect : public GameCore::AI::GameEffectAnalysis {
    struct GrantGreatPersonData;
    struct GrantGreatPersonData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        GameCore::GreatPersonClassTypes m_gpClass;
    };
public:
    // XP2 declaration 0x20d4fd0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20d50a0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI
