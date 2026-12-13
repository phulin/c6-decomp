#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::AdjustBanCityProductionEffect
namespace GameCore::AI {
class AdjustBanCityProductionEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20c3700
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;  // virtual slot 0
    // XP2 declaration 0x20c3860
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;  // virtual slot 1
private:
    struct ProductionData;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustBanCityProductionEffect::ProductionData
namespace GameCore::AI {
struct AdjustBanCityProductionEffect::ProductionData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20de1e0
    ProductionData();
    // XP2 declaration 0x20e1270
    virtual ~ProductionData();  // virtual slot 0
    GameCore::BuildingTypes bannedBuilding;  // offset 0x8
    GameCore::DistrictTypes bannedDistrict;  // offset 0xc
    GameCore::ProjectTypes bannedProject;  // offset 0x10
    bool banAllDistrictBuildings;  // offset 0x14
};
}
#endif // XP2 scaffold
