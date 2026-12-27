#pragma once

#include "Libraries.hpp"

namespace GameCore::AI { struct GameModifierAnalysis; }

#include "GameCore/AI/AiMapChanges.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"
#include "GameCore/AI/ModifierAnalyzer.hpp"
#include "GameEffects/ArgumentList.hpp"

namespace GameCore::AI {

class AttachModifierEffect : public GameCore::AI::GameEffectAnalysis {
    struct ModifierData;
    struct ModifierData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        GameCore::AI::ModifierAnalyzer m_subModifier;
    };
public:
    // XP2 declaration 0x20bd430
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20bd5d0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI
