#pragma once

#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class AdjustImprovementHousingEffect : public GameEffectAnalysis {
public:
    struct ImprovementHousingData;
    AnalysisData* InitializeData(const GameEffects::ArgumentList& arguments) const override;
    bool Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges& changes) const override;
};

struct AdjustImprovementHousingEffect::ImprovementHousingData : public GameEffectAnalysis::AnalysisData {
    ImprovementHousingData();
    ~ImprovementHousingData() override;
    int m_amount;  // 0x8
};

} // namespace GameCore::AI
