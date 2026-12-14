#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Lua::Utility {

// XP2 declaration 0x2c9b170
int GetProperty(xp2::Type<"lua_State"> * L, int idx, const GameCore::Lua::Utility::PropertyMap & kPropertiesMap);
// XP2 declaration 0x2c9b200
GameCore::Lua::Utility::PropertyResult SetProperty(xp2::Type<"lua_State"> * L, int idx, GameCore::Lua::Utility::PropertyMap & kPropertiesMap, unsigned int * puiKey);
// XP2 declaration 0x2ce78a0
void DumpCallStack(xp2::Type<"lua_State"> * L);
// XP2 declaration 0x2ce78b0
bool CallHook(GameCore::Interfaces::IScriptSystem1 * pkScriptSystem, const char * szName, GameCore::Interfaces::IScriptSystemArgs1 * args, bool & value);
// XP2 declaration 0x2ce7930
bool CallProcessor(GameCore::Interfaces::IScriptSystem1 * pkScriptSystem, const char * szName, GameCore::Interfaces::IScriptSystemArgs1 * args, xp2::Type<"Data::TypedVariantMap"> & value);
// XP2 declaration 0x2ce79b0
bool CallTestAll(GameCore::Interfaces::IScriptSystem1 * pkScriptSystem, const char * szName, GameCore::Interfaces::IScriptSystemArgs1 * args, bool & value);
// XP2 declaration 0x2ce7a30
bool CallTestAny(GameCore::Interfaces::IScriptSystem1 * pkScriptSystem, const char * szName, GameCore::Interfaces::IScriptSystemArgs1 * args, bool & value);
// XP2 declaration 0x2ce7ab0
bool CallAccumulator(GameCore::Interfaces::IScriptSystem1 * pkScriptSystem, const char * szName, GameCore::Interfaces::IScriptSystemArgs1 * args, int & value);
// XP2 declaration 0x2ce7b30
bool CallAccumulator(GameCore::Interfaces::IScriptSystem1 * pkScriptSystem, const char * szName, GameCore::Interfaces::IScriptSystemArgs1 * args, float & value);
// XP2 declaration 0x2ce7bb0
bool SendLuaEvent(GameCore::Interfaces::IScriptSystem1 * pkScriptSystem, xp2::Type<"GameCore::Interfaces::IScriptSystem1::EventTarget"> eTarget, const char * szName, GameCore::Interfaces::IScriptSystemArgs1 * args);
// XP2 declaration 0x2ce7c20
bool GetPlotIndex(xp2::Type<"lua_State"> * L, int * piPlotIndex, int iParamIndex, int iExtraParameters, int * piNextParamIndex);
// XP2 declaration 0x2ce7c30
bool GetPlotLocation(xp2::Type<"lua_State"> * L, GameCore::PlotCoord * pPlotLocation, int iParamIndex, int iExtraParameters, int * piNextParamIndex);
// XP2 declaration 0x2ce7c40
bool GetPlotInstance(xp2::Type<"lua_State"> * L, const GameCore::Map::Plot::Instance ** ppkPlot, int iParamIndex, int iExtraParameters, int * piNextParamIndex);
// XP2 declaration 0x2ce7c50
GameCore::Unit::Instance * GetUnitInstance(xp2::Type<"lua_State"> * L, int iParamIndex);
// XP2 declaration 0x2ce7d10
GameCore::Player::UnitID GetUnitID(xp2::Type<"lua_State"> * L, int iParamIndex, int iExtraParameters, int * piNextParamIndex);
// XP2 declaration 0x2ce7e30
GameCore::District::Instance * GetDistrictInstance(xp2::Type<"lua_State"> * L, int iParamIndex);
// XP2 declaration 0x2ce7ef0
GameCore::Player::DistrictID GetDistrictID(xp2::Type<"lua_State"> * L, int iParamIndex, int iExtraParameters, int * piNextParamIndex);
// XP2 declaration 0x2ce8020
GameCore::City::Instance * GetCityInstance(xp2::Type<"lua_State"> * L, int iParamIndex);
// XP2 declaration 0x2ce80e0
GameCore::Player::CityID GetCityID(xp2::Type<"lua_State"> * L, int iParamIndex, int iExtraParameters, int * piNextParamIndex);
// XP2 declaration 0x2ce8210
GameCore::Player::Instance * GetPlayerInstance(xp2::Type<"lua_State"> * L, int iParamIndex);
// XP2 declaration 0x2ce8290
GameCore::PlayerTypes GetPlayerID(xp2::Type<"lua_State"> * L, int iParamIndex);
// XP2 declaration 0x2ce82f0
int GetNumberOrHash(xp2::Type<"lua_State"> * L, int iParamIndex);
// XP2 declaration 0x2ce8360
int GetNumberOrHash(xp2::Type<"Lua::Table::Field"> & kField);
// XP2 declaration 0x2ce83b0
bool GetNumberOrHashArray(xp2::Type<"lua_State"> * L, int iParamIndex, GameCore::Lua::Utility::NumberOrHashArray & kArray);
// XP2 declaration 0x2ce84c0
void TableToTypedVariantMap(xp2::Type<"lua_State"> * L, int iIndex, xp2::Type<"Data::TypedVariantMap"> * pkVariant);
// XP2 declaration 0x2ce84f0
void TableToTypedVariantMap(xp2::Type<"lua_State"> * L, int iIndex, xp2::Type<"Data::TypedVariantVectorMap"> * pkVariant);
// XP2 declaration 0x2ce8520
bool PushObject(xp2::Type<"lua_State"> * L, const GameCore::Player::ComponentID & kID);
// XP2 declaration 0x2ce8600
bool StringParamEquals(xp2::Type<"lua_State"> * L, int iParam, const char * pszString, bool bCaseSensitive);
// XP2 declaration 0x2ce8660
bool AnyStringParamEquals(xp2::Type<"lua_State"> * L, int iFromParam, const char * pszString, bool bCaseSensitive);
// XP2 declaration 0x2ce86c0
bool GetTableNumberOrHashValue(xp2::Type<"lua_State"> * L, int iParam, const char * pszFieldName, int & iVal);
// XP2 declaration 0x2ce8750
bool GetTableValue(xp2::Type<"lua_State"> * L, int iParam, const char * pszFieldName, int & iVal);
// XP2 declaration 0x2ce87a0
bool GetTableValue(xp2::Type<"lua_State"> * L, int iParam, const char * pszFieldName, float & fVal);
// XP2 declaration 0x2ce8800
bool GetTableValue(xp2::Type<"lua_State"> * L, int iParam, const char * pszFieldName, bool & bVal);
// XP2 declaration 0x2ce8ad0
void RegisterScriptData(xp2::Type<"lua_State"> * L);
// XP2 declaration 0x2ce8c60
void RegisterScriptDataForUI(xp2::Type<"lua_State"> * pkMainState, xp2::Type<"lua_State"> * L);
} // namespace xp2::GameCore::Lua::Utility
