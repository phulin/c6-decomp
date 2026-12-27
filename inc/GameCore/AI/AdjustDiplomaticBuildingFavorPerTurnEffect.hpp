#pragma once

#include "Libraries.hpp"

namespace GameCore::AI { struct GameModifierAnalysis; }

#include "GameCore/AI/AiMapChanges.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"
#include "GameCore/BuildingTypes.hpp"
#include "GameEffects/ArgumentList.hpp"

namespace GameCore::AI {

class AdjustDiplomaticBuildingFavorPerTurnEffect : public GameCore::AI::GameEffectAnalysis {
    struct BuildingFavorPerTurnData;
    struct BuildingFavorPerTurnData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_amount;
        GameCore::BuildingTypes m_building;
    };
public:
    // XP2 declaration 0x20c71b0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20c72e0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI
