#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/AI/GameEffectAnalysis.hpp"

namespace xp2::GameCore::AI {

class AdjustDistrictYieldAppealEffect : public GameCore::AI::GameEffectAnalysis {
public:
    class YieldModifierData;
    // XP2 declaration 0x20c5770
    // DWARF: virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    virtual xp2::Type<"GameCore::AI::GameEffectAnalysis::AnalysisData"> * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20c5900
    // DWARF: virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const xp2::Type<"GameCore::AI::GameEffectAnalysis::AnalysisData"> * baseData, GameCore::AI::AiMapChanges & changes) const;
};

class AdjustDistrictYieldAppealEffect::YieldModifierData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20de610
    YieldModifierData();
    // XP2 declaration 0x20e1410
    virtual ~YieldModifierData();
private:
    int m_amount;  // 0x8
    int m_requiredAppeal;  // 0xc
    GameCore::YieldTypes m_yield;  // 0x10
};

} // namespace xp2::GameCore::AI
