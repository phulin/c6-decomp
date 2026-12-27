#pragma once

#include "Libraries.hpp"

namespace GameCore::AI { struct GameModifierAnalysis; }

#include "GameCore/AI/AiMapChanges.hpp"
#include "GameCore/AI/GameRequirementAnalysis.hpp"
#include "GameCore/DistrictTypes.hpp"
#include "GameCore/YieldTypes.hpp"
#include "GameEffects/ArgumentList.hpp"
#include "GameEffects/Arguments.hpp"

namespace GameCore::AI {

class CityHasGoodDistrictRequirement : public GameCore::AI::GameRequirementAnalysis {
    struct DistrictData;
    struct DistrictData : public GameCore::AI::GameRequirementAnalysis::AnalysisData {
        GameCore::DistrictTypes m_district;
        GameCore::YieldTypes m_yield;
        int m_amount;
    };
public:
    // XP2 declaration 0x20eec00
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;
    // XP2 declaration 0x20eed80
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr baseData, GameCore::AI::AiMapChanges & changes) const;
    // XP2 declaration 0x20eedf0
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr clone(GameCore::AI::GameRequirementAnalysis::DataPtr data) const;
};

} // namespace GameCore::AI
