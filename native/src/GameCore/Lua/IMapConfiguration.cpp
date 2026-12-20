#include "GameCore/Lua/IMapConfiguration.hpp"
#include "GameCore/Configuration/Map/Instance.hpp"
#include "lua_State.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cc5b40
const char * IMapConfiguration::GetInstanceName() { return "MapConfiguration"; }

// Linux XP2 RVA 0x2cc5b70
void IMapConfiguration::RegisterMembers(lua_State * L) {
    RegisterMethod(L, lGetValue, "GetValue");
}

} // namespace GameCore::Lua
