#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Map::Terrain { class Manager; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_StaticInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Lua {

class IMapTerrainManager : public GameCore::Lua::StaticInstance<GameCore::Lua::IMapTerrainManager, GameCore::Map::Terrain::Manager> {
public:
    // XP2 declaration 0x2ce9bd0
    static const char * GetInstanceName();
    // XP2 declaration 0x2cce6f0
    static void RegisterMembers(lua_State * L);
protected:
    // XP2 declaration 0x2cce7b0
    static int32 lIsFlooded(lua_State * L);
    // XP2 declaration 0x2cce810
    static int32 lIsSubmerged(lua_State * L);
    // XP2 declaration 0x2cce870
    static int32 lIsProtected(lua_State * L);
    // XP2 declaration 0x2cce8d0
    static int32 lGetCoastalLowlandType(lua_State * L);
    // XP2 declaration 0x2cce920
    static int32 lFloodCoast(lua_State * L);
    // XP2 declaration 0x2cce960
    static int32 lSubmergeCoast(lua_State * L);
    // XP2 declaration 0x2cce9a0
    static int32 lClearCoastalFlooding(lua_State * L);
};

} // namespace GameCore::Lua

namespace GameCore::Lua {
inline const char * IMapTerrainManager::GetInstanceName() { return "TerrainManager"; }
}
