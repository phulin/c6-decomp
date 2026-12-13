#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::Player::Districts
namespace GameCore::Cache::Player {
class Districts {
private:
    using DistrictList = ReflectedIDContainer<GameCore::Cache::District::Instance, 8, 16>;
public:
    // XP2 declaration 0x27d13d0
    Districts(GameCore::Cache::Player::Instance * pkParent);
    // XP2 declaration 0x27d13e0
    ~Districts();
    // XP2 declaration 0x27d13f0
    void Initialize(const GameCore::Player::Districts * pkPlayerDistricts, bool bInitailizeChildObjects);
    // XP2 declaration 0x27d1490
    void Uninitialize();
    // XP2 declaration 0x27d14a0
    void Update(const GameCore::Player::Districts * pkPlayerDistricts, bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x27d1560
    void Update(const GameCore::Cache::District::EventStream::Entry & kEventEntry, bool bUpdateChildObjects);
    // XP2 declaration 0x27d15f0
    GameCore::Cache::District::Instance * Find(GameCore::IDType id) const;
    // XP2 declaration 0x2c8f5b0
    ReflectedIDContainer<GameCore::Cache::District::Instance, 8, 16>::const_iterator Begin() const;
    // XP2 declaration 0x2c8f5e0
    ReflectedIDContainer<GameCore::Cache::District::Instance, 8, 16>::const_iterator End() const;
    // XP2 declaration 0x27a38a0
    const GameCore::Cache::Player::Districts::DistrictList & GetList() const;
protected:
    GameCore::Cache::Player::Instance * m_pkParent;  // offset 0x0
    GameCore::Cache::Player::Districts::DistrictList m_kDistricts;  // offset 0x8
};
}
#endif // XP2 scaffold
