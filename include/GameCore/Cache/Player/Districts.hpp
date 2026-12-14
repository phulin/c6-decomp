#pragma once

#include "xp2/types.hpp"
#include "GameCore/Cache/ReflectedIDContainer.hpp"

namespace GameCore::Cache::Player {

class Districts {
public:
    using DistrictList = ReflectedIDContainer<GameCore::Cache::District::Instance, 8, 16>;

    // XP2 declaration 0x27a38a0
    // DWARF: const GameCore::Cache::Player::Districts::DistrictList & GetList() const;
    const DistrictList & GetList() const;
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
    // DWARF: ReflectedIDContainer<GameCore::Cache::District::Instance, 8, 16>::const_iterator Begin() const;
    ReflectedIDContainer<GameCore::Cache::District::Instance, 8, 16>::const_iterator Begin() const;
    // XP2 declaration 0x2c8f5e0
    // DWARF: ReflectedIDContainer<GameCore::Cache::District::Instance, 8, 16>::const_iterator End() const;
    ReflectedIDContainer<GameCore::Cache::District::Instance, 8, 16>::const_iterator End() const;
private:
    GameCore::Cache::Player::Instance * m_pkParent;  // 0x0
    DistrictList m_kDistricts;  // 0x8
};

} // namespace GameCore::Cache::Player
