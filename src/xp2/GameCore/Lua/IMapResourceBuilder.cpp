#include "xp2/GameCore/Lua/IMapResourceBuilder.hpp"

namespace xp2::GameCore::Lua {

// XP2 pending 0x2ccabb0
GameCore::Map::Resource::Builder * IMapResourceBuilder::GetInstance(xp2::Type<"lua_State"> *, int) {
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

// XP2 pending 0x2ccabc0
void IMapResourceBuilder::RegisterMembers(xp2::Type<"lua_State"> * L) {
    /* XP2 assembly
    0x2ccabc0: push   rbx
    0x2ccabc1: mov    rbx,rdi
    0x2ccabc4: mov    rsi,QWORD PTR [rip+0xe51ce5]        # 3b1c8b0 <GameCore::Lua::IMapResourceBuilder::lSetResourceType(lua_State*)+0xe51c80>
    0x2ccabcb: lea    rdx,[rip+0x2bd0e5]        # 2f87cb7 <GameSummaryRepository_CurrentVersion+0x647>
    0x2ccabd2: call   1e6dfb0 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapResourceBuilder, GameCore::Map::Resource::Builder>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2ccabd7: mov    rsi,QWORD PTR [rip+0xe478ca]        # 3b124a8 <GameCore::Lua::IMapResourceBuilder::lSetResourceCount(lua_State*)+0xe47808>
    0x2ccabde: lea    rdx,[rip+0x2b6495]        # 2f8107a <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x8ba>
    0x2ccabe5: mov    rdi,rbx
    0x2ccabe8: call   1e6dfb0 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapResourceBuilder, GameCore::Map::Resource::Builder>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2ccabed: mov    rsi,QWORD PTR [rip+0xe4ee84]        # 3b19a78 <GameCore::Lua::IMapResourceBuilder::lGetAdjacentResourceCount(lua_State*)+0xe4ed68>
    0x2ccabf4: lea    rdx,[rip+0x2b6490]        # 2f8108b <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x8cb>
    0x2ccabfb: mov    rdi,rbx
    0x2ccabfe: call   1e6dfb0 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapResourceBuilder, GameCore::Map::Resource::Builder>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2ccac03: mov    rsi,QWORD PTR [rip+0xe4c4ee]        # 3b170f8 <GameCore::Lua::IMapResourceBuilder::lChangeResourceCount(lua_State*)+0xe4c358>
    0x2ccac0a: lea    rdx,[rip+0x2b6493]        # 2f810a4 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x8e4>
    0x2ccac11: mov    rdi,rbx
    0x2ccac14: call   1e6dfb0 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapResourceBuilder, GameCore::Map::Resource::Builder>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x2ccac19: mov    rsi,QWORD PTR [rip+0xe50c50]        # 3b1b870 <GameCore::Lua::IMapResourceBuilder::lCanHaveResource(lua_State*)+0xe50a80>
    0x2ccac20: lea    rdx,[rip+0x2b6491]        # 2f810b8 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x8f8>
    0x2ccac27: mov    rdi,rbx
    0x2ccac2a: pop    rbx
    0x2ccac2b: jmp    1e6dfb0 <GameCore::Lua::StaticInstance<GameCore::Lua::IMapResourceBuilder, GameCore::Map::Resource::Builder>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    */
    xp2::unimplemented(0x2ccabc0);
}

// XP2 pending 0x2ce91e0
const char * IMapResourceBuilder::GetInstanceName() {
    /* XP2 assembly
    0x2ce91e0: lea    rax,[rip+0x299d82]        # 2f82f69 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x669>
    0x2ce91e7: ret
    */
    xp2::unimplemented(0x2ce91e0);
}

} // namespace xp2::GameCore::Lua
