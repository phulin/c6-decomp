#pragma once

#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class AdjustResourceAccumulationEffect : public GameEffectAnalysis {
public:
    struct PlayerResourceAccumulationtData;
    AnalysisData* InitializeData(const GameEffects::ArgumentList& arguments) const override;
    bool Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges& changes) const override;
};

struct AdjustResourceAccumulationEffect::PlayerResourceAccumulationtData : public GameEffectAnalysis::AnalysisData {
    PlayerResourceAccumulationtData();
    ~PlayerResourceAccumulationtData() override;
    int m_amount;  // 0x8
    ResourceTypes eResource;  // 0xc
};

} // namespace GameCore::AI
