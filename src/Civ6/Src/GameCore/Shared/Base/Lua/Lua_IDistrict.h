#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::District { class Instance; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Lua {

class IDistrict : public GameCore::Lua::ScopedInstance<GameCore::Lua::IDistrict, GameCore::District::Instance> {
public:
    // XP2 declaration 0x2caba10
    static void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x2cabf30
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x2ca3d00
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x2cabf40
    static int32 lGetX(lua_State * L);
    // XP2 declaration 0x2cabf50
    static int32 lGetY(lua_State * L);
    // XP2 declaration 0x2cabd40
    static int32 lGetLocation(lua_State * L);
    // XP2 declaration 0x2cabf60
    static int32 lGetID(lua_State * L);
    // XP2 declaration 0x2cabf90
    static int32 lGetOwner(lua_State * L);
    // XP2 declaration 0x2cabf70
    static int32 lIsComplete(lua_State * L);
    // XP2 declaration 0x2cabf80
    static int32 lIsPillaged(lua_State * L);
    // XP2 declaration 0x2cabd90
    static int32 lSetPillaged(lua_State * L);
    // XP2 declaration 0x2cabe00
    static int32 lGetCity(lua_State * L);
    // XP2 declaration 0x2cabfa0
    static int32 lGetType(lua_State * L);
    // XP2 declaration 0x2cabfb0
    static int32 lGetDamage(lua_State * L);
    // XP2 declaration 0x2cabfc0
    static int32 lSetDamage(lua_State * L);
    // XP2 declaration 0x2cabfd0
    static int32 lChangeDamage(lua_State * L);
    // XP2 declaration 0x2cabfe0
    static int32 lGetMaxDamage(lua_State * L);
    // XP2 declaration 0x2cabe40
    static int32 lGetDefenseStrength(lua_State * L);
    // XP2 declaration 0x2cabff0
    static int32 lGetYield(lua_State * L);
    // XP2 declaration 0x2cabe80
    static int32 lGetProperty(lua_State * L);
    // XP2 declaration 0x2cabeb0
    static int32 lSetProperty(lua_State * L);
};

inline const char * IDistrict::GetTypeName() { return "District"; }
}
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
namespace GameCore::Lua {
inline int32 IDistrict::lGetX(lua_State* L) {
    return BasicLuaMethod(L, &District::Instance::GetX);
}
}
namespace GameCore::Lua {
inline int32 IDistrict::lGetY(lua_State* L) {
    return BasicLuaMethod(L, &District::Instance::GetY);
}
}
namespace GameCore::Lua {
inline int32 IDistrict::lGetID(lua_State* L) {
    return BasicLuaMethod(L, &District::Instance::GetID);
}
}
namespace GameCore::Lua {
inline int32 IDistrict::lIsComplete(lua_State* L) {
    return BasicLuaMethod(L, &District::Instance::IsComplete);
}
}
namespace GameCore::Lua {
inline int32 IDistrict::lIsPillaged(lua_State* L) {
    return BasicLuaMethod(L, &District::Instance::IsPillaged);
}
}
namespace GameCore::Lua {
inline int32 IDistrict::lGetOwner(lua_State* L) {
    return BasicLuaMethod(L, &District::Instance::GetOwner);
}
}
namespace GameCore::Lua {
inline int32 IDistrict::lGetType(lua_State* L) {
    return BasicLuaMethod(L, &District::Instance::GetType);
}
}
namespace GameCore::Lua {
inline int32 IDistrict::lGetDamage(lua_State* L) {
    return BasicLuaMethod(L, &District::Instance::GetDamage);
}
}
namespace GameCore::Lua {
inline int32 IDistrict::lSetDamage(lua_State* L) {
    return BasicLuaMethod(L, &District::Instance::SetDamage);
}
}
namespace GameCore::Lua {
inline int32 IDistrict::lChangeDamage(lua_State* L) {
    return BasicLuaMethod(L, &District::Instance::ChangeDamage);
}
}
namespace GameCore::Lua {
inline int32 IDistrict::lGetMaxDamage(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::District::Instance::GetMaxDamage);
}
}
namespace GameCore::Lua {
inline int32 IDistrict::lGetYield(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::District::Instance::GetYield);
}
}
