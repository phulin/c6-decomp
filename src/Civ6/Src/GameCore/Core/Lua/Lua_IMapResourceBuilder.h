#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Map::Resource { class Builder; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_StaticInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Lua {

class IMapResourceBuilder : public GameCore::Lua::StaticInstance<GameCore::Lua::IMapResourceBuilder, GameCore::Map::Resource::Builder> {
public:
    // XP2 declaration 0x2ce91e0
    static const char * GetInstanceName();
    // XP2 declaration 0x2ccabb0
    static GameCore::Map::Resource::Builder * GetInstance(lua_State *, int);
    // XP2 declaration 0x2ccabc0
    static void RegisterMembers(lua_State * L);
protected:
    // XP2 declaration 0x2ccac30
    static int32 lSetResourceType(lua_State * L);
    // XP2 declaration 0x2ccaca0
    static int32 lSetResourceCount(lua_State * L);
    // XP2 declaration 0x2ccad10
    static int32 lGetAdjacentResourceCount(lua_State * L);
    // XP2 declaration 0x2ccada0
    static int32 lChangeResourceCount(lua_State * L);
    // XP2 declaration 0x2ccadf0
    static int32 lCanHaveResource(lua_State * L);
};

} // namespace GameCore::Lua

namespace GameCore::Lua {
inline const char * IMapResourceBuilder::GetInstanceName() { return "ResourceBuilder"; }
}
