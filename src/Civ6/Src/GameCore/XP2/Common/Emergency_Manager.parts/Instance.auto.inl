#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
inline int GameCore::Emergency::Instance::GetStartingTurn() const { return iStartingTurn; }
namespace GameCore::Emergency {
inline ::Types::Vector<PlayerTypes, ::Types::LinearAlloc::Default<1, 0> >::const_iterator Instance::begin() const {
    return m_Members.begin();
}
}
namespace GameCore::Emergency {
inline ::Types::Vector<PlayerTypes, ::Types::LinearAlloc::Default<1, 0> >::const_iterator Instance::end() const {
    return m_Members.end();
}
}
namespace GameCore::Emergency {
inline ::Types::Vector<PlayerTypes, ::Types::LinearAlloc::Default<1, 0> >::const_iterator Instance::GetMemberPlayersEnd() const {
    return m_Members.end();
}
}
