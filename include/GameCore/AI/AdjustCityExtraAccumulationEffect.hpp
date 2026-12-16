#pragma once

#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class AdjustCityExtraAccumulationEffect : public GameEffectAnalysis {
public:
    struct CityAccumulationData;
    AnalysisData* InitializeData(const GameEffects::ArgumentList& arguments) const override;
    bool Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges& changes) const override;
};

struct AdjustCityExtraAccumulationEffect::CityAccumulationData : public GameEffectAnalysis::AnalysisData {
    CityAccumulationData();
    ~CityAccumulationData() override;
    int m_amount;  // 0x8
};

} // namespace GameCore::AI
