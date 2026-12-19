#pragma once

#include "XP2/Types.hpp"
#include "GameCore/AI/Control/UnitEvaluator.hpp"
#include <vector>

namespace GameCore::AI::BehaviorTree {

class NavalEscortEvaluator : public GameCore::AI::Control::UnitEvaluator {
public:
    NavalEscortEvaluator(unsigned int numNeeded, const GameCore::PlotCoord & center, int range);
    // DWARF: virtual bool ChooseUnitsFrom(Types::Vector<GameCore::Unit::Instance *, Types::LinearAlloc::Default<1, 0> > & availableUnits);
    bool ChooseUnitsFrom(std::vector<GameCore::Unit::Instance *> & availableUnits) override;
private:
    unsigned int m_escortsNeeded;  // 0x8
    GameCore::PlotCoord m_opCenter;  // 0xc
    int m_range;  // 0x14
};

} // namespace GameCore::AI::BehaviorTree
