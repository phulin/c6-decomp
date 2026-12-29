#pragma once

#include "Civ6/Src/GameCore/XP2/Common/AI/InfluenceMap.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
namespace GameCore::AI {
inline const short * InfluenceMap::front() const {
    return m_influence.get().data();
}
}
namespace GameCore::AI {
inline int InfluenceMap::GetReligiousInfluence(int index) const {
    const unsigned size = m_religiousInfluence.get().size();
    if (index >= 0 && size > 0 && index < m_religiousInfluence.get().size())
        return m_religiousInfluence.get()[index];
    return 0;
}
}
