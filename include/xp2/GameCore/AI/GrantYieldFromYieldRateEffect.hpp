#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/AI/GameEffectAnalysis.hpp"

namespace xp2::GameCore::AI {

class GrantYieldFromYieldRateEffect : public GameCore::AI::GameEffectAnalysis {
public:
    class GrantYieldData;
    // XP2 declaration 0x20d6800
    // DWARF: virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    virtual xp2::Type<"GameCore::AI::GameEffectAnalysis::AnalysisData"> * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20d6980
    // DWARF: virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const xp2::Type<"GameCore::AI::GameEffectAnalysis::AnalysisData"> * baseData, GameCore::AI::AiMapChanges & changes) const;
};

class GrantYieldFromYieldRateEffect::GrantYieldData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20e01c0
    GrantYieldData();
    // XP2 declaration 0x20e2260
    virtual ~GrantYieldData();
private:
    int m_multiplier;  // 0x8
    GameCore::YieldTypes m_yieldGranted;  // 0xc
    GameCore::YieldTypes m_yieldBased;  // 0x10
};

} // namespace xp2::GameCore::AI
