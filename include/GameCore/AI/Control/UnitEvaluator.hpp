#pragma once

#include "xp2/types.hpp"
#include <vector>

namespace GameCore::AI::Control {

class UnitEvaluator {
public:
    UnitEvaluator();
    virtual bool ChooseUnitsFrom(std::vector<GameCore::Unit::Instance*>& availableUnits) = 0;
    virtual bool IsDoneRecruiting() const;
};

} // namespace GameCore::AI::Control
