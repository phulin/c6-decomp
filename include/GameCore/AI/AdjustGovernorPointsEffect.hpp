#pragma once

#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class AdjustGovernorPointsEffect : public GameEffectAnalysis {
public:
    struct GovernorData;
    AnalysisData* InitializeData(const GameEffects::ArgumentList& arguments) const override;
    bool Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges& changes) const override;
};

struct AdjustGovernorPointsEffect::GovernorData : public GameEffectAnalysis::AnalysisData {
    GovernorData();
    ~GovernorData() override;
    int m_amount;  // 0x8
};

} // namespace GameCore::AI
