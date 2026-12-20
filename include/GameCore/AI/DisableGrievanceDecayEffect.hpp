#pragma once

#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class DisableGrievanceDecayEffect : public GameEffectAnalysis {
public:
    struct GrievanceDecayData;
    AnalysisData* InitializeData(const GameEffects::ArgumentList& arguments) const override;
    bool Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges& changes) const override;
};

struct DisableGrievanceDecayEffect::GrievanceDecayData : public GameEffectAnalysis::AnalysisData {
    GrievanceDecayData();
    ~GrievanceDecayData() override;
    bool m_disable;  // 0x8
};

} // namespace GameCore::AI
