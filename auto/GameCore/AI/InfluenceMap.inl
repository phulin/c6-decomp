#pragma once
#include "GameCore/AI/InfluenceMap.hpp"
#include "FAutoVariableAccess.inl"
namespace GameCore::AI {
inline const short * InfluenceMap::front() const {
    return m_influence.get().data();
}
}
