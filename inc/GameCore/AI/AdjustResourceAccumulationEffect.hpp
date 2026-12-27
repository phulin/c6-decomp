#pragma once

#include "Libraries.hpp"

namespace GameCore::AI { struct GameModifierAnalysis; }

#include "GameCore/AI/AiMapChanges.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"
#include "GameCore/ResourceTypes.hpp"
#include "GameEffects/ArgumentList.hpp"

namespace GameCore::AI {

class AdjustResourceAccumulationEffect : public GameCore::AI::GameEffectAnalysis {
    struct PlayerResourceAccumulationtData;
    struct PlayerResourceAccumulationtData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_amount;
        GameCore::ResourceTypes eResource;
    };
public:
    // XP2 declaration 0x20d6c60
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20d6d90
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI
