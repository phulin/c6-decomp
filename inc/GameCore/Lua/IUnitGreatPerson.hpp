#pragma once

#include "Libraries.hpp"

namespace GameCore::Unit { class GreatPerson; }
struct lua_State;

#include "GameCore/Lua/ScopedInstance.hpp"
#include "int32.hpp"

namespace GameCore::Lua {

class IUnitGreatPerson : public GameCore::Lua::ScopedInstance<GameCore::Lua::IUnitGreatPerson, GameCore::Unit::GreatPerson> {
public:
    // XP2 declaration 0x2ce4660
    static void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x2ce4790
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x2ce39e0
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x2ce47a0
    static int32 lGetIndividual(lua_State * L);
    // XP2 declaration 0x2ce47b0
    static int32 lGetClass(lua_State * L);
    // XP2 declaration 0x2ce47c0
    static int32 lGetActionCharges(lua_State * L);
    // XP2 declaration 0x2ce4720
    static int32 lGetIndividualHash(lua_State * L);
};

} // namespace GameCore::Lua
