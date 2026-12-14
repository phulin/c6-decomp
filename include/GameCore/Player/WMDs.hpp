#pragma once

#include "c6/auto_archive.hpp"
#include "c6/auto_variable.hpp"
#include "xp2/types.hpp"

namespace GameCore::Player {

class WMDs {
public:
    // XP2 declaration 0x242b860
    // DWARF: Types::Vector<int, Types::LinearAlloc::Default<1, 0> > GetWMDs() const;
    xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> GetWMDs() const;
    // XP2 declaration 0x27f6370
    int GetWMDListSize() const;
    // XP2 declaration 0x2bc6050
    WMDs(GameCore::Player::Instance * pkParent);
    // XP2 declaration 0x2bc6140
    ~WMDs();
    // XP2 declaration 0x2bc6170
    void Initialize(GameCore::Player::Instance * pkPlayer);
    // XP2 declaration 0x2bc61e0
    void Reset();
    // XP2 declaration 0x2bc6260
    void Uninitialize();
    // XP2 declaration 0x2bc6270
    void ChangeWeaponCount(GameCore::WMDTypes eWMD, int iDelta);
    // XP2 declaration 0x2bc6300
    int GetWeaponCount(GameCore::WMDTypes eWMD) const;
    // XP2 declaration 0x2bc6330
    void SetWeaponCount(GameCore::WMDTypes eWMD, int iValue);
    // XP2 declaration 0x2bc6390
    bool CanDeployWMD(GameCore::WMDTypes eWMD) const;
    // XP2 declaration 0x2bc63c0
    int GetAllWMDCounts() const;
    // XP2 declaration 0x2bc6420
    void GetWMDCounts(int * pkBuffer, unsigned int uiBufferSize) const;
private:
    ::c6::FAutoArchiveClassContainer<GameCore::Player::WMDs> m_syncArchive{*this, "WMDs"};  // 0x0
    GameCore::Player::Instance * m_pkParent;  // 0x98
    xp2::Type<"FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1, 0> >, GameCore::Player::WMDs>"> m_aiWMDs;  // 0xa0
    ::c6::FAutoVariable<unsigned int, GameCore::Player::WMDs> m_uiWMDArraySize;  // 0xc8
};

} // namespace GameCore::Player
