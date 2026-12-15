#pragma once

#include "XP2/Types.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class PlayerUnitStrengthEffect : public GameEffectAnalysis {
public:
    class UnitCombatStrengthData;
    AnalysisData* InitializeData(const GameEffects::ArgumentList& arguments) const override;
    bool Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges& changes) const override;
};

class PlayerUnitStrengthEffect::UnitCombatStrengthData : public GameEffectAnalysis::AnalysisData {
public:
    UnitCombatStrengthData();
    ~UnitCombatStrengthData() override;
private:
    friend class PlayerUnitStrengthEffect;
    int m_amount;  // 0x8
};

} // namespace GameCore::AI
