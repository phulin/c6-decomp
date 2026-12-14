
#if 0 // XP2 scaffold
// GameCore::Cache::Lua::IUnitRockBand
// XP2 pending 0x27b43c0
void GameCore::Cache::Lua::IUnitRockBand::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x27b43c0: push   rbp
    0x27b43c1: push   rbx
    0x27b43c2: push   rax
    0x27b43c3: mov    ebp,esi
    0x27b43c5: mov    rbx,rdi
    0x27b43c8: mov    rsi,QWORD PTR [rip+0x135e0d1]        # 3b124a0 <GameCore::Cache::Lua::IUnitRockBand::lGetUnit(lua_State*)+0x135dfa0>
    0x27b43cf: lea    rcx,[rip+0x75f8d6]        # 2f13cac <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitAbility, GameCore::Cache::Unit::Ability>+0xac>
    0x27b43d6: xor    edx,edx
    0x27b43d8: xor    r8d,r8d
    0x27b43db: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27b43e0: lea    rdx,[rip+0x75f8c6]        # 2f13cad <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitAbility, GameCore::Cache::Unit::Ability>+0xad>
    0x27b43e7: mov    rdi,rbx
    0x27b43ea: mov    esi,ebp
    0x27b43ec: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27b43f1: mov    rsi,QWORD PTR [rip+0x1363580]        # 3b17978 <GameCore::Cache::Lua::IUnitRockBand::lGetRockBandLevel(lua_State*)+0x1363258>
    0x27b43f8: lea    rcx,[rip+0x760110]        # 2f1450f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitManager, GameCore::Cache::Unit::Manager>+0x4f>
    0x27b43ff: xor    edx,edx
    0x27b4401: xor    r8d,r8d
    0x27b4404: mov    rdi,rbx
    0x27b4407: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27b440c: lea    rdx,[rip+0x7600fd]        # 2f14510 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitManager, GameCore::Cache::Unit::Manager>+0x50>
    0x27b4413: mov    rdi,rbx
    0x27b4416: mov    esi,ebp
    0x27b4418: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27b441d: mov    rsi,QWORD PTR [rip+0x136661c]        # 3b1aa40 <GameCore::Cache::Lua::IUnitRockBand::lIsMaxLevel(lua_State*)+0x1366310>
    0x27b4424: lea    rcx,[rip+0x7600f6]        # 2f14521 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitManager, GameCore::Cache::Unit::Manager>+0x61>
    0x27b442b: xor    edx,edx
    0x27b442d: xor    r8d,r8d
    0x27b4430: mov    rdi,rbx
    0x27b4433: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27b4438: lea    rdx,[rip+0x7600e3]        # 2f14522 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitManager, GameCore::Cache::Unit::Manager>+0x62>
    0x27b443f: mov    rdi,rbx
    0x27b4442: mov    esi,ebp
    0x27b4444: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27b4449: mov    rsi,QWORD PTR [rip+0x1369e50]        # 3b1e2a0 <GameCore::Cache::Lua::IUnitRockBand::lIsMaxPromotions(lua_State*)+0x1369b60>
    0x27b4450: lea    rcx,[rip+0x7600d6]        # 2f1452d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitManager, GameCore::Cache::Unit::Manager>+0x6d>
    0x27b4457: xor    edx,edx
    0x27b4459: xor    r8d,r8d
    0x27b445c: mov    rdi,rbx
    0x27b445f: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27b4464: lea    rdx,[rip+0x7600c3]        # 2f1452e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitManager, GameCore::Cache::Unit::Manager>+0x6e>
    0x27b446b: mov    rdi,rbx
    0x27b446e: mov    esi,ebp
    0x27b4470: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27b4475: mov    rsi,QWORD PTR [rip+0x1367de4]        # 3b1c260 <GameCore::Cache::Lua::IUnitRockBand::lGetAlbumSales(lua_State*)+0x1367b10>
    0x27b447c: lea    rcx,[rip+0x7600bb]        # 2f1453e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitManager, GameCore::Cache::Unit::Manager>+0x7e>
    0x27b4483: xor    edx,edx
    0x27b4485: xor    r8d,r8d
    0x27b4488: mov    rdi,rbx
    0x27b448b: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27b4490: lea    rdx,[rip+0x7600a8]        # 2f1453f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitManager, GameCore::Cache::Unit::Manager>+0x7f>
    0x27b4497: mov    rdi,rbx
    0x27b449a: mov    esi,ebp
    0x27b449c: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27b44a1: mov    rsi,QWORD PTR [rip+0x1368da8]        # 3b1d250 <GameCore::Cache::Lua::IUnitRockBand::lGetActivationHighlightPlots(lua_State*)+0x1368d20>
    0x27b44a8: lea    rcx,[rip+0x75f806]        # 2f13cb5 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitAbility, GameCore::Cache::Unit::Ability>+0xb5>
    0x27b44af: xor    edx,edx
    0x27b44b1: xor    r8d,r8d
    0x27b44b4: mov    rdi,rbx
    0x27b44b7: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27b44bc: lea    rdx,[rip+0x75f7f3]        # 2f13cb6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitAbility, GameCore::Cache::Unit::Ability>+0xb6>
    0x27b44c3: mov    rdi,rbx
    0x27b44c6: mov    esi,ebp
    0x27b44c8: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27b44cd: mov    rsi,QWORD PTR [rip+0x13604ec]        # 3b149c0 <GameCore::Cache::Lua::IUnitRockBand::lGetAreaHighlightPlots(lua_State*)+0x13603a0>
    0x27b44d4: lea    rcx,[rip+0x75f7f7]        # 2f13cd2 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitAbility, GameCore::Cache::Unit::Ability>+0xd2>
    0x27b44db: xor    edx,edx
    0x27b44dd: xor    r8d,r8d
    0x27b44e0: mov    rdi,rbx
    0x27b44e3: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27b44e8: lea    rdx,[rip+0x75f7e4]        # 2f13cd3 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitAbility, GameCore::Cache::Unit::Ability>+0xd3>
    0x27b44ef: mov    rdi,rbx
    0x27b44f2: mov    esi,ebp
    0x27b44f4: add    rsp,0x8
    0x27b44f8: pop    rbx
    0x27b44f9: pop    rbp
    0x27b44fa: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x27b43c0";
}
// XP2 pending 0x27b4710
void GameCore::Cache::Lua::IUnitRockBand::HandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x27b4710: jmp    1ef9370 <GameCore::Lua::ScopedInstance<GameCore::Cache::Lua::IUnitRockBand, GameCore::Cache::Unit::RockBand>::DefaultHandleMissingInstance(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x27b4710";
}
// XP2 pending 0x27b48f0
const char * GameCore::Cache::Lua::IUnitRockBand::GetTypeName() {
    /* XP2 assembly
    0x27b48f0: lea    rax,[rip+0x75fc56]        # 2f1454d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitManager, GameCore::Cache::Unit::Manager>+0x8d>
    0x27b48f7: ret
    */
    throw "TODO: reconstruct 0x27b48f0";
}
// XP2 pending 0x27b4500
int32 GameCore::Cache::Lua::IUnitRockBand::lGetUnit(lua_State * L) {
    /* XP2 assembly
    0x27b4500: push   rbx
    0x27b4501: mov    rbx,rdi
    0x27b4504: mov    esi,0x1
    0x27b4509: mov    edx,0x1
    0x27b450e: call   1e914d0 <GameCore::Lua::ScopedInstance<GameCore::Cache::Lua::IUnitRockBand, GameCore::Cache::Unit::RockBand>::GetInstance(lua_State*, int, bool)@plt>
    0x27b4513: mov    rdi,rax
    0x27b4516: call   1e0cbe0 <GameCore::Cache::Unit::RockBand::GetUnit() const@plt>
    0x27b451b: mov    rdi,rbx
    0x27b451e: mov    rsi,rax
    0x27b4521: call   1e80e50 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::Push(lua_State*, GameCore::Cache::Unit::Instance*)@plt>
    0x27b4526: mov    eax,0x1
    0x27b452b: pop    rbx
    0x27b452c: ret
    */
    throw "TODO: reconstruct 0x27b4500";
}
// XP2 pending 0x27b4720
int32 GameCore::Cache::Lua::IUnitRockBand::lGetRockBandLevel(lua_State * L) {
    /* XP2 assembly
    0x27b4720: mov    rsi,QWORD PTR [rip+0x13622e1]        # 3b16a08 <GameCore::Cache::Unit::RockBand::GetRockBandLevel() const+0x130ea28>
    0x27b4727: xor    edx,edx
    0x27b4729: jmp    1f3b050 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitRockBand, GameCore::Cache::Unit::RockBand>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Unit::RockBand::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27b4720";
}
// XP2 pending 0x27b4750
int32 GameCore::Cache::Lua::IUnitRockBand::lGetAlbumSales(lua_State * L) {
    /* XP2 assembly
    0x27b4750: mov    rsi,QWORD PTR [rip+0x1356189]        # 3b0a8e0 <GameCore::Cache::Unit::RockBand::GetAlbumSales() const+0x13028f0>
    0x27b4757: xor    edx,edx
    0x27b4759: jmp    1f3b050 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitRockBand, GameCore::Cache::Unit::RockBand>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Unit::RockBand::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27b4750";
}
// XP2 pending 0x27b4730
int32 GameCore::Cache::Lua::IUnitRockBand::lIsMaxLevel(lua_State * L) {
    /* XP2 assembly
    0x27b4730: mov    rsi,QWORD PTR [rip+0x1367601]        # 3b1bd38 <GameCore::Cache::Unit::RockBand::IsMaxLevel() const+0x1313d38>
    0x27b4737: xor    edx,edx
    0x27b4739: jmp    1eac830 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitRockBand, GameCore::Cache::Unit::RockBand>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Cache::Unit::RockBand::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27b4730";
}
// XP2 pending 0x27b4740
int32 GameCore::Cache::Lua::IUnitRockBand::lIsMaxPromotions(lua_State * L) {
    /* XP2 assembly
    0x27b4740: mov    rsi,QWORD PTR [rip+0x1359021]        # 3b0d768 <GameCore::Cache::Unit::RockBand::IsMaxPromotions() const+0x1305758>
    0x27b4747: xor    edx,edx
    0x27b4749: jmp    1eac830 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitRockBand, GameCore::Cache::Unit::RockBand>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Cache::Unit::RockBand::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27b4740";
}
// XP2 pending 0x27b4530
int32 GameCore::Cache::Lua::IUnitRockBand::lGetActivationHighlightPlots(lua_State * L) {
    /* XP2 assembly
    0x27b4530: push   rbp
    0x27b4531: push   r15
    0x27b4533: push   r14
    0x27b4535: push   rbx
    0x27b4536: sub    rsp,0x428
    0x27b453d: mov    r14,rdi
    0x27b4540: mov    esi,0x1
    0x27b4545: mov    edx,0x1
    0x27b454a: call   1e914d0 <GameCore::Lua::ScopedInstance<GameCore::Cache::Lua::IUnitRockBand, GameCore::Cache::Unit::RockBand>::GetInstance(lua_State*, int, bool)@plt>
    0x27b454f: mov    rbx,rax
    0x27b4552: mov    esi,0x2
    0x27b4557: mov    edx,0xffffffff
    0x27b455c: mov    rdi,r14
    0x27b455f: call   1e0f070 <luaL_optinteger(lua_State*, int, int)@plt>
    0x27b4564: mov    ebp,eax
    0x27b4566: mov    r15,rsp
    0x27b4569: mov    rdi,r15
    0x27b456c: call   1e39f70 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::Vector()@plt>
    0x27b4571: mov    rdi,rbx
    0x27b4574: mov    rsi,r15
    0x27b4577: mov    edx,ebp
    0x27b4579: call   1ecebd0 <GameCore::Cache::Unit::RockBand::GetActivationPlots(Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >&, int) const@plt>
    0x27b457e: mov    rdi,rsp
    0x27b4581: call   1f44f30 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::size() const@plt>
    0x27b4586: test   eax,eax
    0x27b4588: je     27b45e7
    0x27b458a: mov    rdi,rsp
    0x27b458d: call   1f44f30 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::size() const@plt>
    0x27b4592: xor    edx,edx
    0x27b4594: mov    rdi,r14
    0x27b4597: mov    esi,eax
    0x27b4599: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27b459e: mov    rdi,rsp
    0x27b45a1: call   1f44f30 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::size() const@plt>
    0x27b45a6: test   eax,eax
    0x27b45a8: jle    27b45e7
    0x27b45aa: xor    ebx,ebx
    0x27b45ac: mov    r15,rsp
    0x27b45af: nop
    0x27b45b0: mov    rdi,r15
    0x27b45b3: mov    rsi,rbx
    0x27b45b6: call   1f94bd0 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::operator[](unsigned long)@plt>
    0x27b45bb: mov    esi,DWORD PTR [rax]
    0x27b45bd: mov    rdi,r14
    0x27b45c0: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27b45c5: add    rbx,0x1
    0x27b45c9: mov    esi,0xfffffffe
    0x27b45ce: mov    rdi,r14
    0x27b45d1: mov    edx,ebx
    0x27b45d3: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x27b45d8: mov    rdi,r15
    0x27b45db: call   1f44f30 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::size() const@plt>
    0x27b45e0: cdqe
    0x27b45e2: cmp    rbx,rax
    0x27b45e5: jl     27b45b0
    0x27b45e7: mov    rdi,rsp
    0x27b45ea: call   1fa7770 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::~Vector()@plt>
    0x27b45ef: mov    eax,0x1
    0x27b45f4: add    rsp,0x428
    0x27b45fb: pop    rbx
    0x27b45fc: pop    r14
    0x27b45fe: pop    r15
    0x27b4600: pop    rbp
    0x27b4601: ret
    0x27b4602: jmp    27b4604
    0x27b4604: mov    rbx,rax
    0x27b4607: mov    rdi,rsp
    0x27b460a: call   1fa7770 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::~Vector()@plt>
    0x27b460f: mov    rdi,rbx
    0x27b4612: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27b4530";
}
// XP2 pending 0x27b4620
int32 GameCore::Cache::Lua::IUnitRockBand::lGetAreaHighlightPlots(lua_State * L) {
    /* XP2 assembly
    0x27b4620: push   r15
    0x27b4622: push   r14
    0x27b4624: push   rbx
    0x27b4625: sub    rsp,0x430
    0x27b462c: mov    r14,rdi
    0x27b462f: mov    esi,0x1
    0x27b4634: mov    edx,0x1
    0x27b4639: call   1e914d0 <GameCore::Lua::ScopedInstance<GameCore::Cache::Lua::IUnitRockBand, GameCore::Cache::Unit::RockBand>::GetInstance(lua_State*, int, bool)@plt>
    0x27b463e: mov    rbx,rax
    0x27b4641: lea    r15,[rsp+0x8]
    0x27b4646: mov    rdi,r15
    0x27b4649: call   1e39f70 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::Vector()@plt>
    0x27b464e: mov    rdi,rbx
    0x27b4651: mov    rsi,r15
    0x27b4654: call   1e58f50 <GameCore::Cache::Unit::RockBand::GetAreaHighlightPlots(Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >&) const@plt>
    0x27b4659: lea    rdi,[rsp+0x8]
    0x27b465e: call   1f44f30 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::size() const@plt>
    0x27b4663: test   eax,eax
    0x27b4665: je     27b46d7
    0x27b4667: lea    rdi,[rsp+0x8]
    0x27b466c: call   1f44f30 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::size() const@plt>
    0x27b4671: xor    edx,edx
    0x27b4673: mov    rdi,r14
    0x27b4676: mov    esi,eax
    0x27b4678: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27b467d: lea    rdi,[rsp+0x8]
    0x27b4682: call   1f44f30 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::size() const@plt>
    0x27b4687: test   eax,eax
    0x27b4689: jle    27b46d7
    0x27b468b: xor    ebx,ebx
    0x27b468d: lea    r15,[rsp+0x8]
    0x27b4692: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x27b46a0: mov    rdi,r15
    0x27b46a3: mov    rsi,rbx
    0x27b46a6: call   1f94bd0 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::operator[](unsigned long)@plt>
    0x27b46ab: mov    esi,DWORD PTR [rax]
    0x27b46ad: mov    rdi,r14
    0x27b46b0: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27b46b5: add    rbx,0x1
    0x27b46b9: mov    esi,0xfffffffe
    0x27b46be: mov    rdi,r14
    0x27b46c1: mov    edx,ebx
    0x27b46c3: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x27b46c8: mov    rdi,r15
    0x27b46cb: call   1f44f30 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::size() const@plt>
    0x27b46d0: cdqe
    0x27b46d2: cmp    rbx,rax
    0x27b46d5: jl     27b46a0
    0x27b46d7: lea    rdi,[rsp+0x8]
    0x27b46dc: call   1fa7770 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::~Vector()@plt>
    0x27b46e1: mov    eax,0x1
    0x27b46e6: add    rsp,0x430
    0x27b46ed: pop    rbx
    0x27b46ee: pop    r14
    0x27b46f0: pop    r15
    0x27b46f2: ret
    0x27b46f3: jmp    27b46f5
    0x27b46f5: mov    rbx,rax
    0x27b46f8: lea    rdi,[rsp+0x8]
    0x27b46fd: call   1fa7770 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::~Vector()@plt>
    0x27b4702: mov    rdi,rbx
    0x27b4705: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27b4620";
}
#endif // XP2 scaffold
