#pragma once

#include "XP2/Types.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class AdjustBuildingYieldModifier : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20bea50
    // DWARF: virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20bec20
    // DWARF: virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
private:
    struct BuildingYieldData;
};

struct AdjustBuildingYieldModifier::BuildingYieldData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20dd8c0
    BuildingYieldData();
    // XP2 declaration 0x20e0d90
    virtual ~BuildingYieldData();
    GameCore::BuildingTypes m_building;  // 0x8
    GameCore::YieldTypes m_yield;  // 0xc
    GameCore::FixedPoint m_amount;  // 0x10
};

} // namespace GameCore::AI
