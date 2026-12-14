#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/AI/Control/UnitEvaluator.hpp"

namespace xp2::GameCore::AI {

class TacticalAiRecruiter : public GameCore::AI::Control::UnitEvaluator {
public:
    // XP2 declaration 0x21a34e0
    TacticalAiRecruiter();
    // XP2 declaration 0x21a3d10
    // DWARF: virtual bool ChooseUnitsFrom(Types::Vector<GameCore::Unit::Instance *, Types::LinearAlloc::Default<1, 0> > & availableUnits);
    virtual bool ChooseUnitsFrom(xp2::Type<"Types::Vector<GameCore::Unit::Instance *, Types::LinearAlloc::Default<1, 0> >"> & availableUnits);
};

} // namespace xp2::GameCore::AI
