#pragma once

#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class AdjustCityCorpsArmyProductionEffect : public GameEffectAnalysis {
public:
    struct CorpsDiscountData;
    AnalysisData* InitializeData(const GameEffects::ArgumentList& arguments) const override;
    bool Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges& changes) const override;
};

struct AdjustCityCorpsArmyProductionEffect::CorpsDiscountData : public GameEffectAnalysis::AnalysisData {
    CorpsDiscountData();
    ~CorpsDiscountData() override;
    FixedPoint m_amount;  // 0x8
    DomainTypes m_domain;  // 0xc
};

} // namespace GameCore::AI
