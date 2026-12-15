#pragma once

#include "FixedPointT.hpp"

#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class AdjustCityGrowthEffect : public GameEffectAnalysis {
public:
    struct CityGrowthData;
    AnalysisData* InitializeData(const GameEffects::ArgumentList& arguments) const override;
    bool Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges& changes) const override;
};

struct AdjustCityGrowthEffect::CityGrowthData : public GameEffectAnalysis::AnalysisData {
    CityGrowthData();
    ~CityGrowthData() override;
    FixedPoint m_multiplier;  // 0x8
};

} // namespace GameCore::AI
