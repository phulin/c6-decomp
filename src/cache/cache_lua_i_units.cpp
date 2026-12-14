
#if 0 // XP2 scaffold
// GameCore::Cache::Lua::IUnits
// XP2 pending 0x27b5bc0
GameCore::Cache::Lua::IUnits::IUnits() {
    /* XP2 assembly
    0x27b5bc0: mov    rax,QWORD PTR [rip+0x1351fd9]        # 3b07ba0 <vtable for GameCore::Cache::Lua::IUnits+0x50030>
    0x27b5bc7: add    rax,0x10
    0x27b5bcb: mov    QWORD PTR [rdi],rax
    0x27b5bce: ret
    */
    throw "TODO: reconstruct 0x27b5bc0";
}
// XP2 pending 0x27b4b70
void GameCore::Cache::Lua::IUnits::Register(lua_State * L) {
    /* XP2 assembly
    0x27b4b70: push   r15
    0x27b4b72: push   r14
    0x27b4b74: push   rbx
    0x27b4b75: mov    r14,rdi
    0x27b4b78: mov    r15,QWORD PTR [rip+0x136c851]        # 3b213d0 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IUnits, GameCore::Cache::Map::UnitContainer>::ms_pkInitializer-0xe19a0>
    0x27b4b7f: cmp    QWORD PTR [r15],0x0
    0x27b4b83: jne    27b4bcd
    0x27b4b85: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x27b4b8a: lea    rdx,[rip+0x75fb5a]        # 2f146eb <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitTrade, GameCore::Cache::Unit::Trade>+0x4b>
    0x27b4b91: mov    edi,0x8
    0x27b4b96: mov    ecx,0x2b
    0x27b4b9b: mov    r8d,0x33
    0x27b4ba1: xor    r9d,r9d
    0x27b4ba4: mov    esi,eax
    0x27b4ba6: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x27b4bab: mov    rbx,rax
    0x27b4bae: mov    QWORD PTR [rbx],0x0
    0x27b4bb5: mov    rdi,rbx
    0x27b4bb8: call   1eda280 <GameCore::Cache::Lua::IUnits::IUnits()@plt>
    0x27b4bbd: mov    rdi,QWORD PTR [r15]
    0x27b4bc0: mov    QWORD PTR [r15],rbx
    0x27b4bc3: test   rdi,rdi
    0x27b4bc6: je     27b4bcd
    0x27b4bc8: call   1e79f60 <operator delete(void*)@plt>
    0x27b4bcd: mov    rdi,r14
    0x27b4bd0: pop    rbx
    0x27b4bd1: pop    r14
    0x27b4bd3: pop    r15
    0x27b4bd5: jmp    1ee6140 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IUnits, GameCore::Cache::Map::UnitContainer>::RegisterMethods(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x27b4b70";
}
// XP2 pending 0x27b5e10
const char * GameCore::Cache::Lua::IUnits::GetInstanceName() {
    /* XP2 assembly
    0x27b5e10: lea    rax,[rip+0x74e98f]        # 2f047a6 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x266>
    0x27b5e17: ret
    */
    throw "TODO: reconstruct 0x27b5e10";
}
// XP2 pending 0x27b4be0
GameCore::Cache::Map::UnitContainer * GameCore::Cache::Lua::IUnits::GetInstance(lua_State *, int) {
    /* XP2 assembly
    0x27b4be0: push   rax
    0x27b4be1: call   1f35400 <GameCore::Cache::Context::GetMap()@plt>
    0x27b4be6: mov    rcx,QWORD PTR [rax]
    0x27b4be9: mov    rdi,rax
    0x27b4bec: call   QWORD PTR [rcx+0xc0]
    0x27b4bf2: pop    rcx
    0x27b4bf3: ret
    */
    throw "TODO: reconstruct 0x27b4be0";
}
// XP2 pending 0x27b4c00
void GameCore::Cache::Lua::IUnits::RegisterMembers(lua_State * L) {
    /* XP2 assembly
    0x27b4c00: push   rbx
    0x27b4c01: mov    rbx,rsi
    0x27b4c04: mov    rsi,QWORD PTR [rip+0x135da25]        # 3b12630 <GameCore::Cache::Lua::IUnits::lAreUnitsInPlot(lua_State*)+0x135d920>
    0x27b4c0b: lea    rdx,[rip+0x75fb2c]        # 2f1473e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitTrade, GameCore::Cache::Unit::Trade>+0x9e>
    0x27b4c12: mov    rdi,rbx
    0x27b4c15: call   1eb15d0 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IUnits, GameCore::Cache::Map::UnitContainer>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x27b4c1a: mov    rsi,QWORD PTR [rip+0x136b4ff]        # 3b20120 <GameCore::Cache::Lua::IUnits::lAreUnitsInPlotLayerID(lua_State*)+0x136b3a0>
    0x27b4c21: lea    rdx,[rip+0x75fb25]        # 2f1474d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitTrade, GameCore::Cache::Unit::Trade>+0xad>
    0x27b4c28: mov    rdi,rbx
    0x27b4c2b: call   1eb15d0 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IUnits, GameCore::Cache::Map::UnitContainer>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x27b4c30: mov    rsi,QWORD PTR [rip+0x1358231]        # 3b0ce68 <GameCore::Cache::Lua::IUnits::lGetUnitCountInPlot(lua_State*)+0x1357ff8>
    0x27b4c37: lea    rdx,[rip+0x75fb25]        # 2f14763 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitTrade, GameCore::Cache::Unit::Trade>+0xc3>
    0x27b4c3e: mov    rdi,rbx
    0x27b4c41: call   1eb15d0 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IUnits, GameCore::Cache::Map::UnitContainer>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x27b4c46: mov    rsi,QWORD PTR [rip+0x1361d33]        # 3b16980 <GameCore::Cache::Lua::IUnits::lGetUnitByIndexInPlot(lua_State*)+0x1361aa0>
    0x27b4c4d: lea    rdx,[rip+0x75fb22]        # 2f14776 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitTrade, GameCore::Cache::Unit::Trade>+0xd6>
    0x27b4c54: mov    rdi,rbx
    0x27b4c57: call   1eb15d0 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IUnits, GameCore::Cache::Map::UnitContainer>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x27b4c5c: mov    rsi,QWORD PTR [rip+0x1367495]        # 3b1c0f8 <GameCore::Cache::Lua::IUnits::lGetUnitsInPlot(lua_State*)+0x1367128>
    0x27b4c63: lea    rdx,[rip+0x75fb21]        # 2f1478b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitTrade, GameCore::Cache::Unit::Trade>+0xeb>
    0x27b4c6a: mov    rdi,rbx
    0x27b4c6d: call   1eb15d0 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IUnits, GameCore::Cache::Map::UnitContainer>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x27b4c72: mov    rsi,QWORD PTR [rip+0x1356587]        # 3b0b200 <GameCore::Cache::Lua::IUnits::lGetPlayerUnitsInPlot(lua_State*)+0x13560f0>
    0x27b4c79: lea    rdx,[rip+0x75fb1a]        # 2f1479a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitTrade, GameCore::Cache::Unit::Trade>+0xfa>
    0x27b4c80: mov    rdi,rbx
    0x27b4c83: call   1eb15d0 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IUnits, GameCore::Cache::Map::UnitContainer>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x27b4c88: mov    rsi,QWORD PTR [rip+0x1366071]        # 3b1ad00 <GameCore::Cache::Lua::IUnits::lGetPlayerUnitsInPlotLayerID(lua_State*)+0x1365aa0>
    0x27b4c8f: lea    rdx,[rip+0x75fb19]        # 2f147af <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitTrade, GameCore::Cache::Unit::Trade>+0x10f>
    0x27b4c96: mov    rdi,rbx
    0x27b4c99: call   1eb15d0 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IUnits, GameCore::Cache::Map::UnitContainer>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x27b4c9e: mov    rsi,QWORD PTR [rip+0x135a993]        # 3b0f638 <GameCore::Cache::Lua::IUnits::lGetUnitsInPlotLayerID(lua_State*)+0x135a188>
    0x27b4ca5: lea    rdx,[rip+0x75fb1f]        # 2f147cb <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitTrade, GameCore::Cache::Unit::Trade>+0x12b>
    0x27b4cac: mov    rdi,rbx
    0x27b4caf: call   1eb15d0 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IUnits, GameCore::Cache::Map::UnitContainer>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x27b4cb4: mov    rsi,QWORD PTR [rip+0x1358bfd]        # 3b0d8b8 <GameCore::Cache::Lua::IUnits::lGetUnitsInPlotLayerIndex(lua_State*)+0x13581d8>
    0x27b4cbb: lea    rdx,[rip+0x75fb1f]        # 2f147e1 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitTrade, GameCore::Cache::Unit::Trade>+0x141>
    0x27b4cc2: mov    rdi,rbx
    0x27b4cc5: call   1eb15d0 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IUnits, GameCore::Cache::Map::UnitContainer>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x27b4cca: mov    rsi,QWORD PTR [rip+0x136bd87]        # 3b20a58 <GameCore::Cache::Lua::IUnits::lGetUnitCountInPlotLayerID(lua_State*)+0x136b138>
    0x27b4cd1: lea    rdx,[rip+0x75fb22]        # 2f147fa <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitTrade, GameCore::Cache::Unit::Trade>+0x15a>
    0x27b4cd8: mov    rdi,rbx
    0x27b4cdb: call   1eb15d0 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IUnits, GameCore::Cache::Map::UnitContainer>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x27b4ce0: mov    rsi,QWORD PTR [rip+0x13641a1]        # 3b18e88 <GameCore::Cache::Lua::IUnits::lGetUnitCountInPlotLayerIndex(lua_State*)+0x1363488>
    0x27b4ce7: lea    rdx,[rip+0x75fb26]        # 2f14814 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitTrade, GameCore::Cache::Unit::Trade>+0x174>
    0x27b4cee: mov    rdi,rbx
    0x27b4cf1: call   1eb15d0 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IUnits, GameCore::Cache::Map::UnitContainer>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    0x27b4cf6: mov    rsi,QWORD PTR [rip+0x136546b]        # 3b1a168 <GameCore::Cache::Lua::IUnits::lGetLayerCount(lua_State*)+0x1364658>
    0x27b4cfd: lea    rdx,[rip+0x75fb2d]        # 2f14831 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitTrade, GameCore::Cache::Unit::Trade>+0x191>
    0x27b4d04: mov    rdi,rbx
    0x27b4d07: pop    rbx
    0x27b4d08: jmp    1eb15d0 <GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IUnits, GameCore::Cache::Map::UnitContainer>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    */
    throw "TODO: reconstruct 0x27b4c00";
}
// XP2 pending 0x27b4d10
int32 GameCore::Cache::Lua::IUnits::lAreUnitsInPlot(lua_State * L) {
    /* XP2 assembly
    0x27b4d10: push   r14
    0x27b4d12: push   rbx
    0x27b4d13: push   rax
    0x27b4d14: mov    rbx,rdi
    0x27b4d17: mov    r14,rsp
    0x27b4d1a: mov    rdi,r14
    0x27b4d1d: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x27b4d22: mov    edx,0x1
    0x27b4d27: xor    ecx,ecx
    0x27b4d29: xor    r8d,r8d
    0x27b4d2c: mov    rdi,rbx
    0x27b4d2f: mov    rsi,r14
    0x27b4d32: call   1f773c0 <GameCore::Cache::Lua::Utility::GetPlotLocation(lua_State*, GameCore::PlotCoord*, int, int, int*)@plt>
    0x27b4d37: test   al,al
    0x27b4d39: je     27b4d61
    0x27b4d3b: call   1f35400 <GameCore::Cache::Context::GetMap()@plt>
    0x27b4d40: mov    rcx,QWORD PTR [rax]
    0x27b4d43: mov    rdi,rax
    0x27b4d46: call   QWORD PTR [rcx+0xc0]
    0x27b4d4c: mov    rsi,rsp
    0x27b4d4f: mov    rdi,rax
    0x27b4d52: call   1f0c200 <GameCore::Map::UnitContainer::GetUnitCount(GameCore::PlotCoord const&) const@plt>
    0x27b4d57: xor    esi,esi
    0x27b4d59: test   eax,eax
    0x27b4d5b: setg   sil
    0x27b4d5f: jmp    27b4d63
    0x27b4d61: xor    esi,esi
    0x27b4d63: mov    rdi,rbx
    0x27b4d66: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x27b4d6b: mov    eax,0x1
    0x27b4d70: add    rsp,0x8
    0x27b4d74: pop    rbx
    0x27b4d75: pop    r14
    0x27b4d77: ret
    */
    throw "TODO: reconstruct 0x27b4d10";
}
// XP2 pending 0x27b4d80
int32 GameCore::Cache::Lua::IUnits::lAreUnitsInPlotLayerID(lua_State * L) {
    /* XP2 assembly
    0x27b4d80: push   rbp
    0x27b4d81: push   r15
    0x27b4d83: push   r14
    0x27b4d85: push   r12
    0x27b4d87: push   rbx
    0x27b4d88: sub    rsp,0x10
    0x27b4d8c: mov    r14,rdi
    0x27b4d8f: mov    rbx,rsp
    0x27b4d92: mov    rdi,rbx
    0x27b4d95: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x27b4d9a: lea    r8,[rsp+0xc]
    0x27b4d9f: mov    edx,0x1
    0x27b4da4: mov    ecx,0x1
    0x27b4da9: mov    rdi,r14
    0x27b4dac: mov    rsi,rbx
    0x27b4daf: call   1f773c0 <GameCore::Cache::Lua::Utility::GetPlotLocation(lua_State*, GameCore::PlotCoord*, int, int, int*)@plt>
    0x27b4db4: test   al,al
    0x27b4db6: je     27b4df6
    0x27b4db8: mov    esi,DWORD PTR [rsp+0xc]
    0x27b4dbc: mov    rdi,r14
    0x27b4dbf: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x27b4dc4: mov    ebp,eax
    0x27b4dc6: call   1f35400 <GameCore::Cache::Context::GetMap()@plt>
    0x27b4dcb: mov    rcx,QWORD PTR [rax]
    0x27b4dce: mov    rdi,rax
    0x27b4dd1: call   QWORD PTR [rcx+0xc0]
    0x27b4dd7: mov    r12,rax
    0x27b4dda: mov    rsi,rsp
    0x27b4ddd: cmp    ebp,0xffffffff
    0x27b4de0: je     27b4e12
    0x27b4de2: mov    rdi,r12
    0x27b4de5: mov    edx,ebp
    0x27b4de7: call   1f78c40 <GameCore::Map::UnitContainer::GetUnitCount(GameCore::PlotCoord const&, unsigned int) const@plt>
    0x27b4dec: xor    esi,esi
    0x27b4dee: test   eax,eax
    0x27b4df0: setg   sil
    0x27b4df4: jmp    27b4df8
    0x27b4df6: xor    esi,esi
    0x27b4df8: mov    rdi,r14
    0x27b4dfb: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x27b4e00: mov    eax,0x1
    0x27b4e05: add    rsp,0x10
    0x27b4e09: pop    rbx
    0x27b4e0a: pop    r12
    0x27b4e0c: pop    r14
    0x27b4e0e: pop    r15
    0x27b4e10: pop    rbp
    0x27b4e11: ret
    0x27b4e12: xor    ebp,ebp
    0x27b4e14: xor    edx,edx
    0x27b4e16: mov    rdi,r12
    0x27b4e19: call   1e3c3f0 <GameCore::Map::UnitContainer::GetUnits(GameCore::PlotCoord const&, unsigned int) const@plt>
    0x27b4e1e: mov    rdi,r12
    0x27b4e21: call   1f6ebd0 <GameCore::Map::UnitContainer::GetLayerCount() const@plt>
    0x27b4e26: test   eax,eax
    0x27b4e28: jle    27b4e66
    0x27b4e2a: xor    ebp,ebp
    0x27b4e2c: mov    r15,rsp
    0x27b4e2f: xor    ebx,ebx
    0x27b4e31: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x27b4e40: mov    rdi,r12
    0x27b4e43: mov    rsi,r15
    0x27b4e46: mov    edx,ebp
    0x27b4e48: call   1efbc80 <GameCore::Map::UnitContainer::GetUnitCountByIndex(GameCore::PlotCoord const&, int) const@plt>
    0x27b4e4d: add    ebx,eax
    0x27b4e4f: add    ebp,0x1
    0x27b4e52: mov    rdi,r12
    0x27b4e55: call   1f6ebd0 <GameCore::Map::UnitContainer::GetLayerCount() const@plt>
    0x27b4e5a: cmp    ebp,eax
    0x27b4e5c: jl     27b4e40
    0x27b4e5e: xor    ebp,ebp
    0x27b4e60: test   ebx,ebx
    0x27b4e62: setg   bpl
    0x27b4e66: mov    rdi,r14
    0x27b4e69: mov    esi,ebp
    0x27b4e6b: jmp    27b4dfb
    */
    throw "TODO: reconstruct 0x27b4d80";
}
// XP2 pending 0x27b4e70
int32 GameCore::Cache::Lua::IUnits::lGetUnitCountInPlot(lua_State * L) {
    /* XP2 assembly
    0x27b4e70: push   r14
    0x27b4e72: push   rbx
    0x27b4e73: push   rax
    0x27b4e74: mov    rbx,rdi
    0x27b4e77: mov    r14,rsp
    0x27b4e7a: mov    rdi,r14
    0x27b4e7d: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x27b4e82: mov    edx,0x1
    0x27b4e87: xor    ecx,ecx
    0x27b4e89: xor    r8d,r8d
    0x27b4e8c: mov    rdi,rbx
    0x27b4e8f: mov    rsi,r14
    0x27b4e92: call   1f773c0 <GameCore::Cache::Lua::Utility::GetPlotLocation(lua_State*, GameCore::PlotCoord*, int, int, int*)@plt>
    0x27b4e97: test   al,al
    0x27b4e99: je     27b4ebe
    0x27b4e9b: call   1f35400 <GameCore::Cache::Context::GetMap()@plt>
    0x27b4ea0: mov    rcx,QWORD PTR [rax]
    0x27b4ea3: mov    rdi,rax
    0x27b4ea6: call   QWORD PTR [rcx+0xc0]
    0x27b4eac: mov    rsi,rsp
    0x27b4eaf: mov    rdi,rax
    0x27b4eb2: call   1f0c200 <GameCore::Map::UnitContainer::GetUnitCount(GameCore::PlotCoord const&) const@plt>
    0x27b4eb7: mov    rdi,rbx
    0x27b4eba: mov    esi,eax
    0x27b4ebc: jmp    27b4ec3
    0x27b4ebe: xor    esi,esi
    0x27b4ec0: mov    rdi,rbx
    0x27b4ec3: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27b4ec8: mov    eax,0x1
    0x27b4ecd: add    rsp,0x8
    0x27b4ed1: pop    rbx
    0x27b4ed2: pop    r14
    0x27b4ed4: ret
    */
    throw "TODO: reconstruct 0x27b4e70";
}
// XP2 pending 0x27b4ee0
int32 GameCore::Cache::Lua::IUnits::lGetUnitByIndexInPlot(lua_State * L) {
    /* XP2 assembly
    0x27b4ee0: push   rbp
    0x27b4ee1: push   r15
    0x27b4ee3: push   r14
    0x27b4ee5: push   rbx
    0x27b4ee6: sub    rsp,0x18
    0x27b4eea: mov    r14,rdi
    0x27b4eed: lea    rbx,[rsp+0x10]
    0x27b4ef2: mov    rdi,rbx
    0x27b4ef5: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x27b4efa: lea    r8,[rsp+0xc]
    0x27b4eff: mov    edx,0x1
    0x27b4f04: mov    ecx,0x1
    0x27b4f09: mov    rdi,r14
    0x27b4f0c: mov    rsi,rbx
    0x27b4f0f: call   1f773c0 <GameCore::Cache::Lua::Utility::GetPlotLocation(lua_State*, GameCore::PlotCoord*, int, int, int*)@plt>
    0x27b4f14: test   al,al
    0x27b4f16: je     27b4fa8
    0x27b4f1c: mov    esi,DWORD PTR [rsp+0xc]
    0x27b4f20: mov    rdi,r14
    0x27b4f23: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x27b4f28: mov    r15d,eax
    0x27b4f2b: call   1f35400 <GameCore::Cache::Context::GetMap()@plt>
    0x27b4f30: mov    rcx,QWORD PTR [rax]
    0x27b4f33: mov    rdi,rax
    0x27b4f36: call   QWORD PTR [rcx+0xc0]
    0x27b4f3c: lea    rsi,[rsp+0x10]
    0x27b4f41: xor    ebx,ebx
    0x27b4f43: xor    edx,edx
    0x27b4f45: mov    rdi,rax
    0x27b4f48: call   1e3c3f0 <GameCore::Map::UnitContainer::GetUnits(GameCore::PlotCoord const&, unsigned int) const@plt>
    0x27b4f4d: mov    rbp,rax
    0x27b4f50: mov    rdi,rbp
    0x27b4f53: call   1f28b90 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::size() const@plt>
    0x27b4f58: cmp    r15d,eax
    0x27b4f5b: jae    27b4faa
    0x27b4f5d: movsxd rsi,r15d
    0x27b4f60: mov    rdi,rbp
    0x27b4f63: call   1ed8ec0 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::at(unsigned long) const@plt>
    0x27b4f68: mov    rbx,rax
    0x27b4f6b: mov    rdi,rbx
    0x27b4f6e: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x27b4f73: test   al,al
    0x27b4f75: je     27b4fa8
    0x27b4f77: mov    rdi,rbx
    0x27b4f7a: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x27b4f7f: mov    edi,eax
    0x27b4f81: call   1f389b0 <GameCore::Cache::Context::GetPlayer(GameCore::PlayerTypes)@plt>
    0x27b4f86: mov    rdi,rax
    0x27b4f89: call   1e5f520 <GameCore::Cache::Player::Instance::GetUnits() const@plt>
    0x27b4f8e: mov    rbp,rax
    0x27b4f91: mov    rdi,rbx
    0x27b4f94: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x27b4f99: mov    rdi,rbp
    0x27b4f9c: mov    esi,eax
    0x27b4f9e: call   1f8c6c0 <GameCore::Cache::Player::Units::Find(unsigned int) const@plt>
    0x27b4fa3: mov    rbx,rax
    0x27b4fa6: jmp    27b4faa
    0x27b4fa8: xor    ebx,ebx
    0x27b4faa: mov    rdi,r14
    0x27b4fad: mov    rsi,rbx
    0x27b4fb0: call   1e80e50 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::Push(lua_State*, GameCore::Cache::Unit::Instance*)@plt>
    0x27b4fb5: mov    eax,0x1
    0x27b4fba: add    rsp,0x18
    0x27b4fbe: pop    rbx
    0x27b4fbf: pop    r14
    0x27b4fc1: pop    r15
    0x27b4fc3: pop    rbp
    0x27b4fc4: ret
    */
    throw "TODO: reconstruct 0x27b4ee0";
}
// XP2 pending 0x27b4fd0
int32 GameCore::Cache::Lua::IUnits::lGetUnitsInPlot(lua_State * L) {
    /* XP2 assembly
    0x27b4fd0: push   rbp
    0x27b4fd1: push   r15
    0x27b4fd3: push   r14
    0x27b4fd5: push   r13
    0x27b4fd7: push   r12
    0x27b4fd9: push   rbx
    0x27b4fda: sub    rsp,0x78
    0x27b4fde: mov    r14,rdi
    0x27b4fe1: lea    rdi,[rsp+0x10]
    0x27b4fe6: call   1f231f0 <Types::Vector<GameCore::Cache::Unit::Instance*, Types::LinearAlloc::DefaultInline<GameCore::Cache::Unit::Instance*, 8u, 1u, 51u> >::Vector()@plt>
    0x27b4feb: mov    rdi,rsp
    0x27b4fee: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x27b4ff3: mov    rsi,rsp
    0x27b4ff6: mov    edx,0x1
    0x27b4ffb: xor    ecx,ecx
    0x27b4ffd: xor    r8d,r8d
    0x27b5000: mov    rdi,r14
    0x27b5003: call   1f773c0 <GameCore::Cache::Lua::Utility::GetPlotLocation(lua_State*, GameCore::PlotCoord*, int, int, int*)@plt>
    0x27b5008: test   al,al
    0x27b500a: je     27b50be
    0x27b5010: call   1f35400 <GameCore::Cache::Context::GetMap()@plt>
    0x27b5015: mov    rcx,QWORD PTR [rax]
    0x27b5018: mov    rdi,rax
    0x27b501b: call   QWORD PTR [rcx+0xc0]
    0x27b5021: mov    rsi,rsp
    0x27b5024: xor    edx,edx
    0x27b5026: mov    rdi,rax
    0x27b5029: call   1e3c3f0 <GameCore::Map::UnitContainer::GetUnits(GameCore::PlotCoord const&, unsigned int) const@plt>
    0x27b502e: mov    r15,rax
    0x27b5031: mov    rdi,r15
    0x27b5034: call   1e20be0 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::begin() const@plt>
    0x27b5039: mov    rbx,rax
    0x27b503c: mov    rdi,r15
    0x27b503f: call   1fa7910 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::end() const@plt>
    0x27b5044: cmp    rbx,rax
    0x27b5047: je     27b50be
    0x27b5049: lea    r12,[rsp+0x10]
    0x27b504e: lea    r13,[rsp+0x8]
    0x27b5053: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x27b5060: mov    rdi,rbx
    0x27b5063: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x27b5068: test   al,al
    0x27b506a: je     27b50ad
    0x27b506c: mov    rdi,rbx
    0x27b506f: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x27b5074: mov    edi,eax
    0x27b5076: call   1f389b0 <GameCore::Cache::Context::GetPlayer(GameCore::PlayerTypes)@plt>
    0x27b507b: mov    rdi,rax
    0x27b507e: call   1e5f520 <GameCore::Cache::Player::Instance::GetUnits() const@plt>
    0x27b5083: mov    rbp,rax
    0x27b5086: mov    rdi,rbx
    0x27b5089: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x27b508e: mov    rdi,rbp
    0x27b5091: mov    esi,eax
    0x27b5093: call   1f8c6c0 <GameCore::Cache::Player::Units::Find(unsigned int) const@plt>
    0x27b5098: mov    QWORD PTR [rsp+0x8],rax
    0x27b509d: test   rax,rax
    0x27b50a0: je     27b50ad
    0x27b50a2: mov    rdi,r12
    0x27b50a5: mov    rsi,r13
    0x27b50a8: call   1ea0280 <Types::Vector<GameCore::Cache::Unit::Instance*, Types::LinearAlloc::DefaultInline<GameCore::Cache::Unit::Instance*, 8u, 1u, 51u> >::push_back(GameCore::Cache::Unit::Instance* const&)@plt>
    0x27b50ad: add    rbx,0x8
    0x27b50b1: mov    rdi,r15
    0x27b50b4: call   1fa7910 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::end() const@plt>
    0x27b50b9: cmp    rbx,rax
    0x27b50bc: jne    27b5060
    0x27b50be: lea    rsi,[rsp+0x10]
    0x27b50c3: mov    rdi,r14
    0x27b50c6: call   27b5b40 <GameCore::Cache::Lua::Push(lua_State*, Types::Vector<GameCore::Cache::Unit::Instance*, Types::LinearAlloc::DefaultInline<GameCore::Cache::Unit::Instance*, 8u, 1u, 51u> >&)>
    0x27b50cb: lea    rdi,[rsp+0x10]
    0x27b50d0: call   1ec9d20 <Types::Vector<GameCore::Cache::Unit::Instance*, Types::LinearAlloc::DefaultInline<GameCore::Cache::Unit::Instance*, 8u, 1u, 51u> >::~Vector()@plt>
    0x27b50d5: mov    eax,0x1
    0x27b50da: add    rsp,0x78
    0x27b50de: pop    rbx
    0x27b50df: pop    r12
    0x27b50e1: pop    r13
    0x27b50e3: pop    r14
    0x27b50e5: pop    r15
    0x27b50e7: pop    rbp
    0x27b50e8: ret
    0x27b50e9: jmp    27b50f3
    0x27b50eb: jmp    27b50f3
    0x27b50ed: jmp    27b50f3
    0x27b50ef: jmp    27b50f3
    0x27b50f1: jmp    27b50f3
    0x27b50f3: mov    rbx,rax
    0x27b50f6: lea    rdi,[rsp+0x10]
    0x27b50fb: call   1ec9d20 <Types::Vector<GameCore::Cache::Unit::Instance*, Types::LinearAlloc::DefaultInline<GameCore::Cache::Unit::Instance*, 8u, 1u, 51u> >::~Vector()@plt>
    0x27b5100: mov    rdi,rbx
    0x27b5103: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27b4fd0";
}
// XP2 pending 0x27b5110
int32 GameCore::Cache::Lua::IUnits::lGetPlayerUnitsInPlot(lua_State * L) {
    /* XP2 assembly
    0x27b5110: push   rbp
    0x27b5111: push   r15
    0x27b5113: push   r14
    0x27b5115: push   r13
    0x27b5117: push   r12
    0x27b5119: push   rbx
    0x27b511a: sub    rsp,0x78
    0x27b511e: mov    r15,rdi
    0x27b5121: lea    rdi,[rsp+0x10]
    0x27b5126: call   1f231f0 <Types::Vector<GameCore::Cache::Unit::Instance*, Types::LinearAlloc::DefaultInline<GameCore::Cache::Unit::Instance*, 8u, 1u, 51u> >::Vector()@plt>
    0x27b512b: mov    esi,0x1
    0x27b5130: mov    rdi,r15
    0x27b5133: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x27b5138: mov    r14d,eax
    0x27b513b: mov    rdi,rsp
    0x27b513e: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x27b5143: mov    rsi,rsp
    0x27b5146: mov    edx,0x2
    0x27b514b: xor    ecx,ecx
    0x27b514d: xor    r8d,r8d
    0x27b5150: mov    rdi,r15
    0x27b5153: call   1f773c0 <GameCore::Cache::Lua::Utility::GetPlotLocation(lua_State*, GameCore::PlotCoord*, int, int, int*)@plt>
    0x27b5158: test   al,al
    0x27b515a: je     27b5211
    0x27b5160: call   1f35400 <GameCore::Cache::Context::GetMap()@plt>
    0x27b5165: mov    rcx,QWORD PTR [rax]
    0x27b5168: mov    rdi,rax
    0x27b516b: call   QWORD PTR [rcx+0xc0]
    0x27b5171: mov    rsi,rsp
    0x27b5174: xor    edx,edx
    0x27b5176: mov    rdi,rax
    0x27b5179: call   1e3c3f0 <GameCore::Map::UnitContainer::GetUnits(GameCore::PlotCoord const&, unsigned int) const@plt>
    0x27b517e: mov    rbp,rax
    0x27b5181: mov    rdi,rbp
    0x27b5184: call   1e20be0 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::begin() const@plt>
    0x27b5189: mov    rbx,rax
    0x27b518c: mov    rdi,rbp
    0x27b518f: call   1fa7910 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::end() const@plt>
    0x27b5194: cmp    rbx,rax
    0x27b5197: je     27b5211
    0x27b5199: lea    r13,[rsp+0x8]
    0x27b519e: xchg   ax,ax
    0x27b51a0: mov    rdi,rbx
    0x27b51a3: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x27b51a8: test   al,al
    0x27b51aa: je     27b5200
    0x27b51ac: mov    rdi,rbx
    0x27b51af: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x27b51b4: mov    edi,eax
    0x27b51b6: call   1f389b0 <GameCore::Cache::Context::GetPlayer(GameCore::PlayerTypes)@plt>
    0x27b51bb: mov    rdi,rax
    0x27b51be: call   1e5f520 <GameCore::Cache::Player::Instance::GetUnits() const@plt>
    0x27b51c3: mov    r12,rax
    0x27b51c6: mov    rdi,rbx
    0x27b51c9: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x27b51ce: mov    rdi,r12
    0x27b51d1: mov    esi,eax
    0x27b51d3: call   1f8c6c0 <GameCore::Cache::Player::Units::Find(unsigned int) const@plt>
    0x27b51d8: mov    QWORD PTR [rsp+0x8],rax
    0x27b51dd: test   rax,rax
    0x27b51e0: je     27b5200
    0x27b51e2: mov    rdi,rax
    0x27b51e5: call   1fb9268 <GameCore::Cache::Unit::Instance::GetOwner() const@plt>
    0x27b51ea: cmp    eax,r14d
    0x27b51ed: jne    27b5200
    0x27b51ef: lea    rdi,[rsp+0x10]
    0x27b51f4: mov    rsi,r13
    0x27b51f7: call   1ea0280 <Types::Vector<GameCore::Cache::Unit::Instance*, Types::LinearAlloc::DefaultInline<GameCore::Cache::Unit::Instance*, 8u, 1u, 51u> >::push_back(GameCore::Cache::Unit::Instance* const&)@plt>
    0x27b51fc: nop    DWORD PTR [rax+0x0]
    0x27b5200: add    rbx,0x8
    0x27b5204: mov    rdi,rbp
    0x27b5207: call   1fa7910 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::end() const@plt>
    0x27b520c: cmp    rbx,rax
    0x27b520f: jne    27b51a0
    0x27b5211: lea    rsi,[rsp+0x10]
    0x27b5216: mov    rdi,r15
    0x27b5219: call   27b5b40 <GameCore::Cache::Lua::Push(lua_State*, Types::Vector<GameCore::Cache::Unit::Instance*, Types::LinearAlloc::DefaultInline<GameCore::Cache::Unit::Instance*, 8u, 1u, 51u> >&)>
    0x27b521e: lea    rdi,[rsp+0x10]
    0x27b5223: call   1ec9d20 <Types::Vector<GameCore::Cache::Unit::Instance*, Types::LinearAlloc::DefaultInline<GameCore::Cache::Unit::Instance*, 8u, 1u, 51u> >::~Vector()@plt>
    0x27b5228: mov    eax,0x1
    0x27b522d: add    rsp,0x78
    0x27b5231: pop    rbx
    0x27b5232: pop    r12
    0x27b5234: pop    r13
    0x27b5236: pop    r14
    0x27b5238: pop    r15
    0x27b523a: pop    rbp
    0x27b523b: ret
    0x27b523c: jmp    27b5248
    0x27b523e: jmp    27b5248
    0x27b5240: jmp    27b5248
    0x27b5242: jmp    27b5248
    0x27b5244: jmp    27b5248
    0x27b5246: jmp    27b5248
    0x27b5248: mov    rbx,rax
    0x27b524b: lea    rdi,[rsp+0x10]
    0x27b5250: call   1ec9d20 <Types::Vector<GameCore::Cache::Unit::Instance*, Types::LinearAlloc::DefaultInline<GameCore::Cache::Unit::Instance*, 8u, 1u, 51u> >::~Vector()@plt>
    0x27b5255: mov    rdi,rbx
    0x27b5258: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27b5110";
}
// XP2 pending 0x27b5260
int32 GameCore::Cache::Lua::IUnits::lGetPlayerUnitsInPlotLayerID(lua_State * L) {
    /* XP2 assembly
    0x27b5260: push   rbp
    0x27b5261: push   r15
    0x27b5263: push   r14
    0x27b5265: push   r13
    0x27b5267: push   r12
    0x27b5269: push   rbx
    0x27b526a: sub    rsp,0x88
    0x27b5271: mov    r13,rdi
    0x27b5274: lea    rdi,[rsp+0x20]
    0x27b5279: call   1f231f0 <Types::Vector<GameCore::Cache::Unit::Instance*, Types::LinearAlloc::DefaultInline<GameCore::Cache::Unit::Instance*, 8u, 1u, 51u> >::Vector()@plt>
    0x27b527e: mov    esi,0x1
    0x27b5283: mov    rdi,r13
    0x27b5286: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x27b528b: mov    r14d,eax
    0x27b528e: lea    rdi,[rsp+0x8]
    0x27b5293: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x27b5298: lea    rsi,[rsp+0x8]
    0x27b529d: lea    r8,[rsp+0x1c]
    0x27b52a2: mov    edx,0x2
    0x27b52a7: mov    ecx,0x1
    0x27b52ac: mov    rdi,r13
    0x27b52af: call   1f773c0 <GameCore::Cache::Lua::Utility::GetPlotLocation(lua_State*, GameCore::PlotCoord*, int, int, int*)@plt>
    0x27b52b4: test   al,al
    0x27b52b6: je     27b5391
    0x27b52bc: mov    esi,DWORD PTR [rsp+0x1c]
    0x27b52c0: mov    rdi,r13
    0x27b52c3: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x27b52c8: mov    ebx,eax
    0x27b52ca: call   1f35400 <GameCore::Cache::Context::GetMap()@plt>
    0x27b52cf: mov    rcx,QWORD PTR [rax]
    0x27b52d2: mov    rdi,rax
    0x27b52d5: call   QWORD PTR [rcx+0xc0]
    0x27b52db: mov    rbp,rax
    0x27b52de: cmp    ebx,0xffffffff
    0x27b52e1: je     27b53bf
    0x27b52e7: mov    esi,DWORD PTR [rsp+0x8]
    0x27b52eb: mov    edx,DWORD PTR [rsp+0xc]
    0x27b52ef: mov    rdi,rbp
    0x27b52f2: mov    ecx,ebx
    0x27b52f4: call   1e38c70 <GameCore::Map::UnitContainer::GetUnits(int, int, unsigned int) const@plt>
    0x27b52f9: mov    rbp,rax
    0x27b52fc: mov    rdi,rbp
    0x27b52ff: call   1e20be0 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::begin() const@plt>
    0x27b5304: mov    rbx,rax
    0x27b5307: mov    rdi,rbp
    0x27b530a: call   1fa7910 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::end() const@plt>
    0x27b530f: cmp    rbx,rax
    0x27b5312: je     27b5391
    0x27b5318: lea    r12,[rsp+0x10]
    0x27b531d: nop    DWORD PTR [rax]
    0x27b5320: mov    rdi,rbx
    0x27b5323: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x27b5328: test   al,al
    0x27b532a: je     27b5380
    0x27b532c: mov    rdi,rbx
    0x27b532f: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x27b5334: mov    edi,eax
    0x27b5336: call   1f389b0 <GameCore::Cache::Context::GetPlayer(GameCore::PlayerTypes)@plt>
    0x27b533b: mov    rdi,rax
    0x27b533e: call   1e5f520 <GameCore::Cache::Player::Instance::GetUnits() const@plt>
    0x27b5343: mov    r15,rax
    0x27b5346: mov    rdi,rbx
    0x27b5349: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x27b534e: mov    rdi,r15
    0x27b5351: mov    esi,eax
    0x27b5353: call   1f8c6c0 <GameCore::Cache::Player::Units::Find(unsigned int) const@plt>
    0x27b5358: mov    QWORD PTR [rsp+0x10],rax
    0x27b535d: test   rax,rax
    0x27b5360: je     27b5380
    0x27b5362: mov    rdi,rax
    0x27b5365: call   1fb9268 <GameCore::Cache::Unit::Instance::GetOwner() const@plt>
    0x27b536a: cmp    eax,r14d
    0x27b536d: jne    27b5380
    0x27b536f: lea    rdi,[rsp+0x20]
    0x27b5374: mov    rsi,r12
    0x27b5377: call   1ea0280 <Types::Vector<GameCore::Cache::Unit::Instance*, Types::LinearAlloc::DefaultInline<GameCore::Cache::Unit::Instance*, 8u, 1u, 51u> >::push_back(GameCore::Cache::Unit::Instance* const&)@plt>
    0x27b537c: nop    DWORD PTR [rax+0x0]
    0x27b5380: add    rbx,0x8
    0x27b5384: mov    rdi,rbp
    0x27b5387: call   1fa7910 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::end() const@plt>
    0x27b538c: cmp    rbx,rax
    0x27b538f: jne    27b5320
    0x27b5391: lea    rsi,[rsp+0x20]
    0x27b5396: mov    rdi,r13
    0x27b5399: call   27b5b40 <GameCore::Cache::Lua::Push(lua_State*, Types::Vector<GameCore::Cache::Unit::Instance*, Types::LinearAlloc::DefaultInline<GameCore::Cache::Unit::Instance*, 8u, 1u, 51u> >&)>
    0x27b539e: lea    rdi,[rsp+0x20]
    0x27b53a3: call   1ec9d20 <Types::Vector<GameCore::Cache::Unit::Instance*, Types::LinearAlloc::DefaultInline<GameCore::Cache::Unit::Instance*, 8u, 1u, 51u> >::~Vector()@plt>
    0x27b53a8: mov    eax,0x1
    0x27b53ad: add    rsp,0x88
    0x27b53b4: pop    rbx
    0x27b53b5: pop    r12
    0x27b53b7: pop    r13
    0x27b53b9: pop    r14
    0x27b53bb: pop    r15
    0x27b53bd: pop    rbp
    0x27b53be: ret
    0x27b53bf: xor    ebx,ebx
    0x27b53c1: jmp    27b53da
    0x27b53c3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x27b53d0: mov    ebx,DWORD PTR [rsp+0x18]
    0x27b53d4: add    ebx,0x1
    0x27b53d7: mov    r14d,r15d
    0x27b53da: mov    rdi,rbp
    0x27b53dd: call   1f6ebd0 <GameCore::Map::UnitContainer::GetLayerCount() const@plt>
    0x27b53e2: cmp    ebx,eax
    0x27b53e4: jge    27b5391
    0x27b53e6: mov    esi,DWORD PTR [rsp+0x8]
    0x27b53ea: mov    edx,DWORD PTR [rsp+0xc]
    0x27b53ee: mov    rdi,rbp
    0x27b53f1: mov    ecx,ebx
    0x27b53f3: call   1f9db70 <GameCore::Map::UnitContainer::GetUnitsByIndex(int, int, int) const@plt>
    0x27b53f8: mov    r12,rax
    0x27b53fb: mov    DWORD PTR [rsp+0x18],ebx
    0x27b53ff: mov    rdi,r12
    0x27b5402: call   1e20be0 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::begin() const@plt>
    0x27b5407: mov    rbx,rax
    0x27b540a: mov    r15d,r14d
    0x27b540d: jmp    27b5414
    0x27b540f: nop
    0x27b5410: add    rbx,0x8
    0x27b5414: mov    rdi,r12
    0x27b5417: call   1fa7910 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::end() const@plt>
    0x27b541c: cmp    rbx,rax
    0x27b541f: je     27b53d0
    0x27b5421: mov    rdi,rbx
    0x27b5424: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x27b5429: test   al,al
    0x27b542b: je     27b5410
    0x27b542d: mov    rdi,rbx
    0x27b5430: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x27b5435: mov    edi,eax
    0x27b5437: call   1f389b0 <GameCore::Cache::Context::GetPlayer(GameCore::PlayerTypes)@plt>
    0x27b543c: mov    rdi,rax
    0x27b543f: call   1e5f520 <GameCore::Cache::Player::Instance::GetUnits() const@plt>
    0x27b5444: mov    r14,rax
    0x27b5447: mov    rdi,rbx
    0x27b544a: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x27b544f: mov    rdi,r14
    0x27b5452: mov    esi,eax
    0x27b5454: call   1f8c6c0 <GameCore::Cache::Player::Units::Find(unsigned int) const@plt>
    0x27b5459: mov    QWORD PTR [rsp+0x10],rax
    0x27b545e: test   rax,rax
    0x27b5461: je     27b5410
    0x27b5463: mov    rdi,rax
    0x27b5466: call   1fb9268 <GameCore::Cache::Unit::Instance::GetOwner() const@plt>
    0x27b546b: cmp    eax,r15d
    0x27b546e: jne    27b5410
    0x27b5470: lea    rdi,[rsp+0x20]
    0x27b5475: lea    rsi,[rsp+0x10]
    0x27b547a: call   1ea0280 <Types::Vector<GameCore::Cache::Unit::Instance*, Types::LinearAlloc::DefaultInline<GameCore::Cache::Unit::Instance*, 8u, 1u, 51u> >::push_back(GameCore::Cache::Unit::Instance* const&)@plt>
    0x27b547f: jmp    27b5410
    0x27b5481: jmp    27b5499
    0x27b5483: jmp    27b5499
    0x27b5485: jmp    27b5499
    0x27b5487: jmp    27b5499
    0x27b5489: jmp    27b5499
    0x27b548b: jmp    27b5499
    0x27b548d: jmp    27b5499
    0x27b548f: jmp    27b5499
    0x27b5491: jmp    27b5499
    0x27b5493: jmp    27b5499
    0x27b5495: jmp    27b5499
    0x27b5497: jmp    27b5499
    0x27b5499: mov    rbx,rax
    0x27b549c: lea    rdi,[rsp+0x20]
    0x27b54a1: call   1ec9d20 <Types::Vector<GameCore::Cache::Unit::Instance*, Types::LinearAlloc::DefaultInline<GameCore::Cache::Unit::Instance*, 8u, 1u, 51u> >::~Vector()@plt>
    0x27b54a6: mov    rdi,rbx
    0x27b54a9: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27b5260";
}
// XP2 pending 0x27b54b0
int32 GameCore::Cache::Lua::IUnits::lGetUnitsInPlotLayerID(lua_State * L) {
    /* XP2 assembly
    0x27b54b0: push   rbp
    0x27b54b1: push   r15
    0x27b54b3: push   r14
    0x27b54b5: push   r13
    0x27b54b7: push   r12
    0x27b54b9: push   rbx
    0x27b54ba: sub    rsp,0x88
    0x27b54c1: mov    r15,rdi
    0x27b54c4: call   1f9c8e0 <GameCore::Cache::Lua::IUnits::GetInstance(lua_State*, int)@plt>
    0x27b54c9: lea    rdi,[rsp+0x20]
    0x27b54ce: call   1f231f0 <Types::Vector<GameCore::Cache::Unit::Instance*, Types::LinearAlloc::DefaultInline<GameCore::Cache::Unit::Instance*, 8u, 1u, 51u> >::Vector()@plt>
    0x27b54d3: lea    rdi,[rsp+0x8]
    0x27b54d8: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x27b54dd: lea    rsi,[rsp+0x8]
    0x27b54e2: lea    r8,[rsp+0x1c]
    0x27b54e7: mov    edx,0x1
    0x27b54ec: mov    ecx,0x1
    0x27b54f1: mov    rdi,r15
    0x27b54f4: call   1f773c0 <GameCore::Cache::Lua::Utility::GetPlotLocation(lua_State*, GameCore::PlotCoord*, int, int, int*)@plt>
    0x27b54f9: test   al,al
    0x27b54fb: je     27b55ce
    0x27b5501: mov    esi,DWORD PTR [rsp+0x1c]
    0x27b5505: mov    rdi,r15
    0x27b5508: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x27b550d: mov    ebx,eax
    0x27b550f: call   1f35400 <GameCore::Cache::Context::GetMap()@plt>
    0x27b5514: mov    rcx,QWORD PTR [rax]
    0x27b5517: mov    rdi,rax
    0x27b551a: call   QWORD PTR [rcx+0xc0]
    0x27b5520: mov    r14,rax
    0x27b5523: cmp    ebx,0xffffffff
    0x27b5526: je     27b55fc
    0x27b552c: mov    esi,DWORD PTR [rsp+0x8]
    0x27b5530: mov    edx,DWORD PTR [rsp+0xc]
    0x27b5534: mov    rdi,r14
    0x27b5537: mov    ecx,ebx
    0x27b5539: call   1e38c70 <GameCore::Map::UnitContainer::GetUnits(int, int, unsigned int) const@plt>
    0x27b553e: mov    r13,rax
    0x27b5541: mov    rdi,r13
    0x27b5544: call   1e20be0 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::begin() const@plt>
    0x27b5549: mov    rbx,rax
    0x27b554c: mov    rdi,r13
    0x27b554f: call   1fa7910 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::end() const@plt>
    0x27b5554: cmp    rbx,rax
    0x27b5557: je     27b55ce
    0x27b5559: lea    r14,[rsp+0x20]
    0x27b555e: lea    r12,[rsp+0x10]
    0x27b5563: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x27b5570: mov    rdi,rbx
    0x27b5573: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x27b5578: test   al,al
    0x27b557a: je     27b55bd
    0x27b557c: mov    rdi,rbx
    0x27b557f: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x27b5584: mov    edi,eax
    0x27b5586: call   1f389b0 <GameCore::Cache::Context::GetPlayer(GameCore::PlayerTypes)@plt>
    0x27b558b: mov    rdi,rax
    0x27b558e: call   1e5f520 <GameCore::Cache::Player::Instance::GetUnits() const@plt>
    0x27b5593: mov    rbp,rax
    0x27b5596: mov    rdi,rbx
    0x27b5599: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x27b559e: mov    rdi,rbp
    0x27b55a1: mov    esi,eax
    0x27b55a3: call   1f8c6c0 <GameCore::Cache::Player::Units::Find(unsigned int) const@plt>
    0x27b55a8: mov    QWORD PTR [rsp+0x10],rax
    0x27b55ad: test   rax,rax
    0x27b55b0: je     27b55bd
    0x27b55b2: mov    rdi,r14
    0x27b55b5: mov    rsi,r12
    0x27b55b8: call   1ea0280 <Types::Vector<GameCore::Cache::Unit::Instance*, Types::LinearAlloc::DefaultInline<GameCore::Cache::Unit::Instance*, 8u, 1u, 51u> >::push_back(GameCore::Cache::Unit::Instance* const&)@plt>
    0x27b55bd: add    rbx,0x8
    0x27b55c1: mov    rdi,r13
    0x27b55c4: call   1fa7910 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::end() const@plt>
    0x27b55c9: cmp    rbx,rax
    0x27b55cc: jne    27b5570
    0x27b55ce: lea    rsi,[rsp+0x20]
    0x27b55d3: mov    rdi,r15
    0x27b55d6: call   27b5b40 <GameCore::Cache::Lua::Push(lua_State*, Types::Vector<GameCore::Cache::Unit::Instance*, Types::LinearAlloc::DefaultInline<GameCore::Cache::Unit::Instance*, 8u, 1u, 51u> >&)>
    0x27b55db: lea    rdi,[rsp+0x20]
    0x27b55e0: call   1ec9d20 <Types::Vector<GameCore::Cache::Unit::Instance*, Types::LinearAlloc::DefaultInline<GameCore::Cache::Unit::Instance*, 8u, 1u, 51u> >::~Vector()@plt>
    0x27b55e5: mov    eax,0x1
    0x27b55ea: add    rsp,0x88
    0x27b55f1: pop    rbx
    0x27b55f2: pop    r12
    0x27b55f4: pop    r13
    0x27b55f6: pop    r14
    0x27b55f8: pop    r15
    0x27b55fa: pop    rbp
    0x27b55fb: ret
    0x27b55fc: xor    r13d,r13d
    0x27b55ff: jmp    27b5614
    0x27b5601: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x27b5610: add    r13d,0x1
    0x27b5614: mov    rdi,r14
    0x27b5617: call   1f6ebd0 <GameCore::Map::UnitContainer::GetLayerCount() const@plt>
    0x27b561c: cmp    r13d,eax
    0x27b561f: jge    27b55ce
    0x27b5621: mov    esi,DWORD PTR [rsp+0x8]
    0x27b5625: mov    edx,DWORD PTR [rsp+0xc]
    0x27b5629: mov    rdi,r14
    0x27b562c: mov    ecx,r13d
    0x27b562f: call   1f9db70 <GameCore::Map::UnitContainer::GetUnitsByIndex(int, int, int) const@plt>
    0x27b5634: mov    rbp,rax
    0x27b5637: mov    rdi,rbp
    0x27b563a: call   1e20be0 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::begin() const@plt>
    0x27b563f: mov    rbx,rax
    0x27b5642: jmp    27b5654
    0x27b5644: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x27b5650: add    rbx,0x8
    0x27b5654: mov    rdi,rbp
    0x27b5657: call   1fa7910 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::end() const@plt>
    0x27b565c: cmp    rbx,rax
    0x27b565f: je     27b5610
    0x27b5661: mov    rdi,rbx
    0x27b5664: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x27b5669: test   al,al
    0x27b566b: je     27b5650
    0x27b566d: mov    rdi,rbx
    0x27b5670: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x27b5675: mov    edi,eax
    0x27b5677: call   1f389b0 <GameCore::Cache::Context::GetPlayer(GameCore::PlayerTypes)@plt>
    0x27b567c: mov    rdi,rax
    0x27b567f: call   1e5f520 <GameCore::Cache::Player::Instance::GetUnits() const@plt>
    0x27b5684: mov    r12,rax
    0x27b5687: mov    rdi,rbx
    0x27b568a: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x27b568f: mov    rdi,r12
    0x27b5692: mov    esi,eax
    0x27b5694: call   1f8c6c0 <GameCore::Cache::Player::Units::Find(unsigned int) const@plt>
    0x27b5699: mov    QWORD PTR [rsp+0x10],rax
    0x27b569e: test   rax,rax
    0x27b56a1: je     27b5650
    0x27b56a3: lea    rdi,[rsp+0x20]
    0x27b56a8: lea    rsi,[rsp+0x10]
    0x27b56ad: call   1ea0280 <Types::Vector<GameCore::Cache::Unit::Instance*, Types::LinearAlloc::DefaultInline<GameCore::Cache::Unit::Instance*, 8u, 1u, 51u> >::push_back(GameCore::Cache::Unit::Instance* const&)@plt>
    0x27b56b2: jmp    27b5650
    0x27b56b4: jmp    27b56ca
    0x27b56b6: jmp    27b56ca
    0x27b56b8: jmp    27b56ca
    0x27b56ba: jmp    27b56ca
    0x27b56bc: jmp    27b56ca
    0x27b56be: jmp    27b56ca
    0x27b56c0: jmp    27b56ca
    0x27b56c2: jmp    27b56ca
    0x27b56c4: jmp    27b56ca
    0x27b56c6: jmp    27b56ca
    0x27b56c8: jmp    27b56ca
    0x27b56ca: mov    rbx,rax
    0x27b56cd: lea    rdi,[rsp+0x20]
    0x27b56d2: call   1ec9d20 <Types::Vector<GameCore::Cache::Unit::Instance*, Types::LinearAlloc::DefaultInline<GameCore::Cache::Unit::Instance*, 8u, 1u, 51u> >::~Vector()@plt>
    0x27b56d7: mov    rdi,rbx
    0x27b56da: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27b54b0";
}
// XP2 pending 0x27b56e0
int32 GameCore::Cache::Lua::IUnits::lGetUnitsInPlotLayerIndex(lua_State * L) {
    /* XP2 assembly
    0x27b56e0: push   rbp
    0x27b56e1: push   r15
    0x27b56e3: push   r14
    0x27b56e5: push   r13
    0x27b56e7: push   r12
    0x27b56e9: push   rbx
    0x27b56ea: sub    rsp,0x88
    0x27b56f1: mov    r12,rdi
    0x27b56f4: call   1f9c8e0 <GameCore::Cache::Lua::IUnits::GetInstance(lua_State*, int)@plt>
    0x27b56f9: lea    rdi,[rsp+0x20]
    0x27b56fe: call   1f231f0 <Types::Vector<GameCore::Cache::Unit::Instance*, Types::LinearAlloc::DefaultInline<GameCore::Cache::Unit::Instance*, 8u, 1u, 51u> >::Vector()@plt>
    0x27b5703: lea    rdi,[rsp+0x8]
    0x27b5708: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x27b570d: lea    rsi,[rsp+0x8]
    0x27b5712: lea    r8,[rsp+0x1c]
    0x27b5717: mov    edx,0x1
    0x27b571c: mov    ecx,0x1
    0x27b5721: mov    rdi,r12
    0x27b5724: call   1f773c0 <GameCore::Cache::Lua::Utility::GetPlotLocation(lua_State*, GameCore::PlotCoord*, int, int, int*)@plt>
    0x27b5729: test   al,al
    0x27b572b: je     27b58c4
    0x27b5731: mov    esi,DWORD PTR [rsp+0x1c]
    0x27b5735: mov    rdi,r12
    0x27b5738: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x27b573d: mov    ebp,eax
    0x27b573f: call   1f35400 <GameCore::Cache::Context::GetMap()@plt>
    0x27b5744: mov    rcx,QWORD PTR [rax]
    0x27b5747: mov    rdi,rax
    0x27b574a: call   QWORD PTR [rcx+0xc0]
    0x27b5750: mov    r14,rax
    0x27b5753: cmp    ebp,0xffffffff
    0x27b5756: je     27b5813
    0x27b575c: test   ebp,ebp
    0x27b575e: js     27b58c4
    0x27b5764: mov    rdi,r14
    0x27b5767: call   1f6ebd0 <GameCore::Map::UnitContainer::GetLayerCount() const@plt>
    0x27b576c: cmp    ebp,eax
    0x27b576e: jge    27b58c4
    0x27b5774: mov    esi,DWORD PTR [rsp+0x8]
    0x27b5778: mov    edx,DWORD PTR [rsp+0xc]
    0x27b577c: mov    rdi,r14
    0x27b577f: mov    ecx,ebp
    0x27b5781: call   1f9db70 <GameCore::Map::UnitContainer::GetUnitsByIndex(int, int, int) const@plt>
    0x27b5786: mov    r14,rax
    0x27b5789: mov    rdi,r14
    0x27b578c: call   1e20be0 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::begin() const@plt>
    0x27b5791: mov    rbp,rax
    0x27b5794: mov    rdi,r14
    0x27b5797: call   1fa7910 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::end() const@plt>
    0x27b579c: cmp    rbp,rax
    0x27b579f: je     27b58c4
    0x27b57a5: lea    r15,[rsp+0x20]
    0x27b57aa: lea    r13,[rsp+0x10]
    0x27b57af: nop
    0x27b57b0: mov    rdi,rbp
    0x27b57b3: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x27b57b8: test   al,al
    0x27b57ba: je     27b57fd
    0x27b57bc: mov    rdi,rbp
    0x27b57bf: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x27b57c4: mov    edi,eax
    0x27b57c6: call   1f389b0 <GameCore::Cache::Context::GetPlayer(GameCore::PlayerTypes)@plt>
    0x27b57cb: mov    rdi,rax
    0x27b57ce: call   1e5f520 <GameCore::Cache::Player::Instance::GetUnits() const@plt>
    0x27b57d3: mov    rbx,rax
    0x27b57d6: mov    rdi,rbp
    0x27b57d9: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x27b57de: mov    rdi,rbx
    0x27b57e1: mov    esi,eax
    0x27b57e3: call   1f8c6c0 <GameCore::Cache::Player::Units::Find(unsigned int) const@plt>
    0x27b57e8: mov    QWORD PTR [rsp+0x10],rax
    0x27b57ed: test   rax,rax
    0x27b57f0: je     27b57fd
    0x27b57f2: mov    rdi,r15
    0x27b57f5: mov    rsi,r13
    0x27b57f8: call   1ea0280 <Types::Vector<GameCore::Cache::Unit::Instance*, Types::LinearAlloc::DefaultInline<GameCore::Cache::Unit::Instance*, 8u, 1u, 51u> >::push_back(GameCore::Cache::Unit::Instance* const&)@plt>
    0x27b57fd: add    rbp,0x8
    0x27b5801: mov    rdi,r14
    0x27b5804: call   1fa7910 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::end() const@plt>
    0x27b5809: cmp    rbp,rax
    0x27b580c: jne    27b57b0
    0x27b580e: jmp    27b58c4
    0x27b5813: xor    r13d,r13d
    0x27b5816: jmp    27b5824
    0x27b5818: nop    DWORD PTR [rax+rax*1+0x0]
    0x27b5820: add    r13d,0x1
    0x27b5824: mov    rdi,r14
    0x27b5827: call   1f6ebd0 <GameCore::Map::UnitContainer::GetLayerCount() const@plt>
    0x27b582c: cmp    r13d,eax
    0x27b582f: jge    27b58c4
    0x27b5835: mov    esi,DWORD PTR [rsp+0x8]
    0x27b5839: mov    edx,DWORD PTR [rsp+0xc]
    0x27b583d: mov    rdi,r14
    0x27b5840: mov    ecx,r13d
    0x27b5843: call   1f9db70 <GameCore::Map::UnitContainer::GetUnitsByIndex(int, int, int) const@plt>
    0x27b5848: mov    rbp,rax
    0x27b584b: mov    rdi,rbp
    0x27b584e: call   1e20be0 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::begin() const@plt>
    0x27b5853: mov    r15,rax
    0x27b5856: jmp    27b5864
    0x27b5858: nop    DWORD PTR [rax+rax*1+0x0]
    0x27b5860: add    r15,0x8
    0x27b5864: mov    rdi,rbp
    0x27b5867: call   1fa7910 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::end() const@plt>
    0x27b586c: cmp    r15,rax
    0x27b586f: je     27b5820
    0x27b5871: mov    rdi,r15
    0x27b5874: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x27b5879: test   al,al
    0x27b587b: je     27b5860
    0x27b587d: mov    rdi,r15
    0x27b5880: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x27b5885: mov    edi,eax
    0x27b5887: call   1f389b0 <GameCore::Cache::Context::GetPlayer(GameCore::PlayerTypes)@plt>
    0x27b588c: mov    rdi,rax
    0x27b588f: call   1e5f520 <GameCore::Cache::Player::Instance::GetUnits() const@plt>
    0x27b5894: mov    rbx,rax
    0x27b5897: mov    rdi,r15
    0x27b589a: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x27b589f: mov    rdi,rbx
    0x27b58a2: mov    esi,eax
    0x27b58a4: call   1f8c6c0 <GameCore::Cache::Player::Units::Find(unsigned int) const@plt>
    0x27b58a9: mov    QWORD PTR [rsp+0x10],rax
    0x27b58ae: test   rax,rax
    0x27b58b1: je     27b5860
    0x27b58b3: lea    rdi,[rsp+0x20]
    0x27b58b8: lea    rsi,[rsp+0x10]
    0x27b58bd: call   1ea0280 <Types::Vector<GameCore::Cache::Unit::Instance*, Types::LinearAlloc::DefaultInline<GameCore::Cache::Unit::Instance*, 8u, 1u, 51u> >::push_back(GameCore::Cache::Unit::Instance* const&)@plt>
    0x27b58c2: jmp    27b5860
    0x27b58c4: lea    rsi,[rsp+0x20]
    0x27b58c9: mov    rdi,r12
    0x27b58cc: call   27b5b40 <GameCore::Cache::Lua::Push(lua_State*, Types::Vector<GameCore::Cache::Unit::Instance*, Types::LinearAlloc::DefaultInline<GameCore::Cache::Unit::Instance*, 8u, 1u, 51u> >&)>
    0x27b58d1: lea    rdi,[rsp+0x20]
    0x27b58d6: call   1ec9d20 <Types::Vector<GameCore::Cache::Unit::Instance*, Types::LinearAlloc::DefaultInline<GameCore::Cache::Unit::Instance*, 8u, 1u, 51u> >::~Vector()@plt>
    0x27b58db: mov    eax,0x1
    0x27b58e0: add    rsp,0x88
    0x27b58e7: pop    rbx
    0x27b58e8: pop    r12
    0x27b58ea: pop    r13
    0x27b58ec: pop    r14
    0x27b58ee: pop    r15
    0x27b58f0: pop    rbp
    0x27b58f1: ret
    0x27b58f2: jmp    27b5908
    0x27b58f4: jmp    27b5908
    0x27b58f6: jmp    27b5908
    0x27b58f8: jmp    27b5908
    0x27b58fa: jmp    27b5908
    0x27b58fc: jmp    27b5908
    0x27b58fe: jmp    27b5908
    0x27b5900: jmp    27b5908
    0x27b5902: jmp    27b5908
    0x27b5904: jmp    27b5908
    0x27b5906: jmp    27b5908
    0x27b5908: mov    rbx,rax
    0x27b590b: lea    rdi,[rsp+0x20]
    0x27b5910: call   1ec9d20 <Types::Vector<GameCore::Cache::Unit::Instance*, Types::LinearAlloc::DefaultInline<GameCore::Cache::Unit::Instance*, 8u, 1u, 51u> >::~Vector()@plt>
    0x27b5915: mov    rdi,rbx
    0x27b5918: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27b56e0";
}
// XP2 pending 0x27b5920
int32 GameCore::Cache::Lua::IUnits::lGetUnitCountInPlotLayerID(lua_State * L) {
    /* XP2 assembly
    0x27b5920: push   rbp
    0x27b5921: push   r15
    0x27b5923: push   r14
    0x27b5925: push   r12
    0x27b5927: push   rbx
    0x27b5928: sub    rsp,0x10
    0x27b592c: mov    r14,rdi
    0x27b592f: lea    rbx,[rsp+0x8]
    0x27b5934: mov    rdi,rbx
    0x27b5937: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x27b593c: lea    r8,[rsp+0x4]
    0x27b5941: mov    edx,0x1
    0x27b5946: mov    ecx,0x1
    0x27b594b: mov    rdi,r14
    0x27b594e: mov    rsi,rbx
    0x27b5951: call   1f773c0 <GameCore::Cache::Lua::Utility::GetPlotLocation(lua_State*, GameCore::PlotCoord*, int, int, int*)@plt>
    0x27b5956: test   al,al
    0x27b5958: je     27b5997
    0x27b595a: mov    esi,DWORD PTR [rsp+0x4]
    0x27b595e: mov    rdi,r14
    0x27b5961: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x27b5966: mov    ebx,eax
    0x27b5968: call   1f35400 <GameCore::Cache::Context::GetMap()@plt>
    0x27b596d: mov    rcx,QWORD PTR [rax]
    0x27b5970: mov    rdi,rax
    0x27b5973: call   QWORD PTR [rcx+0xc0]
    0x27b5979: mov    r15,rax
    0x27b597c: cmp    ebx,0xffffffff
    0x27b597f: je     27b599e
    0x27b5981: lea    rsi,[rsp+0x8]
    0x27b5986: mov    rdi,r15
    0x27b5989: mov    edx,ebx
    0x27b598b: call   1f78c40 <GameCore::Map::UnitContainer::GetUnitCount(GameCore::PlotCoord const&, unsigned int) const@plt>
    0x27b5990: mov    rdi,r14
    0x27b5993: mov    esi,eax
    0x27b5995: jmp    27b59e7
    0x27b5997: xor    esi,esi
    0x27b5999: mov    rdi,r14
    0x27b599c: jmp    27b59e7
    0x27b599e: mov    rdi,r15
    0x27b59a1: call   1f6ebd0 <GameCore::Map::UnitContainer::GetLayerCount() const@plt>
    0x27b59a6: test   eax,eax
    0x27b59a8: jle    27b59e0
    0x27b59aa: xor    ebx,ebx
    0x27b59ac: lea    r12,[rsp+0x8]
    0x27b59b1: xor    ebp,ebp
    0x27b59b3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x27b59c0: mov    rdi,r15
    0x27b59c3: mov    rsi,r12
    0x27b59c6: mov    edx,ebx
    0x27b59c8: call   1efbc80 <GameCore::Map::UnitContainer::GetUnitCountByIndex(GameCore::PlotCoord const&, int) const@plt>
    0x27b59cd: add    ebp,eax
    0x27b59cf: add    ebx,0x1
    0x27b59d2: mov    rdi,r15
    0x27b59d5: call   1f6ebd0 <GameCore::Map::UnitContainer::GetLayerCount() const@plt>
    0x27b59da: cmp    ebx,eax
    0x27b59dc: jl     27b59c0
    0x27b59de: jmp    27b59e2
    0x27b59e0: xor    ebp,ebp
    0x27b59e2: mov    rdi,r14
    0x27b59e5: mov    esi,ebp
    0x27b59e7: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27b59ec: mov    eax,0x1
    0x27b59f1: add    rsp,0x10
    0x27b59f5: pop    rbx
    0x27b59f6: pop    r12
    0x27b59f8: pop    r14
    0x27b59fa: pop    r15
    0x27b59fc: pop    rbp
    0x27b59fd: ret
    */
    throw "TODO: reconstruct 0x27b5920";
}
// XP2 pending 0x27b5a00
int32 GameCore::Cache::Lua::IUnits::lGetUnitCountInPlotLayerIndex(lua_State * L) {
    /* XP2 assembly
    0x27b5a00: push   rbp
    0x27b5a01: push   r15
    0x27b5a03: push   r14
    0x27b5a05: push   r12
    0x27b5a07: push   rbx
    0x27b5a08: sub    rsp,0x10
    0x27b5a0c: mov    r14,rdi
    0x27b5a0f: lea    rbx,[rsp+0x8]
    0x27b5a14: mov    rdi,rbx
    0x27b5a17: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x27b5a1c: lea    r8,[rsp+0x4]
    0x27b5a21: mov    edx,0x1
    0x27b5a26: mov    ecx,0x1
    0x27b5a2b: mov    rdi,r14
    0x27b5a2e: mov    rsi,rbx
    0x27b5a31: call   1f773c0 <GameCore::Cache::Lua::Utility::GetPlotLocation(lua_State*, GameCore::PlotCoord*, int, int, int*)@plt>
    0x27b5a36: test   al,al
    0x27b5a38: je     27b5a95
    0x27b5a3a: mov    esi,DWORD PTR [rsp+0x4]
    0x27b5a3e: mov    rdi,r14
    0x27b5a41: call   1ef7830 <luaL_checkinteger(lua_State*, int)@plt>
    0x27b5a46: mov    ebp,eax
    0x27b5a48: call   1f35400 <GameCore::Cache::Context::GetMap()@plt>
    0x27b5a4d: mov    rcx,QWORD PTR [rax]
    0x27b5a50: mov    rdi,rax
    0x27b5a53: call   QWORD PTR [rcx+0xc0]
    0x27b5a59: cmp    ebp,0xffffffff
    0x27b5a5c: je     27b5a9c
    0x27b5a5e: test   ebp,ebp
    0x27b5a60: js     27b5a95
    0x27b5a62: mov    rdi,rax
    0x27b5a65: call   1f6ebd0 <GameCore::Map::UnitContainer::GetLayerCount() const@plt>
    0x27b5a6a: cmp    ebp,eax
    0x27b5a6c: jge    27b5a95
    0x27b5a6e: call   1f35400 <GameCore::Cache::Context::GetMap()@plt>
    0x27b5a73: mov    rcx,QWORD PTR [rax]
    0x27b5a76: mov    rdi,rax
    0x27b5a79: call   QWORD PTR [rcx+0xc0]
    0x27b5a7f: lea    rsi,[rsp+0x8]
    0x27b5a84: mov    rdi,rax
    0x27b5a87: mov    edx,ebp
    0x27b5a89: call   1efbc80 <GameCore::Map::UnitContainer::GetUnitCountByIndex(GameCore::PlotCoord const&, int) const@plt>
    0x27b5a8e: mov    rdi,r14
    0x27b5a91: mov    esi,eax
    0x27b5a93: jmp    27b5af7
    0x27b5a95: xor    esi,esi
    0x27b5a97: mov    rdi,r14
    0x27b5a9a: jmp    27b5af7
    0x27b5a9c: call   1f35400 <GameCore::Cache::Context::GetMap()@plt>
    0x27b5aa1: mov    rcx,QWORD PTR [rax]
    0x27b5aa4: mov    rdi,rax
    0x27b5aa7: call   QWORD PTR [rcx+0xc0]
    0x27b5aad: mov    r15,rax
    0x27b5ab0: mov    rdi,r15
    0x27b5ab3: call   1f6ebd0 <GameCore::Map::UnitContainer::GetLayerCount() const@plt>
    0x27b5ab8: test   eax,eax
    0x27b5aba: jle    27b5af0
    0x27b5abc: xor    ebp,ebp
    0x27b5abe: lea    r12,[rsp+0x8]
    0x27b5ac3: xor    ebx,ebx
    0x27b5ac5: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x27b5ad0: mov    rdi,r15
    0x27b5ad3: mov    rsi,r12
    0x27b5ad6: mov    edx,ebp
    0x27b5ad8: call   1efbc80 <GameCore::Map::UnitContainer::GetUnitCountByIndex(GameCore::PlotCoord const&, int) const@plt>
    0x27b5add: add    ebx,eax
    0x27b5adf: add    ebp,0x1
    0x27b5ae2: mov    rdi,r15
    0x27b5ae5: call   1f6ebd0 <GameCore::Map::UnitContainer::GetLayerCount() const@plt>
    0x27b5aea: cmp    ebp,eax
    0x27b5aec: jl     27b5ad0
    0x27b5aee: jmp    27b5af2
    0x27b5af0: xor    ebx,ebx
    0x27b5af2: mov    rdi,r14
    0x27b5af5: mov    esi,ebx
    0x27b5af7: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27b5afc: mov    eax,0x1
    0x27b5b01: add    rsp,0x10
    0x27b5b05: pop    rbx
    0x27b5b06: pop    r12
    0x27b5b08: pop    r14
    0x27b5b0a: pop    r15
    0x27b5b0c: pop    rbp
    0x27b5b0d: ret
    */
    throw "TODO: reconstruct 0x27b5a00";
}
// XP2 pending 0x27b5b10
int32 GameCore::Cache::Lua::IUnits::lGetLayerCount(lua_State * L) {
    /* XP2 assembly
    0x27b5b10: push   rbx
    0x27b5b11: mov    rbx,rdi
    0x27b5b14: call   1f9c8e0 <GameCore::Cache::Lua::IUnits::GetInstance(lua_State*, int)@plt>
    0x27b5b19: mov    rdi,rax
    0x27b5b1c: call   1f6ebd0 <GameCore::Map::UnitContainer::GetLayerCount() const@plt>
    0x27b5b21: mov    rdi,rbx
    0x27b5b24: mov    esi,eax
    0x27b5b26: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27b5b2b: mov    eax,0x1
    0x27b5b30: pop    rbx
    0x27b5b31: ret
    */
    throw "TODO: reconstruct 0x27b5b10";
}
#endif // XP2 scaffold
