#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/AI/GameEffectAnalysis.hpp"

namespace xp2::GameCore::AI {

class AdjustBuildingYieldForDistrictEffect : public GameCore::AI::GameEffectAnalysis {
public:
    class DistrictYieldData;
    // XP2 declaration 0x20bed20
    // DWARF: virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    virtual xp2::Type<"GameCore::AI::GameEffectAnalysis::AnalysisData"> * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20beef0
    // DWARF: virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const xp2::Type<"GameCore::AI::GameEffectAnalysis::AnalysisData"> * baseData, GameCore::AI::AiMapChanges & changes) const;
};

class AdjustBuildingYieldForDistrictEffect::DistrictYieldData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20dd8f0
    DistrictYieldData();
    // XP2 declaration 0x20e0db0
    virtual ~DistrictYieldData();
private:
    GameCore::DistrictTypes m_district;  // 0x8
    GameCore::YieldTypes m_yield;  // 0xc
    GameCore::FixedPoint m_amount;  // 0x10
};

} // namespace xp2::GameCore::AI
