#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustBuildingProductionEffect
namespace GameCore::AI {
class AdjustBuildingProductionEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20bdc00
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20bdf20
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct BuildingProductionData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustBuildingProductionEffect::BuildingProductionData
namespace GameCore::AI {
struct AdjustBuildingProductionEffect::BuildingProductionData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20dd850
    BuildingProductionData();
    // XP2 declaration 0x20e0d30
    virtual ~BuildingProductionData();  // virtual slot 0
    GameCore::BuildingTypes m_building;  // offset 0x8
    GameCore::DistrictTypes m_district;  // offset 0xc
    GameCore::FixedPoint m_multiplier;  // offset 0x10
    bool m_requiresPlacement;  // offset 0x14
    bool m_alreadyBuilt;  // offset 0x15
    GameCore::TechTypes m_requiredTech;  // offset 0x18
    GameCore::CivicTypes m_requiredCivic;  // offset 0x1c
    GameCore::DistrictTypes m_requiredDistrict;  // offset 0x20
};
}
#endif // XP2 scaffold
