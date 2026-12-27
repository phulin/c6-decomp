#pragma once

#include "Libraries.hpp"

namespace GameCore::AI { struct GameModifierAnalysis; }

#include "GameCore/AI/AiMapChanges.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"
#include "GameCore/EraTypes.hpp"
#include "GameCore/UnitPromotionClassTypes.hpp"
#include "GameEffects/ArgumentList.hpp"

namespace GameCore::AI {

class AdjustCityEraTagUnitProductionEffect : public GameCore::AI::GameEffectAnalysis {
    struct EraTagData;
    struct EraTagData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        GameCore::EraTypes m_EraType;
        GameCore::UnitPromotionClassTypes m_ClassTag;
        int m_Amount;
    };
public:
    // XP2 declaration 0x20db4e0
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20db650
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI
