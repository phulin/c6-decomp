#pragma once

#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class GrantSpyEffect : public GameEffectAnalysis {
public:
    struct SpyData;
    AnalysisData* InitializeData(const GameEffects::ArgumentList& arguments) const override;
    bool Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges& changes) const override;
};

struct GrantSpyEffect::SpyData : public GameEffectAnalysis::AnalysisData {
    SpyData();
    ~SpyData() override;
    int m_amount;  // 0x8
};

} // namespace GameCore::AI
