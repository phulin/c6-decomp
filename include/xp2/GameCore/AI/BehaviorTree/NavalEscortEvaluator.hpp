#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/AI/Control/UnitEvaluator.hpp"

namespace xp2::GameCore::AI::BehaviorTree {

class NavalEscortEvaluator : public GameCore::AI::Control::UnitEvaluator {
public:
    // XP2 declaration 0x2702db0
    NavalEscortEvaluator(unsigned int numNeeded, const GameCore::PlotCoord & center, int range);
    // XP2 declaration 0x2702f30
    // DWARF: virtual bool ChooseUnitsFrom(Types::Vector<GameCore::Unit::Instance *, Types::LinearAlloc::Default<1, 0> > & availableUnits);
    virtual bool ChooseUnitsFrom(xp2::Type<"Types::Vector<GameCore::Unit::Instance *, Types::LinearAlloc::Default<1, 0> >"> & availableUnits);
private:
    unsigned int m_escortsNeeded;  // 0x8
    GameCore::PlotCoord m_opCenter;  // 0xc
    int m_range;  // 0x14
};

} // namespace xp2::GameCore::AI::BehaviorTree
