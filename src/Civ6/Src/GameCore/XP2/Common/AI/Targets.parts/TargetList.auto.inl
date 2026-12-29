#pragma once
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
namespace GameCore::AI {
inline TargetList::iterator TargetList::begin() { return m_targets.begin(); }
}
namespace GameCore::AI {
inline TargetList::iterator TargetList::end() { return m_targets.end(); }
}
namespace GameCore::AI {
inline TargetList::const_iterator TargetList::begin() const { return m_targets.begin(); }
}
namespace GameCore::AI {
inline TargetList::const_iterator TargetList::end() const { return m_targets.end(); }
}
namespace GameCore::AI {
inline unsigned int TargetList::size() const {
    return unsigned(m_targets.size());
}
}
namespace GameCore::AI {
inline void TargetList::reserve(uint elements) {
    m_targets.reserve(elements);
}
}
namespace GameCore::AI {
inline void TargetList::clear() {
    m_targets.clear();
}
}
namespace GameCore::AI {
inline void TargetList::push_back(GameCore::AI::AiTarget & target) {
    m_targets.push_back(target);
}
}
#include "Reconstruction/src/AutoVariable/ToString.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
namespace GameCore::AI {
inline TargetList::TargetList(GameCore::AI::TargetList && rhs) {
    *this = std::move(rhs);
}
}
namespace GameCore::AI {
inline AutoVariableString TargetList::toString() const {
    AutoVariableString text;
    text.reserve(0x40);
    text.sprintf("%d targets: ", m_targets.size());
    text << m_targets;
    return text;
}
}
namespace GameCore::AI {
inline GameCore::AI::TargetList & TargetList::operator=(const GameCore::AI::TargetList & rhs) {
    m_targets.operator=(rhs.m_targets);
    return *this;
}
}
