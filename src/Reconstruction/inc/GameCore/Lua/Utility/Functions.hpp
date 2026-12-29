#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Data { class TypedVariantMap; }
namespace Data { class TypedVariantVectorMap; }
namespace GameCore::City { class Instance; }
namespace GameCore::District { class Instance; }
namespace GameCore::Interfaces { class IScriptSystem1; }
namespace GameCore::Interfaces { class IScriptSystemArgs1; }
namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::Player { class CityID; }
namespace GameCore::Player { class ComponentID; }
namespace GameCore::Player { class DistrictID; }
namespace GameCore::Player { class Instance; }
namespace GameCore::Player { class UnitID; }
namespace GameCore { struct PlotCoord; }
namespace GameCore::Unit { class Instance; }
struct lua_State;

#include "Civ6/Src/GameCore/Core/Lua/Lua_Utility.h"
#include "Civ6/Src/GameCore/Core/Lua/Lua_DynamicPropertiesHelpers.h"
#include "Civ6/Src/GameCore/Core/Lua/Lua_DynamicPropertiesHelpers.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Lua::Utility {

// XP2 declaration 0x2ce8660
bool AnyStringParamEquals(lua_State * L, int iFromParam, const char * pszString, bool bCaseSensitive);
// XP2 declaration 0x2ce7b30
bool CallAccumulator(GameCore::Interfaces::IScriptSystem1 * pkScriptSystem, const char * szName, GameCore::Interfaces::IScriptSystemArgs1 * args, float & value);
// XP2 declaration 0x2ce7ab0
bool CallAccumulator(GameCore::Interfaces::IScriptSystem1 * pkScriptSystem, const char * szName, GameCore::Interfaces::IScriptSystemArgs1 * args, int & value);
// XP2 declaration 0x2ce78b0
bool CallHook(GameCore::Interfaces::IScriptSystem1 * pkScriptSystem, const char * szName, GameCore::Interfaces::IScriptSystemArgs1 * args, bool & value);
// XP2 declaration 0x2ce7930
bool CallProcessor(GameCore::Interfaces::IScriptSystem1 * pkScriptSystem, const char * szName, GameCore::Interfaces::IScriptSystemArgs1 * args, ::Data::TypedVariantMap & value);
// XP2 declaration 0x2ce79b0
bool CallTestAll(GameCore::Interfaces::IScriptSystem1 * pkScriptSystem, const char * szName, GameCore::Interfaces::IScriptSystemArgs1 * args, bool & value);
// XP2 declaration 0x2ce7a30
bool CallTestAny(GameCore::Interfaces::IScriptSystem1 * pkScriptSystem, const char * szName, GameCore::Interfaces::IScriptSystemArgs1 * args, bool & value);
// XP2 declaration 0x2ce78a0
void DumpCallStack(lua_State * L);
// XP2 declaration 0x2ce80e0
GameCore::Player::CityID GetCityID(lua_State * L, int iParamIndex, int iExtraParameters, int * piNextParamIndex);
// XP2 declaration 0x2ce8020
GameCore::City::Instance * GetCityInstance(lua_State * L, int iParamIndex);
// XP2 declaration 0x2ce7ef0
GameCore::Player::DistrictID GetDistrictID(lua_State * L, int iParamIndex, int iExtraParameters, int * piNextParamIndex);
// XP2 declaration 0x2ce7e30
GameCore::District::Instance * GetDistrictInstance(lua_State * L, int iParamIndex);
// XP2 declaration 0x2ce82f0
int GetNumberOrHash(lua_State * L, int iParamIndex);
// XP2 declaration 0x2ce83b0
bool GetNumberOrHashArray(lua_State * L, int iParamIndex, GameCore::Lua::Utility::NumberOrHashArray & kArray);
// XP2 declaration 0x2ce8290
GameCore::PlayerTypes GetPlayerID(lua_State * L, int iParamIndex);
// XP2 declaration 0x2ce8210
GameCore::Player::Instance * GetPlayerInstance(lua_State * L, int iParamIndex);
// XP2 declaration 0x2ce7c20
bool GetPlotIndex(lua_State * L, int * piPlotIndex, int iParamIndex, int iExtraParameters, int * piNextParamIndex);
// XP2 declaration 0x2ce7c40
bool GetPlotInstance(lua_State * L, const GameCore::Map::Plot::Instance ** ppkPlot, int iParamIndex, int iExtraParameters, int * piNextParamIndex);
// XP2 declaration 0x2ce7c30
bool GetPlotLocation(lua_State * L, GameCore::PlotCoord * pPlotLocation, int iParamIndex, int iExtraParameters, int * piNextParamIndex);
// XP2 declaration 0x2c9b170
int GetProperty(lua_State * L, int idx, const GameCore::Lua::Utility::PropertyMap & kPropertiesMap);
// XP2 declaration 0x2ce86c0
bool GetTableNumberOrHashValue(lua_State * L, int iParam, const char * pszFieldName, int & iVal);
// XP2 declaration 0x2ce8800
bool GetTableValue(lua_State * L, int iParam, const char * pszFieldName, bool & bVal);
// XP2 declaration 0x2ce87a0
bool GetTableValue(lua_State * L, int iParam, const char * pszFieldName, float & fVal);
// XP2 declaration 0x2ce8750
bool GetTableValue(lua_State * L, int iParam, const char * pszFieldName, int & iVal);
// XP2 declaration 0x2ce7d10
GameCore::Player::UnitID GetUnitID(lua_State * L, int iParamIndex, int iExtraParameters, int * piNextParamIndex);
// XP2 declaration 0x2ce7c50
GameCore::Unit::Instance * GetUnitInstance(lua_State * L, int iParamIndex);
// XP2 declaration 0x2ce8520
bool PushObject(lua_State * L, const GameCore::Player::ComponentID & kID);
// XP2 declaration 0x2ce8ad0
void RegisterScriptData(lua_State * L);
// XP2 declaration 0x2ce8c60
void RegisterScriptDataForUI(lua_State * pkMainState, lua_State * L);
// XP2 declaration 0x2c9b200
GameCore::Lua::Utility::PropertyResult SetProperty(lua_State * L, int idx, GameCore::Lua::Utility::PropertyMap & kPropertiesMap, uint * puiKey);
// XP2 declaration 0x2ce8600
bool StringParamEquals(lua_State * L, int iParam, const char * pszString, bool bCaseSensitive);
// XP2 declaration 0x2ce84c0
void TableToTypedVariantMap(lua_State * L, int iIndex, ::Data::TypedVariantMap * pkVariant);
// XP2 declaration 0x2ce84f0
void TableToTypedVariantMap(lua_State * L, int iIndex, ::Data::TypedVariantVectorMap * pkVariant);

} // namespace GameCore::Lua::Utility
