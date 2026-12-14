#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Lua/ScopedInstance.hpp"

namespace Simulation { struct DistrictWork; }

namespace GameCore::Lua {

class IDistrict : public GameCore::Lua::ScopedInstance<GameCore::Lua::IDistrict, Simulation::DistrictWork> {
public:
    // Linux XP2 RVA 0x2ca3d00
    static const char* GetTypeName() { return "District"; }
    static void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x2cabd40
    static int32_t lGetLocation(lua_State * L);
    // XP2 declaration 0x2cabd90
    static int32_t lSetPillaged(lua_State * L);
    static int32_t lGetCity(lua_State * L);
    // XP2 declaration 0x2cabe40
    static int32_t lGetDefenseStrength(lua_State * L);
    static int32_t lGetProperty(lua_State * L);
    static int32_t lSetProperty(lua_State * L);
public:
    // Linux XP2 RVA 0x2cabf30
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
protected:
    static int32_t lGetX(lua_State * L);
    static int32_t lGetY(lua_State * L);
    static int32_t lGetID(lua_State * L);
    static int32_t lIsComplete(lua_State * L);
    static int32_t lIsPillaged(lua_State * L);
    static int32_t lGetOwner(lua_State * L);
    static int32_t lGetType(lua_State * L);
    static int32_t lGetDamage(lua_State * L);
    static int32_t lSetDamage(lua_State * L);
    static int32_t lChangeDamage(lua_State * L);
    // XP2 declaration 0x2cabfe0
    static int32_t lGetMaxDamage(lua_State * L);
    // XP2 declaration 0x2cabff0
    static int32_t lGetYield(lua_State * L);
};

} // namespace GameCore::Lua
