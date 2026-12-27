#pragma once

#include "Libraries.hpp"

namespace GameCore::AI { struct GameModifierAnalysis; }

#include "GameCore/AI/AiMapChanges.hpp"
#include "GameCore/AI/GameRequirementAnalysis.hpp"
#include "GameEffects/ArgumentList.hpp"
#include "GameEffects/Arguments.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"

namespace GameCore::AI {

class PlotDistrictTagRequirement : public GameCore::AI::GameRequirementAnalysis {
    struct DistrictTagData;
    struct DistrictTagData : public GameCore::AI::GameRequirementAnalysis::AnalysisData {
        ::String::Basic m_tag;
    };
public:
    // XP2 declaration 0x20f0110
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;
    // XP2 declaration 0x20f0220
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;
    // XP2 declaration 0x20f02c0
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr clone(GameCore::AI::GameRequirementAnalysis::DataPtr data) const;
};

} // namespace GameCore::AI
