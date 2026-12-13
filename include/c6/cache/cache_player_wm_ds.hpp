#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::Player::WMDs
namespace GameCore::Cache::Player {
class WMDs {
private:
    struct Values;
public:
    // XP2 declaration 0x27f6260
    WMDs(GameCore::Cache::Player::Instance * pkPlayer);
    // XP2 declaration 0x27f6270
    ~WMDs();
    // XP2 declaration 0x27f6280
    void Initialize(const GameCore::Player::WMDs * pkPlayerWMDs);
    // XP2 declaration 0x27f62a0
    void Uninitialize();
    // XP2 declaration 0x27f6290
    void Update(const GameCore::Player::WMDs * pkPlayerWMDs, bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x27f62f0
    void Update(const GameCore::Cache::PlayerWMDs::EventStream::Entry & kEventData);
    // XP2 declaration 0x27f62b0
    static void Fill(const GameCore::Player::WMDs * pkPlayerWMDs, GameCore::Cache::Player::WMDs::Values & kValues);
    // XP2 declaration 0x27f6300
    int GetWeaponCount(GameCore::WMDTypes eType) const;
    // XP2 declaration 0x27f6320
    bool CanDeployWMD(GameCore::WMDTypes eWMD) const;
protected:
    GameCore::Cache::Player::Instance * m_pkPlayer;  // offset 0x0
    GameCore::Cache::Player::WMDs::Values m_kValues;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::Player::WMDs::Values
namespace GameCore::Cache::Player {
struct WMDs::Values {
public:
    // XP2 declaration 0x27f6340
    Values();
    // XP2 declaration 0x27f6350
    ~Values();
    // XP2 declaration 0x27f6360
    GameCore::Cache::Player::WMDs::Values & operator=(const GameCore::Cache::Player::WMDs::Values &);
    // XP2 declaration 0x27f6d30
    Values(GameCore::Cache::Player::WMDs::Values &&);
    // XP2 declaration 0x27f7320
    Values(const GameCore::Cache::Player::WMDs::Values &);
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> > m_aiWMDs;  // offset 0x0
};
}
#endif // XP2 scaffold
