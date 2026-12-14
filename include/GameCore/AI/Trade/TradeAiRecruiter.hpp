#pragma once

#include "XP2/Types.hpp"
#include "GameCore/AI/Control/UnitEvaluator.hpp"
#include <vector>

namespace GameCore::AI::Trade {

class TradeAiRecruiter : public GameCore::AI::Control::UnitEvaluator {
public:
    // XP2 declaration 0x21b6ed0
    TradeAiRecruiter();
    // XP2 declaration 0x21b6ff0
    // DWARF: virtual bool ChooseUnitsFrom(Types::Vector<GameCore::Unit::Instance *, Types::LinearAlloc::Default<1, 0> > & availableUnits);
    virtual bool ChooseUnitsFrom(std::vector<GameCore::Unit::Instance *> & availableUnits);
};

} // namespace GameCore::AI::Trade
