#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::AI { class InfluenceMap; }
struct lua_State;

#include "GameCore/Lua/ScopedVirtualInstance.hpp"
#include "int32.hpp"

namespace GameCore::Cache::Lua {

class IInfluenceMap : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IInfluenceMap, GameCore::Cache::AI::InfluenceMap> {
public:
    // XP2 declaration 0x27976f0
    static void Register(lua_State * L);
    // XP2 declaration 0x2797770
    virtual void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x2797760
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x2797920
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x27977b0
    static int32 lFind(lua_State * L);
};

} // namespace GameCore::Cache::Lua
