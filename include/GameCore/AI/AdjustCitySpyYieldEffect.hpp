#pragma once

#include "xp2/types.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class AdjustCitySpyYieldEffect : public GameCore::AI::GameEffectAnalysis {
public:
    class SpyYieldData;
    // XP2 declaration 0x20d9470
    // DWARF: virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    virtual xp2::Type<"GameCore::AI::GameEffectAnalysis::AnalysisData"> * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20d95e0
    // DWARF: virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const xp2::Type<"GameCore::AI::GameEffectAnalysis::AnalysisData"> * baseData, GameCore::AI::AiMapChanges & changes) const;
};

class AdjustCitySpyYieldEffect::SpyYieldData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20e0750
    SpyYieldData();
    // XP2 declaration 0x20e2910
    virtual ~SpyYieldData();
private:
    GameCore::FixedPoint m_percentage;  // 0x8
    GameCore::YieldTypes m_yield;  // 0xc
};

} // namespace GameCore::AI
