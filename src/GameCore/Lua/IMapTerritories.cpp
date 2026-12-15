#include "GameCore/Lua/IMapTerritories.hpp"

namespace GameCore::Lua {

// XP2 pending 0x2cceac0
GameCore::Map::Territory::Container * IMapTerritories::GetInstance(lua_State *, int) {
    /* XP2 assembly
    0x2cceac0: push   rax
    0x2cceac1: call   1eb4000 <GameCore::Map::Territory::Container::Edit()@plt>
    0x2cceac6: pop    rcx
    0x2cceac7: ret
    */
    xp2::unimplemented(0x2cceac0);
}

// Linux XP2 RVA 0x2ccead0
void IMapTerritories::RegisterMembers(lua_State* L) {
    RegisterMethod(L, lMembers, "Members");
    RegisterMethod(L, lMembersAux, "MembersAux");
    RegisterMethod(L, lGetTerritory, "GetTerritory");
    RegisterMethod(L, lGetTerritoryAt, "GetTerritoryAt");
    RegisterMethod(L, lGetCount, "GetCount");
}

// XP2 pending 0x2cceb40
int32_t IMapTerritories::lMembers(lua_State * L) {
    /* XP2 assembly
    0x2cceb40: push   rax
    0x2cceb41: mov    rsi,QWORD PTR [rip+0xe3f9c8]        # 3b0e510 <GameCore::Lua::IMapTerritories::lMembersAux(lua_State*)+0xe3f9b0>
    0x2cceb48: lea    rcx,[rip+0x2b29cc]        # 2f8151b <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xd5b>
    0x2cceb4f: xor    edx,edx
    0x2cceb51: xor    r8d,r8d
    0x2cceb54: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2cceb59: mov    eax,0x1
    0x2cceb5e: pop    rcx
    0x2cceb5f: ret
    */
    xp2::unimplemented(0x2cceb40);
}

// XP2 pending 0x2cceb60
int32_t IMapTerritories::lMembersAux(lua_State * L) {
    /* XP2 assembly
    0x2cceb60: push   r14
    0x2cceb62: push   rbx
    0x2cceb63: push   rax
    0x2cceb64: mov    r14,rdi
    0x2cceb67: mov    DWORD PTR [rsp+0x4],0x0
    0x2cceb6f: mov    esi,0x2
    0x2cceb74: call   1eed1b0 <lua_type(lua_State*, int)@plt>
    0x2cceb79: test   eax,eax
    0x2cceb7b: jle    2cceba4
    0x2cceb7d: mov    esi,0x2
    0x2cceb82: mov    rdi,r14
    0x2cceb85: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cceb8a: mov    DWORD PTR [rsp+0x4],eax
    0x2cceb8e: call   1e41050 <GameCore::Lua::IMapTerritories::GetInstance(lua_State*, int)@plt>
    0x2cceb93: lea    rsi,[rsp+0x4]
    0x2cceb98: xor    edx,edx
    0x2cceb9a: mov    rdi,rax
    0x2cceb9d: call   1e5dad0 <GameCore::Map::Territory::Container::Next(int*, bool)@plt>
    0x2cceba2: jmp    2ccebb8
    0x2cceba4: call   1e41050 <GameCore::Lua::IMapTerritories::GetInstance(lua_State*, int)@plt>
    0x2cceba9: lea    rsi,[rsp+0x4]
    0x2ccebae: xor    edx,edx
    0x2ccebb0: mov    rdi,rax
    0x2ccebb3: call   1f54780 <GameCore::Map::Territory::Container::First(int*, bool)@plt>
    0x2ccebb8: mov    rbx,rax
    0x2ccebbb: test   rbx,rbx
    0x2ccebbe: je     2ccebde
    0x2ccebc0: mov    esi,DWORD PTR [rsp+0x4]
    0x2ccebc4: mov    rdi,r14
    0x2ccebc7: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ccebcc: mov    rdi,r14
    0x2ccebcf: mov    rsi,rbx
    0x2ccebd2: call   1f8c710 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapTerritory, GameCore::Map::Territory::Instance>::Push(lua_State*, GameCore::Map::Territory::Instance*)@plt>
    0x2ccebd7: mov    eax,0x2
    0x2ccebdc: jmp    2ccebe0
    0x2ccebde: xor    eax,eax
    0x2ccebe0: add    rsp,0x8
    0x2ccebe4: pop    rbx
    0x2ccebe5: pop    r14
    0x2ccebe7: ret
    */
    xp2::unimplemented(0x2cceb60);
}

// XP2 pending 0x2ccebf0
int32_t IMapTerritories::lGetTerritory(lua_State * L) {
    /* XP2 assembly
    0x2ccebf0: push   rbp
    0x2ccebf1: push   r14
    0x2ccebf3: push   rbx
    0x2ccebf4: mov    rbx,rdi
    0x2ccebf7: mov    r14d,0x1
    0x2ccebfd: mov    esi,0x1
    0x2ccec02: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ccec07: mov    ebp,eax
    0x2ccec09: call   1e41050 <GameCore::Lua::IMapTerritories::GetInstance(lua_State*, int)@plt>
    0x2ccec0e: mov    rdi,rax
    0x2ccec11: mov    esi,ebp
    0x2ccec13: call   1e97900 <GameCore::Map::Territory::Container::Get(unsigned int)@plt>
    0x2ccec18: test   rax,rax
    0x2ccec1b: je     2ccec2a
    0x2ccec1d: mov    rdi,rbx
    0x2ccec20: mov    rsi,rax
    0x2ccec23: call   1f8c710 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapTerritory, GameCore::Map::Territory::Instance>::Push(lua_State*, GameCore::Map::Territory::Instance*)@plt>
    0x2ccec28: jmp    2ccec2d
    0x2ccec2a: xor    r14d,r14d
    0x2ccec2d: mov    eax,r14d
    0x2ccec30: pop    rbx
    0x2ccec31: pop    r14
    0x2ccec33: pop    rbp
    0x2ccec34: ret
    */
    xp2::unimplemented(0x2ccebf0);
}

// XP2 pending 0x2ccec40
int32_t IMapTerritories::lGetTerritoryAt(lua_State * L) {
    /* XP2 assembly
    0x2ccec40: push   r14
    0x2ccec42: push   rbx
    0x2ccec43: push   rax
    0x2ccec44: mov    rbx,rdi
    0x2ccec47: xor    r14d,r14d
    0x2ccec4a: lea    rsi,[rsp+0x4]
    0x2ccec4f: mov    edx,0x1
    0x2ccec54: xor    ecx,ecx
    0x2ccec56: xor    r8d,r8d
    0x2ccec59: call   1e48550 <GameCore::Lua::Utility::GetPlotIndex(lua_State*, int*, int, int, int*)@plt>
    0x2ccec5e: test   al,al
    0x2ccec60: je     2ccec89
    0x2ccec62: call   1e41050 <GameCore::Lua::IMapTerritories::GetInstance(lua_State*, int)@plt>
    0x2ccec67: mov    esi,DWORD PTR [rsp+0x4]
    0x2ccec6b: mov    rdi,rax
    0x2ccec6e: call   1f34f60 <GameCore::Map::Territory::Container::GetAtPlot(int) const@plt>
    0x2ccec73: test   rax,rax
    0x2ccec76: je     2ccec89
    0x2ccec78: mov    rdi,rbx
    0x2ccec7b: mov    rsi,rax
    0x2ccec7e: call   1f8c710 <GameCore::Lua::ScopedInstance<GameCore::Lua::IMapTerritory, GameCore::Map::Territory::Instance>::Push(lua_State*, GameCore::Map::Territory::Instance*)@plt>
    0x2ccec83: mov    r14d,0x1
    0x2ccec89: mov    eax,r14d
    0x2ccec8c: add    rsp,0x8
    0x2ccec90: pop    rbx
    0x2ccec91: pop    r14
    0x2ccec93: ret
    */
    xp2::unimplemented(0x2ccec40);
}

// XP2 pending 0x2cceca0
int32_t IMapTerritories::lGetCount(lua_State * L) {
    /* XP2 assembly
    0x2cceca0: push   rbx
    0x2cceca1: mov    rbx,rdi
    0x2cceca4: call   1e41050 <GameCore::Lua::IMapTerritories::GetInstance(lua_State*, int)@plt>
    0x2cceca9: mov    rdi,rax
    0x2ccecac: call   1e57360 <GameCore::Map::Territory::Container::GetCount() const@plt>
    0x2ccecb1: mov    rdi,rbx
    0x2ccecb4: mov    esi,eax
    0x2ccecb6: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ccecbb: mov    eax,0x1
    0x2ccecc0: pop    rbx
    0x2ccecc1: ret
    */
    xp2::unimplemented(0x2cceca0);
}

// Linux XP2 RVA 0x2ce9e50
const char* IMapTerritories::GetInstanceName() { return "Territories"; }

} // namespace GameCore::Lua
