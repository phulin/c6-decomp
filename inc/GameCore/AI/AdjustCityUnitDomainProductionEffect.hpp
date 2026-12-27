#pragma once

#include "Libraries.hpp"

namespace GameCore::AI { struct GameModifierAnalysis; }

#include "GameCore/AI/AiMapChanges.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"
#include "GameCore/DomainTypes.hpp"
#include "GameEffects/ArgumentList.hpp"

namespace GameCore::AI {

class AdjustCityUnitDomainProductionEffect : public GameCore::AI::GameEffectAnalysis {
    struct CityUnitsDomainData;
    struct CityUnitsDomainData : public GameCore::AI::GameEffectAnalysis::AnalysisData {
        int m_amount;
        GameCore::DomainTypes m_domain;
    };
public:
    // XP2 declaration 0x20bf690
    virtual GameCore::AI::GameEffectAnalysis::AnalysisData * InitializeData(const GameEffects::ArgumentList & arguments) const;
    // XP2 declaration 0x20bf7e0
    virtual bool Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const;
};

} // namespace GameCore::AI
