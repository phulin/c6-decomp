#pragma once

#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class AdjustDiplomaticPointsEffect : public GameEffectAnalysis {
public:
    struct DiploPointsData;
    AnalysisData* InitializeData(const GameEffects::ArgumentList& arguments) const override;
    bool Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges& changes) const override;
};

struct AdjustDiplomaticPointsEffect::DiploPointsData : public GameEffectAnalysis::AnalysisData {
    DiploPointsData();
    ~DiploPointsData() override;
    int m_amount;  // 0x8
};

} // namespace GameCore::AI
