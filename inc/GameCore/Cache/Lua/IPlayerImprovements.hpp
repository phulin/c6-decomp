#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::Player { class Improvements; }
struct lua_State;

#include "GameCore/Lua/ScopedVirtualInstance.hpp"
#include "int32.hpp"

namespace GameCore::Cache::Lua {

class IPlayerImprovements : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerImprovements, GameCore::Cache::Player::Improvements> {
public:
    // XP2 declaration 0x27a4e70
    static void Register(lua_State * L);
    // XP2 declaration 0x27a4ef0
    virtual void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x27a4ee0
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x279e9e0
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x27a4f30
    static int32 lGetImprovementPlots(lua_State * L);
};

} // namespace GameCore::Cache::Lua
