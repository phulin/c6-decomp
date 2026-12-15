#pragma once

#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class AdjustCityProductionBuilding : public GameEffectAnalysis {
public:
    struct ProductionChange;
    AnalysisData* InitializeData(const GameEffects::ArgumentList& arguments) const override;
    bool Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges& changes) const override;
};

struct AdjustCityProductionBuilding::ProductionChange : public GameEffectAnalysis::AnalysisData {
    ProductionChange();
    ~ProductionChange() override;
    int m_amount;  // 0x8
};

} // namespace GameCore::AI
