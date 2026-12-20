#include "GameCore/Lua/IMapTerrainManager.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Map/Terrain/Manager.hpp"
#include "GameCore/Scripting/Manager.hpp"
#include "lua_State.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ce9bd0
const char * IMapTerrainManager::GetInstanceName() { return "TerrainManager"; }

} // namespace GameCore::Lua
