#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Game/Economic/Manager.hpp"
#include <EASTL/vector.h>

namespace GameCore::Cache::Game::Economic {

class Manager {
public:
    using PlayerCorporations = eastl::vector<GameCore::Game::Economic::PlayerCorporation>;
    using PlayerIndustries = eastl::vector<GameCore::Game::Economic::PlayerIndustry>;
    using ResourceArray = eastl::vector<int>;
    using ResourceMonopolyArray = eastl::vector<GameCore::Game::Economic::ResourceMonopolySummary>;
    using PlayerResourceArray = eastl::vector<ResourceArray>;

    class Values {
    public:
        // XP2 declaration 0x27484b0
        Values();
        // XP2 declaration 0x2748540
        ~Values();
    private:
        ResourceArray m_aMapResources;  // 0x0
        PlayerResourceArray m_aPlayerControlledResources;  // 0x20
        ResourceMonopolyArray m_aResourceMonopolies;  // 0x40
        PlayerIndustries m_aPlayerIndustries;  // 0x60
        PlayerCorporations m_aPlayerCorporations;  // 0x80
    };

    // XP2 declaration 0x2747e30
    Manager();
    // XP2 declaration 0x2747e40
    ~Manager();
    // XP2 declaration 0x2747e50
    void Initialize(const GameCore::Game::Economic::Manager * pkParent, bool bInitailizeChildObjects);
    // XP2 declaration 0x2747e60
    void Update(const GameCore::Game::Economic::Manager * pkEconomicManager, bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x2747e70
    void Uninitialize();
    // XP2 declaration 0x2747e80
    // DWARF: static void Fill(const GameCore::Game::Economic::Manager * pkEconomicManager, GameCore::Cache::Game::Economic::Manager::Values & kValues);
    static void Fill(const GameCore::Game::Economic::Manager * pkEconomicManager, Values & kValues);
    // XP2 declaration 0x2747f20
    void Update(const GameCore::Cache::Game::Economic::EventStream::Entry & kEventEntry);
    // XP2 declaration 0x2747f30
    // DWARF: bool GetMapResourceList(GameCore::Cache::Game::Economic::Manager::ResourceArray & pResourceList) const;
    bool GetMapResourceList(ResourceArray & pResourceList) const;
    // XP2 declaration 0x2747f90
    // DWARF: bool GetResourceMonopolyList(GameCore::Cache::Game::Economic::Manager::ResourceMonopolyArray & pMonopolyList) const;
    bool GetResourceMonopolyList(ResourceMonopolyArray & pMonopolyList) const;
    // XP2 declaration 0x2747ff0
    int GetNumControlledResources(GameCore::PlayerTypes ePlayer, GameCore::ResourceTypes eResource) const;
    // XP2 declaration 0x2748010
    // DWARF: void GetPlayerIndustries(GameCore::PlayerTypes ePlayer, GameCore::Cache::Game::Economic::Manager::ResourceArray & pResourceList) const;
    void GetPlayerIndustries(GameCore::PlayerTypes ePlayer, ResourceArray & pResourceList) const;
    // XP2 declaration 0x2748090
    // DWARF: void GetPlayerCorporations(GameCore::PlayerTypes ePlayer, GameCore::Cache::Game::Economic::Manager::ResourceArray & pResourceList) const;
    void GetPlayerCorporations(GameCore::PlayerTypes ePlayer, ResourceArray & pResourceList) const;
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
private:
    const GameCore::Game::Economic::Manager * m_pkParent;  // 0x0
    Values m_kValues;  // 0x8
};

} // namespace GameCore::Cache::Game::Economic
