#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.hpp"

namespace GameCore::Cache::Lua {

class IGovernor : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGovernor, GameCore::Cache::Governor::Instance> {
public:
    // XP2 declaration 0x2796f20
    static void Register(lua_State * L);
    // Linux XP2 RVA 0x2796f90
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
    // XP2 declaration 0x2796fa0
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x27971f0
    static int32_t lGetComponentID(lua_State * L);
    // XP2 declaration 0x2797230
    static int32_t lGetAssignedCity(lua_State * L);
    // XP2 declaration 0x2797260
    static int32_t lHasPromotion(lua_State * L);
public:
    // XP2 declaration 0x27972c0
    IGovernor();
protected:
    // XP2 declaration 0x27972e0
    static int32_t lGetID(lua_State * L);
    // XP2 declaration 0x27972f0
    static int32_t lGetOwner(lua_State * L);
    // XP2 declaration 0x2797300
    static int32_t lGetName(lua_State * L);
    // XP2 declaration 0x2797310
    static int32_t lGetType(lua_State * L);
    // XP2 declaration 0x2797320
    static int32_t lGetTurnsOnSite(lua_State * L);
    // XP2 declaration 0x2797330
    static int32_t lGetIdentityPressure(lua_State * L);
    // XP2 declaration 0x2797340
    static int32_t lIsEstablished(lua_State * L);
    // XP2 declaration 0x2797350
    static int32_t lIsGovernCityState(lua_State * L);
    // XP2 declaration 0x2797360
    static int32_t lGetTurnsToEstablish(lua_State * L);
    // XP2 declaration 0x2797370
    static int32_t lGetNeutralizedTurns(lua_State * L);
public:
    // Linux XP2 RVA 0x27976e0
    static const char* GetTypeName() { return "CacheGovernor"; }
};

} // namespace GameCore::Cache::Lua
