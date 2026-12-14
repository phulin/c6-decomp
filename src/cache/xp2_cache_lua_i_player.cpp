
#if 0 // XP2 scaffold
// GameCore::Cache::Lua::XP2::IPlayer
// XP2 pending 0x2813480
GameCore::Cache::Lua::XP2::IPlayer::IPlayer() {
    /* XP2 assembly
    0x2813480: push   rbx
    0x2813481: mov    rbx,rdi
    0x2813484: call   1e49390 <GameCore::Cache::Lua::XP1::IPlayer::IPlayer()@plt>
    0x2813489: mov    rax,QWORD PTR [rip+0x12f7510]        # 3b0a9a0 <vtable for GameCore::Cache::Lua::XP2::IPlayer+0x51c70>
    0x2813490: add    rax,0x10
    0x2813494: mov    QWORD PTR [rbx],rax
    0x2813497: pop    rbx
    0x2813498: ret
    */
    throw "TODO: reconstruct 0x2813480";
}
// XP2 pending 0x2813060
void GameCore::Cache::Lua::XP2::IPlayer::Register(lua_State * L) {
    /* XP2 assembly
    0x2813060: push   r15
    0x2813062: push   r14
    0x2813064: push   rbx
    0x2813065: mov    r14,rdi
    0x2813068: mov    r15,QWORD PTR [rip+0x12fff21]        # 3b12f90 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayer, GameCore::Lua::PlayerReference>::ms_pkInitializer-0xefc40>
    0x281306f: cmp    QWORD PTR [r15],0x0
    0x2813073: jne    28130bd
    0x2813075: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x281307a: lea    rdx,[rip+0x703bc3]        # 2f16c44 <typeinfo name for GameCore::Cache::Lua::XP2::IGovernor+0x24>
    0x2813081: mov    edi,0x8
    0x2813086: mov    ecx,0x1a
    0x281308b: mov    r8d,0x33
    0x2813091: xor    r9d,r9d
    0x2813094: mov    esi,eax
    0x2813096: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x281309b: mov    rbx,rax
    0x281309e: mov    QWORD PTR [rbx],0x0
    0x28130a5: mov    rdi,rbx
    0x28130a8: call   1eb9e90 <GameCore::Cache::Lua::XP2::IPlayer::IPlayer()@plt>
    0x28130ad: mov    rdi,QWORD PTR [r15]
    0x28130b0: mov    QWORD PTR [r15],rbx
    0x28130b3: test   rdi,rdi
    0x28130b6: je     28130bd
    0x28130b8: call   1e79f60 <operator delete(void*)@plt>
    0x28130bd: mov    rdi,r14
    0x28130c0: pop    rbx
    0x28130c1: pop    r14
    0x28130c3: pop    r15
    0x28130c5: jmp    1f276b0 <GameCore::Cache::Lua::XP1::IPlayer::Register(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x2813060";
}
// XP2 pending 0x28130d0
void GameCore::Cache::Lua::XP2::IPlayer::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x28130d0: push   rbp
    0x28130d1: push   rbx
    0x28130d2: push   rax
    0x28130d3: mov    ebp,edx
    0x28130d5: mov    rbx,rsi
    0x28130d8: call   1edc280 <GameCore::Cache::Lua::XP1::IPlayer::PushMethods(lua_State*, int)@plt>
    0x28130dd: mov    rsi,QWORD PTR [rip+0x1300c94]        # 3b13d78 <GameCore::Cache::Lua::XP2::IPlayer::lGetAgendasAndVisibilities(lua_State*)+0x1300bb8>
    0x28130e4: lea    rcx,[rip+0x703bb0]        # 2f16c9b <typeinfo name for GameCore::Cache::Lua::XP2::IGovernor+0x7b>
    0x28130eb: xor    edx,edx
    0x28130ed: xor    r8d,r8d
    0x28130f0: mov    rdi,rbx
    0x28130f3: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x28130f8: lea    rdx,[rip+0x703b9d]        # 2f16c9c <typeinfo name for GameCore::Cache::Lua::XP2::IGovernor+0x7c>
    0x28130ff: mov    rdi,rbx
    0x2813102: mov    esi,ebp
    0x2813104: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2813109: mov    rsi,QWORD PTR [rip+0x130b590]        # 3b1e6a0 <GameCore::Cache::Lua::XP2::IPlayer::lGetFavor(lua_State*)+0x130b340>
    0x2813110: lea    rcx,[rip+0x703b9f]        # 2f16cb6 <typeinfo name for GameCore::Cache::Lua::XP2::IGovernor+0x96>
    0x2813117: xor    edx,edx
    0x2813119: xor    r8d,r8d
    0x281311c: mov    rdi,rbx
    0x281311f: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2813124: lea    rdx,[rip+0x703b8c]        # 2f16cb7 <typeinfo name for GameCore::Cache::Lua::XP2::IGovernor+0x97>
    0x281312b: mov    rdi,rbx
    0x281312e: mov    esi,ebp
    0x2813130: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2813135: mov    rsi,QWORD PTR [rip+0x1302424]        # 3b15560 <GameCore::Cache::Lua::XP2::IPlayer::lGetFavorPerTurn(lua_State*)+0x13021d0>
    0x281313c: lea    rcx,[rip+0x703b7d]        # 2f16cc0 <typeinfo name for GameCore::Cache::Lua::XP2::IGovernor+0xa0>
    0x2813143: xor    edx,edx
    0x2813145: xor    r8d,r8d
    0x2813148: mov    rdi,rbx
    0x281314b: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x2813150: lea    rdx,[rip+0x703b6a]        # 2f16cc1 <typeinfo name for GameCore::Cache::Lua::XP2::IGovernor+0xa1>
    0x2813157: mov    rdi,rbx
    0x281315a: mov    esi,ebp
    0x281315c: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x2813161: mov    rsi,QWORD PTR [rip+0x12fa930]        # 3b0da98 <GameCore::Cache::Lua::XP2::IPlayer::lGetFavorPerTurnToolTip(lua_State*)+0x12fa6b8>
    0x2813168: lea    rcx,[rip+0x703b62]        # 2f16cd1 <typeinfo name for GameCore::Cache::Lua::XP2::IGovernor+0xb1>
    0x281316f: xor    edx,edx
    0x2813171: xor    r8d,r8d
    0x2813174: mov    rdi,rbx
    0x2813177: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x281317c: lea    rdx,[rip+0x703b4f]        # 2f16cd2 <typeinfo name for GameCore::Cache::Lua::XP2::IGovernor+0xb2>
    0x2813183: mov    rdi,rbx
    0x2813186: mov    esi,ebp
    0x2813188: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x281318d: mov    rsi,QWORD PTR [rip+0x130d66c]        # 3b20800 <GameCore::Cache::Lua::XP2::IPlayer::lGetFavorEnteringCongress(lua_State*)+0x130d3b0>
    0x2813194: lea    rcx,[rip+0x703b4e]        # 2f16ce9 <typeinfo name for GameCore::Cache::Lua::XP2::IGovernor+0xc9>
    0x281319b: xor    edx,edx
    0x281319d: xor    r8d,r8d
    0x28131a0: mov    rdi,rbx
    0x28131a3: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x28131a8: lea    rdx,[rip+0x703b3b]        # 2f16cea <typeinfo name for GameCore::Cache::Lua::XP2::IGovernor+0xca>
    0x28131af: mov    rdi,rbx
    0x28131b2: mov    esi,ebp
    0x28131b4: add    rsp,0x8
    0x28131b8: pop    rbx
    0x28131b9: pop    rbp
    0x28131ba: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x28130d0";
}
// XP2 pending 0x2813360
int32 GameCore::Cache::Lua::XP2::IPlayer::lGetFavor(lua_State * L) {
    /* XP2 assembly
    0x2813360: push   rbx
    0x2813361: mov    rbx,rdi
    0x2813364: call   1e60bc0 <GameCore::Cache::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x2813369: test   rax,rax
    0x281336c: je     2813387
    0x281336e: mov    rdi,rax
    0x2813371: call   1e905d0 <GameCore::Cache::Player::Instance::GetFavor() const@plt>
    0x2813376: mov    rdi,rbx
    0x2813379: mov    esi,eax
    0x281337b: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2813380: mov    eax,0x1
    0x2813385: pop    rbx
    0x2813386: ret
    0x2813387: xor    eax,eax
    0x2813389: pop    rbx
    0x281338a: ret
    */
    throw "TODO: reconstruct 0x2813360";
}
// XP2 pending 0x2813390
int32 GameCore::Cache::Lua::XP2::IPlayer::lGetFavorPerTurn(lua_State * L) {
    /* XP2 assembly
    0x2813390: push   r14
    0x2813392: push   rbx
    0x2813393: push   rax
    0x2813394: mov    rbx,rdi
    0x2813397: call   1e60bc0 <GameCore::Cache::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x281339c: test   rax,rax
    0x281339f: je     28133c8
    0x28133a1: mov    r14,rsp
    0x28133a4: mov    rdi,r14
    0x28133a7: mov    rsi,rax
    0x28133aa: call   1f27d60 <GameCore::Cache::Player::Instance::GetFavorPerTurn() const@plt>
    0x28133af: mov    rdi,r14
    0x28133b2: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x28133b7: mov    rdi,rbx
    0x28133ba: mov    esi,eax
    0x28133bc: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x28133c1: mov    eax,0x1
    0x28133c6: jmp    28133ca
    0x28133c8: xor    eax,eax
    0x28133ca: add    rsp,0x8
    0x28133ce: pop    rbx
    0x28133cf: pop    r14
    0x28133d1: ret
    */
    throw "TODO: reconstruct 0x2813390";
}
// XP2 pending 0x28133e0
int32 GameCore::Cache::Lua::XP2::IPlayer::lGetFavorPerTurnToolTip(lua_State * L) {
    /* XP2 assembly
    0x28133e0: push   rbx
    0x28133e1: sub    rsp,0x20
    0x28133e5: mov    rbx,rdi
    0x28133e8: call   1e60bc0 <GameCore::Cache::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x28133ed: test   rax,rax
    0x28133f0: je     2813428
    0x28133f2: lea    rdi,[rsp+0x8]
    0x28133f7: mov    rsi,rax
    0x28133fa: call   1fa7ab0 <GameCore::Cache::Player::Instance::GetFavorPerTurnToolTip() const@plt>
    0x28133ff: test   BYTE PTR [rsp+0x8],0x1
    0x2813404: lea    rsi,[rsp+0x9]
    0x2813409: cmovne rsi,QWORD PTR [rsp+0x18]
    0x281340f: mov    rdi,rbx
    0x2813412: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2813417: lea    rdi,[rsp+0x8]
    0x281341c: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2813421: mov    ecx,0x1
    0x2813426: jmp    281342a
    0x2813428: xor    ecx,ecx
    0x281342a: mov    eax,ecx
    0x281342c: add    rsp,0x20
    0x2813430: pop    rbx
    0x2813431: ret
    0x2813432: mov    rbx,rax
    0x2813435: lea    rdi,[rsp+0x8]
    0x281343a: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x281343f: mov    rdi,rbx
    0x2813442: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x28133e0";
}
// XP2 pending 0x2813450
int32 GameCore::Cache::Lua::XP2::IPlayer::lGetFavorEnteringCongress(lua_State * L) {
    /* XP2 assembly
    0x2813450: push   rbx
    0x2813451: mov    rbx,rdi
    0x2813454: call   1e60bc0 <GameCore::Cache::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x2813459: test   rax,rax
    0x281345c: je     2813477
    0x281345e: mov    rdi,rax
    0x2813461: call   1e45f10 <GameCore::Cache::Player::Instance::GetFavorEnteringCongress() const@plt>
    0x2813466: mov    rdi,rbx
    0x2813469: mov    esi,eax
    0x281346b: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2813470: mov    eax,0x1
    0x2813475: pop    rbx
    0x2813476: ret
    0x2813477: xor    eax,eax
    0x2813479: pop    rbx
    0x281347a: ret
    */
    throw "TODO: reconstruct 0x2813450";
}
// XP2 pending 0x28131c0
int32 GameCore::Cache::Lua::XP2::IPlayer::lGetAgendasAndVisibilities(lua_State * L) {
    /* XP2 assembly
    0x28131c0: push   rbp
    0x28131c1: push   r15
    0x28131c3: push   r14
    0x28131c5: push   r13
    0x28131c7: push   r12
    0x28131c9: push   rbx
    0x28131ca: sub    rsp,0x38
    0x28131ce: mov    rbx,rdi
    0x28131d1: call   1e60bc0 <GameCore::Cache::Lua::IPlayer::GetPlayerInstance(lua_State*)@plt>
    0x28131d6: mov    rbp,rax
    0x28131d9: mov    rdi,rbp
    0x28131dc: call   1e87ba0 <GameCore::Cache::Player::Instance::GetAgendas() const@plt>
    0x28131e1: lea    rdi,[rsp+0x8]
    0x28131e6: mov    rsi,rax
    0x28131e9: call   1e575a0 <Types::Vector<GameCore::AgendaTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<GameCore::AgendaTypes, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x28131ee: mov    rdi,rbp
    0x28131f1: call   1ebe040 <GameCore::Cache::Player::Instance::GetAgendaVisibilities() const@plt>
    0x28131f6: lea    rdi,[rsp+0x20]
    0x28131fb: mov    rsi,rax
    0x28131fe: call   1e12f50 <Types::Vector<GameCore::DiplomaticVisibilityTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<GameCore::DiplomaticVisibilityTypes, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2813203: lea    rdi,[rsp+0x8]
    0x2813208: call   1fac4e0 <Types::Vector<GameCore::AgendaTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x281320d: mov    ebp,eax
    0x281320f: lea    rdi,[rsp+0x20]
    0x2813214: call   1efeab0 <Types::Vector<GameCore::DiplomaticVisibilityTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2813219: xor    r14d,r14d
    0x281321c: cmp    ebp,eax
    0x281321e: jne    281330e
    0x2813224: lea    rdi,[rsp+0x8]
    0x2813229: call   1fac4e0 <Types::Vector<GameCore::AgendaTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x281322e: xor    edx,edx
    0x2813230: mov    rdi,rbx
    0x2813233: mov    esi,eax
    0x2813235: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x281323a: call   1ed7de0 <GameCore::Cache::Player::Manager::GetInstance()@plt>
    0x281323f: lea    rdi,[rsp+0x8]
    0x2813244: call   1fac4e0 <Types::Vector<GameCore::AgendaTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2813249: test   eax,eax
    0x281324b: je     2813308
    0x2813251: mov    r14d,0x1
    0x2813257: xor    ebp,ebp
    0x2813259: lea    r15,[rsp+0x8]
    0x281325e: lea    r12,[rip+0x620ec2]        # 2e34127 <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x347>
    0x2813265: lea    r13,[rsp+0x20]
    0x281326a: nop    WORD PTR [rax+rax*1+0x0]
    0x2813270: mov    rdi,r15
    0x2813273: mov    rsi,rbp
    0x2813276: call   1eafc30 <Types::Vector<GameCore::AgendaTypes, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x281327b: cmp    DWORD PTR [rax],0xffffffff
    0x281327e: je     28132f1
    0x2813280: xor    esi,esi
    0x2813282: mov    edx,0x2
    0x2813287: mov    rdi,rbx
    0x281328a: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x281328f: mov    rdi,r15
    0x2813292: mov    rsi,rbp
    0x2813295: call   1eafc30 <Types::Vector<GameCore::AgendaTypes, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x281329a: mov    esi,DWORD PTR [rax]
    0x281329c: mov    rdi,rbx
    0x281329f: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x28132a4: mov    esi,0xfffffffe
    0x28132a9: mov    rdi,rbx
    0x28132ac: mov    rdx,r12
    0x28132af: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x28132b4: mov    rdi,r13
    0x28132b7: mov    rsi,rbp
    0x28132ba: call   1e86bf0 <Types::Vector<GameCore::DiplomaticVisibilityTypes, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x28132bf: mov    esi,DWORD PTR [rax]
    0x28132c1: mov    rdi,rbx
    0x28132c4: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x28132c9: mov    esi,0xfffffffe
    0x28132ce: mov    rdi,rbx
    0x28132d1: lea    rdx,[rip+0x724ab5]        # 2f37d8d <typeinfo name for GameCore::Game::DiplomaticRelations::Initialize(GameCore::Game::IInstance*)::$_5+0x1ed>
    0x28132d8: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x28132dd: mov    esi,0xfffffffe
    0x28132e2: mov    rdi,rbx
    0x28132e5: mov    edx,r14d
    0x28132e8: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x28132ed: add    r14d,0x1
    0x28132f1: add    rbp,0x1
    0x28132f5: mov    rdi,r15
    0x28132f8: call   1fac4e0 <Types::Vector<GameCore::AgendaTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x28132fd: mov    eax,eax
    0x28132ff: cmp    rbp,rax
    0x2813302: jb     2813270
    0x2813308: mov    r14d,0x1
    0x281330e: lea    rdi,[rsp+0x20]
    0x2813313: call   1eb1b70 <Types::Vector<GameCore::DiplomaticVisibilityTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2813318: lea    rdi,[rsp+0x8]
    0x281331d: call   1e1c180 <Types::Vector<GameCore::AgendaTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2813322: mov    eax,r14d
    0x2813325: add    rsp,0x38
    0x2813329: pop    rbx
    0x281332a: pop    r12
    0x281332c: pop    r13
    0x281332e: pop    r14
    0x2813330: pop    r15
    0x2813332: pop    rbp
    0x2813333: ret
    0x2813334: jmp    281333d
    0x2813336: jmp    281333d
    0x2813338: mov    rbx,rax
    0x281333b: jmp    281334a
    0x281333d: mov    rbx,rax
    0x2813340: lea    rdi,[rsp+0x20]
    0x2813345: call   1eb1b70 <Types::Vector<GameCore::DiplomaticVisibilityTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x281334a: lea    rdi,[rsp+0x8]
    0x281334f: call   1e1c180 <Types::Vector<GameCore::AgendaTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2813354: mov    rdi,rbx
    0x2813357: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x28131c0";
}
#endif // XP2 scaffold
