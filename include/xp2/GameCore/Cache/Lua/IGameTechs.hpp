#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedInstance.hpp"

namespace xp2::GameCore::Cache::Lua {

class IGameTechs : public GameCore::Lua::ScopedInstance<xp2::Type<"GameCore::Cache::Lua::IGameTechs, GameCore::Cache::Game::Techs">> {
public:
    // XP2 declaration 0x278b350
    static const char * GetTypeName();
    // XP2 declaration 0x2796960
    // DWARF: static void PushMethods(lua_State * L, int t);
    static void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x27969a0
    // DWARF: static int32 lGetActiveTechNodes(lua_State * L);
    static int32_t lGetActiveTechNodes(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2796af0
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
private:
    // XP2 declaration 0x2796b00
    // DWARF: static Lua::Table ExposeTechNode(lua_State * L, const GameCore::Cache::Game::Techs::TechNode & kTechNode);
    static xp2::Type<"Lua::Table"> ExposeTechNode(xp2::Type<"lua_State"> * L, const xp2::Type<"GameCore::Cache::Game::Techs::TechNode"> & kTechNode);
};

} // namespace xp2::GameCore::Cache::Lua
