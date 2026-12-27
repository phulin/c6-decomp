#pragma once

#include "Libraries.hpp"

namespace GameCore::AI { struct GameModifierAnalysis; }

#include "GameCore/AI/AiMapChanges.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"
#include "GameCore/BuildingTypes.hpp"
#include "GameCore/HeroClassTypes.hpp"
#include "GameEffects/ArgumentList.hpp"

namespace GameCore::AI {

class GrantHeroEffect : public GameCore::AI::GameEffectAnalysis {
    struct HeroData;
    struct HeroData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        GameCore::HeroClassTypes m_heroType;
        GameCore::BuildingTypes m_building;
    };
public:
    // XP2 declaration 0x20d1590
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20d16a0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI
