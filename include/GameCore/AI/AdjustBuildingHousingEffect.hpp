#pragma once

#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class AdjustBuildingHousingEffect : public GameEffectAnalysis {
public:
    struct HousingAdjustmentData;
    AnalysisData* InitializeData(const GameEffects::ArgumentList& arguments) const override;
    bool Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges& changes) const override;
};

struct AdjustBuildingHousingEffect::HousingAdjustmentData : public GameEffectAnalysis::AnalysisData {
    HousingAdjustmentData();
    ~HousingAdjustmentData() override;
    int m_amount;  // 0x8
};

} // namespace GameCore::AI
