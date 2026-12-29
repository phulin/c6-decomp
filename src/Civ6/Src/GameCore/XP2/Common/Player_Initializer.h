#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::City { class Instance; }
namespace GameCore::Configuration::Game { class Instance; }
namespace GameCore::Player { class Instance; }
namespace GameCore { struct PlotCoord; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Player {

class Initializer {
public:
    // XP2 declaration 0x2b2b000
    static void InitializeStartingState(GameCore::Player::Instance * pkInstance, GameCore::Configuration::Game::Instance & kConfig);
    // XP2 declaration 0x2b2bc40
    static bool ObsoleteWonders(const GameCore::Configuration::Game::Instance & kConfig, GameCore::Player::Instance * kPlaye, GameCore::BuildingTypes eBuilding);
    // XP2 declaration 0x2b2bae0
    static void BoostCivics(const GameCore::Configuration::Game::Instance & kConfig, GameCore::Player::Instance * kPlayer);
    // XP2 declaration 0x2b2bb90
    static void BoostTechs(const GameCore::Configuration::Game::Instance & kConfig, GameCore::Player::Instance * kPlayer);
    // XP2 declaration 0x2b2bcd0
    static int GetStartingCapitalPopulation(const GameCore::Configuration::Game::Instance & kConfig);
    // XP2 declaration 0x2b2bd10
    static int GetStartingOtherPopulation(const GameCore::Configuration::Game::Instance & kConfig);
    // XP2 declaration 0x2b2bd50
    static int GetStartingCapitalHousing(const GameCore::Configuration::Game::Instance & kConfig);
    // XP2 declaration 0x2b2bd90
    static int GetStartingOtherHousing(const GameCore::Configuration::Game::Instance & kConfig);
    // XP2 declaration 0x2b2bdd0
    static int GetStartingCapitalAmenities(const GameCore::Configuration::Game::Instance & kConfig);
    // XP2 declaration 0x2b2be00
    static int GetStartingOtherAmenities(const GameCore::Configuration::Game::Instance & kConfig);
    // XP2 declaration 0x2b2be30
    static int GetNumTiles(const GameCore::Configuration::Game::Instance & kConfig);
    // XP2 declaration 0x2b2be60
    static bool GetIgnoreGoodyHutTurn(const GameCore::Configuration::Game::Instance & kConfig);
    // XP2 declaration 0x2b2be90
    static int GetGrowthRate(const GameCore::Configuration::Game::Instance & kConfig);
    // XP2 declaration 0x2b2bed0
    static int GetProductionRate(const GameCore::Configuration::Game::Instance & kConfig);
    // XP2 declaration 0x2b2bf10
    static int GetDistrictProductionRate(const GameCore::Configuration::Game::Instance & kConfig);
    // XP2 declaration 0x2b2bf50
    static bool GetStartingGovernmentNotification(const GameCore::Configuration::Game::Instance & kConfig, const GameCore::Player::Instance & kPlayer);
    // XP2 declaration 0x2b2c010
    static void StartingBuildings(const GameCore::Configuration::Game::Instance & kConfig, GameCore::Player::Instance & kPlayer, const GameCore::PlotCoord & kLocation, GameCore::City::Instance * pCity, GameCore::DistrictTypes eDistrict);
};

} // namespace GameCore::Player
