#include "GameCore/UnitTest/Game.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Interfaces/ILogFile1.hpp"
#include "GameCore/Interfaces/ILoggingManager1.hpp"
#include "GameCore/Cache/Map/Plot/Instance.hpp"
#include "GameCore/Cache/Unit/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Player/Treasury.hpp"
#include "GameCore/Trade/Edge.hpp"
#include "GameCore/Trade/Graph.hpp"
#include "GameCore/Trade/Route.hpp"
#include "GameCore/Trade/Vertex.hpp"
#include "GameCore/Unit/Archaeology.hpp"
#include "GameCore/Unit/AttackRangeModifiers.hpp"
#include "GameCore/Unit/CombatModifiers.hpp"
#include "GameCore/Unit/Espionage.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/GreatPerson.hpp"
#include "GameCore/Unit/HealthModifiers.hpp"
#include "GameCore/Unit/HealthReligionModifiers.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/MovementModifiers.hpp"
#include "GameCore/Unit/Religion.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "GameCore/Unit/SightModifiers.hpp"
#include "GameCore/Unit/Trade.hpp"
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
