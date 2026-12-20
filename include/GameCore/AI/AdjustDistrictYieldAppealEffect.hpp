#pragma once

#include "XP2/Types.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class AdjustDistrictYieldAppealEffect : public GameCore::AI::GameEffectAnalysis {
public:
    // XP2 declaration 0x20c5770
    // DWARF: virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20c5900
    // DWARF: virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
private:
    struct YieldModifierData;
};

struct AdjustDistrictYieldAppealEffect::YieldModifierData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20de610
    YieldModifierData();
    // XP2 declaration 0x20e1410
    virtual ~YieldModifierData();
    int m_amount;  // 0x8
    int m_requiredAppeal;  // 0xc
    GameCore::YieldTypes m_yield;  // 0x10
};

} // namespace GameCore::AI
