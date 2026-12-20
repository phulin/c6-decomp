#pragma once

#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class AdjustCityTradeYieldPerDestStrategicInternational : public GameEffectAnalysis {
public:
    struct CityTradeYieldChangeData;
    AnalysisData* InitializeData(const GameEffects::ArgumentList& arguments) const override;
    bool Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges& changes) const override;
};

struct AdjustCityTradeYieldPerDestStrategicInternational::CityTradeYieldChangeData : public GameEffectAnalysis::AnalysisData {
    CityTradeYieldChangeData();
    ~CityTradeYieldChangeData() override;
    GameCore::YieldTypes m_YieldType;  // 0x8
    int m_Amount;  // 0xc
};

} // namespace GameCore::AI
