#pragma once

#include "XP2/Types.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class AdjustUnitXpEffect : public GameEffectAnalysis {
public:
    class XpData;
    AnalysisData* InitializeData(const GameEffects::ArgumentList& arguments) const override;
    bool Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges& changes) const override;
};

class AdjustUnitXpEffect::XpData : public GameEffectAnalysis::AnalysisData {
public:
    XpData();
    ~XpData() override;
private:
    friend class AdjustUnitXpEffect;
    GameCore::FixedPoint m_amount;  // 0x8
};

} // namespace GameCore::AI
