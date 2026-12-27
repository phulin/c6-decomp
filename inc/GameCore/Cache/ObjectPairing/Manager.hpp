#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::ObjectPairing::EventStream { class Entry; }
namespace GameCore::ObjectPairing { class Manager; }
namespace GameCore::Player { class ComponentID; }

#include "GameCore/Cache/ObjectPairing/ChildVectorMap.hpp"
#include "GameCore/Cache/ObjectPairing/IDArray.hpp"
#include "GameCore/Cache/ObjectPairing/ParentMap.hpp"
#include "GameCore/ObjectPairing/ChildVectorMap.hpp"
#include "GameCore/ObjectPairing/ParentMap.hpp"

namespace GameCore::Cache::ObjectPairing {

class Manager {
    GameCore::Cache::ObjectPairing::ChildVectorMap m_ChildLists;
    GameCore::Cache::ObjectPairing::ParentMap m_Parents;
public:
    // XP2 declaration 0x27c4600
    Manager();
    // XP2 declaration 0x27c4680
    ~Manager();
    // XP2 declaration 0x27c46b0
    void Initialize(const GameCore::ObjectPairing::Manager * pkPairingManager, bool bInitailizeChildObjects);
    // XP2 declaration 0x27c4700
    void Uninitialize();
    // XP2 declaration 0x27c46c0
    void Update(const GameCore::ObjectPairing::Manager * pkPairingManager, bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x27c4710
    void Update(const GameCore::Cache::ObjectPairing::EventStream::Entry & kEventData, bool bUpdateChildObjects);
    // XP2 declaration 0x27c4ac0
    const GameCore::Cache::ObjectPairing::IDArray & GetChildren(const GameCore::Player::ComponentID & kParent) const;
    // XP2 declaration 0x27c47d0
    const GameCore::Player::ComponentID & GetParent(const GameCore::Player::ComponentID & kChild) const;
    // XP2 declaration 0x27c4bb0
    static const GameCore::Cache::ObjectPairing::Manager & GetInstance();
private:
    // XP2 declaration 0x27c4990
    bool AddChild(const GameCore::Player::ComponentID & kParent, const GameCore::Player::ComponentID & kChild);
    // XP2 declaration 0x27c4890
    bool RemoveChild(const GameCore::Player::ComponentID & kParent, const GameCore::Player::ComponentID & kChild);
};

} // namespace GameCore::Cache::ObjectPairing
