#pragma once
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BarbarianManagement.parts/BarbarianRecruiter.hpp"
namespace GameCore::AI::BehaviorTree {
inline const BarbarianRecruiter::TagList& BarbarianRecruiter::GetNeededUnitTags() {
    return m_neededTags;
}
}
namespace GameCore::AI::BehaviorTree {
inline BarbarianRecruiter::BarbarianRecruiter(
    int tribe, uint melee, uint ranged, uint siege, uint support,
    GameCore::Definition::BarbarianAttackForceReference def)
    : m_tribe(tribe),
      m_melee(melee),
      m_ranged(ranged),
      m_siege(siege),
      m_support(support),
      m_attackDef(def),
      m_neededTags() {}
}
