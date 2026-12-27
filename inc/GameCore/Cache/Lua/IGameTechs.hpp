#pragma once

#include "Libraries.hpp"

namespace Lua { class Table; }
struct lua_State;

#include "GameCore/Cache/Game/Techs.hpp"
#include "GameCore/Lua/ScopedInstance.hpp"
#include "int32.hpp"

namespace GameCore::Cache::Lua {

class IGameTechs : public GameCore::Lua::ScopedInstance<GameCore::Cache::Lua::IGameTechs, GameCore::Cache::Game::Techs> {
public:
    // XP2 declaration 0x2796960
    static void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x2796af0
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x278b350
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x27969a0
    static int32 lGetActiveTechNodes(lua_State * L);
private:
    // XP2 declaration 0x2796b00
    static ::Lua::Table ExposeTechNode(lua_State * L, const GameCore::Cache::Game::Techs::TechNode & kTechNode);
};

} // namespace GameCore::Cache::Lua
