#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Lua {

// XP2 declaration 0x2cb2040
int GetFractalFlags(xp2::Type<"lua_State"> * L, int idx);
// XP2 declaration 0x2cb2310
bool HasFlag(xp2::Type<"lua_State"> * L, int idx, const char * flag);
namespace climate {
// XP2 declaration 0x2cb6e20
const GameCore::Game::Climate::ClimateDataModel & GetSharedData(xp2::Type<"lua_State"> * L);
}
// XP2 declaration 0x2cb6e60
void PushStorm(xp2::Type<"lua_State"> * L, const GameCore::Game::Climate::Storm * pkStorm);
// XP2 declaration 0x2cb6ff0
void PushDrought(xp2::Type<"lua_State"> * L, const GameCore::Game::Climate::Drought * pkDrought);
// XP2 declaration 0x2cb7130
void PushOneOff(xp2::Type<"lua_State"> * L, const GameCore::Game::Climate::OneOff * pkEvent);
// XP2 declaration 0x2cbe6c0
int PushEvent(xp2::Type<"lua_State"> * L, GameCore::Game::HistoricalEvent * pkEvent);
// XP2 declaration 0x2cc6970
const GameCore::Map::Feature::IManager & GetSharedInterface(xp2::Type<"lua_State"> * L);
namespace river {
// XP2 declaration 0x2ccb9c0
const GameCore::Map::River::IRiverDataModel & GetSharedData(xp2::Type<"lua_State"> * L);
}
// XP2 declaration 0x2ccba00
int GetCurrentGameTurn(xp2::Type<"lua_State"> * L);
// XP2 declaration 0x2ccbd40
int PushRiverInfo(xp2::Type<"lua_State"> * L, unsigned int nWantRiver);
namespace coastal_lowland {
// XP2 declaration 0x2ccea00
const GameCore::Map::Terrain::CoastalLowlandDataModel & GetSharedData(xp2::Type<"lua_State"> * L);
}
// XP2 declaration 0x2cdeee0
const GameCore::Map::Player::Visibility::Instance * GetVisibilityInstance(GameCore::PlayerTypes ePlayer);
// XP2 declaration 0x2ce0e40
bool GetOriginAndDestination(xp2::Type<"lua_State"> * L, int iFromIndex, GameCore::Player::CityID & kOrigin, GameCore::Player::CityID & kDestination);
// XP2 declaration 0x2ce0ec0
void PushVector(xp2::Type<"lua_State"> * L, const GameCore::FixedPointBufferVector & aVector);
// XP2 declaration 0x2ce7070
void Push(xp2::Type<"lua_State"> * L, GameCore::Lua::TempUnitArray & kTempArray);
// XP2 declaration 0x2d40190
GameCore::Player::CityID GetCityIDFromDistrict(xp2::Type<"lua_State"> * L, int iParamIndex, GameCore::DistrictTypes * peDistrictType);
// XP2 declaration 0x2d450e0
void FillScratchMap(GameCore::Map::Instance * pkMap, int iMapHeight, int iMapWidth);
// XP2 declaration 0x2d451d0
void PlaceTileOnPlot(GameCore::Map::Instance * pkMap, GameCore::Map::Plot::Instance * pkPlot, int iLayerNum, int iLayerTileBase, int iGameCoreMagic, int iParam1, int iParam2);
// XP2 declaration 0x2d48270
void PushScopedInstanceTypeName(xp2::Type<"lua_State"> * L, int index);
// XP2 declaration 0x2d482b0
bool CheckScopedInstanceType(xp2::Type<"lua_State"> * L, int index, const char * szType);
} // namespace xp2::GameCore::Lua
