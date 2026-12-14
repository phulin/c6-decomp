#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/AI/GameEffectAnalysis.hpp"

namespace xp2::GameCore::AI {

class AdjustTradeRouteYieldEffect : public GameCore::AI::GameEffectAnalysis {
public:
    class TradeData;
    // XP2 declaration 0x20cc7e0
    // DWARF: virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    virtual xp2::Type<"GameCore::AI::GameEffectAnalysis::AnalysisData"> * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20cc980
    // DWARF: virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const xp2::Type<"GameCore::AI::GameEffectAnalysis::AnalysisData"> * baseData, GameCore::AI::AiMapChanges & changes) const;
};

class AdjustTradeRouteYieldEffect::TradeData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20dee20
    TradeData();
    // XP2 declaration 0x20e1910
    virtual ~TradeData();
private:
    int m_amount;  // 0x8
    GameCore::YieldTypes m_yield;  // 0xc
    bool m_onOrigin;  // 0x10
    bool m_onDestination;  // 0x11
};

} // namespace xp2::GameCore::AI
