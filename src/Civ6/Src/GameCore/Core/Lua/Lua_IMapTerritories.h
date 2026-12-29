#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Map::Territory { class Container; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_StaticInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Lua {

class IMapTerritories : public GameCore::Lua::StaticInstance<GameCore::Lua::IMapTerritories, GameCore::Map::Territory::Container> {
public:
    // XP2 declaration 0x2ce9e50
    static const char * GetInstanceName();
    // XP2 declaration 0x2cceac0
    static GameCore::Map::Territory::Container * GetInstance(lua_State *, int);
    // XP2 declaration 0x2ccead0
    static void RegisterMembers(lua_State * L);
protected:
    // XP2 declaration 0x2cceb40
    static int32 lMembers(lua_State * L);
    // XP2 declaration 0x2cceb60
    static int32 lMembersAux(lua_State * L);
    // XP2 declaration 0x2ccebf0
    static int32 lGetTerritory(lua_State * L);
    // XP2 declaration 0x2ccec40
    static int32 lGetTerritoryAt(lua_State * L);
    // XP2 declaration 0x2cceca0
    static int32 lGetCount(lua_State * L);
};

} // namespace GameCore::Lua

namespace GameCore::Lua {
inline const char * IMapTerritories::GetInstanceName() { return "Territories"; }
}
