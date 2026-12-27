#pragma once

#include "Libraries.hpp"

namespace GameCore::Unit { class Instance; }

#include "GameCore/AI/Control/UnitEvaluator.hpp"
#include "GameCore/Definition/BarbarianAttackForceReference.hpp"
#include "Platform/StaticHeapAllocator.hpp"
#include "String/BasicT.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"
#include "uint.hpp"

namespace GameCore::AI::BehaviorTree {

class BarbarianRecruiter : public GameCore::AI::Control::UnitEvaluator {
    using TagList = ::Types::Vector<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, ::Types::LinearAlloc::Default<1, 0> >;
    int m_tribe;
    uint m_melee;
    uint m_ranged;
    uint m_siege;
    uint m_support;
    GameCore::Definition::BarbarianAttackForceReference m_attackDef;
    GameCore::AI::BehaviorTree::BarbarianRecruiter::TagList m_neededTags;
public:
    // XP2 declaration 0x26b3460
    BarbarianRecruiter(int tribe, uint melee, uint ranged, uint siege, uint support, GameCore::Definition::BarbarianAttackForceReference def);
    // XP2 declaration 0x26b2420
    virtual bool ChooseUnitsFrom(::Types::Vector<GameCore::Unit::Instance *, ::Types::LinearAlloc::Default<1, 0> > & availableUnits);
    int Melee() const;
    int Ranged() const;
    int Siege() const;
    int Support() const;
    // XP2 declaration 0x26b34d0
    const GameCore::AI::BehaviorTree::BarbarianRecruiter::TagList & GetNeededUnitTags();
};

} // namespace GameCore::AI::BehaviorTree
