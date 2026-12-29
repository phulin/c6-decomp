#pragma once

#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IUnitReligion.h"
namespace GameCore::Lua {
inline const char * IUnitReligion::GetTypeName() { return "Unit::Religion"; }
}
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
namespace GameCore::Lua {
inline void IUnitReligion::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
namespace GameCore::Lua {
inline int32 IUnitReligion::lIsConvertsBarbarians(lua_State * L) {
    return BasicLuaMethod(L, &Unit::Religion::IsConvertsBarbarians);
}
}
namespace GameCore::Lua {
inline int32 IUnitReligion::lSetConvertsBarbarians(lua_State * L) {
    return BasicLuaMethod(L, &Unit::Religion::SetConvertsBarbarians);
}
}
namespace GameCore::Lua {
inline int32 IUnitReligion::lIsNoForeignSpread(lua_State * L) {
    return BasicLuaMethod(L, &Unit::Religion::IsNoForeignSpread);
}
}
namespace GameCore::Lua {
inline int32 IUnitReligion::lSetNoForeignSpread(lua_State * L) {
    return BasicLuaMethod(L, &Unit::Religion::SetNoForeignSpread);
}
}
namespace GameCore::Lua {
inline int32 IUnitReligion::lGetReligiousStrength(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Religion::GetReligiousStrength);
}
}
namespace GameCore::Lua {
inline int32 IUnitReligion::lChangeReligiousStrength(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Religion::ChangeReligiousStrength);
}
}
namespace GameCore::Lua {
inline int32 IUnitReligion::lGetReligionType(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Religion::GetReligionType);
}
}
namespace GameCore::Lua {
inline int32 IUnitReligion::lGetSpreadCharges(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Religion::GetSpreadCharges);
}
}
namespace GameCore::Lua {
inline int32 IUnitReligion::lChangeSpreadCharges(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Religion::ChangeSpreadCharges);
}
}
namespace GameCore::Lua {
inline int32 IUnitReligion::lGetReligiousHealCharges(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Religion::GetReligiousHealCharges);
}
}
namespace GameCore::Lua {
inline int32 IUnitReligion::lChangeReligiousHealCharges(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Religion::ChangeReligiousHealCharges);
}
}
namespace GameCore::Lua {
inline int32 IUnitReligion::lGetNWDeferredCharges(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Religion::GetNWDeferredCharges);
}
}
namespace GameCore::Lua {
inline int32 IUnitReligion::lChangeNWDeferredCharges(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Religion::ChangeNWDeferredCharges);
}
}
namespace GameCore::Lua {
inline int32 IUnitReligion::lGetInitiationYield(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Religion::GetInitiationYield);
}
}
namespace GameCore::Lua {
inline int32 IUnitReligion::lSetInitiationYield(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Religion::SetInitiationYield);
}
}
namespace GameCore::Lua {
inline int32 IUnitReligion::lGetInitiationAmount(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Religion::GetInitiationAmount);
}
}
namespace GameCore::Lua {
inline int32 IUnitReligion::lSetInitiationAmount(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Religion::SetInitiationAmount);
}
}
namespace GameCore::Lua {
inline int32 IUnitReligion::lGetEvictPercent(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Religion::GetEvictPercent);
}
}
namespace GameCore::Lua {
inline int32 IUnitReligion::lSetEvictPercent(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Religion::SetEvictPercent);
}
}
namespace GameCore::Lua {
inline int32 IUnitReligion::lChangeEvictPercent(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Religion::ChangeEvictPercent);
}
}
namespace GameCore::Lua {
inline int32 IUnitReligion::lGetForeignSpreadModifier(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Religion::GetForeignSpreadModifier);
}
}
namespace GameCore::Lua {
inline int32 IUnitReligion::lSetForeignSpreadModifier(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Religion::SetForeignSpreadModifier);
}
}
namespace GameCore::Lua {
inline int32 IUnitReligion::lChangeForeignSpreadModifier(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Religion::ChangeForeignSpreadModifier);
}
}
namespace GameCore::Lua {
inline int32 IUnitReligion::lIsRelicUponDeath(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Religion::IsRelicUponDeath);
}
}
namespace GameCore::Lua {
inline int32 IUnitReligion::lSetRelicUponDeath(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Religion::SetRelicUponDeath);
}
}
