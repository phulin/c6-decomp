#pragma once
#include "GameCore/AI/TargetList.hpp"
#include "GameCore/AI/AiTarget.hpp"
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
