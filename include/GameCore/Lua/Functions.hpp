#pragma once

#include <vector>

#include "XP2/Types.hpp"
#include "GameCore/Lua/ScopedInstance.hpp"

namespace GameCore::Game::Climate { struct Manager; }

namespace GameCore::Lua {

int GetFractalFlags(lua_State * L, int idx);
bool HasFlag(lua_State * L, int idx, const char * flag);
namespace climate {
const GameCore::Game::Climate::Manager& GetSharedData(lua_State* L);
}
void PushStorm(lua_State* L, const GameCore::Game::Climate::Storm* site);
void PushDrought(lua_State* L, const GameCore::Game::Climate::Drought* site);
void PushOneOff(lua_State* L, const GameCore::Game::Climate::OneOff* site);
// XP2 declaration 0x2cbe6c0
int PushEvent(lua_State * L, GameCore::Game::HistoricalEvent * pkEvent);
// XP2 declaration 0x2cc6970
const GameCore::Map::Feature::IManager & GetSharedInterface(lua_State * L);
namespace river {
// XP2 declaration 0x2ccb9c0
const GameCore::Map::River::IRiverDataModel & GetSharedData(lua_State * L);
}
// XP2 declaration 0x2ccba00
int GetCurrentGameTurn(lua_State * L);
// XP2 declaration 0x2ccbd40
int PushRiverInfo(lua_State * L, unsigned int nWantRiver);
namespace coastal_lowland {
const GameCore::Map::Terrain::CoastalLowlandDataModel& GetSharedData(lua_State* L);
}
const GameCore::Map::Player::Visibility::Instance * GetVisibilityInstance(lua_State* L, GameCore::PlayerTypes ePlayer);
bool GetOriginAndDestination(lua_State * L, int iFromIndex, GameCore::Player::CityID & kOrigin, GameCore::Player::CityID & kDestination);
void PushVector(lua_State * L, const std::vector<std::int32_t>& amounts);
// XP2 declaration 0x2ce7070
void Push(lua_State * L, GameCore::Lua::TempUnitArray & kTempArray);
// XP2 declaration 0x2d40190
GameCore::Player::CityID GetCityIDFromDistrict(lua_State * L, int iParamIndex, GameCore::DistrictTypes * peDistrictType);
// XP2 declaration 0x2d450e0
void FillScratchMap(GameCore::Map::Instance * pkMap, int iMapHeight, int iMapWidth);
// XP2 declaration 0x2d451d0
void PlaceTileOnPlot(GameCore::Map::Instance * pkMap, GameCore::Map::Plot::Instance * pkPlot, int iLayerNum, int iLayerTileBase, int iGameCoreMagic, int iParam1, int iParam2);
} // namespace GameCore::Lua
