#pragma once

#include <memory>
#include <vector>
#include <EASTL/fixed_vector.h>
#include <EASTL/hash_map.h>
#include "CivTech/SDKSources/EASTL/EASTL/functional.h"

namespace GameCore::Player { class Instance; }

namespace GameCore::Player {

using List = eastl::fixed_vector<GameCore::Player::Instance *, 64, true, eastl::allocator>;

} // namespace GameCore::Player

namespace GameCore::Player { class Instance; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Player {

using TeamMap = eastl::hash_map<GameCore::TeamTypes, eastl::fixed_vector<GameCore::Player::Instance *, 64, true, eastl::allocator>, eastl::hash<GameCore::TeamTypes>, eastl::equal_to<GameCore::TeamTypes>, eastl::allocator, false>;

} // namespace GameCore::Player

namespace Data { class TypedVariantKeyedContainer; }
namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::Player { class ComponentID; }
namespace GameCore::Player { struct InitializationParameters; }
namespace GameCore::Player { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/Core/Common/AI_PlayerComponentAccessor.h"
#include "Civ6/Src/GameCore/Core/Common/Player_ComponentAccessor.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Lists.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Player { class Manager; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::Player::Manager &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::Player::Manager &);
}

namespace GameCore::Player {

class Manager {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::Player::Manager &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::Player::Manager &);
    struct PlayerComponentEntry;
    struct AIPlayerComponentEntry;
    using PropertyMap = ::Data::TypedVariantKeyedContainer;
    using PlayerComponentRegistry = std::vector<GameCore::Player::Manager::PlayerComponentEntry, std::allocator<GameCore::Player::Manager::PlayerComponentEntry> >;
    using AIPlayerComponentRegistry = std::vector<GameCore::Player::Manager::AIPlayerComponentEntry, std::allocator<GameCore::Player::Manager::AIPlayerComponentEntry> >;
    using PlayerPtr = std::unique_ptr<GameCore::Player::Instance, std::default_delete<GameCore::Player::Instance> >;
    using PlayerInstanceVector = std::vector<std::unique_ptr<GameCore::Player::Instance, std::default_delete<GameCore::Player::Instance> >, std::allocator<std::unique_ptr<GameCore::Player::Instance, std::default_delete<GameCore::Player::Instance> > > >;
    using PlayerReferenceVector = std::vector<GameCore::Player::Instance *, std::allocator<GameCore::Player::Instance *> >;
    struct PlayerComponentEntry {
        uint m_uiID;
        ::String::BasicA m_szID;
        GameCore::Player::CreateComponentFunc m_kCreator;
    };
    struct AIPlayerComponentEntry {
        uint m_uiID;
        ::String::BasicA m_szID;
        GameCore::Player::CreateAIComponentFunc m_kCreator;
    };
protected:
    bool m_Initialized;
    uint m_uiPlayerCount;
    GameCore::Player::Manager::PlayerReferenceVector m_aIndexToPlayer;
    GameCore::Player::Manager::PlayerReferenceVector m_aIDToPlayer;
    GameCore::Player::Manager::PlayerInstanceVector m_aAllocatedPlayers;
#ifdef _MSC_VER
    // The 2024 game keeps a second list for the Edit accessors.
    struct PlayerList : List {
        List editable;

