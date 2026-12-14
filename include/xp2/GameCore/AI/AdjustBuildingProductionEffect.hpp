#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/AI/GameEffectAnalysis.hpp"

namespace xp2::GameCore::AI {

class AdjustBuildingProductionEffect : public GameCore::AI::GameEffectAnalysis {
public:
    class BuildingProductionData;
    // XP2 declaration 0x20bdc00
    // DWARF: virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    virtual xp2::Type<"GameCore::AI::GameEffectAnalysis::AnalysisData"> * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20bdf20
    // DWARF: virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const xp2::Type<"GameCore::AI::GameEffectAnalysis::AnalysisData"> * baseData, GameCore::AI::AiMapChanges & changes) const;
};

class AdjustBuildingProductionEffect::BuildingProductionData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20dd850
    BuildingProductionData();
    // XP2 declaration 0x20e0d30
    virtual ~BuildingProductionData();
private:
    GameCore::BuildingTypes m_building;  // 0x8
    GameCore::DistrictTypes m_district;  // 0xc
    GameCore::FixedPoint m_multiplier;  // 0x10
    bool m_requiresPlacement;  // 0x14
    bool m_alreadyBuilt;  // 0x15
    GameCore::TechTypes m_requiredTech;  // 0x18
    GameCore::CivicTypes m_requiredCivic;  // 0x1c
    GameCore::DistrictTypes m_requiredDistrict;  // 0x20
};

} // namespace xp2::GameCore::AI
