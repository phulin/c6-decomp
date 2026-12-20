#pragma once

#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class AdjustAllianceTourismEffect : public GameEffectAnalysis {
public:
    struct AllianceTourismData;
    AnalysisData* InitializeData(const GameEffects::ArgumentList& arguments) const override;
    bool Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges& changes) const override;
};

struct AdjustAllianceTourismEffect::AllianceTourismData : public GameEffectAnalysis::AnalysisData {
    AllianceTourismData();
    ~AllianceTourismData() override;
    FixedPoint m_Amount;  // 0x8
};

} // namespace GameCore::AI
