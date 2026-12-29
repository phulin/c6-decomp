#pragma once

#include "Civ6/Src/GameCore/XP2/Common/AI/InfluenceMap.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
namespace GameCore::AI {
inline const short * InfluenceMap::front() const {
    return m_influence.get().data();
}
}
