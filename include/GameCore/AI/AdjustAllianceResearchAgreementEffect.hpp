#pragma once

#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class AdjustAllianceResearchAgreementEffect : public GameEffectAnalysis {
public:
    struct AllianceResearchData;
    AnalysisData* InitializeData(const GameEffects::ArgumentList& arguments) const override;
    bool Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges& changes) const override;
};

struct AdjustAllianceResearchAgreementEffect::AllianceResearchData : public GameEffectAnalysis::AnalysisData {
    AllianceResearchData();
    ~AllianceResearchData() override;
    int m_Amount;  // 0x8
};

} // namespace GameCore::AI
