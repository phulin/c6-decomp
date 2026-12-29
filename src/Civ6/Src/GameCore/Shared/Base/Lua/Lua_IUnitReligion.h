#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Unit { class Religion; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Lua {

class IUnitReligion : public GameCore::Lua::ScopedInstance<GameCore::Lua::IUnitReligion, GameCore::Unit::Religion> {
public:
    // XP2 declaration 0x2ce5a70
    static void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x2ce5f50
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x2ce39f0
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x2ce5f60
    static int32 lGetReligiousStrength(lua_State * L);
    // XP2 declaration 0x2ce5f70
    static int32 lChangeReligiousStrength(lua_State * L);
    // XP2 declaration 0x2ce5f80
    static int32 lGetReligionType(lua_State * L);
    // XP2 declaration 0x2ce5f00
    static int32 lSetReligionType(lua_State * L);
    // XP2 declaration 0x2ce5f90
    static int32 lGetSpreadCharges(lua_State * L);
    // XP2 declaration 0x2ce5fa0
    static int32 lChangeSpreadCharges(lua_State * L);
    // XP2 declaration 0x2ce5fb0
    static int32 lGetReligiousHealCharges(lua_State * L);
    // XP2 declaration 0x2ce5fc0
    static int32 lChangeReligiousHealCharges(lua_State * L);
    // XP2 declaration 0x2ce5fd0
    static int32 lGetNWDeferredCharges(lua_State * L);
    // XP2 declaration 0x2ce5fe0
    static int32 lChangeNWDeferredCharges(lua_State * L);
    // XP2 declaration 0x2ce5ff0
    static int32 lGetInitiationYield(lua_State * L);
    // XP2 declaration 0x2ce6000
    static int32 lSetInitiationYield(lua_State * L);
    // XP2 declaration 0x2ce6010
    static int32 lGetInitiationAmount(lua_State * L);
    // XP2 declaration 0x2ce6020
    static int32 lSetInitiationAmount(lua_State * L);
    // XP2 declaration 0x2ce6030
    static int32 lGetEvictPercent(lua_State * L);
    // XP2 declaration 0x2ce6040
    static int32 lSetEvictPercent(lua_State * L);
    // XP2 declaration 0x2ce6050
    static int32 lChangeEvictPercent(lua_State * L);
    // XP2 declaration 0x2ce6060
    static int32 lGetForeignSpreadModifier(lua_State * L);
    // XP2 declaration 0x2ce6070
    static int32 lSetForeignSpreadModifier(lua_State * L);
    // XP2 declaration 0x2ce6080
    static int32 lChangeForeignSpreadModifier(lua_State * L);
    // XP2 declaration 0x2ce6090
    static int32 lIsConvertsBarbarians(lua_State * L);
    // XP2 declaration 0x2ce60a0
    static int32 lSetConvertsBarbarians(lua_State * L);
    // XP2 declaration 0x2ce60b0
    static int32 lIsNoForeignSpread(lua_State * L);
    // XP2 declaration 0x2ce60c0
    static int32 lSetNoForeignSpread(lua_State * L);
    // XP2 declaration 0x2ce60d0
    static int32 lIsRelicUponDeath(lua_State * L);
    // XP2 declaration 0x2ce60e0
    static int32 lSetRelicUponDeath(lua_State * L);
};

inline const char * IUnitReligion::GetTypeName() { return "Unit::Religion"; }
}
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"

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
