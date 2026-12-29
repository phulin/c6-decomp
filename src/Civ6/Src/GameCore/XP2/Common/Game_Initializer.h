#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Game {

class InitialItemsOverrides {
public:
    eastl::vector<bool, eastl::allocator> GrantInitialFreeTechsPerPlayer;
    eastl::vector<bool, eastl::allocator> GrantInitialGoldPerPlayer;
    eastl::vector<bool, eastl::allocator> GrantInitialCulturePerPlayer;
    eastl::vector<bool, eastl::allocator> ClearResearchQueuePerPlayer;
    eastl::vector<bool, eastl::allocator> GrantInitialUnitsPerPlayer;
    InitialItemsOverrides();
};

} // namespace GameCore::Game

namespace GameCore::Configuration::Game { class Instance; }
namespace GameCore::Configuration::Player { class Instance; }
namespace GameCore::Game { class Instance; }
namespace GameCore::Interfaces { class IErrorResults1; }
namespace Path { class FixedBuffer; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Game {

class Initializer {
public:
    // XP2 declaration 0x29f6380
    static bool InitializeNewGame(GameCore::Game::Instance * pkInstance, GameCore::Configuration::Game::Instance & kConfig, GameCore::Interfaces::IErrorResults1 * pkResults);
    // XP2 declaration 0x29f6df0
    static bool IsGenerating();
    // XP2 declaration 0x29f5750
    static void InitializeGameInstance(GameCore::Game::Instance * pkInstance, GameCore::Configuration::Game::Instance & kConfig);
    // XP2 declaration 0x29f6bb0
    static void InitializePlayers(GameCore::Game::Instance * pkInstance, GameCore::Configuration::Game::Instance & kConfig);
    // XP2 declaration 0x29f6f20
    static void InitializePlayer(const GameCore::Configuration::Game::Instance & kConfig, const GameCore::Configuration::Player::Instance & kPlayerConfig);
    // XP2 declaration 0x29f6d10
    static void InitializePlayerHistoricalAgendas();
    // XP2 declaration 0x29f6d70
    static void InitializePlayerRandomAgendas(const GameCore::Configuration::Game::Instance & kConfig);
    // XP2 declaration 0x29f70f0
    static void InitializePlayerRandomAgendasForEra(GameCore::EraTypes era);
    // XP2 declaration 0x29f7180
    static void InitializePlayerRandomAgendas(int numNewAgendas, const GameCore::Definition::AgendaTagReferenceCollection & tags, GameCore::DiplomaticVisibilityTypes visibility, GameCore::PlayerTypes player);
    // XP2 declaration 0x29f5830
    static void InitializeAISystems(GameCore::Game::Instance * pkInstance);
    // XP2 declaration 0x29f5a20
    static void InitializeVictoryConditions(GameCore::Game::Instance * pkInstance);
    // XP2 declaration 0x29f5aa0
    static bool InitializePlayersFromStartPositions(GameCore::Game::Instance * pkInstance, GameCore::Configuration::Game::Instance & kConfig, bool bCallScript);
    // XP2 declaration 0x29f60c0
    static void InitializeTeams(GameCore::Game::Instance * pkInstance);
    // XP2 declaration 0x29f8300
    static bool ResolveScriptedValues(GameCore::Configuration::Game::Instance & kConfig);
    // XP2 declaration 0x29f8600
    static bool ResolveRandomValues(GameCore::Configuration::Game::Instance & kConfig);
    // XP2 declaration 0x29f8760
    static bool ResolveDependentValues(GameCore::Configuration::Game::Instance & kConfig);
    // XP2 declaration 0x29f5680
    static int GetStartTurn(const GameCore::Configuration::Game::Instance & kConfig);
    // XP2 declaration 0x29f55d0
    static int GetStartYear(const GameCore::Configuration::Game::Instance & kConfig);
    // XP2 declaration 0x29f8df0
    static bool ResolveRandomLeader(GameCore::PlayerTypes ePlayer, GameCore::Configuration::Game::Instance & kConfig);
    // XP2 declaration 0x29f5480
    static bool OpenWorldBuilderMap(const GameCore::Configuration::Game::Instance & kConfig);
    // XP2 declaration 0x29f55c0
    static void CloseWorldBuilderMap();
    // XP2 declaration 0x29f5390
    static bool ResolveScriptPath(const GameCore::Configuration::Game::Instance & kConfig, Path::FixedBuffer & szScriptName);
protected:
    // XP2 declaration 0x29f56d0
    static void ValidateConfiguration(GameCore::Configuration::Game::Instance & kConfig);
    // XP2 declaration 0x29f8640
    static bool ResolveRandomLeaders(GameCore::Configuration::Game::Instance & kConfig);
    // XP2 declaration 0x29f62d0
    static void PlaceOnSameTeam(GameCore::PlayerTypes ePlayer1, GameCore::PlayerTypes ePlayer2);
};

} // namespace GameCore::Game
