#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/AI/GameEffectAnalysis.hpp"

namespace xp2::GameCore::AI {

class PlayerTokenForTradeRouteEffect : public GameCore::AI::GameEffectAnalysis {
public:
    class PlayerTokenForTradeRouteData;
    // XP2 declaration 0x20cadf0
    // DWARF: virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    virtual xp2::Type<"GameCore::AI::GameEffectAnalysis::AnalysisData"> * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20caee0
    // DWARF: virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const xp2::Type<"GameCore::AI::GameEffectAnalysis::AnalysisData"> * baseData, GameCore::AI::AiMapChanges & changes) const;
};

class PlayerTokenForTradeRouteEffect::PlayerTokenForTradeRouteData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20dec30
    PlayerTokenForTradeRouteData();
    // XP2 declaration 0x20e17f0
    virtual ~PlayerTokenForTradeRouteData();
private:
    int m_amount;  // 0x8
};

} // namespace xp2::GameCore::AI
