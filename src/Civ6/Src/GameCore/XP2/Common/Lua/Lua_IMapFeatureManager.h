#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Map::Feature { class Manager; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_StaticInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Lua {

class IMapFeatureManager : public GameCore::Lua::StaticInstance<GameCore::Lua::IMapFeatureManager, GameCore::Map::Feature::Manager> {
public:
    // XP2 declaration 0x2ce9cd0
    static const char * GetInstanceName();
    // XP2 declaration 0x2cc5fd0
    static GameCore::Map::Feature::Manager * GetInstance(lua_State *, int);
    // XP2 declaration 0x2cc5fe0
    static void RegisterMembers(lua_State * L);
protected:
    // XP2 declaration 0x2cc6170
    static int32 lIsVolcano(lua_State * L);
    // XP2 declaration 0x2cc61d0
    static int32 lGetNumVolcanoes(lua_State * L);
    // XP2 declaration 0x2cc6200
    static int32 lGetNumNaturalWonderVolcanoes(lua_State * L);
    // XP2 declaration 0x2cc6230
    static int32 lGetNumActiveVolcanoes(lua_State * L);
    // XP2 declaration 0x2cc6260
    static int32 lGetVolcanoTypeAtIndex(lua_State * L);
    // XP2 declaration 0x2cc62a0
    static int32 lGetVolcanoType(lua_State * L);
    // XP2 declaration 0x2cc62f0
    static int32 lGetVolcanoName(lua_State * L);
    // XP2 declaration 0x2cc6380
    static int32 lGetVolcanoNameByType(lua_State * L);
    // XP2 declaration 0x2cc6410
    static int32 lGetPercentVolcanoesActive(lua_State * L);
    // XP2 declaration 0x2cc6440
    static int32 lGetNumEruptions(lua_State * L);
    // XP2 declaration 0x2cc6470
    static int32 lGetTotalVolcanoes(lua_State * L);
    // XP2 declaration 0x2cc64a0
    static int32 lGetNumNormalVolcanoes(lua_State * L);
    // XP2 declaration 0x2cc64e0
    static int32 lGetNamedVolcanoes(lua_State * L);
    // XP2 declaration 0x2cc6790
    static int32 lCanSufferEruption(lua_State * L);
    // XP2 declaration 0x2cc67f0
    static int32 lIsActiveVolcano(lua_State * L);
    // XP2 declaration 0x2cc6850
    static int32 lIsVolcanoErupting(lua_State * L);
    // XP2 declaration 0x2cc68e0
    static int32 lIsAffectedByEruption(lua_State * L);
};

} // namespace GameCore::Lua

namespace GameCore::Lua {
inline const char * IMapFeatureManager::GetInstanceName() { return "MapFeatureManager"; }
}
