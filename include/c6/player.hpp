#pragma once

#if 0 // XP2 scaffold
// GameCore::Player::Cities
namespace GameCore::Player {
class Cities {
private:
    using CityList = RecycledIDContainer<GameCore::City::Instance, 8, 16>;
public:
    // XP2 declaration 0x2a58540  stock constructor
    Cities(GameCore::Player::Instance * pPlayer);
    // XP2 declaration 0x2a589c0
    ~Cities();
    // No separate body
    GameCore::Player::Instance & EditPlayer();
    // XP2 declaration 0x2a59720
    GameCore::City::Instance * Create(const GameCore::City::InitializationParameters & kParameters, int iX, int iY, const GameCore::City::Placement::Parameters * pkPlacement);
    // XP2 declaration 0x2a59fd0
    uint GetAICitiesCaptured(bool neverHuman) const;
    // XP2 declaration 0x1fe2870
    RecycledIDContainer<GameCore::City::Instance, 8, 16>::const_iterator begin() const;
    // XP2 declaration 0x1fe2880
    RecycledIDContainer<GameCore::City::Instance, 8, 16>::const_iterator end() const;
    // XP2 declaration 0x20a8cc0
    RecycledIDContainer<GameCore::City::Instance, 8, 16>::iterator begin();
    // XP2 declaration 0x20a8cd0
    RecycledIDContainer<GameCore::City::Instance, 8, 16>::iterator end();
    // No separate body
    int GetPopulationAfterConquest() const;
protected:
    FAutoArchiveClassContainer<GameCore::Player::Cities> m_syncArchive;  // offset 0x0
    GameCore::ParentPtr<GameCore::Player::Instance> m_pPlayer;  // offset 0x98
    GameCore::Player::Cities::CityList m_kCities;  // offset 0xa0
    bool m_Initialized;  // offset 0xe8
    uint m_uiPeakCities;  // offset 0xec
    bool m_bCitiesFreshWaterHousingBonus;  // offset 0xf0
    int m_iCityUrbanDefenses;  // offset 0xf4
    GameCore::Message::Handle m_kOnGameStateLocked;  // offset 0xf8
private:
    using BuildingOverrideList = eastl::vector<eastl::pair<GameCore::BuildingTypes, GameCore::BuildingTypes>, eastl::allocator>;
protected:
    FAutoVariable<GameCore::ContinentTypes, GameCore::Player::Cities> m_eHomeContinent;  // offset 0x108
    FAutoVariable<Types::Vector<GameCore::ContinentTypes, Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Cities> m_aeSettledContinents;  // offset 0x120
    FAutoVariable<Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Cities> m_buildingBuildMap;  // offset 0x148
    FAutoVariable<eastl::vector<eastl::pair<GameCore::BuildingTypes, GameCore::BuildingTypes>, eastl::allocator>, GameCore::Player::Cities> m_buildingBuildOverrides;  // offset 0x170
    FAutoVariable<int, GameCore::Player::Cities> m_iExtraStartingPopulationOffHomeContinent;  // offset 0x1a0
    FAutoVariable<int, GameCore::Player::Cities> m_iPopulationAfterConquest;  // offset 0x1b8
    FAutoVariable<Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Cities> m_bannedBuildings;  // offset 0x1d0
    FAutoVariable<Types::Vector<GameCore::DistrictTypes, Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Cities> m_bannedDistricts;  // offset 0x1f8
    FAutoVariable<Types::Vector<GameCore::DistrictTypes, Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Cities> m_bannedDistrictBuildings;  // offset 0x220
    FAutoVariable<Types::Vector<GameCore::ProjectTypes, Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Cities> m_bannedProjects;  // offset 0x248
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::Manager::AIPlayerComponentEntry
namespace GameCore::Player {
struct Manager::AIPlayerComponentEntry {
public:
    // XP2 declaration 0x2b53860
    AIPlayerComponentEntry();
    // XP2 declaration 0x2b53880
    ~AIPlayerComponentEntry();
    // XP2 declaration 0x2b54c30
    AIPlayerComponentEntry(GameCore::Player::Manager::AIPlayerComponentEntry &&);
    // XP2 declaration 0x2b54e60
    AIPlayerComponentEntry(const GameCore::Player::Manager::AIPlayerComponentEntry &);
    uint m_uiID;  // offset 0x0
    String::BasicA m_szID;  // offset 0x8
    GameCore::Player::CreateAIComponentFunc m_kCreator;  // offset 0x10
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::Manager::PlayerComponentEntry
namespace GameCore::Player {
struct Manager::PlayerComponentEntry {
public:
    // XP2 declaration 0x2b537e0
    PlayerComponentEntry();
    // XP2 declaration 0x2b53800
    ~PlayerComponentEntry();
    // XP2 declaration 0x2b54770
    PlayerComponentEntry(GameCore::Player::Manager::PlayerComponentEntry &&);
    // XP2 declaration 0x2b549a0  stock constructor
    PlayerComponentEntry(const GameCore::Player::Manager::PlayerComponentEntry &);
    uint m_uiID;  // offset 0x0
    String::BasicA m_szID;  // offset 0x8
    GameCore::Player::CreateComponentFunc m_kCreator;  // offset 0x10
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::Manager
namespace GameCore::Player {
class Manager {
private:
    using PropertyMap = Data::TypedVariantKeyedContainer;
public:
    // No separate body
    const GameCore::Player::IndexList & GetPlayerToIndexList() const;
    // No separate body
    const GameCore::Player::IDList & GetPlayerToIDList() const;
    // XP2 declaration 0x2b52e00
    const char * GetCivilizationName(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2667930
    GameCore::PlayerTypes GetLocalObserver() const;
    // XP2 declaration 0x2667940
    bool ObserverCanSeePlayer(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2b52d80
    void InitializeLocalObserver(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2b52b80
    void SetAsObserver(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2b52f60
    const GameCore::Player::PropertyValue & GetProperty(GameCore::PlayerTypes ePlayer, GameCore::Player::PropertyKey kKey) const;
    // XP2 declaration 0x2b52f80
    const GameCore::Player::PropertyValue & GetProperty(GameCore::PlayerTypes ePlayer, GameCore::Player::PropertyKey kSection, GameCore::Player::PropertyKey kKey) const;
    // XP2 declaration 0x2b52fa0
    const GameCore::Player::PropertyValue & GetDefaultProperty(GameCore::Player::PropertyKey kKey) const;
    // XP2 declaration 0x2b52fc0
    const GameCore::Player::PropertyValue & GetDefaultProperty(GameCore::Player::PropertyKey kSection, GameCore::Player::PropertyKey kKey) const;
    // XP2 declaration 0x2b52ec0
    const GameCore::Player::PropertyValue * FindProperty(GameCore::PlayerTypes ePlayer, GameCore::Player::PropertyKey kSection, GameCore::Player::PropertyKey kKey) const;
    // XP2 declaration 0x2b52f20
    const GameCore::Player::PropertyValue * FindDefaultProperty(GameCore::Player::PropertyKey kSection, GameCore::Player::PropertyKey kKey) const;
    // XP2 declaration 0x2b52fe0
    GameCore::Player::Manager::PropertyMap & EditDefaultProperties();
private:
    struct PlayerComponentEntry;
    using PlayerComponentRegistry = std::__1::vector<GameCore::Player::Manager::PlayerComponentEntry, std::__1::allocator<GameCore::Player::Manager::PlayerComponentEntry> >;
    struct AIPlayerComponentEntry;
    using AIPlayerComponentRegistry = std::__1::vector<GameCore::Player::Manager::AIPlayerComponentEntry, std::__1::allocator<GameCore::Player::Manager::AIPlayerComponentEntry> >;
    using PlayerPtr = std::__1::unique_ptr<GameCore::Player::Instance, std::__1::default_delete<GameCore::Player::Instance> >;
    using PlayerInstanceVector = std::__1::vector<std::__1::unique_ptr<GameCore::Player::Instance, std::__1::default_delete<GameCore::Player::Instance> >, std::__1::allocator<std::__1::unique_ptr<GameCore::Player::Instance, std::__1::default_delete<GameCore::Player::Instance> > > >;
    using PlayerReferenceVector = std::__1::vector<GameCore::Player::Instance *, std::__1::allocator<GameCore::Player::Instance *> >;
protected:
    bool m_Initialized;  // offset 0x0
    uint m_uiPlayerCount;  // offset 0x4
    GameCore::Player::Manager::PlayerReferenceVector m_aIndexToPlayer;  // offset 0x8
    GameCore::Player::Manager::PlayerReferenceVector m_aIDToPlayer;  // offset 0x20
    GameCore::Player::Manager::PlayerInstanceVector m_aAllocatedPlayers;  // offset 0x38
    GameCore::Player::List m_aAlivePlayers;  // offset 0x50
    GameCore::Player::IDList m_aAlivePlayerIDs;  // offset 0x278
    GameCore::Player::List m_aWasEverAlivePlayers;  // offset 0x3a8
    GameCore::Player::IDList m_aWasEverAlivePlayerIDs;  // offset 0x5d0
    GameCore::Player::List m_aAliveMajorCivs;  // offset 0x700
    GameCore::Player::IDList m_aAliveMajorCivIDs;  // offset 0x928
    GameCore::Player::List m_aWasEverAliveMajorCivs;  // offset 0xa58
    GameCore::Player::IDList m_aWasEverAliveMajorCivIDs;  // offset 0xc80
    GameCore::Player::List m_aAliveMinorCivs;  // offset 0xdb0
    GameCore::Player::IDList m_aAliveMinorCivIDs;  // offset 0xfd8
    GameCore::Player::List m_aAliveFreeCityCivs;  // offset 0x1108
    GameCore::Player::IDList m_aAliveFreeCityCivIDs;  // offset 0x1330
    GameCore::Player::List m_aWasEverAliveMinorCivs;  // offset 0x1460
    GameCore::Player::List m_aAliveBarbarianCivs;  // offset 0x1688
    GameCore::Player::IDList m_aAliveBarbarianCivIDs;  // offset 0x18b0
    GameCore::Player::TeamMap m_aTeamPlayersMap;  // offset 0x19e0
    GameCore::Player::IndexList m_aIDToIndex;  // offset 0x1a08
    GameCore::Player::IDList m_aIDToID;  // offset 0x1b38
    GameCore::PlayerTypes m_eLocalPlayer;  // offset 0x1c68
    GameCore::PlayerTypes m_eLocalObserver;  // offset 0x1c6c
    GameCore::Player::Manager::PlayerComponentRegistry m_kPlayerComponentRegistry;  // offset 0x1c70
    GameCore::Player::Manager::AIPlayerComponentRegistry m_kAIPlayerComponentRegistry;  // offset 0x1c88
    Data::TypedVariantMap m_kDefaultProperties;  // offset 0x1ca0
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold: outside stock declarations
// XP2 declaration 0x2bf1370
// DWARF Rules_Player.cpp:60; GameCore::Rules::Players::Get()
GameCore::Rules::Players::Instance & GameCore::Rules::Players::Get();
#endif // XP2 scaffold: outside stock declarations
