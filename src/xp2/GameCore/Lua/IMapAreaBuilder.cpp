#include "xp2/GameCore/Lua/IMapAreaBuilder.hpp"

namespace xp2::GameCore::Lua {

// XP2 pending 0x2cc5540
GameCore::Map::Area::Builder * IMapAreaBuilder::GetInstance(xp2::Type<"lua_State"> *, int) {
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

// XP2 pending 0x2cc5550
void IMapAreaBuilder::RegisterMembers(xp2::Type<"lua_State"> * L) {
    /* XP2 assembly
    0x2cc5550: push   rbx
    0x2cc5551: mov    rbx,rdi
    0x2cc5554: mov    rsi,QWORD PTR [rip+0xe4d845]        # 3b12da0 <GameCore::Lua::IMapAreaBuilder::lRecalculate(lua_State*)+0xe4d820>
    0x2cc555b: lea    rdx,[rip+0x2bb38e]        # 2f808f0 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x130>
    0x2cc5562: call   1f74940 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapAreaBuilder, GameCore::Map::Area::Builder>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2cc5567: mov    rsi,QWORD PTR [rip+0xe49492]        # 3b0ea00 <GameCore::Lua::IMapAreaBuilder::lCalculate(lua_State*)+0xe49460>
    0x2cc556e: lea    rdx,[rip+0x2bb387]        # 2f808fc <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x13c>
    0x2cc5575: mov    rdi,rbx
    0x2cc5578: pop    rbx
    0x2cc5579: jmp    1f74940 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapAreaBuilder, GameCore::Map::Area::Builder>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    */
    xp2::unimplemented(0x2cc5550);
}

// XP2 pending 0x2ce9360
const char * IMapAreaBuilder::GetInstanceName() {
    /* XP2 assembly
    0x2ce9360: lea    rax,[rip+0x299c2e]        # 2f82f95 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x695>
    0x2ce9367: ret
    */
    xp2::unimplemented(0x2ce9360);
}

} // namespace xp2::GameCore::Lua
