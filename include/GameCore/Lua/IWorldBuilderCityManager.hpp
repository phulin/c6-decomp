#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/ScopedInstance.hpp"

namespace GameCore::Lua {

class IWorldBuilderCityManager : public GameCore::Lua::ScopedInstance<GameCore::Lua::IWorldBuilderCityManager, GameCore::WorldBuilder::City::Manager> {
public:
    // XP2 declaration 0x2d3ecd0
    static void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x2d3ef70
    static int32_t lGetCity(lua_State * L);
    // XP2 declaration 0x2d3f000
    static int32_t lCreate(lua_State * L);
    // XP2 declaration 0x2d3f0d0
    static int32_t lRemove(lua_State * L);
    // XP2 declaration 0x2d3f140
    static int32_t lRemoveAt(lua_State * L);
    // XP2 declaration 0x2d3f1c0
    static int32_t lRemoveAll(lua_State * L);
    // XP2 declaration 0x2d3f210
    static int32_t lSetPlotOwner(lua_State * L);
    // XP2 declaration 0x2d3f2d0
    static int32_t lGetPlotOwner(lua_State * L);
    // XP2 declaration 0x2d3f3f0
    static int32_t lCreateBuilding(lua_State * L);
    // XP2 declaration 0x2d3f4e0
    static int32_t lRemoveBuilding(lua_State * L);
    // XP2 declaration 0x2d3f570
    static int32_t lCreateDistrict(lua_State * L);
    // XP2 declaration 0x2d3f660
    static int32_t lRemoveDistrict(lua_State * L);
    // XP2 declaration 0x2d3f720
    static int32_t lGetCityValue(lua_State * L);
    // XP2 declaration 0x2d3f820
    static int32_t lSetCityValue(lua_State * L);
    // XP2 declaration 0x2d3f930
    static int32_t lGetDistrictValue(lua_State * L);
    // XP2 declaration 0x2d3fa20
    static int32_t lSetDistrictValue(lua_State * L);
public:
    // Linux XP2 RVA 0x2d3fb70
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
private:
    // XP2 declaration 0x2d3fb80
    // DWARF: static void PushRequirementsResults(lua_State * L, GameCore::Requirements::Results * pResults);
    static void PushRequirementsResults(lua_State * L, xp2::Type<"GameCore::Requirements::Results"> * pResults);
public:
    // Linux XP2 RVA 0x2d40390
    static const char* GetTypeName() { return "WorldBuilderCityManager"; }
};

} // namespace GameCore::Lua
