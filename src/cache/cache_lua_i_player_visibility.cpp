
#if 0 // XP2 scaffold
// GameCore::Cache::Lua::IPlayerVisibility
// XP2 pending 0x27aa4c0
GameCore::Cache::Lua::IPlayerVisibility::IPlayerVisibility() {
    /* XP2 assembly
    0x27aa4c0: mov    rax,QWORD PTR [rip+0x13600f9]        # 3b0a5c0 <vtable for GameCore::Cache::Lua::IPlayerVisibility+0x52f90>
    0x27aa4c7: add    rax,0x10
    0x27aa4cb: mov    QWORD PTR [rdi],rax
    0x27aa4ce: ret
    */
    throw "TODO: reconstruct 0x27aa4c0";
}
// XP2 pending 0x27a9fa0
void GameCore::Cache::Lua::IPlayerVisibility::Register(lua_State * L) {
    /* XP2 assembly
    0x27a9fa0: push   r15
    0x27a9fa2: push   r14
    0x27a9fa4: push   rbx
    0x27a9fa5: mov    r14,rdi
    0x27a9fa8: mov    r15,QWORD PTR [rip+0x1360d49]        # 3b0acf8 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerVisibility, GameCore::Lua::PlayerReference>::ms_pkInitializer-0xf7ff8>
    0x27a9faf: cmp    QWORD PTR [r15],0x0
    0x27a9fb3: jne    27a9ffd
    0x27a9fb5: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x27a9fba: lea    rdx,[rip+0x768afe]        # 2f12abf <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerUnits, GameCore::Cache::Player::Units>+0x4f>
    0x27a9fc1: mov    edi,0x8
    0x27a9fc6: mov    ecx,0x38
    0x27a9fcb: mov    r8d,0x33
    0x27a9fd1: xor    r9d,r9d
    0x27a9fd4: mov    esi,eax
    0x27a9fd6: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x27a9fdb: mov    rbx,rax
    0x27a9fde: mov    QWORD PTR [rbx],0x0
    0x27a9fe5: mov    rdi,rbx
    0x27a9fe8: call   1e84a10 <GameCore::Cache::Lua::IPlayerVisibility::IPlayerVisibility()@plt>
    0x27a9fed: mov    rdi,QWORD PTR [r15]
    0x27a9ff0: mov    QWORD PTR [r15],rbx
    0x27a9ff3: test   rdi,rdi
    0x27a9ff6: je     27a9ffd
    0x27a9ff8: call   1e79f60 <operator delete(void*)@plt>
    0x27a9ffd: mov    rsi,QWORD PTR [rip+0x135f3bc]        # 3b093c0 <GameCore::Cache::Lua::IPlayerVisibility::pRegister(lua_State*)+0x135f3a0>
    0x27aa004: xor    edx,edx
    0x27aa006: mov    rdi,r14
    0x27aa009: pop    rbx
    0x27aa00a: pop    r14
    0x27aa00c: pop    r15
    0x27aa00e: jmp    1f68dd0 <Lua::Details::CCallWithErrorHandling(lua_State*, int (*)(lua_State*), void*)@plt>
    */
    throw "TODO: reconstruct 0x27a9fa0";
}
// XP2 pending 0x27aa0e0
void GameCore::Cache::Lua::IPlayerVisibility::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x27aa0e0: push   rbp
    0x27aa0e1: push   rbx
    0x27aa0e2: push   rax
    0x27aa0e3: mov    ebp,edx
    0x27aa0e5: mov    rbx,rsi
    0x27aa0e8: mov    rsi,QWORD PTR [rip+0x1370441]        # 3b1a530 <GameCore::Cache::Lua::IPlayerVisibility::lIsRevealed(lua_State*)+0x1370360>
    0x27aa0ef: lea    rcx,[rip+0x768a27]        # 2f12b1d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerUnits, GameCore::Cache::Player::Units>+0xad>
    0x27aa0f6: xor    edx,edx
    0x27aa0f8: xor    r8d,r8d
    0x27aa0fb: mov    rdi,rbx
    0x27aa0fe: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27aa103: lea    rdx,[rip+0x768a14]        # 2f12b1e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerUnits, GameCore::Cache::Player::Units>+0xae>
    0x27aa10a: mov    rdi,rbx
    0x27aa10d: mov    esi,ebp
    0x27aa10f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27aa114: mov    rsi,QWORD PTR [rip+0x1365b3d]        # 3b0fc58 <GameCore::Cache::Lua::IPlayerVisibility::lIsVisible(lua_State*)+0x13659f8>
    0x27aa11b: lea    rcx,[rip+0x768a07]        # 2f12b29 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerUnits, GameCore::Cache::Player::Units>+0xb9>
    0x27aa122: xor    edx,edx
    0x27aa124: xor    r8d,r8d
    0x27aa127: mov    rdi,rbx
    0x27aa12a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27aa12f: lea    rdx,[rip+0x7689f4]        # 2f12b2a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerUnits, GameCore::Cache::Player::Units>+0xba>
    0x27aa136: mov    rdi,rbx
    0x27aa139: mov    esi,ebp
    0x27aa13b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27aa140: mov    rsi,QWORD PTR [rip+0x1368941]        # 3b12a88 <GameCore::Cache::Lua::IPlayerVisibility::lIsUnitVisible(lua_State*)+0x1368798>
    0x27aa147: lea    rcx,[rip+0x7689e6]        # 2f12b34 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerUnits, GameCore::Cache::Player::Units>+0xc4>
    0x27aa14e: xor    edx,edx
    0x27aa150: xor    r8d,r8d
    0x27aa153: mov    rdi,rbx
    0x27aa156: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27aa15b: lea    rdx,[rip+0x7689d3]        # 2f12b35 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerUnits, GameCore::Cache::Player::Units>+0xc5>
    0x27aa162: mov    rdi,rbx
    0x27aa165: mov    esi,ebp
    0x27aa167: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27aa16c: mov    rsi,QWORD PTR [rip+0x135ddf5]        # 3b07f68 <GameCore::Cache::Lua::IPlayerVisibility::lGetState(lua_State*)+0x135dc18>
    0x27aa173: lea    rcx,[rip+0x7689c9]        # 2f12b43 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerUnits, GameCore::Cache::Player::Units>+0xd3>
    0x27aa17a: xor    edx,edx
    0x27aa17c: xor    r8d,r8d
    0x27aa17f: mov    rdi,rbx
    0x27aa182: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27aa187: lea    rdx,[rip+0x7689b6]        # 2f12b44 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerUnits, GameCore::Cache::Player::Units>+0xd4>
    0x27aa18e: mov    rdi,rbx
    0x27aa191: mov    esi,ebp
    0x27aa193: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27aa198: mov    rsi,QWORD PTR [rip+0x1371b79]        # 3b1bd18 <GameCore::Cache::Lua::IPlayerVisibility::lGetLayerValue(lua_State*)+0x1371938>
    0x27aa19f: lea    rcx,[rip+0x7689a7]        # 2f12b4d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerUnits, GameCore::Cache::Player::Units>+0xdd>
    0x27aa1a6: xor    edx,edx
    0x27aa1a8: xor    r8d,r8d
    0x27aa1ab: mov    rdi,rbx
    0x27aa1ae: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27aa1b3: lea    rdx,[rip+0x768994]        # 2f12b4e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerUnits, GameCore::Cache::Player::Units>+0xde>
    0x27aa1ba: mov    rdi,rbx
    0x27aa1bd: mov    esi,ebp
    0x27aa1bf: add    rsp,0x8
    0x27aa1c3: pop    rbx
    0x27aa1c4: pop    rbp
    0x27aa1c5: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x27aa0e0";
}
// XP2 pending 0x27aa470
void GameCore::Cache::Lua::IPlayerVisibility::HandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x27aa470: jmp    1efeaa0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerVisibility, GameCore::Lua::PlayerReference>::DefaultHandleMissingInstance(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x27aa470";
}
// XP2 pending 0x27aa910
const char * GameCore::Cache::Lua::IPlayerVisibility::GetTypeName() {
    /* XP2 assembly
    0x27aa910: lea    rax,[rip+0x768257]        # 2f12b6e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerUnits, GameCore::Cache::Player::Units>+0xfe>
    0x27aa917: ret
    */
    throw "TODO: reconstruct 0x27aa910";
}
// XP2 pending 0x27aa020
int GameCore::Cache::Lua::IPlayerVisibility::pRegister(lua_State * L) {
    /* XP2 assembly
    0x27aa020: push   rbp
    0x27aa021: push   rbx
    0x27aa022: push   rax
    0x27aa023: mov    rbx,rdi
    0x27aa026: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x27aa02b: mov    rdi,rax
    0x27aa02e: call   1eec120 <GameCore::Player::Manager::GetPlayerToID() const@plt>
    0x27aa033: test   rax,rax
    0x27aa036: je     27aa0c9
    0x27aa03c: lea    rsi,[rip+0x768b19]        # 2f12b5c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerUnits, GameCore::Cache::Player::Units>+0xec>
    0x27aa043: mov    rdi,rbx
    0x27aa046: call   1e5aea0 <lua_getglobal(lua_State*, char const*)@plt>
    0x27aa04b: mov    esi,0xffffffff
    0x27aa050: mov    rdi,rbx
    0x27aa053: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x27aa058: test   eax,eax
    0x27aa05a: je     27aa091
    0x27aa05c: mov    esi,0x1
    0x27aa061: mov    rdi,rbx
    0x27aa064: call   1f9f1e0 <lua_pop(lua_State*, int)@plt>
    0x27aa069: xor    esi,esi
    0x27aa06b: xor    edx,edx
    0x27aa06d: mov    rdi,rbx
    0x27aa070: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27aa075: mov    esi,0xffffffff
    0x27aa07a: mov    rdi,rbx
    0x27aa07d: call   1e46800 <lua_pushvalue(lua_State*, int)@plt>
    0x27aa082: lea    rsi,[rip+0x768ad3]        # 2f12b5c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerUnits, GameCore::Cache::Player::Units>+0xec>
    0x27aa089: mov    rdi,rbx
    0x27aa08c: call   1f21900 <lua_setglobal(lua_State*, char const*)@plt>
    0x27aa091: xor    ebp,ebp
    0x27aa093: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x27aa0a0: mov    edi,ebp
    0x27aa0a2: call   1e88fc0 <GameCore::Cache::Lua::IPlayer::GetPlayerReference(GameCore::PlayerTypes)@plt>
    0x27aa0a7: mov    rdi,rbx
    0x27aa0aa: mov    rsi,rax
    0x27aa0ad: call   1ec8c60 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerVisibility, GameCore::Lua::PlayerReference>::Push(lua_State*, GameCore::Lua::PlayerReference*)@plt>
    0x27aa0b2: mov    esi,0xfffffffe
    0x27aa0b7: mov    rdi,rbx
    0x27aa0ba: mov    edx,ebp
    0x27aa0bc: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x27aa0c1: add    ebp,0x1
    0x27aa0c4: cmp    ebp,0x40
    0x27aa0c7: jne    27aa0a0
    0x27aa0c9: xor    eax,eax
    0x27aa0cb: add    rsp,0x8
    0x27aa0cf: pop    rbx
    0x27aa0d0: pop    rbp
    0x27aa0d1: ret
    */
    throw "TODO: reconstruct 0x27aa020";
}
// XP2 pending 0x27aa260
int32 GameCore::Cache::Lua::IPlayerVisibility::lIsVisible(lua_State * L) {
    /* XP2 assembly
    0x27aa260: push   r15
    0x27aa262: push   r14
    0x27aa264: push   r12
    0x27aa266: push   rbx
    0x27aa267: push   rax
    0x27aa268: mov    r14,rdi
    0x27aa26b: mov    esi,0x1
    0x27aa270: mov    edx,0x1
    0x27aa275: call   1e964c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerVisibility, GameCore::Lua::PlayerReference>::GetInstance(lua_State*, int, bool)@plt>
    0x27aa27a: mov    edi,DWORD PTR [rax]
    0x27aa27c: call   27aa480 <GameCore::Cache::Lua::GetVisibilityInstance(GameCore::PlayerTypes)>
    0x27aa281: mov    r15,rax
    0x27aa284: test   r15,r15
    0x27aa287: je     27aa2da
    0x27aa289: mov    r12,rsp
    0x27aa28c: mov    rdi,r12
    0x27aa28f: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x27aa294: xor    ebx,ebx
    0x27aa296: mov    edx,0x2
    0x27aa29b: xor    ecx,ecx
    0x27aa29d: xor    r8d,r8d
    0x27aa2a0: mov    rdi,r14
    0x27aa2a3: mov    rsi,r12
    0x27aa2a6: call   1f773c0 <GameCore::Cache::Lua::Utility::GetPlotLocation(lua_State*, GameCore::PlotCoord*, int, int, int*)@plt>
    0x27aa2ab: test   al,al
    0x27aa2ad: je     27aa2dc
    0x27aa2af: mov    rdi,rsp
    0x27aa2b2: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x27aa2b7: xor    esi,esi
    0x27aa2b9: test   al,al
    0x27aa2bb: je     27aa2cb
    0x27aa2bd: mov    rsi,rsp
    0x27aa2c0: mov    rdi,r15
    0x27aa2c3: call   1e5e0a0 <GameCore::Cache::Map::Player::Visibility::Instance::IsVisible(GameCore::PlotCoord const&) const@plt>
    0x27aa2c8: movzx  esi,al
    0x27aa2cb: mov    rdi,r14
    0x27aa2ce: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x27aa2d3: mov    ebx,0x1
    0x27aa2d8: jmp    27aa2dc
    0x27aa2da: xor    ebx,ebx
    0x27aa2dc: mov    eax,ebx
    0x27aa2de: add    rsp,0x8
    0x27aa2e2: pop    rbx
    0x27aa2e3: pop    r12
    0x27aa2e5: pop    r14
    0x27aa2e7: pop    r15
    0x27aa2e9: ret
    */
    throw "TODO: reconstruct 0x27aa260";
}
// XP2 pending 0x27aa2f0
int32 GameCore::Cache::Lua::IPlayerVisibility::lIsUnitVisible(lua_State * L) {
    /* XP2 assembly
    0x27aa2f0: push   rbp
    0x27aa2f1: push   r14
    0x27aa2f3: push   rbx
    0x27aa2f4: mov    r14,rdi
    0x27aa2f7: mov    esi,0x1
    0x27aa2fc: mov    edx,0x1
    0x27aa301: call   1e964c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerVisibility, GameCore::Lua::PlayerReference>::GetInstance(lua_State*, int, bool)@plt>
    0x27aa306: mov    edi,DWORD PTR [rax]
    0x27aa308: call   27aa480 <GameCore::Cache::Lua::GetVisibilityInstance(GameCore::PlayerTypes)>
    0x27aa30d: mov    rbx,rax
    0x27aa310: xor    ebp,ebp
    0x27aa312: test   rbx,rbx
    0x27aa315: je     27aa349
    0x27aa317: mov    esi,0x2
    0x27aa31c: mov    edx,0x1
    0x27aa321: mov    rdi,r14
    0x27aa324: call   1ec8610 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x27aa329: test   rax,rax
    0x27aa32c: je     27aa349
    0x27aa32e: mov    rdi,rbx
    0x27aa331: mov    rsi,rax
    0x27aa334: call   1e4a520 <GameCore::Cache::Map::Player::Visibility::Instance::IsVisible(GameCore::Cache::Unit::Instance const*) const@plt>
    0x27aa339: movzx  esi,al
    0x27aa33c: mov    rdi,r14
    0x27aa33f: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x27aa344: mov    ebp,0x1
    0x27aa349: mov    eax,ebp
    0x27aa34b: pop    rbx
    0x27aa34c: pop    r14
    0x27aa34e: pop    rbp
    0x27aa34f: ret
    */
    throw "TODO: reconstruct 0x27aa2f0";
}
// XP2 pending 0x27aa1d0
int32 GameCore::Cache::Lua::IPlayerVisibility::lIsRevealed(lua_State * L) {
    /* XP2 assembly
    0x27aa1d0: push   r15
    0x27aa1d2: push   r14
    0x27aa1d4: push   r12
    0x27aa1d6: push   rbx
    0x27aa1d7: push   rax
    0x27aa1d8: mov    r14,rdi
    0x27aa1db: mov    esi,0x1
    0x27aa1e0: mov    edx,0x1
    0x27aa1e5: call   1e964c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerVisibility, GameCore::Lua::PlayerReference>::GetInstance(lua_State*, int, bool)@plt>
    0x27aa1ea: mov    edi,DWORD PTR [rax]
    0x27aa1ec: call   27aa480 <GameCore::Cache::Lua::GetVisibilityInstance(GameCore::PlayerTypes)>
    0x27aa1f1: mov    r15,rax
    0x27aa1f4: test   r15,r15
    0x27aa1f7: je     27aa24a
    0x27aa1f9: mov    r12,rsp
    0x27aa1fc: mov    rdi,r12
    0x27aa1ff: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x27aa204: xor    ebx,ebx
    0x27aa206: mov    edx,0x2
    0x27aa20b: xor    ecx,ecx
    0x27aa20d: xor    r8d,r8d
    0x27aa210: mov    rdi,r14
    0x27aa213: mov    rsi,r12
    0x27aa216: call   1f773c0 <GameCore::Cache::Lua::Utility::GetPlotLocation(lua_State*, GameCore::PlotCoord*, int, int, int*)@plt>
    0x27aa21b: test   al,al
    0x27aa21d: je     27aa24c
    0x27aa21f: mov    rdi,rsp
    0x27aa222: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x27aa227: xor    esi,esi
    0x27aa229: test   al,al
    0x27aa22b: je     27aa23b
    0x27aa22d: mov    rsi,rsp
    0x27aa230: mov    rdi,r15
    0x27aa233: call   1eee1a0 <GameCore::Cache::Map::Player::Visibility::Instance::IsRevealed(GameCore::PlotCoord const&) const@plt>
    0x27aa238: movzx  esi,al
    0x27aa23b: mov    rdi,r14
    0x27aa23e: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x27aa243: mov    ebx,0x1
    0x27aa248: jmp    27aa24c
    0x27aa24a: xor    ebx,ebx
    0x27aa24c: mov    eax,ebx
    0x27aa24e: add    rsp,0x8
    0x27aa252: pop    rbx
    0x27aa253: pop    r12
    0x27aa255: pop    r14
    0x27aa257: pop    r15
    0x27aa259: ret
    */
    throw "TODO: reconstruct 0x27aa1d0";
}
// XP2 pending 0x27aa350
int32 GameCore::Cache::Lua::IPlayerVisibility::lGetState(lua_State * L) {
    /* XP2 assembly
    0x27aa350: push   r15
    0x27aa352: push   r14
    0x27aa354: push   rbx
    0x27aa355: sub    rsp,0x10
    0x27aa359: mov    rbx,rdi
    0x27aa35c: mov    esi,0x1
    0x27aa361: mov    edx,0x1
    0x27aa366: call   1e964c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerVisibility, GameCore::Lua::PlayerReference>::GetInstance(lua_State*, int, bool)@plt>
    0x27aa36b: mov    edi,DWORD PTR [rax]
    0x27aa36d: call   27aa480 <GameCore::Cache::Lua::GetVisibilityInstance(GameCore::PlayerTypes)>
    0x27aa372: mov    r14,rax
    0x27aa375: test   r14,r14
    0x27aa378: je     27aa3c2
    0x27aa37a: lea    r15,[rsp+0x8]
    0x27aa37f: mov    rdi,r15
    0x27aa382: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x27aa387: mov    edx,0x2
    0x27aa38c: xor    ecx,ecx
    0x27aa38e: xor    r8d,r8d
    0x27aa391: mov    rdi,rbx
    0x27aa394: mov    rsi,r15
    0x27aa397: call   1f773c0 <GameCore::Cache::Lua::Utility::GetPlotLocation(lua_State*, GameCore::PlotCoord*, int, int, int*)@plt>
    0x27aa39c: test   al,al
    0x27aa39e: je     27aa3c2
    0x27aa3a0: lea    rdi,[rsp+0x8]
    0x27aa3a5: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x27aa3aa: test   al,al
    0x27aa3ac: je     27aa3c2
    0x27aa3ae: lea    rsi,[rsp+0x8]
    0x27aa3b3: mov    rdi,r14
    0x27aa3b6: call   1ea55e0 <GameCore::Cache::Map::Player::Visibility::Instance::GetRevealedState(GameCore::PlotCoord const&) const@plt>
    0x27aa3bb: mov    rdi,rbx
    0x27aa3be: mov    esi,eax
    0x27aa3c0: jmp    27aa3c7
    0x27aa3c2: xor    esi,esi
    0x27aa3c4: mov    rdi,rbx
    0x27aa3c7: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27aa3cc: mov    eax,0x1
    0x27aa3d1: add    rsp,0x10
    0x27aa3d5: pop    rbx
    0x27aa3d6: pop    r14
    0x27aa3d8: pop    r15
    0x27aa3da: ret
    */
    throw "TODO: reconstruct 0x27aa350";
}
// XP2 pending 0x27aa3e0
int32 GameCore::Cache::Lua::IPlayerVisibility::lGetLayerValue(lua_State * L) {
    /* XP2 assembly
    0x27aa3e0: push   rbp
    0x27aa3e1: push   r15
    0x27aa3e3: push   r14
    0x27aa3e5: push   rbx
    0x27aa3e6: push   rax
    0x27aa3e7: mov    rbx,rdi
    0x27aa3ea: mov    esi,0x1
    0x27aa3ef: mov    edx,0x1
    0x27aa3f4: call   1e964c0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerVisibility, GameCore::Lua::PlayerReference>::GetInstance(lua_State*, int, bool)@plt>
    0x27aa3f9: mov    edi,DWORD PTR [rax]
    0x27aa3fb: call   27aa480 <GameCore::Cache::Lua::GetVisibilityInstance(GameCore::PlayerTypes)>
    0x27aa400: mov    r15,rax
    0x27aa403: test   r15,r15
    0x27aa406: je     27aa45f
    0x27aa408: mov    esi,0x2
    0x27aa40d: mov    rdi,rbx
    0x27aa410: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27aa415: mov    ebp,eax
    0x27aa417: xor    r14d,r14d
    0x27aa41a: lea    rsi,[rsp+0x4]
    0x27aa41f: mov    edx,0x3
    0x27aa424: xor    ecx,ecx
    0x27aa426: xor    r8d,r8d
    0x27aa429: mov    rdi,rbx
    0x27aa42c: call   1e10730 <GameCore::Cache::Lua::Utility::GetPlotIndex(lua_State*, int*, int, int, int*)@plt>
    0x27aa431: test   al,al
    0x27aa433: je     27aa462
    0x27aa435: mov    esi,DWORD PTR [rsp+0x4]
    0x27aa439: test   esi,esi
    0x27aa43b: js     27aa462
    0x27aa43d: mov    rdi,r15
    0x27aa440: mov    edx,ebp
    0x27aa442: call   1e19790 <GameCore::Cache::Map::Player::Visibility::Instance::GetLayerEntry(unsigned int, unsigned int) const@plt>
    0x27aa447: test   rax,rax
    0x27aa44a: je     27aa462
    0x27aa44c: movsx  esi,WORD PTR [rax]
    0x27aa44f: mov    rdi,rbx
    0x27aa452: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27aa457: mov    r14d,0x1
    0x27aa45d: jmp    27aa462
    0x27aa45f: xor    r14d,r14d
    0x27aa462: mov    eax,r14d
    0x27aa465: add    rsp,0x8
    0x27aa469: pop    rbx
    0x27aa46a: pop    r14
    0x27aa46c: pop    r15
    0x27aa46e: pop    rbp
    0x27aa46f: ret
    */
    throw "TODO: reconstruct 0x27aa3e0";
}
#endif // XP2 scaffold
