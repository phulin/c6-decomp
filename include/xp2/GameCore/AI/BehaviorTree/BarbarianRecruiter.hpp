#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/AI/Control/UnitEvaluator.hpp"

namespace xp2::GameCore::AI::BehaviorTree {

class BarbarianRecruiter : public GameCore::AI::Control::UnitEvaluator {
public:
    // XP2 declaration 0x26b2420
    // DWARF: virtual bool ChooseUnitsFrom(Types::Vector<GameCore::Unit::Instance *, Types::LinearAlloc::Default<1, 0> > & availableUnits);
    virtual bool ChooseUnitsFrom(xp2::Type<"Types::Vector<GameCore::Unit::Instance *, Types::LinearAlloc::Default<1, 0> >"> & availableUnits);
    // XP2 declaration 0x26b3460
    BarbarianRecruiter(int tribe, unsigned int melee, unsigned int ranged, unsigned int siege, unsigned int support, GameCore::Definition::BarbarianAttackForceReference def);
    // XP2 declaration 0x26b34d0
    // DWARF: const GameCore::AI::BehaviorTree::BarbarianRecruiter::TagList & GetNeededUnitTags();
    const xp2::Type<"GameCore::AI::BehaviorTree::BarbarianRecruiter::TagList"> & GetNeededUnitTags();
    // XP2 declaration 0x26b34e0
    ~BarbarianRecruiter();
private:
    int m_tribe;  // 0x8
    unsigned int m_melee;  // 0xc
    unsigned int m_ranged;  // 0x10
    unsigned int m_siege;  // 0x14
    unsigned int m_support;  // 0x18
    GameCore::Definition::BarbarianAttackForceReference m_attackDef;  // 0x20
    xp2::Type<"GameCore::AI::BehaviorTree::BarbarianRecruiter::TagList"> m_neededTags;  // 0x28
};

} // namespace xp2::GameCore::AI::BehaviorTree
