#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/StaticInstance.hpp"

namespace GameCore::Lua {

class IMapRiverManager : public GameCore::Lua::StaticInstance<GameCore::Lua::IMapRiverManager, GameCore::Map::River::Manager> {
public:
    // XP2 declaration 0x2ccaeb0
    static void RegisterMembers(lua_State * L);
protected:
    // XP2 declaration 0x2ccb040
    static int32_t lGetNumRivers(lua_State * L);
    // XP2 declaration 0x2ccb070
    static int32_t lGetRiverTypeAtIndex(lua_State * L);
    // XP2 declaration 0x2ccb0b0
    static int32_t lGetRiverIDAtIndex(lua_State * L);
    // XP2 declaration 0x2ccb0f0
    static int32_t lGetRiverIndexByID(lua_State * L);
    // XP2 declaration 0x2ccb130
    static int32_t lIsFlooded(lua_State * L);
    // XP2 declaration 0x2ccb1e0
    static int32_t lGetRiverType(lua_State * L);
    // XP2 declaration 0x2ccb290
    static int32_t lGetRiverTypes(lua_State * L);
    // XP2 declaration 0x2ccb390
    static int32_t lGetRiverName(lua_State * L);
    // XP2 declaration 0x2ccb440
    static int32_t lGetRiverNameByType(lua_State * L);
    // XP2 declaration 0x2ccb4d0
    static int32_t lGetFloodplainLocation(lua_State * L);
    // XP2 declaration 0x2ccb540
    static int32_t lGetFloodplainPlots(lua_State * L);
    // XP2 declaration 0x2ccb620
    static int32_t lGetNumFloodableRivers(lua_State * L);
    // XP2 declaration 0x2ccb650
    static int32_t lGetNumFloods(lua_State * L);
    // XP2 declaration 0x2ccb680
    static int32_t lGetRiverForFloodplain(lua_State * L);
    // XP2 declaration 0x2ccb6e0
    static int32_t lCanBeFlooded(lua_State * L);
    // XP2 declaration 0x2ccb740
    static int32_t lEnumerateRivers(lua_State * L);
    // XP2 declaration 0x2ccb940
    static int32_t lGetRiverByIndex(lua_State * L);
    // XP2 declaration 0x2ccb970
    static int32_t lGetRiverByID(lua_State * L);
public:
    // Linux XP2 RVA 0x2ce9c50
    static const char* GetInstanceName() { return "RiverManager"; }
};

} // namespace GameCore::Lua
