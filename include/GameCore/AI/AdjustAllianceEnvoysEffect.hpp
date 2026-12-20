#pragma once

#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class AdjustAllianceEnvoysEffect : public GameEffectAnalysis {
public:
    struct AllianceEnvoysData;
    AnalysisData* InitializeData(const GameEffects::ArgumentList& arguments) const override;
    bool Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges& changes) const override;
};

struct AdjustAllianceEnvoysEffect::AllianceEnvoysData : public GameEffectAnalysis::AnalysisData {
    AllianceEnvoysData();
    ~AllianceEnvoysData() override;
    int m_Amount;  // 0x8
};

} // namespace GameCore::AI
