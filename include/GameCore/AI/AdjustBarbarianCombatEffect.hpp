#pragma once

#include "XP2/Types.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class AdjustBarbarianCombatEffect : public GameEffectAnalysis {
public:
    class CombatAdjustmentData;
    AnalysisData* InitializeData(const GameEffects::ArgumentList& arguments) const override;
    bool Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges& changes) const override;
};

class AdjustBarbarianCombatEffect::CombatAdjustmentData : public GameEffectAnalysis::AnalysisData {
public:
    CombatAdjustmentData();
    ~CombatAdjustmentData() override;
private:
    friend class AdjustBarbarianCombatEffect;
    GameCore::FixedPoint m_multiplier;  // 0x8
};

} // namespace GameCore::AI
