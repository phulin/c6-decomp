
#if 0 // XP2 scaffold
// GameCore::Cache::Lua::IDefinitions
// XP2 pending 0x27803b0
void GameCore::Cache::Lua::IDefinitions::Register(lua_State * L) {
    /* XP2 assembly
    0x27803b0: mov    rsi,QWORD PTR [rip+0x1386b39]        # 3b06ef0 <GameCore::Cache::Lua::IDefinitions::pRegister(lua_State*)+0x1386b30>
    0x27803b7: xor    edx,edx
    0x27803b9: jmp    1f68dd0 <Lua::Details::CCallWithErrorHandling(lua_State*, int (*)(lua_State*), void*)@plt>
    */
    throw "TODO: reconstruct 0x27803b0";
}
// XP2 pending 0x27803c0
int GameCore::Cache::Lua::IDefinitions::pRegister(lua_State * L) {
    /* XP2 assembly
    0x27803c0: push   rbx
    0x27803c1: mov    rbx,rdi
    0x27803c4: xor    esi,esi
    0x27803c6: xor    edx,edx
    0x27803c8: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27803cd: mov    esi,0xffffffff
    0x27803d2: mov    rdi,rbx
    0x27803d5: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x27803da: lea    rsi,[rip+0x6be792]        # 2e3eb73 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x8f53>
    0x27803e1: mov    rdi,rbx
    0x27803e4: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x27803e9: mov    rsi,QWORD PTR [rip+0x13989d8]        # 3b18dc8 <GameCore::Cache::Lua::IDefinitions::lGetTypeHash(lua_State*)+0x1398968>
    0x27803f0: lea    rcx,[rip+0x78c252]        # 2f0c649 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDealManager, GameCore::Cache::Diplomacy::Deal::Manager>+0x59>
    0x27803f7: xor    edx,edx
    0x27803f9: xor    r8d,r8d
    0x27803fc: mov    rdi,rbx
    0x27803ff: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2780404: lea    rdx,[rip+0x78c23f]        # 2f0c64a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDealManager, GameCore::Cache::Diplomacy::Deal::Manager>+0x5a>
    0x278040b: mov    esi,0xfffffffe
    0x2780410: mov    rdi,rbx
    0x2780413: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2780418: mov    rsi,QWORD PTR [rip+0x139c609]        # 3b1ca28 <GameCore::Cache::Lua::IDefinitions::lGetTypeName(lua_State*)+0x139c538>
    0x278041f: lea    rcx,[rip+0x78c230]        # 2f0c656 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDealManager, GameCore::Cache::Diplomacy::Deal::Manager>+0x66>
    0x2780426: xor    edx,edx
    0x2780428: xor    r8d,r8d
    0x278042b: mov    rdi,rbx
    0x278042e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2780433: lea    rdx,[rip+0x78c21d]        # 2f0c657 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDealManager, GameCore::Cache::Diplomacy::Deal::Manager>+0x67>
    0x278043a: mov    esi,0xfffffffe
    0x278043f: mov    rdi,rbx
    0x2780442: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2780447: mov    esi,0x1
    0x278044c: mov    rdi,rbx
    0x278044f: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x2780454: xor    eax,eax
    0x2780456: pop    rbx
    0x2780457: ret
    */
    throw "TODO: reconstruct 0x27803c0";
}
// XP2 pending 0x2780460
int32 GameCore::Cache::Lua::IDefinitions::lGetTypeHash(lua_State * L) {
    /* XP2 assembly
    0x2780460: push   rbp
    0x2780461: push   r15
    0x2780463: push   r14
    0x2780465: push   rbx
    0x2780466: push   rax
    0x2780467: mov    rbx,rdi
    0x278046a: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x278046f: xor    ebp,ebp
    0x2780471: cmp    eax,0x2
    0x2780474: jl     27804de
    0x2780476: mov    esi,0x1
    0x278047b: mov    rdi,rbx
    0x278047e: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2780483: mov    r14d,eax
    0x2780486: mov    esi,0x2
    0x278048b: mov    rdi,rbx
    0x278048e: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2780493: mov    r15,rsp
    0x2780496: mov    rdi,r15
    0x2780499: mov    esi,eax
    0x278049b: call   1eecf00 <GameCore::HashID::HashID(int)@plt>
    0x27804a0: mov    rdi,r15
    0x27804a3: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x27804a8: test   al,al
    0x27804aa: je     27804b4
    0x27804ac: mov    esi,DWORD PTR [rsp]
    0x27804af: mov    rdi,rbx
    0x27804b2: jmp    27804d4
    0x27804b4: mov    rdi,rsp
    0x27804b7: call   1e0e2a0 <GameCore::HashID::IsIndex() const@plt>
    0x27804bc: test   al,al
    0x27804be: je     27804de
    0x27804c0: mov    esi,DWORD PTR [rsp]
    0x27804c3: mov    edi,r14d
    0x27804c6: call   1e0acb0 <GameCore::Cache::Lua::GetTypeHashFromIndex(GameCore::DefinitionTypes::TypeHash, unsigned int)@plt>
    0x27804cb: test   eax,eax
    0x27804cd: je     27804de
    0x27804cf: mov    rdi,rbx
    0x27804d2: mov    esi,eax
    0x27804d4: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27804d9: mov    ebp,0x1
    0x27804de: mov    eax,ebp
    0x27804e0: add    rsp,0x8
    0x27804e4: pop    rbx
    0x27804e5: pop    r14
    0x27804e7: pop    r15
    0x27804e9: pop    rbp
    0x27804ea: ret
    */
    throw "TODO: reconstruct 0x2780460";
}
// XP2 pending 0x27804f0
int32 GameCore::Cache::Lua::IDefinitions::lGetTypeName(lua_State * L) {
    /* XP2 assembly
    0x27804f0: push   rbp
    0x27804f1: push   rbx
    0x27804f2: push   rax
    0x27804f3: mov    rbx,rdi
    0x27804f6: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x27804fb: mov    ecx,eax
    0x27804fd: xor    eax,eax
    0x27804ff: cmp    ecx,0x2
    0x2780502: jl     27805ff
    0x2780508: mov    esi,0x1
    0x278050d: mov    rdi,rbx
    0x2780510: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2780515: mov    ebp,eax
    0x2780517: mov    esi,0x2
    0x278051c: mov    rdi,rbx
    0x278051f: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2780524: mov    rdi,rsp
    0x2780527: mov    esi,eax
    0x2780529: call   1eecf00 <GameCore::HashID::HashID(int)@plt>
    0x278052e: xor    eax,eax
    0x2780530: cmp    ebp,0xdf6d7482
    0x2780536: jle    2780569
    0x2780538: cmp    ebp,0xff7a3d6e
    0x278053e: jle    278058b
    0x2780540: cmp    ebp,0xff7a3d6f
    0x2780546: je     27805bf
    0x2780548: cmp    ebp,0x126f942e
    0x278054e: je     27805c9
    0x2780550: cmp    ebp,0x15d11e18
    0x2780556: jne    27805ff
    0x278055c: mov    edi,DWORD PTR [rsp]
    0x278055f: call   1f1e510 <char const* GameCore::Types::GetNameT<GameCore::UnitTypes>(GameCore::HashID)@plt>
    0x2780564: jmp    27805ef
    0x2780569: cmp    ebp,0xd23c5149
    0x278056f: jg     27805a5
    0x2780571: cmp    ebp,0x855d97a5
    0x2780577: je     27805d3
    0x2780579: cmp    ebp,0xb1ee7844
    0x278057f: jne    27805ff
    0x2780581: mov    edi,DWORD PTR [rsp]
    0x2780584: call   1e521d0 <char const* GameCore::Types::GetNameT<GameCore::YieldTypes>(GameCore::HashID)@plt>
    0x2780589: jmp    27805ef
    0x278058b: cmp    ebp,0xdf6d7483
    0x2780591: je     27805dd
    0x2780593: cmp    ebp,0xfae4d2ae
    0x2780599: jne    27805ff
    0x278059b: mov    edi,DWORD PTR [rsp]
    0x278059e: call   1fb1720 <char const* GameCore::Types::GetNameT<GameCore::LeaderTypes>(GameCore::HashID)@plt>
    0x27805a3: jmp    27805ef
    0x27805a5: cmp    ebp,0xd23c514a
    0x27805ab: je     27805e7
    0x27805ad: cmp    ebp,0xd8a30267
    0x27805b3: jne    27805ff
    0x27805b5: mov    edi,DWORD PTR [rsp]
    0x27805b8: call   1f70970 <char const* GameCore::Types::GetNameT<GameCore::BuildingTypes>(GameCore::HashID)@plt>
    0x27805bd: jmp    27805ef
    0x27805bf: mov    edi,DWORD PTR [rsp]
    0x27805c2: call   1e19b50 <char const* GameCore::Types::GetNameT<GameCore::PolicyTypes>(GameCore::HashID)@plt>
    0x27805c7: jmp    27805ef
    0x27805c9: mov    edi,DWORD PTR [rsp]
    0x27805cc: call   1efb280 <char const* GameCore::Types::GetNameT<GameCore::CivilizationTypes>(GameCore::HashID)@plt>
    0x27805d1: jmp    27805ef
    0x27805d3: mov    edi,DWORD PTR [rsp]
    0x27805d6: call   1ed9fd0 <char const* GameCore::Types::GetNameT<GameCore::ResourceTypes>(GameCore::HashID)@plt>
    0x27805db: jmp    27805ef
    0x27805dd: mov    edi,DWORD PTR [rsp]
    0x27805e0: call   1e8b430 <char const* GameCore::Types::GetNameT<GameCore::FeatureTypes>(GameCore::HashID)@plt>
    0x27805e5: jmp    27805ef
    0x27805e7: mov    edi,DWORD PTR [rsp]
    0x27805ea: call   1f46aa0 <char const* GameCore::Types::GetNameT<GameCore::ImprovementTypes>(GameCore::HashID)@plt>
    0x27805ef: mov    rdi,rbx
    0x27805f2: mov    rsi,rax
    0x27805f5: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27805fa: mov    eax,0x1
    0x27805ff: add    rsp,0x8
    0x2780603: pop    rbx
    0x2780604: pop    rbp
    0x2780605: ret
    */
    throw "TODO: reconstruct 0x27804f0";
}
#endif // XP2 scaffold
