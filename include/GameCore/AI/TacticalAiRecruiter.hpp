#pragma once

#include "XP2/Types.hpp"
#include "GameCore/AI/Control/UnitEvaluator.hpp"
#include <vector>

namespace GameCore::AI {

class TacticalAiRecruiter : public GameCore::AI::Control::UnitEvaluator {
public:
    // XP2 declaration 0x21a34e0
    TacticalAiRecruiter();
    // XP2 declaration 0x21a3d10
    // DWARF: virtual bool ChooseUnitsFrom(Types::Vector<GameCore::Unit::Instance *, Types::LinearAlloc::Default<1, 0> > & availableUnits);
    virtual bool ChooseUnitsFrom(std::vector<GameCore::Unit::Instance *> & availableUnits);
};

} // namespace GameCore::AI
