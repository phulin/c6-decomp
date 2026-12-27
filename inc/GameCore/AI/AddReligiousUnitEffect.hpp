#pragma once

#include "Libraries.hpp"

namespace GameCore::AI { struct GameModifierAnalysis; }

#include "GameCore/AI/AiMapChanges.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"
#include "GameCore/UnitTypes.hpp"
#include "GameEffects/ArgumentList.hpp"

namespace GameCore::AI {

class AddReligiousUnitEffect : public GameCore::AI::GameEffectAnalysis {
    struct UnitData;
    struct UnitData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        GameCore::UnitTypes m_religiousUnit;
    };
public:
    // XP2 declaration 0x20bd9b0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20bda80
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI
