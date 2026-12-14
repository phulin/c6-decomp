#pragma once

#include "XP2/Types.hpp"
#include "GameCore/AI/ModifierAnalyzer.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class AttachModifierEffect : public GameCore::AI::GameEffectAnalysis {
public:
    class ModifierData;
    // XP2 declaration 0x20bd430
    // DWARF: virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20bd5d0
    // DWARF: virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

class AttachModifierEffect::ModifierData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    // XP2 declaration 0x20dd330
    ModifierData();
    // XP2 declaration 0x20e0c80
    // XP2 declaration 0x20e0cb0
    virtual ~ModifierData();
private:
    ModifierAnalyzer m_subModifier;  // 0x8
};

} // namespace GameCore::AI
