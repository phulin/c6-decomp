#include "GameCore/Lua/StaticInstance.hpp"
#include "GameCore/Lua/IAutoplayManager.hpp"
#include "GameCore/Lua/ICities.hpp"
#include "GameCore/Lua/ICombatManager.hpp"
#include "GameCore/Lua/IDealManager.hpp"
#include "GameCore/Lua/IGameCapabilities.hpp"
#include "GameCore/Lua/IGameClimate.hpp"
#include "GameCore/Lua/IGameConfiguration.hpp"
#include "GameCore/Lua/IGameRandomEvents.hpp"
#include "GameCore/Lua/IGameSummary.hpp"
#include "GameCore/Lua/IHallofFame.hpp"
#include "GameCore/Lua/IMap.hpp"
#include "GameCore/Lua/IMapAreaBuilder.hpp"
#include "GameCore/Lua/IMapAreas.hpp"
#include "GameCore/Lua/IMapConfiguration.hpp"
#include "GameCore/Lua/IMapFeatureManager.hpp"
#include "GameCore/Lua/IMapImprovementBuilder.hpp"
#include "GameCore/Lua/IMapResourceBuilder.hpp"
#include "GameCore/Lua/IMapRiverManager.hpp"
#include "GameCore/Lua/IMapRouteBuilder.hpp"
#include "GameCore/Lua/IMapRoutes.hpp"
#include "GameCore/Lua/IMapStartPositioner.hpp"
#include "GameCore/Lua/IMapTerrainBuilder.hpp"
#include "GameCore/Lua/IMapTerrainManager.hpp"
#include "GameCore/Lua/IMapTerritories.hpp"
#include "GameCore/Lua/INotificationManager.hpp"
#include "GameCore/Lua/IPlayerVisibilityManager.hpp"
#include "GameCore/Lua/ITunerManager.hpp"
#include "GameCore/Lua/IUnitManager.hpp"
#include "GameCore/Lua/IUnits.hpp"
#include "GameCore/Lua/IWorldBuilderManager.hpp"
#include "GameCore/Lua/IWorldBuilderManager_Inactive.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ca0770
template<> void StaticInstance<GameCore::Lua::IAutoplayManager, GameCore::Game::Autoplay::Manager>::RegisterMethod(lua_State* L, lua_CFunction func, const char* funcName) {
    detail::setMethod(L, -2, funcName, func);
}

// Linux XP2 RVA 0x2ce8f30
template<> void StaticInstance<GameCore::Lua::IAutoplayManager, GameCore::Game::Autoplay::Manager>::Register(lua_State* L) {
    GameCore::Lua::detail::registerProtected(L, pRegister);
}

// Linux XP2 RVA 0x2ca1030
template<> void StaticInstance<GameCore::Lua::ICities, GameCore::Map::CityContainer>::RegisterMethod(lua_State* L, lua_CFunction func, const char* funcName) {
    detail::setMethod(L, -2, funcName, func);
}

// Linux XP2 RVA 0x2ce8e90
template<> void StaticInstance<GameCore::Lua::ICities, GameCore::Map::CityContainer>::Register(lua_State* L) {
    GameCore::Lua::detail::registerProtected(L, pRegister);
}

// Linux XP2 RVA 0x2ca8160
template<> void StaticInstance<GameCore::Lua::ICombatManager, GameCore::Combat::Manager>::RegisterMethod(lua_State* L, lua_CFunction func, const char* funcName) {
    detail::setMethod(L, -2, funcName, func);
}

// Linux XP2 RVA 0x2ce8f00
template<> void StaticInstance<GameCore::Lua::ICombatManager, GameCore::Combat::Manager>::Register(lua_State* L) {
    GameCore::Lua::detail::registerProtected(L, pRegister);
}

// Linux XP2 RVA 0x2cab780
template<> void StaticInstance<GameCore::Lua::IDealManager, GameCore::Diplomacy::Deal::Manager>::RegisterMethod(lua_State* L, lua_CFunction func, const char* funcName) {
    detail::setMethod(L, -2, funcName, func);
}

