#include "GameCore/Lua/IMapResourceBuilder.hpp"
#include "GameCore/Map/Resource/Builder.hpp"
#include "lua_State.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ccabc0
void IMapResourceBuilder::RegisterMembers(lua_State * L) {
    RegisterMethod(L, lSetResourceType, "SetResourceType");
    RegisterMethod(L, lSetResourceCount, "SetResourceCount");
    RegisterMethod(L, lGetAdjacentResourceCount, "GetAdjacentResourceCount");
    RegisterMethod(L, lChangeResourceCount, "ChangeResourceCount");
    RegisterMethod(L, lCanHaveResource, "CanHaveResource");
}

// Linux XP2 RVA 0x2ce91e0
const char * IMapResourceBuilder::GetInstanceName() { return "ResourceBuilder"; }

} // namespace GameCore::Lua
