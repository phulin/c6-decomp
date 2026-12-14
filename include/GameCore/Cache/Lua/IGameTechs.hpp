#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Cache/Game/Techs.hpp"
#include "GameCore/Lua/ScopedInstance.hpp"
#include "Lua/Table.hpp"

namespace GameCore::Cache::Lua {

class IGameTechs : public GameCore::Lua::ScopedInstance<GameCore::Cache::Lua::IGameTechs, GameCore::Cache::Game::Techs> {
public:
    // Linux XP2 RVA 0x278b350
    static const char* GetTypeName() { return "CacheGameTechs"; }
    static void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x27969a0
    static int32_t lGetActiveTechNodes(lua_State * L);
public:
    // Linux XP2 RVA 0x2796af0
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
private:
    // XP2 declaration 0x2796b00
    // DWARF: static Lua::Table ExposeTechNode(lua_State * L, const GameCore::Cache::Game::Techs::TechNode & kTechNode);
    static ::Lua::Table ExposeTechNode(lua_State * L, const GameCore::Cache::Game::Techs::TechNode & kTechNode);
};

} // namespace GameCore::Cache::Lua
