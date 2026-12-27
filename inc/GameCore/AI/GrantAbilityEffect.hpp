#pragma once

#include "Libraries.hpp"

namespace GameCore::AI { struct GameModifierAnalysis; }
namespace GameCore::AI { struct ModifierAnalyzer; }

#include "GameCore/AI/AiMapChanges.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"
#include "GameEffects/ArgumentList.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"

namespace GameCore::AI {

class GrantAbilityEffect : public GameCore::AI::GameEffectAnalysis {
    struct AbilityData;
    struct AbilityData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        ::Types::Vector<GameCore::AI::ModifierAnalyzer, ::Types::LinearAlloc::Default<1, 0> > m_subModifiers;
    };
public:
    // XP2 declaration 0x20d2a50
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20d2cb0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI
