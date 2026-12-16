#pragma once

#include "GameCore/AI/GameRequirementAnalysis.hpp"

namespace GameCore::AI {

class CityHasGovernorRequirement : public GameRequirementAnalysis {
public:
    DataPtr InitializeData(const GameEffects::Arguments& arguments, const GameEffects::ArgumentList& newArguments) const override;
    bool MeetsRequirement(GameModifierAnalysis& analysis, DataPtr data, AiMapChanges& changes) const override;
};

} // namespace GameCore::AI
