#pragma once

#include "GameCore/AI/GameRequirementAnalysis.hpp"

namespace GameCore::AI {

class AllianceTradeRouteRequirement : public GameRequirementAnalysis {
public:
    DataPtr InitializeData(const GameEffects::Arguments&, const GameEffects::ArgumentList&) const override;
    bool MeetsRequirement(GameModifierAnalysis& analysis, DataPtr data, AiMapChanges& changes) const override;
};

} // namespace GameCore::AI
