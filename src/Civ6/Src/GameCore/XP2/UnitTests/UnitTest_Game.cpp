#include "Civ6/Src/GameCore/XP2/UnitTests/UnitTest_Game.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Route.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/AttackRangeModifiers.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/CombatModifiers.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/HealthModifiers.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/HealthReligionModifiers.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/MovementModifiers.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/SightModifiers.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"
#include "au/GameCore/UnitTest/Game.cpp.h"

namespace GameCore::UnitTest {

// Keep the fixture even when its individual XP2 test cases aren't linked.
 static GameCore::Game::Instance* ms_pkGameInstance;

// Linux XP2 RVA 0x2dcaa80
void Game::TestSetup(GameCore::Game::Instance* instance) {
    ms_pkGameInstance = instance;
}

// Linux XP2 RVA 0x2dcb050
void Game::TestCleanUp() {
    ms_pkGameInstance = nullptr;
}

// Linux XP2 RVA 0x2dcb060
void Game::TestClassSizes() {
    auto* log = Context::Globals::GetLogging()->GetLogFile(0x2a318542u);
    if (!log) return;
    log->MessageP("Common Class Sizes:");
    log->MessageV("%s, size = %d", "Unit::Instance", static_cast<int>(sizeof(Unit::Instance)));
    log->MessageV("%s, size = %d", "Unit::GreatPerson", static_cast<int>(sizeof(Unit::GreatPerson)));
    log->MessageV("%s, size = %d", "Unit::Archaeology", static_cast<int>(sizeof(Unit::Archaeology)));
    log->MessageV("%s, size = %d", "Unit::Espionage", static_cast<int>(sizeof(Unit::Espionage)));
    log->MessageV("%s, size = %d", "Unit::Experience", static_cast<int>(sizeof(Unit::Experience)));
    log->MessageV("%s, size = %d", "Unit::Trade", static_cast<int>(sizeof(Unit::Trade)));
    log->MessageV("%s, size = %d", "Unit::Religion", static_cast<int>(sizeof(Unit::Religion)));
    log->MessageV("%s, size = %d", "Unit::RockBand", static_cast<int>(sizeof(Unit::RockBand)));
    log->MessageV("%s, size = %d", "Unit::HealthModifiers", static_cast<int>(sizeof(Unit::HealthModifiers)));
    log->MessageV("%s, size = %d", "Unit::HealthReligionModifiers", static_cast<int>(sizeof(Unit::HealthReligionModifiers)));
    log->MessageV("%s, size = %d", "Unit::CombatModifiers", static_cast<int>(sizeof(Unit::CombatModifiers)));
    log->MessageV("%s, size = %d", "Unit::MovementModifiers", static_cast<int>(sizeof(Unit::MovementModifiers)));
    log->MessageV("%s, size = %d", "Unit::SightModifiers", static_cast<int>(sizeof(Unit::SightModifiers)));
    log->MessageV("%s, size = %d", "Unit::AttackRangeModifiers", static_cast<int>(sizeof(Unit::AttackRangeModifiers)));
    log->MessageV("%s, size = %d", "Cache::Unit::Instance", static_cast<int>(sizeof(Cache::Unit::Instance)));
    log->MessageV("%s, size = %d", "Player::Instance", static_cast<int>(sizeof(Player::Instance)));
    log->MessageV("%s, size = %d", "Map::Plot::Instance", static_cast<int>(sizeof(Map::Plot::Instance)));
    log->MessageV("%s, size = %d", "Cache::Map::Plot::Instance", static_cast<int>(sizeof(Cache::Map::Plot::Instance)));
    log->MessageV("%s, size = %d", "Player::Trade", static_cast<int>(sizeof(Player::Trade)));
    log->MessageV("%s, size = %d", "Player::Techs", static_cast<int>(sizeof(Player::Techs)));
    log->MessageV("%s, size = %d", "Player::Stats", static_cast<int>(sizeof(Player::Stats)));
    log->MessageV("%s, size = %d", "Player::Treasury", static_cast<int>(sizeof(Player::Treasury)));
    log->MessageV("%s, size = %d", "Trade::Vertex", static_cast<int>(sizeof(Trade::Vertex)));
    log->MessageV("%s, size = %d", "Trade::Edge", static_cast<int>(sizeof(Trade::Edge)));
    log->MessageV("%s, size = %d", "Trade::Route", static_cast<int>(sizeof(Trade::Route)));
    log->MessageV("%s, size = %d", "Trade::Graph", static_cast<int>(sizeof(Trade::Graph)));
}

} // namespace GameCore::UnitTest
