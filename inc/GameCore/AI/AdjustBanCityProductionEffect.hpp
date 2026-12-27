#pragma once

#include "Libraries.hpp"

namespace GameCore::AI { struct GameModifierAnalysis; }

#include "GameCore/AI/AiMapChanges.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"
#include "GameCore/BuildingTypes.hpp"
#include "GameCore/DistrictTypes.hpp"
#include "GameCore/ProjectTypes.hpp"
#include "GameEffects/ArgumentList.hpp"

namespace GameCore::AI {

class AdjustBanCityProductionEffect : public GameCore::AI::GameEffectAnalysis {
    struct ProductionData;
    struct ProductionData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        GameCore::BuildingTypes bannedBuilding;
        GameCore::DistrictTypes bannedDistrict;
        GameCore::ProjectTypes bannedProject;
        bool banAllDistrictBuildings;
    };
public:
    // XP2 declaration 0x20c3700
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20c3860
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI
