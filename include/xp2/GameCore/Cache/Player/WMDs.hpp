#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Cache::Player {

class WMDs {
public:
    class Values;
    // XP2 declaration 0x27f6260
    WMDs(GameCore::Cache::Player::Instance * pkPlayer);
    // XP2 declaration 0x27f6270
    ~WMDs();
    // XP2 declaration 0x27f6280
    void Initialize(const GameCore::Player::WMDs * pkPlayerWMDs);
    // XP2 declaration 0x27f6290
    void Update(const GameCore::Player::WMDs * pkPlayerWMDs, bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x27f62a0
    void Uninitialize();
    // XP2 declaration 0x27f62b0
    // DWARF: static void Fill(const GameCore::Player::WMDs * pkPlayerWMDs, GameCore::Cache::Player::WMDs::Values & kValues);
    static void Fill(const GameCore::Player::WMDs * pkPlayerWMDs, xp2::Type<"GameCore::Cache::Player::WMDs::Values"> & kValues);
    // XP2 declaration 0x27f62f0
    void Update(const GameCore::Cache::PlayerWMDs::EventStream::Entry & kEventData);
    // XP2 declaration 0x27f6300
    int GetWeaponCount(GameCore::WMDTypes eType) const;
    // XP2 declaration 0x27f6320
    bool CanDeployWMD(GameCore::WMDTypes eWMD) const;
private:
    GameCore::Cache::Player::Instance * m_pkPlayer;  // 0x0
    xp2::Type<"GameCore::Cache::Player::WMDs::Values"> m_kValues;  // 0x8
};

class WMDs::Values {
public:
    // XP2 declaration 0x27f6340
    Values();
    // XP2 declaration 0x27f6350
    ~Values();
    // XP2 declaration 0x27f6360
    WMDs::Values & operator=(const WMDs::Values &);
    // XP2 declaration 0x27f6d30
    Values(WMDs::Values &&);
    // XP2 declaration 0x27f7320
    Values(const WMDs::Values &);
private:
    xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> m_aiWMDs;  // 0x0
};

} // namespace xp2::GameCore::Cache::Player
