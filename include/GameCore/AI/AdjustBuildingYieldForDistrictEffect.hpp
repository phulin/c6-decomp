#pragma once

#include "XP2/Types.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class AdjustBuildingYieldForDistrictEffect : public GameEffectAnalysis {
public:
    class DistrictYieldData;
    AnalysisData* InitializeData(const GameEffects::ArgumentList& arguments) const override;
    bool Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges& changes) const override;
};

class AdjustBuildingYieldForDistrictEffect::DistrictYieldData : public GameEffectAnalysis::AnalysisData {
public:
    DistrictYieldData();
    ~DistrictYieldData() override;
private:
    friend class AdjustBuildingYieldForDistrictEffect;
    DistrictTypes m_district;  // 0x8
    YieldTypes m_yield;  // 0xc
    FixedPoint m_amount;  // 0x10
};

} // namespace GameCore::AI
