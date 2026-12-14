#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/AI/GameEffectAnalysis.hpp"

namespace xp2::GameCore::AI {

class AdjustBuildingYieldModifier : public GameCore::AI::GameEffectAnalysis {
public:
    class BuildingYieldData;
    // XP2 declaration 0x20bea50
    // DWARF: virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    virtual xp2::Type<"GameCore::AI::GameEffectAnalysis::AnalysisData"> * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20bec20
    // DWARF: virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const xp2::Type<"GameCore::AI::GameEffectAnalysis::AnalysisData"> * baseData, GameCore::AI::AiMapChanges & changes) const;
};

class AdjustBuildingYieldModifier::BuildingYieldData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20dd8c0
    BuildingYieldData();
    // XP2 declaration 0x20e0d90
    virtual ~BuildingYieldData();
private:
    GameCore::BuildingTypes m_building;  // 0x8
    GameCore::YieldTypes m_yield;  // 0xc
    GameCore::FixedPoint m_amount;  // 0x10
};

} // namespace xp2::GameCore::AI
