#pragma once

#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class AdjustPlotYieldEffect : public GameEffectAnalysis {
public:
    struct AdjustYieldData;
    AnalysisData* InitializeData(const GameEffects::ArgumentList& arguments) const override;
    bool Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges& changes) const override;
};

struct AdjustPlotYieldEffect::AdjustYieldData : public GameEffectAnalysis::AnalysisData {
    AdjustYieldData();
    ~AdjustYieldData() override;
    int m_amount;  // 0x8
    GameCore::YieldTypes m_yield;  // 0xc
};

} // namespace GameCore::AI
