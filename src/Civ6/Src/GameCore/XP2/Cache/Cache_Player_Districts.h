#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::District::EventStream { class Entry; }
namespace GameCore::Cache::District { class Instance; }
namespace GameCore::Cache::Player { class Instance; }
namespace GameCore::Player { class Districts; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_IDType.h"
#include "Civ6/Src/GameCore/XP2/Cache/ReflectedIDContainer.h"

namespace GameCore::Cache::Player {

class Districts {
    using DistrictList = ReflectedIDContainer<GameCore::Cache::District::Instance, 8, 16>;
protected:
    GameCore::Cache::Player::Instance * m_pkParent;
    GameCore::Cache::Player::Districts::DistrictList m_kDistricts;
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
};

inline ReflectedIDContainer<GameCore::Cache::District::Instance, 8, 16>::const_iterator Districts::Begin() const {
    return m_kDistricts.Begin();
}
}
namespace GameCore::Cache::Player {
inline ReflectedIDContainer<GameCore::Cache::District::Instance, 8, 16>::const_iterator Districts::End() const {
    return m_kDistricts.End();
}
}
namespace GameCore::Cache::Player {
inline const GameCore::Cache::Player::Districts::DistrictList & Districts::GetList() const {
    return m_kDistricts;
}
}
