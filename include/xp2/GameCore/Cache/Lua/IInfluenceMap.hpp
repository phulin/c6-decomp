#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedVirtualInstance.hpp"

namespace xp2::GameCore::Cache::Lua {

class IInfluenceMap : public GameCore::Lua::ScopedVirtualInstance<xp2::Type<"GameCore::Cache::Lua::IInfluenceMap, GameCore::Cache::AI::InfluenceMap">> {
public:
    // XP2 declaration 0x27976f0
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2797760
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2797770
    // DWARF: virtual void PushMethods(lua_State * L, int t);
    virtual void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x27977b0
    // DWARF: static int32 lFind(lua_State * L);
    static int32_t lFind(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2797800
    IInfluenceMap();
    // XP2 declaration 0x2797920
    static const char * GetTypeName();
};

} // namespace xp2::GameCore::Cache::Lua
