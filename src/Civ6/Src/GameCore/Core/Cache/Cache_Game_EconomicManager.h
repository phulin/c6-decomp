#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Game::Economic::EventStream { struct Entry; }
namespace GameCore::Game::Economic { class Manager; }

#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

namespace GameCore::Cache::Game::Economic {

class Manager {
    struct Values;
    using ResourceArray = eastl::vector<int, eastl::allocator>;
    using PlayerResourceArray = eastl::vector<eastl::vector<int, eastl::allocator>, eastl::allocator>;
    using PlayerIndustries = eastl::vector<GameCore::Game::Economic::PlayerIndustry, eastl::allocator>;
    using PlayerCorporations = eastl::vector<GameCore::Game::Economic::PlayerCorporation, eastl::allocator>;
    using ResourceMonopolyArray = eastl::vector<GameCore::Game::Economic::ResourceMonopolySummary, eastl::allocator>;
    struct Values {
        GameCore::Cache::Game::Economic::Manager::ResourceArray m_aMapResources;
        GameCore::Cache::Game::Economic::Manager::PlayerResourceArray m_aPlayerControlledResources;
        GameCore::Cache::Game::Economic::Manager::ResourceMonopolyArray m_aResourceMonopolies;
        GameCore::Cache::Game::Economic::Manager::PlayerIndustries m_aPlayerIndustries;
        GameCore::Cache::Game::Economic::Manager::PlayerCorporations m_aPlayerCorporations;
    };
protected:
    const GameCore::Game::Economic::Manager * m_pkParent;
    GameCore::Cache::Game::Economic::Manager::Values m_kValues;
public:
    // XP2 declaration 0x2747e30
    Manager() = default;
    // XP2 declaration 0x2747e40
    ~Manager() = default;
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
    ::String::BasicU8 GetCorporationName(GameCore::PlayerTypes ePlayer, GameCore::ResourceTypes eResource) const;
};

} // namespace GameCore::Cache::Game::Economic
