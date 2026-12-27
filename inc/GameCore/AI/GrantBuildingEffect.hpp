#pragma once

#include "Libraries.hpp"

namespace GameCore::AI { struct GameModifierAnalysis; }

#include "GameCore/AI/AiMapChanges.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"
#include "GameCore/BuildingTypes.hpp"
#include "GameEffects/ArgumentList.hpp"

namespace GameCore::AI {

class GrantBuildingEffect : public GameCore::AI::GameEffectAnalysis {
    struct GrantBuildingData;
    struct GrantBuildingData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        GameCore::BuildingTypes m_building;
    };
public:
    // XP2 declaration 0x20d4840
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20d4910
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI
