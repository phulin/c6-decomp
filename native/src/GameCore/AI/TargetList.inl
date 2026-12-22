#pragma once

#include "GameCore/Player/ComponentID.inl"
#include "GameCore/AI/AiTarget.hpp"
#include "GameCore/AI/TargetList.hpp"
#include <utility>
#include "Types/Vector.inl"

namespace GameCore::AI {

template<class Predicate>
TargetList TargetList::Filter(Predicate func) const {
    TargetList result;
    result.m_targets.reserve(size());
    for (auto candidate : *this) {
        if (func(candidate)) result.m_targets.push_back(std::move(candidate));
    }
    return result;
}

// Linux XP2 RVA 0x26f4a90
inline const GameCore::AI::AiTarget & TargetList::operator[](unsigned int i) const {
    return m_targets[i];
}

} // namespace GameCore::AI
