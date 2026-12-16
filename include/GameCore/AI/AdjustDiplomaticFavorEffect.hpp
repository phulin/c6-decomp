#pragma once

#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class AdjustDiplomaticFavorEffect : public GameEffectAnalysis {
public:
    struct PlayerFavorData;
    AnalysisData* InitializeData(const GameEffects::ArgumentList& arguments) const override;
    bool Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges& changes) const override;
};

struct AdjustDiplomaticFavorEffect::PlayerFavorData : public GameEffectAnalysis::AnalysisData {
    PlayerFavorData();
    ~PlayerFavorData() override;
    int m_amount;  // 0x8
};

} // namespace GameCore::AI
