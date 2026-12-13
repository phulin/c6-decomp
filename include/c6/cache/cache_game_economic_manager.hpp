#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::Game::Economic::Manager
namespace GameCore::Cache::Game::Economic {
class Manager {
private:
    using ResourceArray = eastl::vector<int, eastl::allocator>;
    using PlayerResourceArray = eastl::vector<eastl::vector<int, eastl::allocator>, eastl::allocator>;
    using PlayerIndustries = eastl::vector<GameCore::Game::Economic::PlayerIndustry, eastl::allocator>;
    using PlayerCorporations = eastl::vector<GameCore::Game::Economic::PlayerCorporation, eastl::allocator>;
    using ResourceMonopolyArray = eastl::vector<GameCore::Game::Economic::ResourceMonopolySummary, eastl::allocator>;
    struct Values;
public:
    // XP2 declaration 0x2747e30
    Manager();
    // XP2 declaration 0x2747e40
    ~Manager();
    // XP2 declaration 0x2747e50
    void Initialize(const GameCore::Game::Economic::Manager * pkParent, bool bInitailizeChildObjects);
    // XP2 declaration 0x2747e70
    void Uninitialize();
    // XP2 declaration 0x2747e60
    void Update(const GameCore::Game::Economic::Manager * pkEconomicManager, bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x2747f20
    void Update(const GameCore::Cache::Game::Economic::EventStream::Entry & kEventEntry);
    // XP2 declaration 0x2747e80
    static void Fill(const GameCore::Game::Economic::Manager * pkEconomicManager, GameCore::Cache::Game::Economic::Manager::Values & kValues);
    // XP2 declaration 0x2747f30
    bool GetMapResourceList(GameCore::Cache::Game::Economic::Manager::ResourceArray & pResourceList) const;
    // XP2 declaration 0x2747f90
    bool GetResourceMonopolyList(GameCore::Cache::Game::Economic::Manager::ResourceMonopolyArray & pMonopolyList) const;
    // XP2 declaration 0x2747ff0
    int GetNumControlledResources(GameCore::PlayerTypes ePlayer, GameCore::ResourceTypes eResource) const;
    // XP2 declaration 0x2748010
    void GetPlayerIndustries(GameCore::PlayerTypes ePlayer, GameCore::Cache::Game::Economic::Manager::ResourceArray & pResourceList) const;
    // XP2 declaration 0x2748090
    void GetPlayerCorporations(GameCore::PlayerTypes ePlayer, GameCore::Cache::Game::Economic::Manager::ResourceArray & pResourceList) const;
    // XP2 declaration 0x2748150
    GameCore::PlayerTypes GetResourceMonopolyPlayer(GameCore::ResourceTypes eResource) const;
    // XP2 declaration 0x2748160
    bool IsResourceMonopoly(GameCore::ResourceTypes eResource) const;
    // XP2 declaration 0x2748180
    bool HasIndustry(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x27481d0
    bool HasCorporation(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2748250
    bool HasIndustryOf(GameCore::PlayerTypes ePlayer, GameCore::ResourceTypes eResource) const;
    // XP2 declaration 0x27482b0
    bool HasCorporationOf(GameCore::PlayerTypes ePlayer, GameCore::ResourceTypes eResource) const;
    // XP2 declaration 0x2748340
    bool CanHaveIndustry(GameCore::PlayerTypes ePlayer, GameCore::ResourceTypes eResource) const;
    // XP2 declaration 0x2748390
    bool CanHaveCorporation(GameCore::PlayerTypes ePlayer, GameCore::ResourceTypes eResource) const;
    // XP2 declaration 0x27483e0
    String::BasicU8 GetCorporationName(GameCore::PlayerTypes ePlayer, GameCore::ResourceTypes eResource) const;
protected:
    const GameCore::Game::Economic::Manager * m_pkParent;  // offset 0x0
    GameCore::Cache::Game::Economic::Manager::Values m_kValues;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::Game::Economic::Manager::Values
namespace GameCore::Cache::Game::Economic {
struct Manager::Values {
public:
    // XP2 declaration 0x27484b0
    Values();
    // XP2 declaration 0x2748540
    ~Values();
    GameCore::Cache::Game::Economic::Manager::ResourceArray m_aMapResources;  // offset 0x0
    GameCore::Cache::Game::Economic::Manager::PlayerResourceArray m_aPlayerControlledResources;  // offset 0x20
    GameCore::Cache::Game::Economic::Manager::ResourceMonopolyArray m_aResourceMonopolies;  // offset 0x40
    GameCore::Cache::Game::Economic::Manager::PlayerIndustries m_aPlayerIndustries;  // offset 0x60
    GameCore::Cache::Game::Economic::Manager::PlayerCorporations m_aPlayerCorporations;  // offset 0x80
};
}
#endif // XP2 scaffold
