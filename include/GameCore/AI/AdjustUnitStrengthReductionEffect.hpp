#pragma once

#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class AdjustUnitStrengthReductionEffect : public GameEffectAnalysis {
public:
    struct StengthData;
    AnalysisData* InitializeData(const GameEffects::ArgumentList& arguments) const override;
    bool Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges& changes) const override;
};

struct AdjustUnitStrengthReductionEffect::StengthData : public GameEffectAnalysis::AnalysisData {
    StengthData();
    ~StengthData() override;
    int m_Amount;  // 0x8
};

} // namespace GameCore::AI
