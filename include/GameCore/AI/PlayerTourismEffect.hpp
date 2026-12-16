#pragma once

#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class PlayerTourismEffect : public GameEffectAnalysis {
public:
    struct TourismData;
    AnalysisData* InitializeData(const GameEffects::ArgumentList& arguments) const override;
    bool Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges& changes) const override;
};

struct PlayerTourismEffect::TourismData : public GameEffectAnalysis::AnalysisData {
    TourismData();
    ~TourismData() override;
    GameCore::FixedPoint m_amount;  // 0x8
};

} // namespace GameCore::AI
