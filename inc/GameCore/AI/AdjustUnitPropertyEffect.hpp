#pragma once

#include "Libraries.hpp"

namespace GameCore::AI { struct GameModifierAnalysis; }

#include "GameCore/AI/AiMapChanges.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"
#include "GameEffects/ArgumentList.hpp"
#include "uint.hpp"

namespace GameCore::AI {

class AdjustUnitPropertyEffect : public GameCore::AI::GameEffectAnalysis {
    struct UnitPropertyData;
    struct UnitPropertyData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        uint m_key;
        int m_amount;
    };
public:
    // XP2 declaration 0x20cfb00
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20cfc60
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI
