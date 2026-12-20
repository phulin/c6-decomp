#include "GameCore/Lua/IMapTerrainManager.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Map/Terrain/Manager.hpp"
#include "GameCore/Scripting/Manager.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/StaticInstance.inl"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ce9bd0
const char * IMapTerrainManager::GetInstanceName() { return "TerrainManager"; }

// Linux XP2 RVA 0x2cce6f0
void IMapTerrainManager::RegisterMembers(lua_State* L) {
    RegisterMethod(L, lIsFlooded, "IsFlooded");
    RegisterMethod(L, lIsSubmerged, "IsSubmerged");
    RegisterMethod(L, lIsProtected, "IsProtected");
    RegisterMethod(L, lGetCoastalLowlandType, "GetCoastalLowlandType");
    if (GameCore::Scripting::Manager::GetInstance().IsGameCoreState(L)) {
        RegisterMethod(L, lFloodCoast, "FloodCoast");
        RegisterMethod(L, lSubmergeCoast, "SubmergeCoast");
        RegisterMethod(L, lClearCoastalFlooding, "ClearCoastalFlooding");
    }
}

} // namespace GameCore::Lua
