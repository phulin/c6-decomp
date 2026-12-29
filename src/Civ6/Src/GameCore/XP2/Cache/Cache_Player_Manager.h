#pragma once

#include <memory>
#include <vector>
#include <EASTL/fixed_vector.h>

#include "Civ6/Src/GameCore/Core/Common/Player_Lists.h"

namespace GameCore::Cache::Player {

using IDList = GameCore::Player::IDList;

using IndexList = GameCore::Player::IndexList;

} // namespace GameCore::Cache::Player

namespace GameCore::Cache::Player { class Instance; }

namespace GameCore::Cache::Player {

using List = eastl::fixed_vector<GameCore::Cache::Player::Instance *, 64, true, eastl::allocator>;

} // namespace GameCore::Cache::Player

namespace GameCore::Cache::Player::EventStream { class PlayerInitializationEntry; }
namespace GameCore::Cache::Player::EventStream { class PlayerManagerEntry; }
namespace GameCore::Cache::Player { class Instance; }
namespace GameCore::Player { class Manager; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Cache::Player {

class Manager {
    using PlayerPtr = std::unique_ptr<GameCore::Cache::Player::Instance, std::default_delete<GameCore::Cache::Player::Instance> >;
    using PlayerInstanceVector = std::vector<std::unique_ptr<GameCore::Cache::Player::Instance, std::default_delete<GameCore::Cache::Player::Instance> >, std::allocator<std::unique_ptr<GameCore::Cache::Player::Instance, std::default_delete<GameCore::Cache::Player::Instance> > > >;
    using PlayerReferenceVector = std::vector<GameCore::Cache::Player::Instance *, std::allocator<GameCore::Cache::Player::Instance *> >;
protected:
    bool m_bIsInitialized;
    GameCore::Cache::Player::Manager::PlayerReferenceVector m_aIndexToPlayer;
    GameCore::Cache::Player::Manager::PlayerReferenceVector m_aIDToPlayer;
    GameCore::Cache::Player::Manager::PlayerInstanceVector m_aAllocatedPlayers;
    GameCore::Cache::Player::List m_aAlivePlayers;
    GameCore::Cache::Player::IDList m_aAlivePlayerIDs;
    GameCore::Cache::Player::List m_aWasEverAlivePlayers;
    GameCore::Cache::Player::IDList m_aWasEverAlivePlayerIDs;
    GameCore::Cache::Player::List m_aAliveMajorCivs;
    GameCore::Cache::Player::IDList m_aAliveMajorCivIDs;
    GameCore::Cache::Player::List m_aWasEverAliveMajorCivs;
    GameCore::Cache::Player::IDList m_aWasEverAliveMajorCivIDs;
    GameCore::Cache::Player::List m_aAliveMinorCivs;
    GameCore::Cache::Player::IDList m_aAliveMinorCivIDs;
    GameCore::Cache::Player::List m_aAliveBarbarianCivs;
    GameCore::Cache::Player::IDList m_aAliveBarbarianCivIDs;
    GameCore::Cache::Player::IndexList m_aIDToIndex;
    GameCore::Cache::Player::IDList m_aIDToID;
    GameCore::PlayerTypes m_eLocalPlayer;
    GameCore::PlayerTypes m_eLocalObserver;
public:
    // XP2 declaration 0x27e36e0
    Manager();
    // XP2 declaration 0x27e39b0
    void Initialize(const GameCore::Player::Manager * pkManager, bool bInitializeChildObjects);
    // XP2 declaration 0x27e3ce0
    void Uninitialize();
    // XP2 declaration 0x27d3390
    bool IsInitialized() const;
    // XP2 declaration 0x27e3e30
    void Update(const GameCore::Player::Manager * pkManager, bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x27e4100
    void Update(const GameCore::Cache::Player::EventStream::PlayerManagerEntry & kEventData, bool bUpdateChildObjects);
    // XP2 declaration 0x27e4120
    void Update(const GameCore::Cache::Player::EventStream::PlayerInitializationEntry & kEventData, bool bUpdateChildObjects);
    // XP2 declaration 0x27e3cd0
    void InitializeLists();
    // XP2 declaration 0x2715d10
    bool IsValid(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x27e41e0
    bool IsAlive(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x27e4220
    bool IsBarbarian(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x27e4260
    bool IsMajor(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x27e42a0
    bool IsMinor(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2722890
    GameCore::PlayerTypes GetLocalPlayer() const;
    // XP2 declaration 0x27228a0
    GameCore::PlayerTypes GetLocalObserver() const;
    // XP2 declaration 0x27228b0
    bool ObserverCanSeePlayer(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x271c950
    const GameCore::Cache::Player::Instance & GetPlayer(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x27228e0
    GameCore::Cache::Player::Instance & EditPlayer(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2715c90
    const GameCore::Cache::Player::Instance * GetValidPlayer(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x27e44f0
    GameCore::Cache::Player::Instance * EditValidPlayer(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x278a430
    const GameCore::Cache::Player::List & GetAlive() const;
    // XP2 declaration 0x2717a60
    const GameCore::Cache::Player::IDList & GetAliveIDs() const;
    // XP2 declaration 0x278a3d0
    const GameCore::Cache::Player::List & GetWasEverAlive() const { return m_aWasEverAlivePlayers; }
    // XP2 declaration 0x27a3090
    const GameCore::Cache::Player::IDList & GetWasEverAliveIDs() const;
    // XP2 declaration 0x27a6480
    const GameCore::Cache::Player::List & GetAliveMajors() const { return m_aAliveMajorCivs; }
    // XP2 declaration 0x27a6490
    const GameCore::Cache::Player::IDList & GetAliveMajorIDs() const;
    // XP2 declaration 0x27a64a0
    const GameCore::Cache::Player::List & GetWasEverAliveMajors() const { return m_aWasEverAliveMajorCivs; }
    // XP2 declaration 0x27a64b0
    const GameCore::Cache::Player::IDList & GetWasEverAliveMajorIDs() const;
    // XP2 declaration 0x27a64c0
    const GameCore::Cache::Player::List & GetAliveMinors() const { return m_aAliveMinorCivs; }
    // XP2 declaration 0x27a64d0
    const GameCore::Cache::Player::IDList & GetAliveMinorIDs() const;
    // XP2 declaration 0x27a64e0
    const GameCore::Cache::Player::List & GetAliveBarbarians() const { return m_aAliveBarbarianCivs; }
    // XP2 declaration 0x27a64f0
    const GameCore::Cache::Player::IDList & GetAliveBarbarianIDs() const;
    // XP2 declaration 0x27a6570
    int GetAliveMajorsCount() const { return m_aAliveMajorCivs.size(); }
    // XP2 declaration 0x27a6590
    int GetAliveMinorsCount() const { return m_aAliveMinorCivs.size(); }
    // XP2 declaration 0x27a65a0
    int GetAliveBarbariansCount() const { return m_aAliveBarbarianCivs.size(); }
    // XP2 declaration 0x27a6580
    int GetWasEverAliveMajorsCount() const { return m_aWasEverAliveMajorCivs.size(); }
    // XP2 declaration 0x27a6560
    int GetWasEverAliveCount() const { return m_aWasEverAlivePlayerIDs.size(); }
    // XP2 declaration 0x27f5e50
    const int * GetPlayerToIndex() const;
    // XP2 declaration 0x279b5c0
    const GameCore::PlayerTypes * GetPlayerToID() const;
    // XP2 declaration 0x27e42e0
    static GameCore::Cache::Player::Manager & GetInstance();
protected:
    // XP2 declaration 0x27e3910
    void ClearLists();
    // XP2 declaration 0x27e3f00
    void UpdateLists();
    // XP2 declaration 0x27e3b10
    GameCore::Cache::Player::Instance * AllocateInstance(GameCore::PlayerTypes eID);
    // XP2 declaration 0x27e3d80
    void DeallocateInstance(GameCore::PlayerTypes eID, GameCore::Cache::Player::Instance * pkInstance);
};

// Linux XP2 RVA 0x278a430
inline const GameCore::Cache::Player::List & Manager::GetAlive() const {
    return m_aAlivePlayers;
}

// Linux XP2 RVA 0x27a64f0
inline const GameCore::Cache::Player::IDList & Manager::GetAliveBarbarianIDs() const {
    return m_aAliveBarbarianCivIDs;
}

// Linux XP2 RVA 0x2717a60
inline const GameCore::Cache::Player::IDList & Manager::GetAliveIDs() const {
    return m_aAlivePlayerIDs;
}

// Linux XP2 RVA 0x27a6490
inline const GameCore::Cache::Player::IDList & Manager::GetAliveMajorIDs() const {
    return m_aAliveMajorCivIDs;
}

// Linux XP2 RVA 0x27a64d0
inline const GameCore::Cache::Player::IDList & Manager::GetAliveMinorIDs() const {
    return m_aAliveMinorCivIDs;
}

// Linux XP2 RVA 0x27a3090
inline const GameCore::Cache::Player::IDList & Manager::GetWasEverAliveIDs() const {
    return m_aWasEverAlivePlayerIDs;
}

// Linux XP2 RVA 0x27a64b0
inline const GameCore::Cache::Player::IDList & Manager::GetWasEverAliveMajorIDs() const {
    return m_aWasEverAliveMajorCivIDs;
}

// Linux XP2 RVA 0x2715d10
inline bool Manager::IsValid(GameCore::PlayerTypes ePlayer) const {
    return unsigned(ePlayer) < 64 && m_aIDToIndex[unsigned(ePlayer)] != -1;
}

inline const GameCore::Cache::Player::Instance & Manager::GetPlayer(GameCore::PlayerTypes ePlayer) const {
    return *m_aIDToPlayer[static_cast<int>(ePlayer)];
}
}
namespace GameCore::Cache::Player {
inline const GameCore::Cache::Player::Instance * Manager::GetValidPlayer(GameCore::PlayerTypes ePlayer) const {
    return IsValid(ePlayer) ? m_aIDToPlayer[static_cast<int>(ePlayer)] : nullptr;
}
}
namespace GameCore::Cache::Player {
inline const int * Manager::GetPlayerToIndex() const {
    return m_aIDToIndex.data();
}
}

namespace GameCore::Cache::Player {
inline PlayerTypes Manager::GetLocalPlayer() const { return m_eLocalPlayer; }
}
namespace GameCore::Cache::Player {
inline PlayerTypes Manager::GetLocalObserver() const { return m_eLocalObserver; }
}
namespace GameCore::Cache::Player {
inline Instance& Manager::EditPlayer(PlayerTypes ePlayer) { return *m_aIDToPlayer[static_cast<int>(ePlayer)]; }
}
namespace GameCore::Cache::Player {
inline bool Manager::ObserverCanSeePlayer(PlayerTypes ePlayer) const {
    return GetLocalObserver() == ePlayer || GetLocalObserver() == static_cast<PlayerTypes>(1000);
}
}
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
namespace GameCore::Cache::Player {
inline bool Manager::IsInitialized() const {
    return m_bIsInitialized;
}
}

#ifdef _MSC_VER
namespace GameCore::Cache::Player {

inline Instance* Manager::EditValidPlayer(PlayerTypes player) {
    return IsValid(player) ? m_aIDToPlayer[static_cast<unsigned>(player)] : nullptr;
}

} // namespace GameCore::Cache::Player
#endif

#ifdef _MSC_VER
inline const GameCore::PlayerTypes* GameCore::Cache::Player::Manager::GetPlayerToID() const {
    return m_aIDToID.data();
}
#endif
