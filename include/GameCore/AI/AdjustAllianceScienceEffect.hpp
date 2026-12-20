#pragma once

#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class AdjustAllianceScienceEffect : public GameEffectAnalysis {
public:
    struct AllianceScienceData;
    AnalysisData* InitializeData(const GameEffects::ArgumentList& arguments) const override;
    bool Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges& changes) const override;
};

struct AdjustAllianceScienceEffect::AllianceScienceData : public GameEffectAnalysis::AnalysisData {
    AllianceScienceData();
    ~AllianceScienceData() override;
    int m_Amount;  // 0x8
};

} // namespace GameCore::AI
