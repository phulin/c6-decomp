#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedInstance.hpp"

namespace xp2::GameCore::Lua {

class IUnitGreatPerson : public GameCore::Lua::ScopedInstance<xp2::Type<"GameCore::Lua::IUnitGreatPerson, GameCore::Unit::GreatPerson">> {
public:
    // XP2 declaration 0x2ce39e0
    static const char * GetTypeName();
    // XP2 declaration 0x2ce4660
    // DWARF: static void PushMethods(lua_State * L, int t);
    static void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x2ce4720
    // DWARF: static int32 lGetIndividualHash(lua_State * L);
    static int32_t lGetIndividualHash(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2ce4790
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x2ce47a0
    // DWARF: static int32 lGetIndividual(lua_State * L);
    static int32_t lGetIndividual(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce47b0
    // DWARF: static int32 lGetClass(lua_State * L);
    static int32_t lGetClass(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ce47c0
    // DWARF: static int32 lGetActionCharges(lua_State * L);
    static int32_t lGetActionCharges(xp2::Type<"lua_State"> * L);
};

} // namespace xp2::GameCore::Lua