// Linux XP2 RVA 0x2ce8f20
template<> void StaticInstance<GameCore::Lua::IDealManager, GameCore::Diplomacy::Deal::Manager>::Register(lua_State* L) {
    GameCore::Lua::detail::registerProtected(L, pRegister);
}

// Linux XP2 RVA 0x2ce8f50
template<> void StaticInstance<GameCore::Lua::IGameCapabilities, GameCore::Game::Capabilities::Manager>::Register(lua_State* L) {
    GameCore::Lua::detail::registerProtected(L, pRegister);
}

// Linux XP2 RVA 0x2d3e8a0
template<> void StaticInstance<GameCore::Lua::IGameCapabilities, GameCore::Game::Capabilities::Manager>::RegisterMethod(lua_State* L, lua_CFunction func, const char* funcName) {
    detail::setMethod(L, -2, funcName, func);
}

// Linux XP2 RVA 0x2cb72f0
template<> void StaticInstance<GameCore::Lua::IGameClimate, GameCore::Game::Climate::Manager>::RegisterMethod(lua_State* L, lua_CFunction func, const char* funcName) {
    detail::setMethod(L, -2, funcName, func);
}

// Linux XP2 RVA 0x2ce8fb0
template<> void StaticInstance<GameCore::Lua::IGameClimate, GameCore::Game::Climate::Manager>::Register(lua_State* L) {
    GameCore::Lua::detail::registerProtected(L, pRegister);
}

// Linux XP2 RVA 0x2cb7890
template<> void StaticInstance<GameCore::Lua::IGameConfiguration, GameCore::Configuration::Game::Instance>::RegisterMethod(lua_State* L, lua_CFunction func, const char* funcName) {
    detail::setMethod(L, -2, funcName, func);
}

// Linux XP2 RVA 0x2ce8ed0
template<> void StaticInstance<GameCore::Lua::IGameConfiguration, GameCore::Configuration::Game::Instance>::Register(lua_State* L) {
    GameCore::Lua::detail::registerProtected(L, pRegister);
}

// Linux XP2 RVA 0x2cbeb00
template<> void StaticInstance<GameCore::Lua::IGameRandomEvents, GameCore::Game::RandomEvents>::RegisterMethod(lua_State* L, lua_CFunction func, const char* funcName) {
    detail::setMethod(L, -2, funcName, func);
}

// Linux XP2 RVA 0x2ce8f60
template<> void StaticInstance<GameCore::Lua::IGameRandomEvents, GameCore::Game::RandomEvents>::Register(lua_State* L) {
    GameCore::Lua::detail::registerProtected(L, pRegister);
}

// Linux XP2 RVA 0x2cc02a0
template<> void StaticInstance<GameCore::Lua::IGameSummary, GameCore::GameSummary::Instance>::RegisterMethod(lua_State* L, lua_CFunction func, const char* funcName) {
    detail::setMethod(L, -2, funcName, func);
}

// Linux XP2 RVA 0x2ce8ea0
template<> void StaticInstance<GameCore::Lua::IGameSummary, GameCore::GameSummary::Instance>::Register(lua_State* L) {
    GameCore::Lua::detail::registerProtected(L, pRegister);
}

// Linux XP2 RVA 0x2cc31e0
template<> void StaticInstance<GameCore::Lua::IHallofFame, GameCore::GameSummary::Instance>::RegisterMethod(lua_State* L, lua_CFunction func, const char* funcName) {
    detail::setMethod(L, -2, funcName, func);
}

// Linux XP2 RVA 0x2ce8eb0
template<> void StaticInstance<GameCore::Lua::IHallofFame, GameCore::GameSummary::Instance>::Register(lua_State* L) {
    GameCore::Lua::detail::registerProtected(L, pRegister);
}

// Linux XP2 RVA 0x2cc4ab0
template<> void StaticInstance<GameCore::Lua::IMap, GameCore::Map::Instance>::RegisterMethod(lua_State* L, lua_CFunction func, const char* funcName) {
    detail::setMethod(L, -2, funcName, func);
}

