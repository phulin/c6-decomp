#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Map::Area { class Container; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_StaticInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Lua {

class IMapAreas : public GameCore::Lua::StaticInstance<GameCore::Lua::IMapAreas, GameCore::Map::Area::Container> {
public:
    // XP2 declaration 0x2ce90e0
    static const char * GetInstanceName();
    // XP2 declaration 0x2cc5600
    static GameCore::Map::Area::Container * GetInstance(lua_State *, int);
    // XP2 declaration 0x2cc5620
    static void RegisterMembers(lua_State * L);
protected:
    // XP2 declaration 0x2cc56b0
    static int32 lMembers(lua_State * L);
    // XP2 declaration 0x2cc56d0
    static int32 lMembersAux(lua_State * L);
    // XP2 declaration 0x2cc5770
    static int32 lGetArea(lua_State * L);
    // XP2 declaration 0x2cc57d0
    static int32 lFindBiggestArea(lua_State * L);
    // XP2 declaration 0x2cc5830
    static int32 lGetCount(lua_State * L);
    // XP2 declaration 0x2cc5860
    static int32 lGetLandCount(lua_State * L);
};

} // namespace GameCore::Lua

namespace GameCore::Lua {
inline const char * IMapAreas::GetInstanceName() { return "Areas"; }
}
