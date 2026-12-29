#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Map::River { class Manager; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_StaticInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Lua {

class IMapRiverManager : public GameCore::Lua::StaticInstance<GameCore::Lua::IMapRiverManager, GameCore::Map::River::Manager> {
public:
    // XP2 declaration 0x2ce9c50
    static const char * GetInstanceName();
    // XP2 declaration 0x2ccaeb0
    static void RegisterMembers(lua_State * L);
protected:
    // XP2 declaration 0x2ccb040
    static int32 lGetNumRivers(lua_State * L);
    // XP2 declaration 0x2ccb070
    static int32 lGetRiverTypeAtIndex(lua_State * L);
    // XP2 declaration 0x2ccb0b0
    static int32 lGetRiverIDAtIndex(lua_State * L);
    // XP2 declaration 0x2ccb0f0
    static int32 lGetRiverIndexByID(lua_State * L);
    // XP2 declaration 0x2ccb130
    static int32 lIsFlooded(lua_State * L);
    // XP2 declaration 0x2ccb390
    static int32 lGetRiverName(lua_State * L);
    // XP2 declaration 0x2ccb1e0
    static int32 lGetRiverType(lua_State * L);
    // XP2 declaration 0x2ccb290
    static int32 lGetRiverTypes(lua_State * L);
    // XP2 declaration 0x2ccb440
    static int32 lGetRiverNameByType(lua_State * L);
    // XP2 declaration 0x2ccb4d0
    static int32 lGetFloodplainLocation(lua_State * L);
    // XP2 declaration 0x2ccb540
    static int32 lGetFloodplainPlots(lua_State * L);
    // XP2 declaration 0x2ccb620
    static int32 lGetNumFloodableRivers(lua_State * L);
    // XP2 declaration 0x2ccb650
    static int32 lGetNumFloods(lua_State * L);
    // XP2 declaration 0x2ccb680
    static int32 lGetRiverForFloodplain(lua_State * L);
    // XP2 declaration 0x2ccb6e0
    static int32 lCanBeFlooded(lua_State * L);
    // XP2 declaration 0x2ccb740
    static int32 lEnumerateRivers(lua_State * L);
    // XP2 declaration 0x2ccb940
    static int32 lGetRiverByIndex(lua_State * L);
    // XP2 declaration 0x2ccb970
    static int32 lGetRiverByID(lua_State * L);
};

} // namespace GameCore::Lua

namespace GameCore::Lua {
inline const char * IMapRiverManager::GetInstanceName() { return "RiverManager"; }
}