        void clear() {
            List::clear();
            editable.clear();
        }
        void push_back(Instance* const& player) {
            List::push_back(player);
            editable.push_back(player);
        }
    };
public:
    const List& EditAlive() const { return m_aAlivePlayers.editable; }
    const List& EditWasEverAlive() const { return m_aWasEverAlivePlayers.editable; }
    const List& EditAliveMajors() const { return m_aAliveMajorCivs.editable; }
    const List& EditWasEverAliveMajors() const { return m_aWasEverAliveMajorCivs.editable; }
    const List& EditAliveMinors() const { return m_aAliveMinorCivs.editable; }
    const List& EditWasEverAliveMinors() const { return m_aWasEverAliveMinorCivs.editable; }
    const List& EditAliveFreeCities() const { return m_aAliveFreeCityCivs.editable; }
    const List& EditAliveBarbarians() const { return m_aAliveBarbarianCivs.editable; }
#else
    using PlayerList = List;

public:
    // The Linux release has only the Get accessors. They already return
    // a list of mutable player pointers.
    __attribute__((always_inline)) const List& EditAlive() const { return GetAlive(); }
    __attribute__((always_inline)) const List& EditWasEverAlive() const { return GetWasEverAlive(); }
    __attribute__((always_inline)) const List& EditAliveMajors() const { return GetAliveMajors(); }
    __attribute__((always_inline)) const List& EditWasEverAliveMajors() const { return GetWasEverAliveMajors(); }
    __attribute__((always_inline)) const List& EditAliveMinors() const { return GetAliveMinors(); }
    __attribute__((always_inline)) const List& EditWasEverAliveMinors() const { return GetWasEverAliveMinors(); }
    __attribute__((always_inline)) const List& EditAliveFreeCities() const { return GetAliveFreeCities(); }
    __attribute__((always_inline)) const List& EditAliveBarbarians() const { return GetAliveBarbarians(); }
#endif

protected:
    PlayerList m_aAlivePlayers;
    GameCore::Player::IDList m_aAlivePlayerIDs;
    PlayerList m_aWasEverAlivePlayers;
    GameCore::Player::IDList m_aWasEverAlivePlayerIDs;
    PlayerList m_aAliveMajorCivs;
    GameCore::Player::IDList m_aAliveMajorCivIDs;
    PlayerList m_aWasEverAliveMajorCivs;
    GameCore::Player::IDList m_aWasEverAliveMajorCivIDs;
    PlayerList m_aAliveMinorCivs;
    GameCore::Player::IDList m_aAliveMinorCivIDs;
    PlayerList m_aAliveFreeCityCivs;
    GameCore::Player::IDList m_aAliveFreeCityCivIDs;
    PlayerList m_aWasEverAliveMinorCivs;
    PlayerList m_aAliveBarbarianCivs;
    GameCore::Player::IDList m_aAliveBarbarianCivIDs;
    GameCore::Player::TeamMap m_aTeamPlayersMap;
    GameCore::Player::IndexList m_aIDToIndex;
    GameCore::Player::IDList m_aIDToID;
    GameCore::PlayerTypes m_eLocalPlayer;
    GameCore::PlayerTypes m_eLocalObserver;
    GameCore::Player::Manager::PlayerComponentRegistry m_kPlayerComponentRegistry;
    GameCore::Player::Manager::AIPlayerComponentRegistry m_kAIPlayerComponentRegistry;
    ::Data::TypedVariantMap m_kDefaultProperties;
public:
    // XP2 declaration 0x2b51210
    Manager();
    // XP2 declaration 0x2b51640
    ~Manager();
    // XP2 declaration 0x2b51770
    bool Initialize();
    // XP2 declaration 0x2b51830
    bool IsInitialized() const;
    // XP2 declaration 0x2b51840
    void Uninitialize();
    // XP2 declaration 0x2b51c10
    void InitializeLists();
    // XP2 declaration 0x2b51180
    GameCore::Player::Instance * InitializePlayer(const GameCore::Player::InitializationParameters & kParams);
    // XP2 declaration 0x2b51ec0
    void UninitializePlayer(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2005000
    bool IsValidRange(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2004fc0
    bool IsValid(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2b52740
    bool IsAlive(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2b52780
    bool WasEverAlive(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2b527c0
    bool IsBarbarian(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2b52800
    bool IsFreeCities(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2b52840
    bool IsMajor(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2b52880
    bool IsMinor(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2b528c0
    bool IsHuman(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2b52900
    bool IsAI(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x256d6a0
    const GameCore::Player::Instance & GetPlayer(GameCore::PlayerTypes ePlayer) const { return *m_aIDToPlayer[static_cast<int>(ePlayer)]; }
    // XP2 declaration 0x1fcc1b0
    GameCore::Player::Instance & GetPlayer(GameCore::PlayerTypes ePlayer) { return *m_aIDToPlayer[static_cast<int>(ePlayer)]; }
    // XP2 declaration 0x2423430
    GameCore::Player::Instance & EditPlayer(GameCore::PlayerTypes ePlayer) { return *m_aIDToPlayer[static_cast<int>(ePlayer)]; }
    // XP2 declaration 0x2003940
    const GameCore::Player::Instance * GetValidPlayer(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2427d30
    GameCore::Player::Instance * EditValidPlayer(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x206d900
    const GameCore::Player::List & GetAlive() const;
    // XP2 declaration 0x1fe5640
    const GameCore::Player::IDList & GetAliveIDs() const;
    // XP2 declaration 0x24273f0
    const GameCore::Player::List & GetWasEverAlive() const;
    // XP2 declaration 0x26a8ed0
    const GameCore::Player::IDList & GetWasEverAliveIDs() const;
    // XP2 declaration 0x206deb0
    const GameCore::Player::List & GetAliveMajors() const;
    // XP2 declaration 0x2004210
    const GameCore::Player::IDList & GetAliveMajorIDs() const;
    // XP2 declaration 0x263d5d0
    const GameCore::Player::List & GetWasEverAliveMajors() const;
    // XP2 declaration 0x2423740
    const GameCore::Player::IDList & GetWasEverAliveMajorIDs() const;
    // XP2 declaration 0x20a0d40
    const GameCore::Player::List & GetAliveMinors() const;
    // XP2 declaration 0x208ea10
    const GameCore::Player::IDList & GetAliveMinorIDs() const;
    // XP2 declaration 0x242d200
    const GameCore::Player::List & GetWasEverAliveMinors() const;
    // XP2 declaration 0x20b9e20
    const GameCore::Player::List & GetAliveFreeCities() const;
    // XP2 declaration 0x28205f0
    const GameCore::Player::IDList & GetAliveFreeCityIDs() const;
    // XP2 declaration 0x20b9e30
    const GameCore::Player::List & GetAliveBarbarians() const;
    // XP2 declaration 0x20dfd50
    const GameCore::Player::IDList & GetAliveBarbarianIDs() const;
    // XP2 declaration 0x2b52940
    const GameCore::Player::List * GetTeamPlayers(GameCore::TeamTypes eTeam) const;
    // XP2 declaration 0x2b529b0
    GameCore::TeamTypes GetListTeamID(const GameCore::Player::List * teamMembers) const;
    // XP2 declaration 0x24274a0
    const GameCore::Player::TeamMap & GetTeamPlayersMap() const;
    // XP2 declaration 0x206e200
    int GetAliveMajorsCount() const;
    // XP2 declaration 0x20e0680
    int GetAliveMinorsCount() const;
    // XP2 declaration 0x2cdbbf0
    int GetAliveBarbariansCount() const;
    // XP2 declaration 0x2118ef0
    int GetWasEverAliveMajorsCount() const;
    // XP2 declaration 0x20b9e00
    int GetWasEverAliveCount() const;
    // XP2 declaration 0x2425460
    int GetWasEverAliveMinorsCount() const;
    // XP2 declaration 0x2004680
    const int * GetPlayerToIndex() const;
    const GameCore::Player::IndexList & GetPlayerToIndexList() const;
    // XP2 declaration 0x27aa4e0
    const GameCore::PlayerTypes * GetPlayerToID() const;
    const GameCore::Player::IDList & GetPlayerToIDList() const;
    // XP2 declaration 0x2b52e00
    const char * GetCivilizationName(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2b529e0
    GameCore::Player::Instance * GetScratchPlayer(bool bInitialize);
    // XP2 declaration 0x2b52a40
    void ReleaseScratchPlayer();
    // XP2 declaration 0x2b51f50
    void Meet(GameCore::PlayerTypes ePlayer1, GameCore::PlayerTypes ePlayer2, const GameCore::Map::Plot::Instance * pkPlot, GameCore::Player::ComponentID kViewingObject);
    // XP2 declaration 0x2667920
    GameCore::PlayerTypes GetLocalPlayer() const;
    // XP2 declaration 0x2b52d60
    void InitializeLocalPlayer(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2667930
    GameCore::PlayerTypes GetLocalObserver() const;
    // XP2 declaration 0x2667940
    bool ObserverCanSeePlayer(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2b52d80
    void InitializeLocalObserver(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2b52d90
    GameCore::PlayerTypes GetFirstTurnActiveHuman() const;
    // XP2 declaration 0x2b52a60
    bool SetAsHuman(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2b52af0
    bool SetAsAI(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2b52b80
    void SetAsObserver(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2b52c60
    bool SetLocalPlayerToObserver();
    // XP2 declaration 0x2b52c80
    bool SetLocalPlayerTo(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2b52c30
    bool SetLocalObserverTo(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2b52ca0
    bool SetLocalPlayerAndObserver(GameCore::PlayerTypes eLocalPlayer, GameCore::PlayerTypes eLocalObserver, bool updateSlotStatus);
    // XP2 declaration 0x2b52ff0
    uint RegisterComponent(const char * pszComponentName, GameCore::Player::CreateComponentFunc kFunc);
    // XP2 declaration 0x2b53120
    uint RegisterAIComponent(const char * pszComponentName, GameCore::Player::CreateAIComponentFunc kFunc);
    // XP2 declaration 0x2b53250
    void CreateComponents();
    // XP2 declaration 0x2b52f60
    const GameCore::Player::PropertyValue & GetProperty(GameCore::PlayerTypes ePlayer, GameCore::Player::PropertyKey kKey) const;
    // XP2 declaration 0x2b52f80
    const GameCore::Player::PropertyValue & GetProperty(GameCore::PlayerTypes ePlayer, GameCore::Player::PropertyKey kSection, GameCore::Player::PropertyKey kKey) const;
    // XP2 declaration 0x2b52fa0
    const GameCore::Player::PropertyValue & GetDefaultProperty(GameCore::Player::PropertyKey kKey) const;
    // XP2 declaration 0x2b52fc0
    const GameCore::Player::PropertyValue & GetDefaultProperty(GameCore::Player::PropertyKey kSection, GameCore::Player::PropertyKey kKey) const;
    // XP2 declaration 0x2b52e70
    const GameCore::Player::PropertyValue * FindProperty(GameCore::PlayerTypes ePlayer, GameCore::Player::PropertyKey kKey) const;
    // XP2 declaration 0x2b52ec0
    const GameCore::Player::PropertyValue * FindProperty(GameCore::PlayerTypes ePlayer, GameCore::Player::PropertyKey kSection, GameCore::Player::PropertyKey kKey) const;
    // XP2 declaration 0x2b52eb0
    const GameCore::Player::PropertyValue * FindDefaultProperty(GameCore::Player::PropertyKey kKey) const;
    // XP2 declaration 0x2b52f20
    const GameCore::Player::PropertyValue * FindDefaultProperty(GameCore::Player::PropertyKey kSection, GameCore::Player::PropertyKey kKey) const;
    // XP2 declaration 0x2b52fe0
    GameCore::Player::Manager::PropertyMap & EditDefaultProperties();
    // XP2 declaration 0x2b53260
    static GameCore::Player::Manager & GetInstance();
    // XP2 declaration 0x2b53270
    static const GameCore::Player::Manager & Get();
    // XP2 declaration 0x2b53280
    static GameCore::Player::Manager & EditInstance();
    // XP2 declaration 0x2b53290
    static GameCore::Player::Manager & Edit();
    // XP2 declaration 0x2b532a0
    static bool HasInstance();
    // XP2 declaration 0x2b532b0
    static void SetInstance(GameCore::Player::Manager * pkInstance);
protected:
    // XP2 declaration 0x2b51f30
    GameCore::Player::List & EditTeamPlayers(GameCore::TeamTypes eTeam);
    // XP2 declaration 0x2b51570
    void ClearLists();
    // XP2 declaration 0x2b519d0
    GameCore::Player::Instance * AllocateInstance(GameCore::PlayerTypes eID);
    // XP2 declaration 0x2b51910
    void DeallocateInstance(GameCore::PlayerTypes eID, GameCore::Player::Instance * pkInstance);
};

// Linux XP2 RVA 0x263d5d0
inline const GameCore::Player::List & Manager::GetWasEverAliveMajors() const { return m_aWasEverAliveMajorCivs; }

// Linux XP2 RVA 0x2004210
inline const GameCore::Player::IDList & Manager::GetAliveMajorIDs() const { return m_aAliveMajorCivIDs; }

// Linux XP2 RVA 0x2005000
inline bool Manager::IsValidRange(PlayerTypes ePlayer) const {
    return static_cast<uint>(ePlayer) < static_cast<uint>(PlayerTypes::MAX_PLAYER_ID);
}

// Linux XP2 RVA 0x206d900
inline const GameCore::Player::List & Manager::GetAlive() const { return m_aAlivePlayers; }

// Linux XP2 RVA 0x206deb0
inline const GameCore::Player::List & Manager::GetAliveMajors() const {
    return m_aAliveMajorCivs;
}

// Linux XP2 RVA 0x24273f0
inline const GameCore::Player::List & Manager::GetWasEverAlive() const { return m_aWasEverAlivePlayers; }

// Linux XP2 RVA 0x20a0d40
inline const GameCore::Player::List & Manager::GetAliveMinors() const { return m_aAliveMinorCivs; }

// Linux XP2 RVA 0x28205f0
inline const GameCore::Player::IDList & Manager::GetAliveFreeCityIDs() const { return m_aAliveFreeCityCivIDs; }

} // namespace GameCore::Player

// Linux XP2 RVA 0x24274a0
inline const GameCore::Player::TeamMap & GameCore::Player::Manager::GetTeamPlayersMap() const { return m_aTeamPlayersMap; }

namespace GameCore::Player {

// Linux XP2 RVA 0x208ea10
inline const GameCore::Player::IDList & Manager::GetAliveMinorIDs() const { return m_aAliveMinorCivIDs; }

// Linux XP2 RVA 0x2667920
inline PlayerTypes Manager::GetLocalPlayer() const { return m_eLocalPlayer; }

} // namespace GameCore::Player

#include "CivTech/Libs/Platform/Common/Platform_Memory.h"
namespace GameCore::Player {
inline bool Manager::ObserverCanSeePlayer(GameCore::PlayerTypes ePlayer) const {
    return ePlayer == m_eLocalObserver || m_eLocalObserver == PlayerTypes::OBSERVER_ID;
}
}
namespace GameCore::Player {
inline GameCore::PlayerTypes Manager::GetLocalObserver() const {
    return m_eLocalObserver;
}
}
inline const GameCore::Player::IDList & GameCore::Player::Manager::GetWasEverAliveIDs() const { return m_aWasEverAlivePlayerIDs; }
inline const GameCore::Player::IDList & GameCore::Player::Manager::GetWasEverAliveMajorIDs() const { return m_aWasEverAliveMajorCivIDs; }
inline const GameCore::Player::List & GameCore::Player::Manager::GetWasEverAliveMinors() const { return m_aWasEverAliveMinorCivs; }
inline const GameCore::Player::List & GameCore::Player::Manager::GetAliveFreeCities() const { return m_aAliveFreeCityCivs; }
inline const GameCore::Player::List & GameCore::Player::Manager::GetAliveBarbarians() const { return m_aAliveBarbarianCivs; }

namespace GameCore::Player {
inline const Instance * Manager::GetValidPlayer(PlayerTypes ePlayer) const {
    return IsValid(ePlayer) ? m_aIDToPlayer[static_cast<int>(ePlayer)] : nullptr;
}
}
namespace GameCore::Player {
inline Instance * Manager::EditValidPlayer(PlayerTypes ePlayer) {
    return IsValid(ePlayer) ? m_aIDToPlayer[static_cast<int>(ePlayer)] : nullptr;
}
}
namespace GameCore::Player {
inline const int * Manager::GetPlayerToIndex() const {
    return m_aIDToIndex.data();
}
}
namespace GameCore::Player {
inline const PlayerTypes * Manager::GetPlayerToID() const {
    return m_aIDToID.data();
}
}
namespace GameCore::Player {
inline bool Manager::IsValid(PlayerTypes ePlayer) const {
    return IsValidRange(ePlayer) && m_aIDToIndex[static_cast<int>(ePlayer)] != -1;
}
}

namespace GameCore::Player {
inline int Manager::GetAliveMajorsCount() const {
    return static_cast<int>(m_aAliveMajorCivs.size());
}
}
namespace GameCore::Player {
inline int Manager::GetWasEverAliveCount() const {
    return static_cast<int>(m_aWasEverAlivePlayerIDs.size());
}
}
namespace GameCore::Player {
inline int Manager::GetAliveMinorsCount() const {
    return static_cast<int>(m_aAliveMinorCivs.size());
}
}
namespace GameCore::Player {
inline int Manager::GetWasEverAliveMajorsCount() const {
    return static_cast<int>(m_aWasEverAliveMajorCivs.size());
}
}
namespace GameCore::Player {
inline int Manager::GetWasEverAliveMinorsCount() const {
    return static_cast<int>(m_aWasEverAliveMinorCivs.size());
}
}
namespace GameCore::Player {
inline int Manager::GetAliveBarbariansCount() const {
    return static_cast<int>(m_aAliveBarbarianCivs.size());
}
}

// Linux XP2 RVA 0x1fe5640
inline const GameCore::Player::IDList& GameCore::Player::Manager::GetAliveIDs() const { return m_aAlivePlayerIDs; }

// Linux XP2 RVA 0x20dfd50
inline const GameCore::Player::IDList & GameCore::Player::Manager::GetAliveBarbarianIDs() const { return m_aAliveBarbarianCivIDs; }
