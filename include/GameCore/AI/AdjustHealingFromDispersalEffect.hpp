#pragma once

#include "XP2/Types.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class AdjustHealingFromDispersalEffect : public GameCore::AI::GameEffectAnalysis {
    struct DispersalHealingData;
public:
    // XP2 declaration 0x20c9710
    // DWARF: virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20c9800
    // DWARF: virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

struct AdjustHealingFromDispersalEffect::DispersalHealingData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
    // XP2 declaration 0x20deae0
    DispersalHealingData();
    // XP2 declaration 0x20e16b0
    virtual ~DispersalHealingData();
    int m_amount;  // 0x8
};

} // namespace GameCore::AI
