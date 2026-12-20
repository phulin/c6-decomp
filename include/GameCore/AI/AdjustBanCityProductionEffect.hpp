#pragma once

#include "XP2/Types.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class AdjustBanCityProductionEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20c3700
    // DWARF: virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20c3860
    // DWARF: virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
private:
    struct ProductionData;
};

struct AdjustBanCityProductionEffect::ProductionData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20de1e0
    ProductionData();
    // XP2 declaration 0x20e1270
    virtual ~ProductionData();
    GameCore::BuildingTypes bannedBuilding;  // 0x8
    GameCore::DistrictTypes bannedDistrict;  // 0xc
    GameCore::ProjectTypes bannedProject;  // 0x10
    bool banAllDistrictBuildings;  // 0x14
};

} // namespace GameCore::AI
