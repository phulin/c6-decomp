#pragma once

#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class AdjustPlayerResourceStockpileCapEffect : public GameEffectAnalysis {
public:
    struct StockpileData;
    AnalysisData* InitializeData(const GameEffects::ArgumentList& arguments) const override;
    bool Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges& changes) const override;
};

struct AdjustPlayerResourceStockpileCapEffect::StockpileData : public GameEffectAnalysis::AnalysisData {
    StockpileData();
    ~StockpileData() override;
    int m_amount;  // 0x8
    ResourceTypes m_resource;  // 0xc
};

} // namespace GameCore::AI
