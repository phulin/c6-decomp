#pragma once

#include "XP2/Types.hpp"
#include "GameCore/AI/GameRequirementAnalysis.hpp"

namespace GameCore::AI {

class OpponentIsFortifiedRequirement : public GameRequirementAnalysis {
public:
    DataPtr InitializeData(
        const GameEffects::Arguments& arguments, const GameEffects::ArgumentList& newArguments) const override;
    bool MeetsRequirement(GameModifierAnalysis& analysis, DataPtr data, AiMapChanges& changes) const override;
};

} // namespace GameCore::AI
