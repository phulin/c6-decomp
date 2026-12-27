#pragma once

#include "Libraries.hpp"

namespace GameCore::AI { struct GameModifierAnalysis; }

#include "GameCore/AI/AiMapChanges.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"
#include "GameCore/GreatPersonClassTypes.hpp"
#include "GameEffects/ArgumentList.hpp"

namespace GameCore::AI {

class AdjustGreatPersonPtsPercentEffect : public GameCore::AI::GameEffectAnalysis {
    struct GreatPersonData;
    struct GreatPersonData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        GameCore::GreatPersonClassTypes m_greatPerson;
        int m_amount;
    };
public:
    // XP2 declaration 0x20c6460
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20c6550
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI
