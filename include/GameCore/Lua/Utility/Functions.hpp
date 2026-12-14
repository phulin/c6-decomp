#pragma once

#include "GameCore/Interfaces/ScriptSystem.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Map/IInstance.hpp"
#include "Lua/Table.hpp"

#include <string>

namespace Lua::Details {
void Push(lua_State*, const char*);
void Push(lua_State*, int);
void Push(lua_State*, bool);
void Push(lua_State*, float);
void Push(lua_State*, double);
void Push(lua_State*, const std::string&);
void Push(lua_State*, const GameCore::Player::ComponentID&);

int DecodeS32(double);
unsigned DecodeU32(double);

template<class T> T Get(lua_State*, int);
template<> int Get<int>(lua_State*, int);
template<> double Get<double>(lua_State*, int);
template<> const char* Get<const char*>(lua_State*, int);
template<> GameCore::Player::ComponentID Get<GameCore::Player::ComponentID>(lua_State*, int);
template<> Simulation::PlotCoord Get<Simulation::PlotCoord>(lua_State*, int);

// The analog conversions return references. SetField widens unsigned
// arguments to double only after the reference has been read.
template<class T>
struct ToLuaAnalog {
    // Linux XP2 RVA 0x2775860, 0x2775970, 0x2779c50, 0x277ef50, 0x27862b0, 0x27865b0, 0x27866b0, 0x278b9e0, 0x2796f10, 0x27acd80, 0x27babd0, 0x27bacd0, 0x2cbec70
    template<class U> static U& Convert(U& value) { return value; }
};

template<class T>
struct FromLuaAnalog {
    // Linux XP2 RVA 0x27a19b0, 0x2ce8ac0
    template<class U> static U& Convert(U& value) { return value; }
};

template<>
struct FromLuaAnalog<unsigned> {
    // Linux XP2 RVA 0x2ce89f0
    static unsigned Convert(double value) { return DecodeU32(value); }
};

// Each of these validators is a bare ret, preserving even a false flag.
template<class T>
struct ArgValidator {
    // Linux XP2 RVA 0x27a19a0, 0x2ce8ab0
    template<class U> static void Validate(U&, bool&, lua_State*) {}
};

template<>
struct ArgValidator<unsigned> {
    // Linux XP2 RVA 0x2ce89e0
    static void Validate(double&, bool&, lua_State*) {}
};

void Push(lua_State* L, const Simulation::PlotCoord& location);
bool Get(lua_State* L, GameCore::Player::ComponentID* out, int index);
}

namespace GameCore::Lua::Utility {

enum class PropertyResult : int { Success, MissingKey, InvalidKey, Updated, Removed };

void ToVariantValue(lua_State*, int, ::Data::TypedVariant&, Definition::PropertyManager* = nullptr);
void PushDataVariantMap(lua_State*, const ::Data::TypedVariantMap&, bool resolveNames,
                        const Definition::PropertyManager* = nullptr);
void PushProperties(lua_State*, const ::Data::TypedVariantMap&, const Definition::PropertyManager* = nullptr);
int PushProperty(lua_State*, const ::Data::TypedVariant*, const Definition::PropertyManager* = nullptr);

int GetProperty(lua_State * L, int idx, const GameCore::Lua::Utility::PropertyMap & kPropertiesMap);
GameCore::Lua::Utility::PropertyResult SetProperty(lua_State * L, int idx, GameCore::Lua::Utility::PropertyMap & kPropertiesMap, unsigned int * puiKey);
// XP2 declaration 0x2ce78a0
void DumpCallStack(lua_State * L);
bool CallHook(Host&, Interfaces::IScriptSystem1&, const char*, Interfaces::IScriptSystemArgs1*, bool&);
// XP2 declaration 0x2ce7930
bool CallProcessor(GameCore::Interfaces::IScriptSystem1 * pkScriptSystem, const char * szName, GameCore::Interfaces::IScriptSystemArgs1 * args, ::Data::TypedVariantMap & value);
// XP2 declaration 0x2ce79b0
bool CallTestAll(GameCore::Interfaces::IScriptSystem1 * pkScriptSystem, const char * szName, GameCore::Interfaces::IScriptSystemArgs1 * args, bool & value);
// XP2 declaration 0x2ce7a30
bool CallTestAny(GameCore::Interfaces::IScriptSystem1 * pkScriptSystem, const char * szName, GameCore::Interfaces::IScriptSystemArgs1 * args, bool & value);
// XP2 declaration 0x2ce7ab0
bool CallAccumulator(GameCore::Interfaces::IScriptSystem1 * pkScriptSystem, const char * szName, GameCore::Interfaces::IScriptSystemArgs1 * args, int & value);
// XP2 declaration 0x2ce7b30
bool CallAccumulator(GameCore::Interfaces::IScriptSystem1 * pkScriptSystem, const char * szName, GameCore::Interfaces::IScriptSystemArgs1 * args, float & value);
// XP2 declaration 0x2ce7bb0
bool SendLuaEvent(GameCore::Interfaces::IScriptSystem1 * pkScriptSystem, GameCore::Interfaces::IScriptSystem1::EventTarget eTarget, const char * szName, GameCore::Interfaces::IScriptSystemArgs1 * args);
bool GetPlotIndex(lua_State * L, int * piPlotIndex, int iParamIndex, int iExtraParameters, int * piNextParamIndex);
bool GetPlotLocation(lua_State * L, Simulation::PlotCoord * pPlotLocation, int iParamIndex, int iExtraParameters, int * piNextParamIndex);
// XP2 declaration 0x2ce7c40
bool GetPlotInstance(lua_State * L, const GameCore::Map::Plot::Instance ** ppkPlot, int iParamIndex, int iExtraParameters, int * piNextParamIndex);
// XP2 declaration 0x2ce7c50
GameCore::Unit::Instance * GetUnitInstance(lua_State * L, int iParamIndex);
// XP2 declaration 0x2ce7d10
GameCore::Player::UnitID GetUnitID(lua_State * L, int iParamIndex, int iExtraParameters, int * piNextParamIndex);
// XP2 declaration 0x2ce7e30
GameCore::District::Instance * GetDistrictInstance(lua_State * L, int iParamIndex);
// XP2 declaration 0x2ce7ef0
GameCore::Player::DistrictID GetDistrictID(lua_State * L, int iParamIndex, int iExtraParameters, int * piNextParamIndex);
GameCore::City::Instance * GetCityInstance(lua_State * L, int iParamIndex);
GameCore::Player::ComponentID GetCityID(lua_State* L, int first, int trailing, int* next);
// XP2 declaration 0x2ce8210
GameCore::Player::Instance * GetPlayerInstance(lua_State * L, int iParamIndex);
GameCore::PlayerTypes GetPlayerID(lua_State * L, int iParamIndex);
int GetNumberOrHash(lua_State * L, int iParamIndex);
// XP2 declaration 0x2ce8360
int GetNumberOrHash(::Lua::Table::Field & kField);
bool GetNumberOrHashArray(lua_State * L, int iParamIndex, GameCore::Lua::Utility::NumberOrHashArray & kArray);
// XP2 declaration 0x2ce84c0
void TableToTypedVariantMap(lua_State * L, int iIndex, ::Data::TypedVariantMap * pkVariant);
// XP2 declaration 0x2ce84f0
void TableToTypedVariantMap(lua_State * L, int iIndex, ::Data::TypedVariantVectorMap * pkVariant);
bool PushObject(lua_State * L, const GameCore::Player::ComponentID & kID);
// XP2 declaration 0x2ce8600
bool StringParamEquals(lua_State * L, int iParam, const char * pszString, bool bCaseSensitive);
// XP2 declaration 0x2ce8660
bool AnyStringParamEquals(lua_State * L, int iFromParam, const char * pszString, bool bCaseSensitive);
// XP2 declaration 0x2ce86c0
bool GetTableNumberOrHashValue(lua_State * L, int iParam, const char * pszFieldName, int & iVal);
// XP2 declaration 0x2ce8750
bool GetTableValue(lua_State * L, int iParam, const char * pszFieldName, int & iVal);
// XP2 declaration 0x2ce87a0
bool GetTableValue(lua_State * L, int iParam, const char * pszFieldName, float & fVal);
// XP2 declaration 0x2ce8800
bool GetTableValue(lua_State * L, int iParam, const char * pszFieldName, bool & bVal);
// XP2 declaration 0x2ce8ad0
void RegisterScriptData(lua_State * L);
// XP2 declaration 0x2ce8c60
void RegisterScriptDataForUI(lua_State * pkMainState, lua_State * L);
} // namespace GameCore::Lua::Utility