// Linux XP2 RVA 0x2ce8e00
template<> void StaticInstance<GameCore::Lua::IMap, GameCore::Map::Instance>::Register(lua_State* L) {
    GameCore::Lua::detail::registerProtected(L, pRegister);
}

// Linux XP2 RVA 0x2cc55c0
template<> void StaticInstance<GameCore::Lua::IMapAreaBuilder, GameCore::Map::Area::Builder>::RegisterMethod(lua_State* L, lua_CFunction func, const char* funcName) {
    detail::setMethod(L, -2, funcName, func);
}

// Linux XP2 RVA 0x2ce8e60
template<> void StaticInstance<GameCore::Lua::IMapAreaBuilder, GameCore::Map::Area::Builder>::Register(lua_State* L) {
    GameCore::Lua::detail::registerProtected(L, pRegister);
}

// Linux XP2 RVA 0x2cc5890
template<> void StaticInstance<GameCore::Lua::IMapAreas, GameCore::Map::Area::Container>::RegisterMethod(lua_State* L, lua_CFunction func, const char* funcName) {
    detail::setMethod(L, -2, funcName, func);
}

// Linux XP2 RVA 0x2ce8e10
template<> void StaticInstance<GameCore::Lua::IMapAreas, GameCore::Map::Area::Container>::Register(lua_State* L) {
    GameCore::Lua::detail::registerProtected(L, pRegister);
}

// Linux XP2 RVA 0x2cc5c40
template<> void StaticInstance<GameCore::Lua::IMapConfiguration, GameCore::Configuration::Map::Instance>::RegisterMethod(lua_State* L, lua_CFunction func, const char* funcName) {
    detail::setMethod(L, -2, funcName, func);
}

// Linux XP2 RVA 0x2ce8ee0
template<> void StaticInstance<GameCore::Lua::IMapConfiguration, GameCore::Configuration::Map::Instance>::Register(lua_State* L) {
    GameCore::Lua::detail::registerProtected(L, pRegister);
}

// Linux XP2 RVA 0x2cc69c0
template<> void StaticInstance<GameCore::Lua::IMapFeatureManager, GameCore::Map::Feature::Manager>::RegisterMethod(lua_State* L, lua_CFunction func, const char* funcName) {
    detail::setMethod(L, -2, funcName, func);
}

// Linux XP2 RVA 0x2ce8f90
template<> void StaticInstance<GameCore::Lua::IMapFeatureManager, GameCore::Map::Feature::Manager>::Register(lua_State* L) {
    GameCore::Lua::detail::registerProtected(L, pRegister);
}

// Linux XP2 RVA 0x2cc6bb0
template<> void StaticInstance<GameCore::Lua::IMapImprovementBuilder, GameCore::Map::Improvement::Builder>::RegisterMethod(lua_State* L, lua_CFunction func, const char* funcName) {
    detail::setMethod(L, -2, funcName, func);
}

// Linux XP2 RVA 0x2ce8e20
template<> void StaticInstance<GameCore::Lua::IMapImprovementBuilder, GameCore::Map::Improvement::Builder>::Register(lua_State* L) {
    GameCore::Lua::detail::registerProtected(L, pRegister);
}

// Linux XP2 RVA 0x2ccae70
template<> void StaticInstance<GameCore::Lua::IMapResourceBuilder, GameCore::Map::Resource::Builder>::RegisterMethod(lua_State* L, lua_CFunction func, const char* funcName) {
    detail::setMethod(L, -2, funcName, func);
}

// Linux XP2 RVA 0x2ce8e30
template<> void StaticInstance<GameCore::Lua::IMapResourceBuilder, GameCore::Map::Resource::Builder>::Register(lua_State* L) {
    GameCore::Lua::detail::registerProtected(L, pRegister);
}

// Linux XP2 RVA 0x2ccc3a0
template<> void StaticInstance<GameCore::Lua::IMapRiverManager, GameCore::Map::River::Manager>::RegisterMethod(lua_State* L, lua_CFunction func, const char* funcName) {
    detail::setMethod(L, -2, funcName, func);
}

