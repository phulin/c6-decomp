#include "GameCore/Lua/IMapResourceBuilder.hpp"

namespace GameCore::Lua {

// XP2 pending 0x2ccabb0
GameCore::Map::Resource::Builder * IMapResourceBuilder::GetInstance(lua_State *, int) {
    /* XP2 assembly
    0x2ccabb0: push   rax
    0x2ccabb1: call   1ec1860 <GameCore::Context::Globals::EditMap()@plt>
    0x2ccabb6: mov    rdi,rax
    0x2ccabb9: call   1e90910 <GameCore::Map::Instance::GetResourceBuilder()@plt>
    0x2ccabbe: pop    rcx
    0x2ccabbf: ret
    */
    xp2::unimplemented(0x2ccabb0);
}

// Linux XP2 RVA 0x2ccabc0
void IMapResourceBuilder::RegisterMembers(lua_State* L) {
    RegisterMethod(L, lSetResourceType, "SetResourceType");
    RegisterMethod(L, lSetResourceCount, "SetResourceCount");
    RegisterMethod(L, lGetAdjacentResourceCount, "GetAdjacentResourceCount");
    RegisterMethod(L, lChangeResourceCount, "ChangeResourceCount");
    RegisterMethod(L, lCanHaveResource, "CanHaveResource");
}

// Linux XP2 RVA 0x2ce91e0
const char* IMapResourceBuilder::GetInstanceName() { return "ResourceBuilder"; }

} // namespace GameCore::Lua
