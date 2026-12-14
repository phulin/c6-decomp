
#if 0 // XP2 scaffold
// GameCore::Lua::IWorldBuilderUnitManager
// XP2 pending 0x2d47db0
void GameCore::Lua::IWorldBuilderUnitManager::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x2d47db0: push   rbp
    0x2d47db1: push   rbx
    0x2d47db2: push   rax
    0x2d47db3: mov    ebp,esi
    0x2d47db5: mov    rbx,rdi
    0x2d47db8: mov    rsi,QWORD PTR [rip+0xdd1041]        # 3b18e00 <GameCore::Lua::IWorldBuilderUnitManager::lCreate(lua_State*)+0xdd0f90>
    0x2d47dbf: lea    rcx,[rip+0x236fb6]        # 2f7ed7c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameFalloutManager, GameCore::Game::Fallout::Manager>+0x5c>
    0x2d47dc6: xor    edx,edx
    0x2d47dc8: xor    r8d,r8d
    0x2d47dcb: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2d47dd0: lea    rdx,[rip+0x236fa6]        # 2f7ed7d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameFalloutManager, GameCore::Game::Fallout::Manager>+0x5d>
    0x2d47dd7: mov    rdi,rbx
    0x2d47dda: mov    esi,ebp
    0x2d47ddc: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d47de1: mov    rsi,QWORD PTR [rip+0xdc3040]        # 3b0ae28 <GameCore::Lua::IWorldBuilderUnitManager::lRemove(lua_State*)+0xdc2ec8>
    0x2d47de8: lea    rcx,[rip+0x23f8c5]        # 2f876b4 <GameSummaryRepository_CurrentVersion+0x44>
    0x2d47def: xor    edx,edx
    0x2d47df1: xor    r8d,r8d
    0x2d47df4: mov    rdi,rbx
    0x2d47df7: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2d47dfc: lea    rdx,[rip+0x23f8b2]        # 2f876b5 <GameSummaryRepository_CurrentVersion+0x45>
    0x2d47e03: mov    rdi,rbx
    0x2d47e06: mov    esi,ebp
    0x2d47e08: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d47e0d: mov    rsi,QWORD PTR [rip+0xdd0cfc]        # 3b18b10 <GameCore::Lua::IWorldBuilderUnitManager::lRemoveAt(lua_State*)+0xdd0b40>
    0x2d47e14: lea    rcx,[rip+0x23f8a1]        # 2f876bc <GameSummaryRepository_CurrentVersion+0x4c>
    0x2d47e1b: xor    edx,edx
    0x2d47e1d: xor    r8d,r8d
    0x2d47e20: mov    rdi,rbx
    0x2d47e23: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2d47e28: lea    rdx,[rip+0x23f88e]        # 2f876bd <GameSummaryRepository_CurrentVersion+0x4d>
    0x2d47e2f: mov    rdi,rbx
    0x2d47e32: mov    esi,ebp
    0x2d47e34: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2d47e39: mov    rsi,QWORD PTR [rip+0xdbf1d0]        # 3b07010 <GameCore::Lua::IWorldBuilderUnitManager::lRemoveAll(lua_State*)+0xdbef20>
    0x2d47e40: lea    rcx,[rip+0x23f87f]        # 2f876c6 <GameSummaryRepository_CurrentVersion+0x56>
    0x2d47e47: xor    edx,edx
    0x2d47e49: xor    r8d,r8d
    0x2d47e4c: mov    rdi,rbx
    0x2d47e4f: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2d47e54: lea    rdx,[rip+0x23f86c]        # 2f876c7 <GameSummaryRepository_CurrentVersion+0x57>
    0x2d47e5b: mov    rdi,rbx
    0x2d47e5e: mov    esi,ebp
    0x2d47e60: add    rsp,0x8
    0x2d47e64: pop    rbx
    0x2d47e65: pop    rbp
    0x2d47e66: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x2d47db0";
}
// XP2 pending 0x2d48140
void GameCore::Lua::IWorldBuilderUnitManager::HandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x2d48140: jmp    1e29920 <GameCore::Lua::ScopedInstance<GameCore::Lua::IWorldBuilderUnitManager, GameCore::WorldBuilder::Unit::Manager>::DefaultHandleMissingInstance(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2d48140";
}
// XP2 pending 0x2d42210
const char * GameCore::Lua::IWorldBuilderUnitManager::GetTypeName() {
    /* XP2 assembly
    0x2d42210: lea    rax,[rip+0x2459dd]        # 2f87bf4 <GameSummaryRepository_CurrentVersion+0x584>
    0x2d42217: ret
    */
    throw "TODO: reconstruct 0x2d42210";
}
// XP2 pending 0x2d47e70
int32 GameCore::Lua::IWorldBuilderUnitManager::lCreate(lua_State * L) {
    /* XP2 assembly
    0x2d47e70: push   rbp
    0x2d47e71: push   r15
    0x2d47e73: push   r14
    0x2d47e75: push   r12
    0x2d47e77: push   rbx
    0x2d47e78: sub    rsp,0x10
    0x2d47e7c: mov    rbx,rdi
    0x2d47e7f: mov    esi,0x1
    0x2d47e84: mov    edx,0x1
    0x2d47e89: call   1ec2fc0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IWorldBuilderUnitManager, GameCore::WorldBuilder::Unit::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x2d47e8e: mov    rdi,rbx
    0x2d47e91: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d47e96: xor    r14d,r14d
    0x2d47e99: cmp    eax,0x4
    0x2d47e9c: jl     2d47f42
    0x2d47ea2: mov    esi,0x2
    0x2d47ea7: mov    rdi,rbx
    0x2d47eaa: call   1e8d970 <GameCore::Lua::Utility::GetNumberOrHash(lua_State*, int)@plt>
    0x2d47eaf: mov    r15d,eax
    0x2d47eb2: mov    esi,0x3
    0x2d47eb7: mov    rdi,rbx
    0x2d47eba: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2d47ebf: mov    r12d,eax
    0x2d47ec2: lea    rbp,[rsp+0x8]
    0x2d47ec7: mov    rdi,rbp
    0x2d47eca: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2d47ecf: xor    r14d,r14d
    0x2d47ed2: mov    edx,0x4
    0x2d47ed7: xor    ecx,ecx
    0x2d47ed9: xor    r8d,r8d
    0x2d47edc: mov    rdi,rbx
    0x2d47edf: mov    rsi,rbp
    0x2d47ee2: call   1eb6b70 <GameCore::Lua::IMapPlot::GetPlotLocation(lua_State*, GameCore::PlotCoord*, int, int, int*)@plt>
    0x2d47ee7: test   al,al
    0x2d47ee9: je     2d47f42
    0x2d47eeb: call   1e32460 <GameCore::WorldBuilder::Unit::Manager::GetInstance()@plt>
    0x2d47ef0: mov    rbp,rsp
    0x2d47ef3: lea    r8,[rsp+0x8]
    0x2d47ef8: mov    rdi,rbp
    0x2d47efb: mov    rsi,rax
    0x2d47efe: mov    edx,r15d
    0x2d47f01: mov    ecx,r12d
    0x2d47f04: call   1e44d90 <GameCore::WorldBuilder::Unit::Manager::Create(GameCore::UnitTypes, GameCore::PlayerTypes, GameCore::PlotCoord const&)@plt>
    0x2d47f09: mov    rdi,rbp
    0x2d47f0c: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x2d47f11: test   al,al
    0x2d47f13: je     2d47f42
    0x2d47f15: mov    rbp,rsp
    0x2d47f18: mov    rdi,rbp
    0x2d47f1b: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x2d47f20: mov    rdi,rbx
    0x2d47f23: mov    esi,eax
    0x2d47f25: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2d47f2a: mov    rdi,rbp
    0x2d47f2d: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x2d47f32: mov    rdi,rbx
    0x2d47f35: mov    esi,eax
    0x2d47f37: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2d47f3c: mov    r14d,0x2
    0x2d47f42: mov    eax,r14d
    0x2d47f45: add    rsp,0x10
    0x2d47f49: pop    rbx
    0x2d47f4a: pop    r12
    0x2d47f4c: pop    r14
    0x2d47f4e: pop    r15
    0x2d47f50: pop    rbp
    0x2d47f51: ret
    */
    throw "TODO: reconstruct 0x2d47e70";
}
// XP2 pending 0x2d47f60
int32 GameCore::Lua::IWorldBuilderUnitManager::lRemove(lua_State * L) {
    /* XP2 assembly
    0x2d47f60: push   r14
    0x2d47f62: push   rbx
    0x2d47f63: push   rax
    0x2d47f64: mov    rbx,rdi
    0x2d47f67: mov    esi,0x1
    0x2d47f6c: mov    edx,0x1
    0x2d47f71: call   1ec2fc0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IWorldBuilderUnitManager, GameCore::WorldBuilder::Unit::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x2d47f76: mov    rdi,rbx
    0x2d47f79: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d47f7e: cmp    eax,0x2
    0x2d47f81: jl     2d47fb7
    0x2d47f83: mov    r14,rsp
    0x2d47f86: mov    edx,0x2
    0x2d47f8b: xor    ecx,ecx
    0x2d47f8d: xor    r8d,r8d
    0x2d47f90: mov    rdi,r14
    0x2d47f93: mov    rsi,rbx
    0x2d47f96: call   1fac030 <GameCore::Lua::Utility::GetUnitID(lua_State*, int, int, int*)@plt>
    0x2d47f9b: mov    rdi,r14
    0x2d47f9e: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x2d47fa3: test   al,al
    0x2d47fa5: je     2d47fb7
    0x2d47fa7: call   1e32460 <GameCore::WorldBuilder::Unit::Manager::GetInstance()@plt>
    0x2d47fac: mov    rsi,rsp
    0x2d47faf: mov    rdi,rax
    0x2d47fb2: call   1ed9ca0 <GameCore::WorldBuilder::Unit::Manager::Remove(GameCore::Player::UnitID const&)@plt>
    0x2d47fb7: xor    eax,eax
    0x2d47fb9: add    rsp,0x8
    0x2d47fbd: pop    rbx
    0x2d47fbe: pop    r14
    0x2d47fc0: ret
    */
    throw "TODO: reconstruct 0x2d47f60";
}
// XP2 pending 0x2d47fd0
int32 GameCore::Lua::IWorldBuilderUnitManager::lRemoveAt(lua_State * L) {
    /* XP2 assembly
    0x2d47fd0: push   rbp
    0x2d47fd1: push   r15
    0x2d47fd3: push   r14
    0x2d47fd5: push   r13
    0x2d47fd7: push   r12
    0x2d47fd9: push   rbx
    0x2d47fda: sub    rsp,0x18
    0x2d47fde: mov    rbx,rdi
    0x2d47fe1: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d47fe6: cmp    eax,0x2
    0x2d47fe9: jl     2d480d8
    0x2d47fef: lea    rbp,[rsp+0x8]
    0x2d47ff4: mov    rdi,rbp
    0x2d47ff7: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2d47ffc: mov    edx,0x2
    0x2d48001: xor    ecx,ecx
    0x2d48003: xor    r8d,r8d
    0x2d48006: mov    rdi,rbx
    0x2d48009: mov    rsi,rbp
    0x2d4800c: call   1eb6b70 <GameCore::Lua::IMapPlot::GetPlotLocation(lua_State*, GameCore::PlotCoord*, int, int, int*)@plt>
    0x2d48011: test   al,al
    0x2d48013: je     2d480d8
    0x2d48019: call   1eef550 <GameCore::Map::GetInstance()@plt>
    0x2d4801e: mov    rcx,QWORD PTR [rax]
    0x2d48021: mov    rdi,rax
    0x2d48024: call   QWORD PTR [rcx+0xc0]
    0x2d4802a: mov    r12,rax
    0x2d4802d: mov    rdi,r12
    0x2d48030: call   1f6ebd0 <GameCore::Map::UnitContainer::GetLayerCount() const@plt>
    0x2d48035: test   eax,eax
    0x2d48037: jle    2d480d8
    0x2d4803d: xor    r13d,r13d
    0x2d48040: lea    r14,[rsp+0x8]
    0x2d48045: lea    r15,[rsp+0x10]
    0x2d4804a: nop    WORD PTR [rax+rax*1+0x0]
    0x2d48050: mov    rdi,r12
    0x2d48053: mov    rsi,r14
    0x2d48056: mov    edx,r13d
    0x2d48059: call   1f934b0 <GameCore::Map::UnitContainer::GetUnitsByIndex(GameCore::PlotCoord const&, int) const@plt>
    0x2d4805e: mov    rbp,rax
    0x2d48061: mov    rdi,rbp
    0x2d48064: call   1e20be0 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::begin() const@plt>
    0x2d48069: mov    rbx,rax
    0x2d4806c: mov    rdi,rbp
    0x2d4806f: call   1fa7910 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::end() const@plt>
    0x2d48074: mov    rbp,rax
    0x2d48077: cmp    rbx,rbp
    0x2d4807a: je     2d480c3
    0x2d4807c: nop    DWORD PTR [rax+0x0]
    0x2d48080: mov    rdi,rbx
    0x2d48083: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x2d48088: test   al,al
    0x2d4808a: jne    2d480a0
    0x2d4808c: add    rbx,0x8
    0x2d48090: cmp    rbp,rbx
    0x2d48093: jne    2d48080
    0x2d48095: jmp    2d480c3
    0x2d48097: nop    WORD PTR [rax+rax*1+0x0]
    0x2d480a0: mov    rdi,r15
    0x2d480a3: call   1f3c1d0 <GameCore::Player::UnitID::UnitID()@plt>
    0x2d480a8: mov    rdi,r15
    0x2d480ab: mov    rsi,rbx
    0x2d480ae: call   1f73b80 <GameCore::Player::UnitID::Set(GameCore::Player::ComponentID const&)@plt>
    0x2d480b3: call   1e32460 <GameCore::WorldBuilder::Unit::Manager::GetInstance()@plt>
    0x2d480b8: mov    rdi,rax
    0x2d480bb: mov    rsi,r15
    0x2d480be: call   1ed9ca0 <GameCore::WorldBuilder::Unit::Manager::Remove(GameCore::Player::UnitID const&)@plt>
    0x2d480c3: add    r13d,0x1
    0x2d480c7: mov    rdi,r12
    0x2d480ca: call   1f6ebd0 <GameCore::Map::UnitContainer::GetLayerCount() const@plt>
    0x2d480cf: cmp    r13d,eax
    0x2d480d2: jl     2d48050
    0x2d480d8: xor    eax,eax
    0x2d480da: add    rsp,0x18
    0x2d480de: pop    rbx
    0x2d480df: pop    r12
    0x2d480e1: pop    r13
    0x2d480e3: pop    r14
    0x2d480e5: pop    r15
    0x2d480e7: pop    rbp
    0x2d480e8: ret
    */
    throw "TODO: reconstruct 0x2d47fd0";
}
// XP2 pending 0x2d480f0
int32 GameCore::Lua::IWorldBuilderUnitManager::lRemoveAll(lua_State * L) {
    /* XP2 assembly
    0x2d480f0: push   rbx
    0x2d480f1: mov    rbx,rdi
    0x2d480f4: mov    esi,0x1
    0x2d480f9: mov    edx,0x1
    0x2d480fe: call   1ec2fc0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IWorldBuilderUnitManager, GameCore::WorldBuilder::Unit::Manager>::GetInstance(lua_State*, int, bool)@plt>
    0x2d48103: mov    rdi,rbx
    0x2d48106: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2d4810b: cmp    eax,0x2
    0x2d4810e: jl     2d4812e
    0x2d48110: mov    esi,0x2
    0x2d48115: mov    rdi,rbx
    0x2d48118: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2d4811d: mov    ebx,eax
    0x2d4811f: call   1e32460 <GameCore::WorldBuilder::Unit::Manager::GetInstance()@plt>
    0x2d48124: mov    rdi,rax
    0x2d48127: mov    esi,ebx
    0x2d48129: call   1f78e20 <GameCore::WorldBuilder::Unit::Manager::RemoveAll(GameCore::PlayerTypes)@plt>
    0x2d4812e: xor    eax,eax
    0x2d48130: pop    rbx
    0x2d48131: ret
    */
    throw "TODO: reconstruct 0x2d480f0";
}
#endif // XP2 scaffold
