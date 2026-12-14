#pragma once

#include "XP2/Types.hpp"
#include "GameCore/AI/Control/UnitEvaluator.hpp"
#include <vector>

namespace Simulation::Initialization { struct StartingGrants; }
namespace GameCore::Trade { struct Manager; }

namespace GameCore::AI::Trade {

class TradeAiRecruiter : public GameCore::AI::Control::UnitEvaluator {
public:
    TradeAiRecruiter();
    const Simulation::Initialization::StartingGrants* grants{};
    const GameCore::Trade::Manager* routes{};
    // DWARF: virtual bool ChooseUnitsFrom(Types::Vector<GameCore::Unit::Instance *, Types::LinearAlloc::Default<1, 0> > & availableUnits);
    bool ChooseUnitsFrom(std::vector<Unit::Instance*>& availableUnits) override;
};

} // namespace GameCore::AI::Trade
