#pragma once

#include "XP2/Types.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class GrantCityYieldEffect : public GameCore::AI::GameEffectAnalysis {
    struct GrantCityYieldData;
public:
    // XP2 declaration 0x20d4b70
    // DWARF: virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20d4ce0
    // DWARF: virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

struct GrantCityYieldEffect::GrantCityYieldData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
    // XP2 declaration 0x20dffc0
    GrantCityYieldData();
    // XP2 declaration 0x20e20c0
    virtual ~GrantCityYieldData();
    GameCore::FixedPoint m_unitCostPercentage;  // 0x8
    GameCore::YieldTypes m_yield;  // 0xc
};

} // namespace GameCore::AI
