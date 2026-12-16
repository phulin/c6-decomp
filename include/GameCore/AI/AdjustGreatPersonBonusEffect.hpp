#pragma once

#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class AdjustGreatPersonBonusEffect : public GameEffectAnalysis {
public:
    struct GpBonusData;
    AnalysisData* InitializeData(const GameEffects::ArgumentList& arguments) const override;
    bool Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges& changes) const override;
};

struct AdjustGreatPersonBonusEffect::GpBonusData : public GameEffectAnalysis::AnalysisData {
    GpBonusData();
    ~GpBonusData() override;
    GameCore::FixedPoint m_percentageBonus;  // 0x8
    GameCore::GovernmentBonusTypes m_bonusType;  // 0xc
};

} // namespace GameCore::AI
