#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.hpp"

namespace GameCore::Lua {

class IGameDiplomacy : public GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IGameDiplomacy, GameCore::Game::DiplomaticRelations> {
public:
    // Linux XP2 RVA 0x2cb55b0
    static const char* GetTypeName() { return "GameDiplomacy"; }
    // XP2 declaration 0x2cb78d0
    static void Register(lua_State * L);
    // Linux XP2 RVA 0x2cb7940
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
    // XP2 declaration 0x2cb7950
    virtual void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x2cb7990
    IGameDiplomacy();
protected:
    // XP2 declaration 0x2cb79b0
    static int32_t lSetAlliesShareVisFlag(lua_State * L);
};

} // namespace GameCore::Lua
