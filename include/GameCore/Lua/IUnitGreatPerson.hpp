#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/ScopedInstance.hpp"

namespace GameCore::Lua {

class IUnitGreatPerson : public GameCore::Lua::ScopedInstance<GameCore::Lua::IUnitGreatPerson, GameCore::Unit::GreatPerson> {
public:
    // Linux XP2 RVA 0x2ce39e0
    static const char* GetTypeName() { return "Unit::GreatPerson"; }
    // XP2 declaration 0x2ce4660
    static void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x2ce4720
    static int32_t lGetIndividualHash(lua_State * L);
public:
    // Linux XP2 RVA 0x2ce4790
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
protected:
    // XP2 declaration 0x2ce47a0
    static int32_t lGetIndividual(lua_State * L);
    // XP2 declaration 0x2ce47b0
    static int32_t lGetClass(lua_State * L);
    // XP2 declaration 0x2ce47c0
    static int32_t lGetActionCharges(lua_State * L);
};

} // namespace GameCore::Lua
