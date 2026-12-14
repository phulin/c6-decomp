#pragma once

#include "xp2/types.hpp"
#include "GameCore/AI/Control/UnitEvaluator.hpp"

namespace GameCore::AI::Trade {

class TradeAiRecruiter : public GameCore::AI::Control::UnitEvaluator {
public:
    // XP2 declaration 0x21b6ed0
    TradeAiRecruiter();
    // XP2 declaration 0x21b6ff0
    // DWARF: virtual bool ChooseUnitsFrom(Types::Vector<GameCore::Unit::Instance *, Types::LinearAlloc::Default<1, 0> > & availableUnits);
    virtual bool ChooseUnitsFrom(xp2::Type<"Types::Vector<GameCore::Unit::Instance *, Types::LinearAlloc::Default<1, 0> >"> & availableUnits);
};

} // namespace GameCore::AI::Trade
