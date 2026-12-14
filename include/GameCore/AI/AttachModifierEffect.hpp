#pragma once

#include "XP2/Types.hpp"
#include "GameCore/AI/ModifierAnalyzer.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class AttachModifierEffect : public GameCore::AI::GameEffectAnalysis {
public:
    class ModifierData;
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

class AttachModifierEffect::ModifierData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
public:
    ModifierData();
    virtual ~ModifierData();
private:
    friend class AttachModifierEffect;
    ModifierAnalyzer m_subModifier;  // 0x8
};

} // namespace GameCore::AI
