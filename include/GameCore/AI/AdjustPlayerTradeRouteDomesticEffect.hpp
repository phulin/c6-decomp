#pragma once

#include "xp2/types.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class AdjustPlayerTradeRouteDomesticEffect : public GameCore::AI::GameEffectAnalysis {
public:
    class TradeData;
    // XP2 declaration 0x20da850
    // DWARF: virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    virtual xp2::Type<"GameCore::AI::GameEffectAnalysis::AnalysisData"> * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20da980
    // DWARF: virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const xp2::Type<"GameCore::AI::GameEffectAnalysis::AnalysisData"> * baseData, GameCore::AI::AiMapChanges & changes) const;
};

class AdjustPlayerTradeRouteDomesticEffect::TradeData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20e0920
    TradeData();
    // XP2 declaration 0x20e2a10
    virtual ~TradeData();
private:
    int m_Amount;  // 0x8
    GameCore::YieldTypes m_Yield;  // 0xc
};

} // namespace GameCore::AI
