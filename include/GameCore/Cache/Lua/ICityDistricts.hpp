#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.hpp"

namespace GameCore::Cache::Lua {

class ICityDistricts : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityDistricts, GameCore::Cache::City::Districts> {
public:
    // Linux XP2 RVA 0x2773e50
    static const char* GetTypeName() { return "CacheCityDistricts"; }
    // XP2 declaration 0x277a070
    static void Register(lua_State * L);
    // Linux XP2 RVA 0x277a0e0
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
    // XP2 declaration 0x277a0f0
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x277a300
    static int32_t lMembersAux(lua_State * L);
    // XP2 declaration 0x277a3a0
    static int32_t lMembers(lua_State * L);
    // XP2 declaration 0x277a3d0
    static int32_t lGetCount(lua_State * L);
    // XP2 declaration 0x277a410
    static int32_t lFindID(lua_State * L);
    // XP2 declaration 0x277a460
    static int32_t lGetDistrict(lua_State * L);
    // XP2 declaration 0x277a4d0
    static int32_t lIsComplete(lua_State * L);
    // XP2 declaration 0x277a540
    static int32_t lIsPillaged(lua_State * L);
public:
    // XP2 declaration 0x277a5b0
    ICityDistricts();
protected:
    // XP2 declaration 0x277a5d0
    static int32_t lHasDistrict(lua_State * L);
    // XP2 declaration 0x277a5e0
    static int32_t lGetNumZonedDistrictsRequiringPopulation(lua_State * L);
    // XP2 declaration 0x277a5f0
    static int32_t lGetNumAllowedDistrictsRequiringPopulation(lua_State * L);
    // XP2 declaration 0x277a600
    static int32_t lIsContaminated(lua_State * L);
    // XP2 declaration 0x277a610
    static int32_t lGetNumDistricts(lua_State * L);
};

} // namespace GameCore::Cache::Lua
