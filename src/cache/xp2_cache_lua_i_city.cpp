
#if 0 // XP2 scaffold
// GameCore::Cache::Lua::XP2::ICity
// XP2 pending 0x280f850
GameCore::Cache::Lua::XP2::ICity::ICity() {
    /* XP2 assembly
    0x280f850: push   rbx
    0x280f851: mov    rbx,rdi
    0x280f854: call   1f2d9a0 <GameCore::Cache::Lua::XP1::ICity::ICity()@plt>
    0x280f859: mov    rax,QWORD PTR [rip+0x1305fa8]        # 3b15808 <vtable for GameCore::Cache::Lua::XP2::ICity+0x5cc98>
    0x280f860: add    rax,0x10
    0x280f864: mov    QWORD PTR [rbx],rax
    0x280f867: pop    rbx
    0x280f868: ret
    */
    throw "TODO: reconstruct 0x280f850";
}
// XP2 pending 0x280f6d0
void GameCore::Cache::Lua::XP2::ICity::Register(lua_State * L) {
    /* XP2 assembly
    0x280f6d0: push   r14
    0x280f6d2: push   rbx
    0x280f6d3: push   rax
    0x280f6d4: mov    r14,QWORD PTR [rip+0x12fb1bd]        # 3b0a898 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::ms_pkInitializer-0xf80c8>
    0x280f6db: cmp    QWORD PTR [r14],0x0
    0x280f6df: je     280f6e9
    0x280f6e1: add    rsp,0x8
    0x280f6e5: pop    rbx
    0x280f6e6: pop    r14
    0x280f6e8: ret
    0x280f6e9: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x280f6ee: lea    rdx,[rip+0x70700f]        # 2f16704 <typeinfo name for GameCore::Cache::Lua::XP1::IPlayerGreatPeoplePoints+0x34>
    0x280f6f5: mov    edi,0x8
    0x280f6fa: mov    ecx,0x17
    0x280f6ff: mov    r8d,0x33
    0x280f705: xor    r9d,r9d
    0x280f708: mov    esi,eax
    0x280f70a: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x280f70f: mov    rbx,rax
    0x280f712: mov    QWORD PTR [rbx],0x0
    0x280f719: mov    rdi,rbx
    0x280f71c: call   1ecfbc0 <GameCore::Cache::Lua::XP2::ICity::ICity()@plt>
    0x280f721: mov    rdi,QWORD PTR [r14]
    0x280f724: mov    QWORD PTR [r14],rbx
    0x280f727: test   rdi,rdi
    0x280f72a: je     280f6e1
    0x280f72c: add    rsp,0x8
    0x280f730: pop    rbx
    0x280f731: pop    r14
    0x280f733: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x280f6d0";
}
// XP2 pending 0x280f740
void GameCore::Cache::Lua::XP2::ICity::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x280f740: push   rbp
    0x280f741: push   rbx
    0x280f742: push   rax
    0x280f743: mov    ebp,edx
    0x280f745: mov    rbx,rsi
    0x280f748: call   1ec27c0 <GameCore::Cache::Lua::XP1::ICity::PushMethods(lua_State*, int)@plt>
    0x280f74d: mov    rsi,QWORD PTR [rip+0x1308a6c]        # 3b181c0 <GameCore::Cache::Lua::XP2::ICity::lGetPower(lua_State*)+0x1308a10>
    0x280f754: lea    rcx,[rip+0x706ffe]        # 2f16759 <typeinfo name for GameCore::Cache::Lua::XP1::IPlayerGreatPeoplePoints+0x89>
    0x280f75b: xor    edx,edx
    0x280f75d: xor    r8d,r8d
    0x280f760: mov    rdi,rbx
    0x280f763: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x280f768: lea    rdx,[rip+0x706feb]        # 2f1675a <typeinfo name for GameCore::Cache::Lua::XP1::IPlayerGreatPeoplePoints+0x8a>
    0x280f76f: mov    rdi,rbx
    0x280f772: mov    esi,ebp
    0x280f774: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x280f779: mov    rsi,QWORD PTR [rip+0x12f6fe0]        # 3b06760 <GameCore::Cache::Lua::XP2::ICity::lGetPowerAdvice(lua_State*)+0x12f6f80>
    0x280f780: lea    rcx,[rip+0x706fdc]        # 2f16763 <typeinfo name for GameCore::Cache::Lua::XP1::IPlayerGreatPeoplePoints+0x93>
    0x280f787: xor    edx,edx
    0x280f789: xor    r8d,r8d
    0x280f78c: mov    rdi,rbx
    0x280f78f: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x280f794: lea    rdx,[rip+0x706fc9]        # 2f16764 <typeinfo name for GameCore::Cache::Lua::XP1::IPlayerGreatPeoplePoints+0x94>
    0x280f79b: mov    rdi,rbx
    0x280f79e: mov    esi,ebp
    0x280f7a0: add    rsp,0x8
    0x280f7a4: pop    rbx
    0x280f7a5: pop    rbp
    0x280f7a6: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x280f740";
}
// XP2 pending 0x280f7b0
int32 GameCore::Cache::Lua::XP2::ICity::lGetPower(lua_State * L) {
    /* XP2 assembly
    0x280f7b0: push   rbx
    0x280f7b1: mov    rbx,rdi
    0x280f7b4: mov    esi,0x1
    0x280f7b9: mov    edx,0x1
    0x280f7be: call   1e239c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x280f7c3: mov    rdi,rax
    0x280f7c6: call   1ea7620 <GameCore::Cache::City::Instance::EditPower()@plt>
    0x280f7cb: mov    rdi,rbx
    0x280f7ce: mov    rsi,rax
    0x280f7d1: call   1effad0 <GameCore::Lua::ScopedInstance<GameCore::Cache::Lua::ICityPower, GameCore::Cache::City::Power>::Push(lua_State*, GameCore::Cache::City::Power*)@plt>
    0x280f7d6: mov    eax,0x1
    0x280f7db: pop    rbx
    0x280f7dc: ret
    */
    throw "TODO: reconstruct 0x280f7b0";
}
// XP2 pending 0x280f7e0
int32 GameCore::Cache::Lua::XP2::ICity::lGetPowerAdvice(lua_State * L) {
    /* XP2 assembly
    0x280f7e0: push   rbx
    0x280f7e1: sub    rsp,0x20
    0x280f7e5: mov    rbx,rdi
    0x280f7e8: mov    esi,0x1
    0x280f7ed: mov    edx,0x1
    0x280f7f2: call   1e239c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x280f7f7: lea    rdi,[rsp+0x8]
    0x280f7fc: mov    rsi,rax
    0x280f7ff: call   1e1b1a0 <GameCore::Cache::City::Instance::GetPowerAdvice() const@plt>
    0x280f804: test   BYTE PTR [rsp+0x8],0x1
    0x280f809: lea    rsi,[rsp+0x9]
    0x280f80e: cmovne rsi,QWORD PTR [rsp+0x18]
    0x280f814: mov    rdi,rbx
    0x280f817: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x280f81c: lea    rdi,[rsp+0x8]
    0x280f821: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x280f826: mov    eax,0x1
    0x280f82b: add    rsp,0x20
    0x280f82f: pop    rbx
    0x280f830: ret
    0x280f831: mov    rbx,rax
    0x280f834: lea    rdi,[rsp+0x8]
    0x280f839: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x280f83e: mov    rdi,rbx
    0x280f841: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x280f7e0";
}
#endif // XP2 scaffold
