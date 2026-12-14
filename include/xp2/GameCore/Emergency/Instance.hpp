#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Emergency {

class Instance {
public:
    // XP2 declaration 0x21d5ab0
    // DWARF: Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1, 0> >::const_iterator begin() const;
    xp2::Type<"Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1, 0> >::const_iterator"> begin() const;
    // XP2 declaration 0x21d5ac0
    // DWARF: Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1, 0> >::const_iterator end() const;
    xp2::Type<"Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1, 0> >::const_iterator"> end() const;
    // XP2 declaration 0x272ecf0
    bool GetStatus(unsigned int uIndex) const;
    // XP2 declaration 0x2938ee0
    ~Instance();
    // XP2 declaration 0x2939c50
    GameCore::Emergency::Instance & operator=(const GameCore::Emergency::Instance &);
private:
    GameCore::PlayerTypes eTarget;  // 0x0
    GameCore::EmergencyTypes eEmergencyType;  // 0x4
    int iStartingTurn;  // 0x8
    int iEndingTurn;  // 0xc
    bool bComplete;  // 0x10
    bool bExpired;  // 0x11
    bool bForceTargetWin;  // 0x12
    xp2::Type<"Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >"> m_InviteesLooked;  // 0x18
    xp2::Type<"Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1, 0> >"> m_Members;  // 0x30
    xp2::Type<"Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> >"> m_Data;  // 0x48
    xp2::Type<"Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >"> m_Success;  // 0x60
    xp2::Type<"Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> >"> m_sStringData;  // 0x78
    xp2::Type<"GameCore::Emergency::Instance::DataTypes"> m_DataType;  // 0x90
    xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> m_PlayerScores;  // 0x98
};

} // namespace xp2::GameCore::Emergency
