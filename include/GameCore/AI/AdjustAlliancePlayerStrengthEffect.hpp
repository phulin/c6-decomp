#pragma once

#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class AdjustAlliancePlayerStrengthEffect : public GameEffectAnalysis {
public:
    struct AllianceStrengthData;
    AnalysisData* InitializeData(const GameEffects::ArgumentList& arguments) const override;
    bool Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges& changes) const override;
};

struct AdjustAlliancePlayerStrengthEffect::AllianceStrengthData : public GameEffectAnalysis::AnalysisData {
    AllianceStrengthData();
    ~AllianceStrengthData() override;
    int m_Amount;  // 0x8
};

} // namespace GameCore::AI
