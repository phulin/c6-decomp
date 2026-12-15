#include "GameCore/Lua/IMapAreaBuilder.hpp"

namespace GameCore::Lua {

// XP2 pending 0x2cc5540
GameCore::Map::Area::Builder * IMapAreaBuilder::GetInstance(lua_State *, int) {
    /* XP2 assembly
    0x2cc5540: push   rax
    0x2cc5541: call   1ec1860 <GameCore::Context::Globals::EditMap()@plt>
    0x2cc5546: mov    rdi,rax
    0x2cc5549: call   1fad6f0 <GameCore::Map::Instance::GetAreaBuilder()@plt>
    0x2cc554e: pop    rcx
    0x2cc554f: ret
    */
    xp2::unimplemented(0x2cc5540);
}

// Linux XP2 RVA 0x2cc5550
void IMapAreaBuilder::RegisterMembers(lua_State* L) {
    RegisterMethod(L, lRecalculate, "Recalculate");
    RegisterMethod(L, lCalculate, "Calculate");
}

// Linux XP2 RVA 0x2ce9360
const char* IMapAreaBuilder::GetInstanceName() { return "AreaBuilder"; }

} // namespace GameCore::Lua
