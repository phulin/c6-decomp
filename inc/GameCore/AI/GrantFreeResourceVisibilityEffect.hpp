#pragma once

#include "Libraries.hpp"

namespace GameCore::AI { struct GameModifierAnalysis; }

#include "GameCore/AI/AiMapChanges.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"
#include "GameCore/ResourceTypes.hpp"
#include "GameEffects/ArgumentList.hpp"

namespace GameCore::AI {

class GrantFreeResourceVisibilityEffect : public GameCore::AI::GameEffectAnalysis {
    struct FreeResourceVisbilityData;
    struct FreeResourceVisbilityData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        GameCore::ResourceTypes m_resource;
    };
public:
    // XP2 declaration 0x20d53d0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20d54a0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI
