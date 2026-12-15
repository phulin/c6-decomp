#pragma once

#include "XP2/Types.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"
#include "GameCore/AI/ModifierAnalyzer.hpp"

namespace GameCore::AI {

class GrantAbilityEffect : public GameEffectAnalysis {
public:
    class AbilityData;
    AnalysisData* InitializeData(const GameEffects::ArgumentList& arguments) const override;
    bool Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges& changes) const override;
};

class GrantAbilityEffect::AbilityData : public GameEffectAnalysis::AnalysisData {
public:
    AbilityData();
    ~AbilityData() override;
private:
    friend class GrantAbilityEffect;
    TreeModifierList m_subModifiers;  // 0x8
};

} // namespace GameCore::AI
