#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.hpp"

namespace GameCore::Cache::Lua {

class IGameDiplomacy : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameDiplomacy, GameCore::Cache::Game::DiplomaticRelations> {
public:
    // Linux XP2 RVA 0x278b260
    static const char* GetTypeName() { return "CacheGameDiplomacy"; }
    // XP2 declaration 0x278b9f0
    static void Register(lua_State * L);
    // Linux XP2 RVA 0x278ba60
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
    // XP2 declaration 0x278ba70
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x278bae0
    static int32_t lGetMinPeaceDuration(lua_State * L);
    // XP2 declaration 0x278bb10
    static int32_t lGetDenounceTimeLimit(lua_State * L);
public:
    // XP2 declaration 0x278bb40
    IGameDiplomacy();
};

} // namespace GameCore::Cache::Lua
