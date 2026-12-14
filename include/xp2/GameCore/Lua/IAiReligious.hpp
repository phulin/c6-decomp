#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedInstance.hpp"

namespace xp2::GameCore::Lua {

class IAiReligious : public GameCore::Lua::ScopedInstance<xp2::Type<"GameCore::Lua::IAiReligious, GameCore::AI::Religious">> {
public:
    // XP2 declaration 0x2ca0310
    // DWARF: static void PushMethods(lua_State * L, int t);
    static void PushMethods(xp2::Type<"lua_State"> * L, int t);
    // XP2 declaration 0x2ca0350
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x2ca0360
    // DWARF: static int32 lSetFavoredReligion(lua_State * L);
    static int32_t lSetFavoredReligion(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2ca04f0
    static const char * GetTypeName();
};

} // namespace xp2::GameCore::Lua
