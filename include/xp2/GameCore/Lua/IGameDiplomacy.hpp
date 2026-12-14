#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedVirtualInstance.hpp"

namespace xp2::GameCore::Lua {

class IGameDiplomacy : public GameCore::Lua::ScopedVirtualInstance<xp2::Type<"GameCore::Lua::IGameDiplomacy, GameCore::Game::DiplomaticRelations">> {
public:
    // XP2 declaration 0x2cb55b0
    static const char * GetTypeName();
    // XP2 declaration 0x2cb78d0
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb7940
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb7950
    // DWARF: virtual void PushMethods(lua_State * L, int t);
    virtual void PushMethods(xp2::Type<"lua_State"> * L, int t);
    // XP2 declaration 0x2cb7990
    IGameDiplomacy();
protected:
    // XP2 declaration 0x2cb79b0
    // DWARF: static int32 lSetAlliesShareVisFlag(lua_State * L);
    static int32_t lSetAlliesShareVisFlag(xp2::Type<"lua_State"> * L);
};

} // namespace xp2::GameCore::Lua
