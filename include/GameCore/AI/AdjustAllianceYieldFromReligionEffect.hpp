#pragma once

#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class AdjustAllianceYieldFromReligionEffect : public GameEffectAnalysis {
public:
    struct AllianceYieldData;
    AnalysisData* InitializeData(const GameEffects::ArgumentList& arguments) const override;
    bool Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges& changes) const override;
};

struct AdjustAllianceYieldFromReligionEffect::AllianceYieldData : public GameEffectAnalysis::AnalysisData {
    AllianceYieldData();
    ~AllianceYieldData() override;
    FixedPoint m_Amount;  // 0x8
};

} // namespace GameCore::AI
