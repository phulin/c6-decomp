#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Reporting/Notification/Manager.hpp"
#include <EASTL/map.h>
#include <EASTL/vector.h>

namespace GameCore::Cache::ObjectPairing {

class Manager {
public:
    // XP2 declaration 0x27c4600
    Manager();
    // XP2 declaration 0x27c4680
    ~Manager();
    // XP2 declaration 0x27c46b0
    void Initialize(const GameCore::ObjectPairing::Manager * pkPairingManager, bool bInitailizeChildObjects);
    // XP2 declaration 0x27c46c0
    void Update(const GameCore::ObjectPairing::Manager * pkPairingManager, bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x27c4700
    void Uninitialize();
    // XP2 declaration 0x27c4710
    void Update(const GameCore::Cache::ObjectPairing::EventStream::Entry & kEventData, bool bUpdateChildObjects);
    // XP2 declaration 0x27c47d0
    const GameCore::Player::ComponentID & GetParent(const GameCore::Player::ComponentID & kChild) const;
private:
    // XP2 declaration 0x27c4890
    bool RemoveChild(const GameCore::Player::ComponentID & kParent, const GameCore::Player::ComponentID & kChild);
    // XP2 declaration 0x27c4990
    bool AddChild(const GameCore::Player::ComponentID & kParent, const GameCore::Player::ComponentID & kChild);
public:
    // XP2 declaration 0x27c4ac0
    const GameCore::Cache::ObjectPairing::IDArray & GetChildren(const GameCore::Player::ComponentID & kParent) const;
    // XP2 declaration 0x27c4bb0
    static const GameCore::Cache::ObjectPairing::Manager & GetInstance();
private:
    GameCore::Cache::ObjectPairing::ChildVectorMap m_ChildLists;  // 0x0
    GameCore::Cache::ObjectPairing::ParentMap m_Parents;  // 0x30
};

} // namespace GameCore::Cache::ObjectPairing
