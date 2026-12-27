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

class OpponentPromotionClassRequirement : public GameCore::AI::GameRequirementAnalysis {
    struct PromotionClassData;
    struct PromotionClassData : public GameCore::AI::GameRequirementAnalysis::AnalysisData {
        ::String::Basic m_promotionClass;
    };
public:
    // XP2 declaration 0x20efac0
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const;
    // XP2 declaration 0x20efbd0
    virtual bool MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const;
    // XP2 declaration 0x20efc30
    virtual GameCore::AI::GameRequirementAnalysis::DataPtr clone(GameCore::AI::GameRequirementAnalysis::DataPtr data) const;
};

} // namespace GameCore::AI
