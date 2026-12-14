#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.hpp"

namespace GameCore::Lua {

class IGameDiplomacy : public GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IGameDiplomacy, GameCore::Game::DiplomaticRelations> {
public:
    // Linux XP2 RVA 0x2cb55b0
    static const char* GetTypeName() { return "GameDiplomacy"; }
    static void Register(lua_State * L);
    // Linux XP2 RVA 0x2cb7940
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
    virtual void PushMethods(lua_State * L, int t);
    IGameDiplomacy();
protected:
    // XP2 declaration 0x2cb79b0
    static int32_t lSetAlliesShareVisFlag(lua_State * L);
};

} // namespace GameCore::Lua
