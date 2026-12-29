#pragma once

#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"

namespace GameCore::Emergency {

// Linux XP2 RVA 0x206dd10
inline ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> >::const_iterator Instance::GetData(Instance::DataTypes eDataType) const {
    return m_DataType == eDataType ? m_Data.get_iterator_const(0) : m_Data.end();
}

// Linux XP2 RVA 0x206dd30
inline ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> >::const_iterator Instance::GetDataEnd() const {
    return m_Data.end();
}

// Linux XP2 RVA 0x2430320
inline int Instance::GetPlayerScore(PlayerTypes ePlayer) const {
    return unsigned(ePlayer) < m_PlayerScores.size() ? m_PlayerScores[static_cast<std::int64_t>(ePlayer)] : 0;
}

// Linux XP2 RVA 0x272eb70
inline ::String::Basic Instance::GetStringData(uint iIndex) const {
    return iIndex < m_sStringData.size() ? m_sStringData[iIndex] : ::String::Basic("");
}

// Linux XP2 RVA 0x272ece0
inline uint Instance::GetNumGoals() const {
    return m_Success.size();
}

// Linux XP2 RVA 0x272ecf0
inline bool Instance::GetStatus(uint uIndex) const { return uIndex < m_Success.size() ? m_Success[uIndex] : false; }

} // namespace GameCore::Emergency
