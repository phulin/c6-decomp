#pragma once

#include "XP2/Types.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class AdjustUnitUpgradeDiscountEffect : public GameEffectAnalysis {
public:
    class DiscountData;
    AnalysisData* InitializeData(const GameEffects::ArgumentList& arguments) const override;
    bool Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges& changes) const override;
};

class AdjustUnitUpgradeDiscountEffect::DiscountData : public GameEffectAnalysis::AnalysisData {
public:
    DiscountData();
    ~DiscountData() override;
private:
    friend class AdjustUnitUpgradeDiscountEffect;
    GameCore::FixedPoint m_amount;  // 0x8
};

} // namespace GameCore::AI
