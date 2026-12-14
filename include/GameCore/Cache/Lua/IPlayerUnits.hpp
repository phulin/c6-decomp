#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.hpp"

namespace GameCore::Cache::Lua {

class IPlayerUnits : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerUnits, GameCore::Cache::Player::Units> {
public:
    // Linux XP2 RVA 0x279e9c0
    static const char* GetTypeName() { return "CachePlayerUnits"; }
    static void Register(lua_State * L);
    // Linux XP2 RVA 0x27a9950
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x27a9aa0
    static int32_t lMembersAux(lua_State * L);
    // XP2 declaration 0x27a9b30
    static int32_t lMembers(lua_State * L);
    // XP2 declaration 0x27a9b60
    static int32_t lGetCount(lua_State * L);
    // XP2 declaration 0x27a9ba0
    static int32_t lFindID(lua_State * L);
    // XP2 declaration 0x27a9bf0
    static int32_t lGetFirstReadyUnit(lua_State * L);
    // XP2 declaration 0x27a9c20
    static int32_t lGetNextExtractingArchaeologist(lua_State * L);
    // XP2 declaration 0x27a9c50
    static int32_t lGetProcessingState(lua_State * L);
public:
    IPlayerUnits();
};

} // namespace GameCore::Cache::Lua
