#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.hpp"

namespace GameCore::Cache::Lua {

class IPlayerImprovements : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerImprovements, GameCore::Cache::Player::Improvements> {
public:
    static const char* GetTypeName();
    static void Register(lua_State * L);
    static void HandleMissingInstance(lua_State* L);
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x27a4f30
    static int32_t lGetImprovementPlots(lua_State * L);
public:
    IPlayerImprovements();
};

} // namespace GameCore::Cache::Lua
