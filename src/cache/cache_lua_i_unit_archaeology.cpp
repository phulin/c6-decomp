
#if 0 // XP2 scaffold
// GameCore::Cache::Lua::IUnitArchaeology
// XP2 pending 0x27b0140
GameCore::Cache::Lua::IUnitArchaeology::IUnitArchaeology() {
    /* XP2 assembly
    0x27b0140: mov    rax,QWORD PTR [rip+0x136a8a1]        # 3b1a9e8 <vtable for GameCore::Cache::Lua::IUnitArchaeology+0x630a8>
    0x27b0147: add    rax,0x10
    0x27b014b: mov    QWORD PTR [rdi],rax
    0x27b014e: ret
    */
    throw "TODO: reconstruct 0x27b0140";
}
// XP2 pending 0x27afd60
void GameCore::Cache::Lua::IUnitArchaeology::Register(lua_State * L) {
    /* XP2 assembly
    0x27afd60: push   r14
    0x27afd62: push   rbx
    0x27afd63: push   rax
    0x27afd64: mov    r14,QWORD PTR [rip+0x135668d]        # 3b063f8 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnitArchaeology, GameCore::Cache::Unit::Archaeology>::ms_pkInitializer-0xfc918>
    0x27afd6b: cmp    QWORD PTR [r14],0x0
    0x27afd6f: je     27afd79
    0x27afd71: add    rsp,0x8
    0x27afd75: pop    rbx
    0x27afd76: pop    r14
    0x27afd78: ret
    0x27afd79: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x27afd7e: lea    rdx,[rip+0x763eca]        # 2f13c4f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitAbility, GameCore::Cache::Unit::Ability>+0x4f>
    0x27afd85: mov    edi,0x8
    0x27afd8a: mov    ecx,0x1b
    0x27afd8f: mov    r8d,0x33
    0x27afd95: xor    r9d,r9d
    0x27afd98: mov    esi,eax
    0x27afd9a: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x27afd9f: mov    rbx,rax
    0x27afda2: mov    QWORD PTR [rbx],0x0
    0x27afda9: mov    rdi,rbx
    0x27afdac: call   1f7b540 <GameCore::Cache::Lua::IUnitArchaeology::IUnitArchaeology()@plt>
    0x27afdb1: mov    rdi,QWORD PTR [r14]
    0x27afdb4: mov    QWORD PTR [r14],rbx
    0x27afdb7: test   rdi,rdi
    0x27afdba: je     27afd71
    0x27afdbc: add    rsp,0x8
    0x27afdc0: pop    rbx
    0x27afdc1: pop    r14
    0x27afdc3: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x27afd60";
}
// XP2 pending 0x27afde0
void GameCore::Cache::Lua::IUnitArchaeology::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x27afde0: push   rbp
    0x27afde1: push   rbx
    0x27afde2: push   rax
    0x27afde3: mov    ebp,edx
    0x27afde5: mov    rbx,rsi
    0x27afde8: mov    rsi,QWORD PTR [rip+0x135aab9]        # 3b0a8a8 <GameCore::Cache::Lua::IUnitArchaeology::lGetUnit(lua_State*)+0x135a978>
    0x27afdef: lea    rcx,[rip+0x763eb6]        # 2f13cac <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitAbility, GameCore::Cache::Unit::Ability>+0xac>
    0x27afdf6: xor    edx,edx
    0x27afdf8: xor    r8d,r8d
    0x27afdfb: mov    rdi,rbx
    0x27afdfe: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27afe03: lea    rdx,[rip+0x763ea3]        # 2f13cad <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitAbility, GameCore::Cache::Unit::Ability>+0xad>
    0x27afe0a: mov    rdi,rbx
    0x27afe0d: mov    esi,ebp
    0x27afe0f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27afe14: mov    rsi,QWORD PTR [rip+0x13707b5]        # 3b205d0 <GameCore::Cache::Lua::IUnitArchaeology::lGetActivationHighlightPlots(lua_State*)+0x1370670>
    0x27afe1b: lea    rcx,[rip+0x763e93]        # 2f13cb5 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitAbility, GameCore::Cache::Unit::Ability>+0xb5>
    0x27afe22: xor    edx,edx
    0x27afe24: xor    r8d,r8d
    0x27afe27: mov    rdi,rbx
    0x27afe2a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27afe2f: lea    rdx,[rip+0x763e80]        # 2f13cb6 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitAbility, GameCore::Cache::Unit::Ability>+0xb6>
    0x27afe36: mov    rdi,rbx
    0x27afe39: mov    esi,ebp
    0x27afe3b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27afe40: mov    rsi,QWORD PTR [rip+0x1363409]        # 3b13250 <GameCore::Cache::Lua::IUnitArchaeology::lGetAreaHighlightPlots(lua_State*)+0x1363200>
    0x27afe47: lea    rcx,[rip+0x763e84]        # 2f13cd2 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitAbility, GameCore::Cache::Unit::Ability>+0xd2>
    0x27afe4e: xor    edx,edx
    0x27afe50: xor    r8d,r8d
    0x27afe53: mov    rdi,rbx
    0x27afe56: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27afe5b: lea    rdx,[rip+0x763e71]        # 2f13cd3 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitAbility, GameCore::Cache::Unit::Ability>+0xd3>
    0x27afe62: mov    rdi,rbx
    0x27afe65: mov    esi,ebp
    0x27afe67: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27afe6c: mov    rsi,QWORD PTR [rip+0x137046d]        # 3b202e0 <GameCore::Cache::Lua::IUnitArchaeology::lGetArtifactIndex(lua_State*)+0x1370180>
    0x27afe73: lea    rcx,[rip+0x763e6f]        # 2f13ce9 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitAbility, GameCore::Cache::Unit::Ability>+0xe9>
    0x27afe7a: xor    edx,edx
    0x27afe7c: xor    r8d,r8d
    0x27afe7f: mov    rdi,rbx
    0x27afe82: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27afe87: lea    rdx,[rip+0x763e5c]        # 2f13cea <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitAbility, GameCore::Cache::Unit::Ability>+0xea>
    0x27afe8e: mov    rdi,rbx
    0x27afe91: mov    esi,ebp
    0x27afe93: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27afe98: mov    rsi,QWORD PTR [rip+0x136edc9]        # 3b1ec68 <GameCore::Cache::Lua::IUnitArchaeology::lGetGreatWorkIndex(lua_State*)+0x136eaf8>
    0x27afe9f: lea    rcx,[rip+0x763aa4]        # 2f1394a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x39a>
    0x27afea6: xor    edx,edx
    0x27afea8: xor    r8d,r8d
    0x27afeab: mov    rdi,rbx
    0x27afeae: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27afeb3: lea    rdx,[rip+0x763a91]        # 2f1394b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x39b>
    0x27afeba: mov    rdi,rbx
    0x27afebd: mov    esi,ebp
    0x27afebf: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27afec4: mov    rsi,QWORD PTR [rip+0x13592b5]        # 3b09180 <GameCore::Cache::Lua::IUnitArchaeology::lGetHomeCityID(lua_State*)+0x1359000>
    0x27afecb: lea    rcx,[rip+0x763e29]        # 2f13cfb <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitAbility, GameCore::Cache::Unit::Ability>+0xfb>
    0x27afed2: xor    edx,edx
    0x27afed4: xor    r8d,r8d
    0x27afed7: mov    rdi,rbx
    0x27afeda: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27afedf: lea    rdx,[rip+0x763e16]        # 2f13cfc <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitAbility, GameCore::Cache::Unit::Ability>+0xfc>
    0x27afee6: mov    rdi,rbx
    0x27afee9: mov    esi,ebp
    0x27afeeb: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27afef0: mov    rsi,QWORD PTR [rip+0x136d7b9]        # 3b1d6b0 <GameCore::Cache::Lua::IUnitArchaeology::lGetHomeBuilding(lua_State*)+0x136d520>
    0x27afef7: lea    rcx,[rip+0x763e0c]        # 2f13d0a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitAbility, GameCore::Cache::Unit::Ability>+0x10a>
    0x27afefe: xor    edx,edx
    0x27aff00: xor    r8d,r8d
    0x27aff03: mov    rdi,rbx
    0x27aff06: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27aff0b: lea    rdx,[rip+0x763df9]        # 2f13d0b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitAbility, GameCore::Cache::Unit::Ability>+0x10b>
    0x27aff12: mov    rdi,rbx
    0x27aff15: mov    esi,ebp
    0x27aff17: add    rsp,0x8
    0x27aff1b: pop    rbx
    0x27aff1c: pop    rbp
    0x27aff1d: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x27afde0";
}
// XP2 pending 0x27afdd0
void GameCore::Cache::Lua::IUnitArchaeology::HandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x27afdd0: jmp    1e85a50 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnitArchaeology, GameCore::Cache::Unit::Archaeology>::DefaultHandleMissingInstance(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x27afdd0";
}
// XP2 pending 0x27af690
const char * GameCore::Cache::Lua::IUnitArchaeology::GetTypeName() {
    /* XP2 assembly
    0x27af690: lea    rax,[rip+0x76435a]        # 2f139f1 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x441>
    0x27af697: ret
    */
    throw "TODO: reconstruct 0x27af690";
}
// XP2 pending 0x27aff30
int32 GameCore::Cache::Lua::IUnitArchaeology::lGetUnit(lua_State * L) {
    /* XP2 assembly
    0x27aff30: push   rbx
    0x27aff31: mov    rbx,rdi
    0x27aff34: mov    esi,0x1
    0x27aff39: mov    edx,0x1
    0x27aff3e: call   1e13510 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnitArchaeology, GameCore::Cache::Unit::Archaeology>::GetInstance(lua_State*, int, bool)@plt>
    0x27aff43: mov    rdi,rax
    0x27aff46: call   1fa3f80 <GameCore::Cache::Unit::Archaeology::GetUnit() const@plt>
    0x27aff4b: mov    rdi,rbx
    0x27aff4e: mov    rsi,rax
    0x27aff51: call   1e80e50 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::Push(lua_State*, GameCore::Cache::Unit::Instance*)@plt>
    0x27aff56: mov    eax,0x1
    0x27aff5b: pop    rbx
    0x27aff5c: ret
    */
    throw "TODO: reconstruct 0x27aff30";
}
// XP2 pending 0x27aff60
int32 GameCore::Cache::Lua::IUnitArchaeology::lGetActivationHighlightPlots(lua_State * L) {
    /* XP2 assembly
    0x27aff60: push   rbp
    0x27aff61: push   r15
    0x27aff63: push   r14
    0x27aff65: push   rbx
    0x27aff66: sub    rsp,0x428
    0x27aff6d: mov    r14,rdi
    0x27aff70: mov    esi,0x1
    0x27aff75: mov    edx,0x1
    0x27aff7a: call   1e13510 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnitArchaeology, GameCore::Cache::Unit::Archaeology>::GetInstance(lua_State*, int, bool)@plt>
    0x27aff7f: mov    rbx,rax
    0x27aff82: mov    esi,0x2
    0x27aff87: mov    edx,0xffffffff
    0x27aff8c: mov    rdi,r14
    0x27aff8f: call   1e0f070 <luaL_optinteger(lua_State*, int, int)@plt>
    0x27aff94: mov    ebp,eax
    0x27aff96: mov    r15,rsp
    0x27aff99: mov    rdi,r15
    0x27aff9c: call   1e39f70 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::Vector()@plt>
    0x27affa1: mov    rdi,rbx
    0x27affa4: mov    rsi,r15
    0x27affa7: mov    edx,ebp
    0x27affa9: call   1f466e0 <GameCore::Cache::Unit::Archaeology::GetActivationPlots(Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >&, int) const@plt>
    0x27affae: mov    rdi,rsp
    0x27affb1: call   1f44f30 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::size() const@plt>
    0x27affb6: test   eax,eax
    0x27affb8: je     27b0017
    0x27affba: mov    rdi,rsp
    0x27affbd: call   1f44f30 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::size() const@plt>
    0x27affc2: xor    edx,edx
    0x27affc4: mov    rdi,r14
    0x27affc7: mov    esi,eax
    0x27affc9: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27affce: mov    rdi,rsp
    0x27affd1: call   1f44f30 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::size() const@plt>
    0x27affd6: test   eax,eax
    0x27affd8: jle    27b0017
    0x27affda: xor    ebx,ebx
    0x27affdc: mov    r15,rsp
    0x27affdf: nop
    0x27affe0: mov    rdi,r15
    0x27affe3: mov    rsi,rbx
    0x27affe6: call   1f94bd0 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::operator[](unsigned long)@plt>
    0x27affeb: mov    esi,DWORD PTR [rax]
    0x27affed: mov    rdi,r14
    0x27afff0: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27afff5: add    rbx,0x1
    0x27afff9: mov    esi,0xfffffffe
    0x27afffe: mov    rdi,r14
    0x27b0001: mov    edx,ebx
    0x27b0003: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x27b0008: mov    rdi,r15
    0x27b000b: call   1f44f30 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::size() const@plt>
    0x27b0010: cdqe
    0x27b0012: cmp    rbx,rax
    0x27b0015: jl     27affe0
    0x27b0017: mov    rdi,rsp
    0x27b001a: call   1fa7770 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::~Vector()@plt>
    0x27b001f: mov    eax,0x1
    0x27b0024: add    rsp,0x428
    0x27b002b: pop    rbx
    0x27b002c: pop    r14
    0x27b002e: pop    r15
    0x27b0030: pop    rbp
    0x27b0031: ret
    0x27b0032: jmp    27b0034
    0x27b0034: mov    rbx,rax
    0x27b0037: mov    rdi,rsp
    0x27b003a: call   1fa7770 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::~Vector()@plt>
    0x27b003f: mov    rdi,rbx
    0x27b0042: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27aff60";
}
// XP2 pending 0x27b0050
int32 GameCore::Cache::Lua::IUnitArchaeology::lGetAreaHighlightPlots(lua_State * L) {
    /* XP2 assembly
    0x27b0050: push   r15
    0x27b0052: push   r14
    0x27b0054: push   rbx
    0x27b0055: sub    rsp,0x430
    0x27b005c: mov    r14,rdi
    0x27b005f: mov    esi,0x1
    0x27b0064: mov    edx,0x1
    0x27b0069: call   1e13510 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnitArchaeology, GameCore::Cache::Unit::Archaeology>::GetInstance(lua_State*, int, bool)@plt>
    0x27b006e: mov    rbx,rax
    0x27b0071: lea    r15,[rsp+0x8]
    0x27b0076: mov    rdi,r15
    0x27b0079: call   1e39f70 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::Vector()@plt>
    0x27b007e: mov    rdi,rbx
    0x27b0081: mov    rsi,r15
    0x27b0084: call   1e287a0 <GameCore::Cache::Unit::Archaeology::GetAreaHighlightPlots(Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >&) const@plt>
    0x27b0089: lea    rdi,[rsp+0x8]
    0x27b008e: call   1f44f30 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::size() const@plt>
    0x27b0093: test   eax,eax
    0x27b0095: je     27b0107
    0x27b0097: lea    rdi,[rsp+0x8]
    0x27b009c: call   1f44f30 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::size() const@plt>
    0x27b00a1: xor    edx,edx
    0x27b00a3: mov    rdi,r14
    0x27b00a6: mov    esi,eax
    0x27b00a8: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27b00ad: lea    rdi,[rsp+0x8]
    0x27b00b2: call   1f44f30 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::size() const@plt>
    0x27b00b7: test   eax,eax
    0x27b00b9: jle    27b0107
    0x27b00bb: xor    ebx,ebx
    0x27b00bd: lea    r15,[rsp+0x8]
    0x27b00c2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x27b00d0: mov    rdi,r15
    0x27b00d3: mov    rsi,rbx
    0x27b00d6: call   1f94bd0 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::operator[](unsigned long)@plt>
    0x27b00db: mov    esi,DWORD PTR [rax]
    0x27b00dd: mov    rdi,r14
    0x27b00e0: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27b00e5: add    rbx,0x1
    0x27b00e9: mov    esi,0xfffffffe
    0x27b00ee: mov    rdi,r14
    0x27b00f1: mov    edx,ebx
    0x27b00f3: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x27b00f8: mov    rdi,r15
    0x27b00fb: call   1f44f30 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::size() const@plt>
    0x27b0100: cdqe
    0x27b0102: cmp    rbx,rax
    0x27b0105: jl     27b00d0
    0x27b0107: lea    rdi,[rsp+0x8]
    0x27b010c: call   1fa7770 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::~Vector()@plt>
    0x27b0111: mov    eax,0x1
    0x27b0116: add    rsp,0x430
    0x27b011d: pop    rbx
    0x27b011e: pop    r14
    0x27b0120: pop    r15
    0x27b0122: ret
    0x27b0123: jmp    27b0125
    0x27b0125: mov    rbx,rax
    0x27b0128: lea    rdi,[rsp+0x8]
    0x27b012d: call   1fa7770 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::~Vector()@plt>
    0x27b0132: mov    rdi,rbx
    0x27b0135: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27b0050";
}
// XP2 pending 0x27b0160
int32 GameCore::Cache::Lua::IUnitArchaeology::lGetArtifactIndex(lua_State * L) {
    /* XP2 assembly
    0x27b0160: mov    rsi,QWORD PTR [rip+0x136a6d9]        # 3b1a840 <GameCore::Cache::Unit::Archaeology::GetArtifactIndex() const+0x136a4a0>
    0x27b0167: xor    edx,edx
    0x27b0169: jmp    1f341d0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitArchaeology, GameCore::Cache::Unit::Archaeology>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Unit::Archaeology::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27b0160";
}
// XP2 pending 0x27b0170
int32 GameCore::Cache::Lua::IUnitArchaeology::lGetGreatWorkIndex(lua_State * L) {
    /* XP2 assembly
    0x27b0170: mov    rsi,QWORD PTR [rip+0x136fbb1]        # 3b1fd28 <GameCore::Cache::Unit::Archaeology::GetGreatWorkIndex() const+0x136f928>
    0x27b0177: xor    edx,edx
    0x27b0179: jmp    1f427d0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitArchaeology, GameCore::Cache::Unit::Archaeology>::BasicLuaMethod<GameCore::GreatWorkListIndex>(lua_State*, GameCore::GreatWorkListIndex (GameCore::Cache::Unit::Archaeology::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27b0170";
}
// XP2 pending 0x27b0180
int32 GameCore::Cache::Lua::IUnitArchaeology::lGetHomeCityID(lua_State * L) {
    /* XP2 assembly
    0x27b0180: mov    rsi,QWORD PTR [rip+0x135ba41]        # 3b0bbc8 <GameCore::Cache::Unit::Archaeology::GetHomeCityID() const+0x135b768>
    0x27b0187: xor    edx,edx
    0x27b0189: jmp    1f97a80 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitArchaeology, GameCore::Cache::Unit::Archaeology>::BasicLuaMethod<unsigned int>(lua_State*, unsigned int (GameCore::Cache::Unit::Archaeology::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27b0180";
}
// XP2 pending 0x27b0190
int32 GameCore::Cache::Lua::IUnitArchaeology::lGetHomeBuilding(lua_State * L) {
    /* XP2 assembly
    0x27b0190: mov    rsi,QWORD PTR [rip+0x135ca21]        # 3b0cbb8 <GameCore::Cache::Unit::Archaeology::GetHomeBuilding() const+0x135c6f8>
    0x27b0197: xor    edx,edx
    0x27b0199: jmp    1e0c2d0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitArchaeology, GameCore::Cache::Unit::Archaeology>::BasicLuaMethod<GameCore::BuildingTypes>(lua_State*, GameCore::BuildingTypes (GameCore::Cache::Unit::Archaeology::*)() const)@plt>
    */
    throw "TODO: reconstruct 0x27b0190";
}
#endif // XP2 scaffold
