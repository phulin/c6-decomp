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
namespace GameCore::Emergency {
inline bool Instance::HasPlayerExamined(PlayerTypes playerID) const {
    if (eTarget == playerID) return m_InviteesLooked[m_InviteesLooked.size() - 1];
    unsigned i = 0;
    for (auto member : m_Members) {
        if (member == playerID) return m_InviteesLooked[i];
        ++i;
    }
    return true;
}
}
namespace GameCore::Emergency {
inline void Instance::SetPlayerExamined(PlayerTypes playerID, bool bNewValue) {
    if (m_InviteesLooked.size() != m_Members.size() + 1) return;
    if (eTarget == playerID) {
        m_InviteesLooked[m_InviteesLooked.size() - 1] = bNewValue;
        return;
    }
    unsigned i = 0;
    for (auto member : m_Members) {
        if (member == playerID) {
            m_InviteesLooked[i] = bNewValue;
            return;
        }
        ++i;
    }
}
}
