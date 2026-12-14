#pragma once

#include "XP2/Types.hpp"
#include "GameCore/AI/Control/UnitEvaluator.hpp"
#include <vector>

namespace Simulation::Initialization { struct StartingGrants; }

namespace GameCore::AI {

class HomelandAiRecruiter : public GameCore::AI::Control::UnitEvaluator {
public:
    HomelandAiRecruiter();
    const Simulation::Initialization::StartingGrants* grants{};
    // DWARF: virtual bool ChooseUnitsFrom(Types::Vector<GameCore::Unit::Instance *, Types::LinearAlloc::Default<1, 0> > & availableUnits);
    virtual bool ChooseUnitsFrom(std::vector<GameCore::Unit::Instance *> & availableUnits);
};

} // namespace GameCore::AI
