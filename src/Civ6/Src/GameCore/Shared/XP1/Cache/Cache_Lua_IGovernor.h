#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Governor { class Instance; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Cache::Lua {

class IGovernor : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGovernor, GameCore::Cache::Governor::Instance> {
public:
    // XP2 declaration 0x2796f20
    static void Register(lua_State * L);
    // XP2 declaration 0x2796fa0
    virtual void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x2796f90
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x27976e0
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x27971f0
    static int32 lGetComponentID(lua_State * L);
    // XP2 declaration 0x27972e0
    static int32 lGetID(lua_State * L);
    // XP2 declaration 0x27972f0
    static int32 lGetOwner(lua_State * L);
    // XP2 declaration 0x2797300
    static int32 lGetName(lua_State * L);
    // XP2 declaration 0x2797310
    static int32 lGetType(lua_State * L);
    // XP2 declaration 0x2797230
    static int32 lGetAssignedCity(lua_State * L);
    // XP2 declaration 0x2797320
    static int32 lGetTurnsOnSite(lua_State * L);
    // XP2 declaration 0x2797330
    static int32 lGetIdentityPressure(lua_State * L);
    // XP2 declaration 0x2797340
    static int32 lIsEstablished(lua_State * L);
    // XP2 declaration 0x2797350
    static int32 lIsGovernCityState(lua_State * L);
    // XP2 declaration 0x2797260
    static int32 lHasPromotion(lua_State * L);
    // XP2 declaration 0x2797360
    static int32 lGetTurnsToEstablish(lua_State * L);
    // XP2 declaration 0x2797370
    static int32 lGetNeutralizedTurns(lua_State * L);
};

} // namespace GameCore::Cache::Lua

#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Governor_Instance.h"

namespace GameCore::Cache::Lua {
inline const char * IGovernor::GetTypeName() { return "CacheGovernor"; }
}
namespace GameCore::Cache::Lua {
inline int32 IGovernor::lGetID(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Governor::Instance::GetID);
}
}
namespace GameCore::Cache::Lua {
inline int32 IGovernor::lGetIdentityPressure(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Governor::Instance::GetIdentityPressure);
}
}
namespace GameCore::Cache::Lua {
inline int32 IGovernor::lGetName(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Governor::Instance::GetName);
}
}
namespace GameCore::Cache::Lua {
inline int32 IGovernor::lGetNeutralizedTurns(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Governor::Instance::GetNeutralizedTurns);
}
}
namespace GameCore::Cache::Lua {
inline int32 IGovernor::lGetOwner(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Governor::Instance::GetOwner);
}
}
namespace GameCore::Cache::Lua {
inline int32 IGovernor::lGetTurnsOnSite(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Governor::Instance::GetTurnsOnSite);
}
}
namespace GameCore::Cache::Lua {
inline int32 IGovernor::lGetTurnsToEstablish(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Governor::Instance::GetTurnsToEstablish);
}
}
namespace GameCore::Cache::Lua {
inline int32 IGovernor::lGetType(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Governor::Instance::GetType);
}
}
namespace GameCore::Cache::Lua {
inline int32 IGovernor::lIsEstablished(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Governor::Instance::IsEstablished);
}
}
namespace GameCore::Cache::Lua {
inline int32 IGovernor::lIsGovernCityState(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Governor::Instance::IsGovernCityState);
}
}