// Linux XP2 RVA 0x2ce8f80
template<> void StaticInstance<GameCore::Lua::IMapRiverManager, GameCore::Map::River::Manager>::Register(lua_State* L) {
    GameCore::Lua::detail::registerProtected(L, pRegister);
}

// Linux XP2 RVA 0x2ccc690
template<> void StaticInstance<GameCore::Lua::IMapRouteBuilder, GameCore::Map::Route::Builder>::RegisterMethod(lua_State* L, lua_CFunction func, const char* funcName) {
    detail::setMethod(L, -2, funcName, func);
}

// Linux XP2 RVA 0x2ce8e40
template<> void StaticInstance<GameCore::Lua::IMapRouteBuilder, GameCore::Map::Route::Builder>::Register(lua_State* L) {
    GameCore::Lua::detail::registerProtected(L, pRegister);
}

// Linux XP2 RVA 0x2ccc7a0
template<> void StaticInstance<GameCore::Lua::IMapRoutes, GameCore::Map::Route::Manager>::RegisterMethod(lua_State* L, lua_CFunction func, const char* funcName) {
    detail::setMethod(L, -2, funcName, func);
}

// Linux XP2 RVA 0x2ce8fd0
template<> void StaticInstance<GameCore::Lua::IMapRoutes, GameCore::Map::Route::Manager>::Register(lua_State* L) {
    GameCore::Lua::detail::registerProtected(L, pRegister);
}

// Linux XP2 RVA 0x2ccd650
template<> void StaticInstance<GameCore::Lua::IMapStartPositioner, GameCore::Map::StartPositioner>::RegisterMethod(lua_State* L, lua_CFunction func, const char* funcName) {
    detail::setMethod(L, -2, funcName, func);
}

// Linux XP2 RVA 0x2ce8e70
template<> void StaticInstance<GameCore::Lua::IMapStartPositioner, GameCore::Map::StartPositioner>::Register(lua_State* L) {
    GameCore::Lua::detail::registerProtected(L, pRegister);
}

// Linux XP2 RVA 0x2cce610
template<> void StaticInstance<GameCore::Lua::IMapTerrainBuilder, GameCore::Map::Terrain::Builder>::RegisterMethod(lua_State* L, lua_CFunction func, const char* funcName) {
    detail::setMethod(L, -2, funcName, func);
}

// Linux XP2 RVA 0x2ce8e50
template<> void StaticInstance<GameCore::Lua::IMapTerrainBuilder, GameCore::Map::Terrain::Builder>::Register(lua_State* L) {
    GameCore::Lua::detail::registerProtected(L, pRegister);
}

// Linux XP2 RVA 0x2ccea40
template<> void StaticInstance<GameCore::Lua::IMapTerrainManager, GameCore::Map::Terrain::Manager>::RegisterMethod(lua_State* L, lua_CFunction func, const char* funcName) {
    detail::setMethod(L, -2, funcName, func);
}

// Linux XP2 RVA 0x2ce8f70
template<> void StaticInstance<GameCore::Lua::IMapTerrainManager, GameCore::Map::Terrain::Manager>::Register(lua_State* L) {
    GameCore::Lua::detail::registerProtected(L, pRegister);
}

// Linux XP2 RVA 0x2ccecd0
template<> void StaticInstance<GameCore::Lua::IMapTerritories, GameCore::Map::Territory::Container>::RegisterMethod(lua_State* L, lua_CFunction func, const char* funcName) {
    detail::setMethod(L, -2, funcName, func);
}

// Linux XP2 RVA 0x2ce8fc0
template<> void StaticInstance<GameCore::Lua::IMapTerritories, GameCore::Map::Territory::Container>::Register(lua_State* L) {
    GameCore::Lua::detail::registerProtected(L, pRegister);
}

