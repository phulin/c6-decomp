#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.hpp"

namespace GameCore::Lua {

class IGameDiplomacy : public GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IGameDiplomacy, GameCore::Game::DiplomaticRelations> {
public:
    static const char* GetTypeName();
    static void Register(lua_State * L);
    static void HandleMissingInstance(lua_State* L);
    virtual void PushMethods(lua_State * L, int t);
    IGameDiplomacy();
protected:
    static int32_t lSetAlliesShareVisFlag(lua_State * L);
};

} // namespace GameCore::Lua
