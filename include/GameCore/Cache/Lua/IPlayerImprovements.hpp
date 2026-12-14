#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.hpp"

namespace GameCore::Cache::Lua {

class IPlayerImprovements : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerImprovements, GameCore::Cache::Player::Improvements> {
public:
    // Linux XP2 RVA 0x279e9e0
    static const char* GetTypeName() { return "CachePlayerImprovements"; }
    // XP2 declaration 0x27a4e70
    static void Register(lua_State * L);
    // Linux XP2 RVA 0x27a4ee0
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
    // XP2 declaration 0x27a4ef0
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x27a4f30
    static int32_t lGetImprovementPlots(lua_State * L);
public:
    // XP2 declaration 0x27a5010
    IPlayerImprovements();
};

} // namespace GameCore::Cache::Lua
