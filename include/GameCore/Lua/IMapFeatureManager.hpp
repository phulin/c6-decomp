#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/StaticInstance.hpp"

namespace GameCore::Lua {

class IMapFeatureManager : public GameCore::Lua::StaticInstance<GameCore::Lua::IMapFeatureManager, GameCore::Map::Feature::Manager> {
public:
    // XP2 declaration 0x2cc5fd0
    static GameCore::Map::Feature::Manager * GetInstance(lua_State *, int);
    // XP2 declaration 0x2cc5fe0
    static void RegisterMembers(lua_State * L);
protected:
    // XP2 declaration 0x2cc6170
    static int32_t lIsVolcano(lua_State * L);
    // XP2 declaration 0x2cc61d0
    static int32_t lGetNumVolcanoes(lua_State * L);
    // XP2 declaration 0x2cc6200
    static int32_t lGetNumNaturalWonderVolcanoes(lua_State * L);
    // XP2 declaration 0x2cc6230
    static int32_t lGetNumActiveVolcanoes(lua_State * L);
    // XP2 declaration 0x2cc6260
    static int32_t lGetVolcanoTypeAtIndex(lua_State * L);
    // XP2 declaration 0x2cc62a0
    static int32_t lGetVolcanoType(lua_State * L);
    // XP2 declaration 0x2cc62f0
    static int32_t lGetVolcanoName(lua_State * L);
    // XP2 declaration 0x2cc6380
    static int32_t lGetVolcanoNameByType(lua_State * L);
    // XP2 declaration 0x2cc6410
    static int32_t lGetPercentVolcanoesActive(lua_State * L);
    // XP2 declaration 0x2cc6440
    static int32_t lGetNumEruptions(lua_State * L);
    // XP2 declaration 0x2cc6470
    static int32_t lGetTotalVolcanoes(lua_State * L);
    // XP2 declaration 0x2cc64a0
    static int32_t lGetNumNormalVolcanoes(lua_State * L);
    // XP2 declaration 0x2cc64e0
    static int32_t lGetNamedVolcanoes(lua_State * L);
    // XP2 declaration 0x2cc6790
    static int32_t lCanSufferEruption(lua_State * L);
    // XP2 declaration 0x2cc67f0
    static int32_t lIsActiveVolcano(lua_State * L);
    // XP2 declaration 0x2cc6850
    static int32_t lIsVolcanoErupting(lua_State * L);
    // XP2 declaration 0x2cc68e0
    static int32_t lIsAffectedByEruption(lua_State * L);
public:
    // Linux XP2 RVA 0x2ce9cd0
    static const char* GetInstanceName() { return "MapFeatureManager"; }
};

} // namespace GameCore::Lua
