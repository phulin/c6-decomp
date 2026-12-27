#pragma once

#include "Libraries.hpp"

namespace GameCore::AI { struct GameModifierAnalysis; }

#include "FixedPointT.hpp"
#include "GameCore/AI/AiMapChanges.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"
#include "GameCore/BuildingTypes.hpp"
#include "GameCore/CivicTypes.hpp"
#include "GameCore/DistrictTypes.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameCore/TechTypes.hpp"
#include "GameEffects/ArgumentList.hpp"

namespace GameCore::AI {

class AdjustBuildingProductionEffect : public GameCore::AI::GameEffectAnalysis {
    struct BuildingProductionData;
    struct BuildingProductionData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        GameCore::BuildingTypes m_building;
        GameCore::DistrictTypes m_district;
        GameCore::FixedPoint m_multiplier;
        bool m_requiresPlacement;
        bool m_alreadyBuilt;
        GameCore::TechTypes m_requiredTech;
        GameCore::CivicTypes m_requiredCivic;
        GameCore::DistrictTypes m_requiredDistrict;
    };
public:
    // XP2 declaration 0x20bdc00
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20bdf20
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI
