#pragma once

#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class AdjustGrievanceGenerationEffect : public GameEffectAnalysis {
public:
    struct GrievanceData;
    AnalysisData* InitializeData(const GameEffects::ArgumentList& arguments) const override;
    bool Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges& changes) const override;
};

struct AdjustGrievanceGenerationEffect::GrievanceData : public GameEffectAnalysis::AnalysisData {
    GrievanceData();
    ~GrievanceData() override;
    int m_amount;  // 0x8
};

} // namespace GameCore::AI