// Linux XP2 RVA 0x2cd1080
template<> void StaticInstance<GameCore::Lua::INotificationManager, GameCore::Reporting::Notification::Manager>::RegisterMethod(lua_State* L, lua_CFunction func, const char* funcName) {
    detail::setMethod(L, -2, funcName, func);
}

// Linux XP2 RVA 0x2ce8f10
template<> void StaticInstance<GameCore::Lua::INotificationManager, GameCore::Reporting::Notification::Manager>::Register(lua_State* L) {
    GameCore::Lua::detail::registerProtected(L, pRegister);
}

// Linux XP2 RVA 0x2cdf330
template<> void StaticInstance<GameCore::Lua::IPlayerVisibilityManager, GameCore::Map::Player::Visibility::Manager>::RegisterMethod(lua_State* L, lua_CFunction func, const char* funcName) {
    detail::setMethod(L, -2, funcName, func);
}

// Linux XP2 RVA 0x2ce8ec0
template<> void StaticInstance<GameCore::Lua::IPlayerVisibilityManager, GameCore::Map::Player::Visibility::Manager>::Register(lua_State* L) {
    GameCore::Lua::detail::registerProtected(L, pRegister);
}

// Linux XP2 RVA 0x2ce8fa0
template<> void StaticInstance<GameCore::Lua::ITunerManager, GameCore::Tuner::Manager>::Register(lua_State* L) {
    GameCore::Lua::detail::registerProtected(L, pRegister);
}

// Linux XP2 RVA 0x2d3ec90
template<> void StaticInstance<GameCore::Lua::ITunerManager, GameCore::Tuner::Manager>::RegisterMethod(lua_State* L, lua_CFunction func, const char* funcName) {
    detail::setMethod(L, -2, funcName, func);
}

// Linux XP2 RVA 0x2ce5970
template<> void StaticInstance<GameCore::Lua::IUnitManager, GameCore::Unit::Manager>::RegisterMethod(lua_State* L, lua_CFunction func, const char* funcName) {
    detail::setMethod(L, -2, funcName, func);
}

// Linux XP2 RVA 0x2ce8ef0
template<> void StaticInstance<GameCore::Lua::IUnitManager, GameCore::Unit::Manager>::Register(lua_State* L) {
    GameCore::Lua::detail::registerProtected(L, pRegister);
}

// Linux XP2 RVA 0x2ce74b0
template<> void StaticInstance<GameCore::Lua::IUnits, GameCore::Map::UnitContainer>::RegisterMethod(lua_State* L, lua_CFunction func, const char* funcName) {
    detail::setMethod(L, -2, funcName, func);
}

// Linux XP2 RVA 0x2ce8e80
template<> void StaticInstance<GameCore::Lua::IUnits, GameCore::Map::UnitContainer>::Register(lua_State* L) {
    GameCore::Lua::detail::registerProtected(L, pRegister);
}

// Linux XP2 RVA 0x2ce8f40
template<> void StaticInstance<GameCore::Lua::IWorldBuilderManager, GameCore::WorldBuilder::Manager>::Register(lua_State* L) {
    GameCore::Lua::detail::registerProtected(L, pRegister);
}

// Linux XP2 RVA 0x2d411f0
template<> void StaticInstance<GameCore::Lua::IWorldBuilderManager, GameCore::WorldBuilder::Manager>::RegisterMethod(lua_State* L, lua_CFunction func, const char* funcName) {
    detail::setMethod(L, -2, funcName, func);
}

// Linux XP2 RVA 0x2ce8fe0
template<> void StaticInstance<GameCore::Lua::IWorldBuilderManager_Inactive, GameCore::WorldBuilder::Manager>::Register(lua_State* L) {
    GameCore::Lua::detail::registerProtected(L, pRegister);
}

// Linux XP2 RVA 0x2d420c0
template<> void StaticInstance<GameCore::Lua::IWorldBuilderManager_Inactive, GameCore::WorldBuilder::Manager>::RegisterMethod(lua_State* L, lua_CFunction func, const char* funcName) {
    detail::setMethod(L, -2, funcName, func);
}

} // namespace GameCore::Lua
