#include "GameCore/Lua/IMapConfiguration.hpp"
#include "GameCore/Configuration/Map/Instance.hpp"
#include "lua_State.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Context/Instance.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cc5b40
const char * IMapConfiguration::GetInstanceName() { return "MapConfiguration"; }

// Linux XP2 RVA 0x2cc5b70
void IMapConfiguration::RegisterMembers(lua_State * L) {
    RegisterMethod(L, lGetValue, "GetValue");
}

// Linux XP2 RVA 0x2cc5b50
const Configuration::Map::Instance* IMapConfiguration::GetInstance(lua_State*, int) {
    return &Context::Globals::GetContext()->GetConfiguration().GetMapConfiguration();
}

} // namespace GameCore::Lua
