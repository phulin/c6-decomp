#pragma once

#include "XP2/Types.hpp"
#include "GameCore/AI/Control/UnitEvaluator.hpp"
#include <vector>

namespace Simulation::Initialization { struct StartingGrants; }

namespace GameCore::AI {

class TacticalAiRecruiter : public GameCore::AI::Control::UnitEvaluator {
public:
    TacticalAiRecruiter();
    const Simulation::Initialization::StartingGrants* grants{};
    // DWARF: virtual bool ChooseUnitsFrom(Types::Vector<GameCore::Unit::Instance *, Types::LinearAlloc::Default<1, 0> > & availableUnits);
    bool ChooseUnitsFrom(std::vector<Unit::Instance*>& availableUnits) override;
};

} // namespace GameCore::AI
