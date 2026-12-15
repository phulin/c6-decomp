#pragma once

#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class AdjustCityPopulationEffect : public GameEffectAnalysis {
public:
    struct CityPopData;
    AnalysisData* InitializeData(const GameEffects::ArgumentList& arguments) const override;
    bool Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges& changes) const override;
};

struct AdjustCityPopulationEffect::CityPopData : public GameEffectAnalysis::AnalysisData {
    CityPopData();
    ~CityPopData() override;
    int m_amount;  // 0x8
};

} // namespace GameCore::AI
