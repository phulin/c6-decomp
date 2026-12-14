#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedVirtualInstance.hpp"

namespace xp2::GameCore::Cache::Lua {

class ICityDistricts : public GameCore::Lua::ScopedVirtualInstance<xp2::Type<"GameCore::Cache::Lua::ICityDistricts, GameCore::Cache::City::Districts">> {
public:
    // XP2 declaration 0x2773e50
    static const char * GetTypeName();
    // XP2 declaration 0x277a070
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x277a0e0
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x277a0f0
    // DWARF: virtual void PushMethods(lua_State * L, int t);
    virtual void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x277a300
    // DWARF: static int32 lMembersAux(lua_State * L);
    static int32_t lMembersAux(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x277a3a0
    // DWARF: static int32 lMembers(lua_State * L);
    static int32_t lMembers(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x277a3d0
    // DWARF: static int32 lGetCount(lua_State * L);
    static int32_t lGetCount(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x277a410
    // DWARF: static int32 lFindID(lua_State * L);
    static int32_t lFindID(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x277a460
    // DWARF: static int32 lGetDistrict(lua_State * L);
    static int32_t lGetDistrict(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x277a4d0
    // DWARF: static int32 lIsComplete(lua_State * L);
    static int32_t lIsComplete(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x277a540
    // DWARF: static int32 lIsPillaged(lua_State * L);
    static int32_t lIsPillaged(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x277a5b0
    ICityDistricts();
protected:
    // XP2 declaration 0x277a5d0
    // DWARF: static int32 lHasDistrict(lua_State * L);
    static int32_t lHasDistrict(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x277a5e0
    // DWARF: static int32 lGetNumZonedDistrictsRequiringPopulation(lua_State * L);
    static int32_t lGetNumZonedDistrictsRequiringPopulation(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x277a5f0
    // DWARF: static int32 lGetNumAllowedDistrictsRequiringPopulation(lua_State * L);
    static int32_t lGetNumAllowedDistrictsRequiringPopulation(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x277a600
    // DWARF: static int32 lIsContaminated(lua_State * L);
    static int32_t lIsContaminated(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x277a610
    // DWARF: static int32 lGetNumDistricts(lua_State * L);
    static int32_t lGetNumDistricts(xp2::Type<"lua_State"> * L);
};

} // namespace xp2::GameCore::Cache::Lua
