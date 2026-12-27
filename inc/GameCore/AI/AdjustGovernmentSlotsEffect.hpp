#pragma once

#include "Libraries.hpp"

namespace GameCore::AI { struct GameModifierAnalysis; }

#include "GameCore/AI/AiMapChanges.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"
#include "GameCore/GovernmentSlotTypes.hpp"
#include "GameEffects/ArgumentList.hpp"

namespace GameCore::AI {

class AdjustGovernmentSlotsEffect : public GameCore::AI::GameEffectAnalysis {
    struct GovernmentData;
    struct GovernmentData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        GameCore::GovernmentSlotTypes m_slotType;
    };
public:
    // XP2 declaration 0x20c7ec0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20c7f90
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI
