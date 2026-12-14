#pragma once

#include "xp2/types.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"
#include "GameCore/AI/ModifierAnalyzer.hpp"
#include <vector>

namespace GameCore::AI {

class GrantAbilityEffect : public GameCore::AI::GameEffectAnalysis {
public:
    class AbilityData;
    // XP2 declaration 0x20d2a50
    // DWARF: virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20d2cb0
    // DWARF: virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

class GrantAbilityEffect::AbilityData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20dfb50
    AbilityData();
    // XP2 declaration 0x20e1ef0
    // XP2 declaration 0x20e1f20
    virtual ~AbilityData();
private:
    std::vector<GameCore::AI::ModifierAnalyzer> m_subModifiers;  // 0x8
};

} // namespace GameCore::AI
