#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.hpp"

namespace GameCore::Cache::Lua {

class IGameDiplomacy : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameDiplomacy, GameCore::Cache::Game::DiplomaticRelations> {
public:
    static const char* GetTypeName();
    static void Register(lua_State * L);
    static void HandleMissingInstance(lua_State* L);
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x278bae0
    static int32_t lGetMinPeaceDuration(lua_State * L);
    // XP2 declaration 0x278bb10
    static int32_t lGetDenounceTimeLimit(lua_State * L);
public:
    IGameDiplomacy();
};

} // namespace GameCore::Cache::Lua
