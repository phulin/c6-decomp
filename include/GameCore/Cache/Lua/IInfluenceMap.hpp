#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.hpp"

namespace GameCore::Cache::Lua {

class IInfluenceMap : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IInfluenceMap, GameCore::Cache::AI::InfluenceMap> {
public:
    static void Register(lua_State * L);
    // Linux XP2 RVA 0x2797760
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x27977b0
    static int32_t lFind(lua_State * L);
public:
    IInfluenceMap();
    // Linux XP2 RVA 0x2797920
    static const char* GetTypeName() { return "CacheInfluenceMap"; }
};

} // namespace GameCore::Cache::Lua
