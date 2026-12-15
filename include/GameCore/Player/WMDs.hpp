#pragma once

#include "FAutoArchive.hpp"
#include "FAutoVariable.hpp"
#include "XP2/Types.hpp"
#include "Types/Vector.hpp"

namespace GameCore::Player {

class WMDs {
public:
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>> GetWMDs() const;
    int GetWMDListSize() const;
    WMDs(GameCore::Player::Instance * pkParent);
    ~WMDs();
    void Initialize(GameCore::Player::Instance * pkPlayer);
    void Reset();
    void Uninitialize();
    void ChangeWeaponCount(GameCore::WMDTypes eWMD, int iDelta);
    int GetWeaponCount(GameCore::WMDTypes eWMD) const;
    void SetWeaponCount(GameCore::WMDTypes eWMD, int iValue);
    // XP2 declaration 0x2bc6390
    bool CanDeployWMD(GameCore::WMDTypes eWMD) const;
    int GetAllWMDCounts() const;
    // XP2 declaration 0x2bc6420
    void GetWMDCounts(int * pkBuffer, unsigned int uiBufferSize) const;
private:
    ::FAutoArchiveClassContainer<GameCore::Player::WMDs> m_syncArchive{*this, "WMDs"};  // 0x0
    GameCore::Player::Instance * m_pkParent;  // 0x98
    FAutoVariable<::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>>, GameCore::Player::WMDs> m_aiWMDs;  // 0xa0
    ::FAutoVariable<unsigned int, GameCore::Player::WMDs> m_uiWMDArraySize;  // 0xc8
};

} // namespace GameCore::Player
