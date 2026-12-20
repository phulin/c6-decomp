#pragma once

#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class PlayerTokenForTradeRouteEffect : public GameEffectAnalysis {
public:
    struct PlayerTokenForTradeRouteData;
    AnalysisData* InitializeData(const GameEffects::ArgumentList& arguments) const override;
    bool Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges& changes) const override;
};

struct PlayerTokenForTradeRouteEffect::PlayerTokenForTradeRouteData : public GameEffectAnalysis::AnalysisData {
    PlayerTokenForTradeRouteData();
    ~PlayerTokenForTradeRouteData() override;
    int m_amount;  // 0x8
};

} // namespace GameCore::AI
