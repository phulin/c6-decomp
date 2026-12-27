#pragma once

#include "Libraries.hpp"

namespace GameCore::Game { class DiplomaticRelations; }
struct lua_State;

#include "GameCore/Lua/ScopedVirtualInstance.hpp"
#include "int32.hpp"

namespace GameCore::Lua {

class IGameDiplomacy : public GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IGameDiplomacy, GameCore::Game::DiplomaticRelations> {
public:
    // XP2 declaration 0x2cb78d0
    static void Register(lua_State * L);
    // XP2 declaration 0x2cb7950
    virtual void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x2cb7940
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x2cb55b0
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x2cb79b0
    static int32 lSetAlliesShareVisFlag(lua_State * L);
};

} // namespace GameCore::Lua
