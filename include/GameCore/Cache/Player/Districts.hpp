#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Cache/ReflectedIDContainer.hpp"

namespace GameCore::Cache::Player {

class Districts {
public:
    using DistrictList = ReflectedIDContainer<GameCore::Cache::District::Instance, 8, 16>;

    // DWARF: const GameCore::Cache::Player::Districts::DistrictList & GetList() const;
    const DistrictList & GetList() const;
    Districts(GameCore::Cache::Player::Instance * pkParent);
    ~Districts();
    // XP2 declaration 0x27d13f0
    void Initialize(const GameCore::Player::Districts * pkPlayerDistricts, bool bInitailizeChildObjects);
    void Uninitialize();
    // XP2 declaration 0x27d14a0
    void Update(const GameCore::Player::Districts * pkPlayerDistricts, bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x27d1560
    void Update(const GameCore::Cache::District::EventStream::Entry & kEventEntry, bool bUpdateChildObjects);
    GameCore::Cache::District::Instance * Find(unsigned int id) const;
    // DWARF: ReflectedIDContainer<GameCore::Cache::District::Instance, 8, 16>::const_iterator Begin() const;
    ReflectedIDContainer<GameCore::Cache::District::Instance, 8, 16>::const_iterator Begin() const;
    // DWARF: ReflectedIDContainer<GameCore::Cache::District::Instance, 8, 16>::const_iterator End() const;
    ReflectedIDContainer<GameCore::Cache::District::Instance, 8, 16>::const_iterator End() const;
protected:
    GameCore::Cache::Player::Instance * m_pkParent;  // 0x0
    DistrictList m_kDistricts;  // 0x8
};

} // namespace GameCore::Cache::Player
