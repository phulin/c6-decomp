#pragma once

#include "XP2/Types.hpp"
#include "GameCore/AI/Control/UnitEvaluator.hpp"
#include <vector>

namespace GameCore::AI::BehaviorTree {

class SpyAtCityEvaluator : public GameCore::AI::Control::UnitEvaluator {
public:
    SpyAtCityEvaluator(const GameCore::PlotCoord & destination);
    // DWARF: virtual bool ChooseUnitsFrom(Types::Vector<GameCore::Unit::Instance *, Types::LinearAlloc::Default<1, 0> > & availableUnits);
    bool ChooseUnitsFrom(std::vector<GameCore::Unit::Instance *> & availableUnits) override;
private:
    GameCore::PlotCoord m_destination;  // 0x8
};

} // namespace GameCore::AI::BehaviorTree
