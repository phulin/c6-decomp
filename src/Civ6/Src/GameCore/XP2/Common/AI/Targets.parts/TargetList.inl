#pragma once

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include <utility>
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"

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
