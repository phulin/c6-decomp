
#if 0 // XP2 scaffold
// GameCore::Cache::Lua::IUnitExperience
// XP2 pending 0x27b08d0
GameCore::Cache::Lua::IUnitExperience::IUnitExperience() {
    /* XP2 assembly
    0x27b08d0: mov    rax,QWORD PTR [rip+0x13664e1]        # 3b16db8 <vtable for GameCore::Cache::Lua::IUnitExperience+0x5f408>
    0x27b08d7: add    rax,0x10
    0x27b08db: mov    QWORD PTR [rdi],rax
    0x27b08de: ret
    */
    throw "TODO: reconstruct 0x27b08d0";
}
// XP2 pending 0x27b04f0
void GameCore::Cache::Lua::IUnitExperience::Register(lua_State * L) {
    /* XP2 assembly
    0x27b04f0: push   r14
    0x27b04f2: push   rbx
    0x27b04f3: push   rax
    0x27b04f4: mov    r14,QWORD PTR [rip+0x136dba5]        # 3b1e0a0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnitExperience, GameCore::Cache::Unit::Experience>::ms_pkInitializer-0xe4c80>
    0x27b04fb: cmp    QWORD PTR [r14],0x0
    0x27b04ff: je     27b0509
    0x27b0501: add    rsp,0x8
    0x27b0505: pop    rbx
    0x27b0506: pop    r14
    0x27b0508: ret
    0x27b0509: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x27b050e: lea    rdx,[rip+0x7638f3]        # 2f13e08 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitArchaeology, GameCore::Cache::Unit::Archaeology>+0x58>
    0x27b0515: mov    edi,0x8
    0x27b051a: mov    ecx,0x1a
    0x27b051f: mov    r8d,0x33
    0x27b0525: xor    r9d,r9d
    0x27b0528: mov    esi,eax
    0x27b052a: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x27b052f: mov    rbx,rax
    0x27b0532: mov    QWORD PTR [rbx],0x0
    0x27b0539: mov    rdi,rbx
    0x27b053c: call   1eedba0 <GameCore::Cache::Lua::IUnitExperience::IUnitExperience()@plt>
    0x27b0541: mov    rdi,QWORD PTR [r14]
    0x27b0544: mov    QWORD PTR [r14],rbx
    0x27b0547: test   rdi,rdi
    0x27b054a: je     27b0501
    0x27b054c: add    rsp,0x8
    0x27b0550: pop    rbx
    0x27b0551: pop    r14
    0x27b0553: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x27b04f0";
}
// XP2 pending 0x27b0570
void GameCore::Cache::Lua::IUnitExperience::PushMethods(lua_State * L, int t) {
    /* XP2 assembly
    0x27b0570: push   rbp
    0x27b0571: push   rbx
    0x27b0572: push   rax
    0x27b0573: mov    ebp,edx
    0x27b0575: mov    rbx,rsi
    0x27b0578: mov    rsi,QWORD PTR [rip+0x1355761]        # 3b05ce0 <GameCore::Cache::Lua::IUnitExperience::lGetUnit(lua_State*)+0x1355620>
    0x27b057f: lea    rcx,[rip+0x763726]        # 2f13cac <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitAbility, GameCore::Cache::Unit::Ability>+0xac>
    0x27b0586: xor    edx,edx
    0x27b0588: xor    r8d,r8d
    0x27b058b: mov    rdi,rbx
    0x27b058e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27b0593: lea    rdx,[rip+0x763713]        # 2f13cad <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitAbility, GameCore::Cache::Unit::Ability>+0xad>
    0x27b059a: mov    rdi,rbx
    0x27b059d: mov    esi,ebp
    0x27b059f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27b05a4: mov    rsi,QWORD PTR [rip+0x13658f5]        # 3b15ea0 <GameCore::Cache::Lua::IUnitExperience::lGetExperiencePoints(lua_State*)+0x13657b0>
    0x27b05ab: lea    rcx,[rip+0x7638b2]        # 2f13e64 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitArchaeology, GameCore::Cache::Unit::Archaeology>+0xb4>
    0x27b05b2: xor    edx,edx
    0x27b05b4: xor    r8d,r8d
    0x27b05b7: mov    rdi,rbx
    0x27b05ba: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27b05bf: lea    rdx,[rip+0x76389f]        # 2f13e65 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitArchaeology, GameCore::Cache::Unit::Archaeology>+0xb5>
    0x27b05c6: mov    rdi,rbx
    0x27b05c9: mov    esi,ebp
    0x27b05cb: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27b05d0: mov    rsi,QWORD PTR [rip+0x135d8c9]        # 3b0dea0 <GameCore::Cache::Lua::IUnitExperience::lGetExperienceForNextLevel(lua_State*)+0x135d780>
    0x27b05d7: lea    rcx,[rip+0x76389b]        # 2f13e79 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitArchaeology, GameCore::Cache::Unit::Archaeology>+0xc9>
    0x27b05de: xor    edx,edx
    0x27b05e0: xor    r8d,r8d
    0x27b05e3: mov    rdi,rbx
    0x27b05e6: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27b05eb: lea    rdx,[rip+0x763888]        # 2f13e7a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitArchaeology, GameCore::Cache::Unit::Archaeology>+0xca>
    0x27b05f2: mov    rdi,rbx
    0x27b05f5: mov    esi,ebp
    0x27b05f7: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27b05fc: mov    rsi,QWORD PTR [rip+0x135df6d]        # 3b0e570 <GameCore::Cache::Lua::IUnitExperience::lGetLevel(lua_State*)+0x135de20>
    0x27b0603: lea    rcx,[rip+0x76388a]        # 2f13e94 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitArchaeology, GameCore::Cache::Unit::Archaeology>+0xe4>
    0x27b060a: xor    edx,edx
    0x27b060c: xor    r8d,r8d
    0x27b060f: mov    rdi,rbx
    0x27b0612: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27b0617: lea    rdx,[rip+0x763877]        # 2f13e95 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitArchaeology, GameCore::Cache::Unit::Archaeology>+0xe5>
    0x27b061e: mov    rdi,rbx
    0x27b0621: mov    esi,ebp
    0x27b0623: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27b0628: mov    rsi,QWORD PTR [rip+0x136ec81]        # 3b1f2b0 <GameCore::Cache::Lua::IUnitExperience::lHasPromotion(lua_State*)+0x136eb30>
    0x27b062f: lea    rcx,[rip+0x75f0dc]        # 2f0f712 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameReligion, GameCore::Cache::Game::Religion>+0x122>
    0x27b0636: xor    edx,edx
    0x27b0638: xor    r8d,r8d
    0x27b063b: mov    rdi,rbx
    0x27b063e: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27b0643: lea    rdx,[rip+0x75f0c9]        # 2f0f713 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameReligion, GameCore::Cache::Game::Religion>+0x123>
    0x27b064a: mov    rdi,rbx
    0x27b064d: mov    esi,ebp
    0x27b064f: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27b0654: mov    rsi,QWORD PTR [rip+0x136b335]        # 3b1b990 <GameCore::Cache::Lua::IUnitExperience::lGetPromotions(lua_State*)+0x136b1c0>
    0x27b065b: lea    rcx,[rip+0x76383c]        # 2f13e9e <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitArchaeology, GameCore::Cache::Unit::Archaeology>+0xee>
    0x27b0662: xor    edx,edx
    0x27b0664: xor    r8d,r8d
    0x27b0667: mov    rdi,rbx
    0x27b066a: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27b066f: lea    rdx,[rip+0x763829]        # 2f13e9f <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitArchaeology, GameCore::Cache::Unit::Archaeology>+0xef>
    0x27b0676: mov    rdi,rbx
    0x27b0679: mov    esi,ebp
    0x27b067b: call   1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    0x27b0680: mov    rsi,QWORD PTR [rip+0x135b739]        # 3b0bdc0 <GameCore::Cache::Lua::IUnitExperience::lGetVeteranName(lua_State*)+0x135b520>
    0x27b0687: lea    rcx,[rip+0x76381f]        # 2f13ead <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitArchaeology, GameCore::Cache::Unit::Archaeology>+0xfd>
    0x27b068e: xor    edx,edx
    0x27b0690: xor    r8d,r8d
    0x27b0693: mov    rdi,rbx
    0x27b0696: call   1e29af0 <hks_pushnamedcclosure(lua_State*, int (*)(lua_State*), int, char const*, int)@plt>
    0x27b069b: lea    rdx,[rip+0x76380c]        # 2f13eae <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitArchaeology, GameCore::Cache::Unit::Archaeology>+0xfe>
    0x27b06a2: mov    rdi,rbx
    0x27b06a5: mov    esi,ebp
    0x27b06a7: add    rsp,0x8
    0x27b06ab: pop    rbx
    0x27b06ac: pop    rbp
    0x27b06ad: jmp    1f30360 <lua_setfield(lua_State*, int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x27b0570";
}
// XP2 pending 0x27b0560
void GameCore::Cache::Lua::IUnitExperience::HandleMissingInstance(lua_State * L) {
    /* XP2 assembly
    0x27b0560: jmp    1edcf20 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnitExperience, GameCore::Cache::Unit::Experience>::DefaultHandleMissingInstance(lua_State*)@plt>
    */
    throw "TODO: reconstruct 0x27b0560";
}
// XP2 pending 0x27af6a0
const char * GameCore::Cache::Lua::IUnitExperience::GetTypeName() {
    /* XP2 assembly
    0x27af6a0: lea    rax,[rip+0x76435f]        # 2f13a06 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x456>
    0x27af6a7: ret
    */
    throw "TODO: reconstruct 0x27af6a0";
}
// XP2 pending 0x27b06c0
int32 GameCore::Cache::Lua::IUnitExperience::lGetUnit(lua_State * L) {
    /* XP2 assembly
    0x27b06c0: push   rbx
    0x27b06c1: mov    rbx,rdi
    0x27b06c4: mov    esi,0x1
    0x27b06c9: mov    edx,0x1
    0x27b06ce: call   1e4a750 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnitExperience, GameCore::Cache::Unit::Experience>::GetInstance(lua_State*, int, bool)@plt>
    0x27b06d3: mov    rdi,rax
    0x27b06d6: call   1e01ee0 <GameCore::Cache::Unit::Experience::GetUnit() const@plt>
    0x27b06db: mov    rdi,rbx
    0x27b06de: mov    rsi,rax
    0x27b06e1: call   1e80e50 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::Push(lua_State*, GameCore::Cache::Unit::Instance*)@plt>
    0x27b06e6: mov    eax,0x1
    0x27b06eb: pop    rbx
    0x27b06ec: ret
    */
    throw "TODO: reconstruct 0x27b06c0";
}
// XP2 pending 0x27b06f0
int32 GameCore::Cache::Lua::IUnitExperience::lGetExperiencePoints(lua_State * L) {
    /* XP2 assembly
    0x27b06f0: push   rbx
    0x27b06f1: mov    rbx,rdi
    0x27b06f4: mov    esi,0x1
    0x27b06f9: mov    edx,0x1
    0x27b06fe: call   1e4a750 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnitExperience, GameCore::Cache::Unit::Experience>::GetInstance(lua_State*, int, bool)@plt>
    0x27b0703: mov    rdi,rax
    0x27b0706: call   1f15740 <GameCore::Cache::Unit::Experience::GetExperiencePoints() const@plt>
    0x27b070b: mov    rdi,rbx
    0x27b070e: mov    esi,eax
    0x27b0710: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27b0715: mov    eax,0x1
    0x27b071a: pop    rbx
    0x27b071b: ret
    */
    throw "TODO: reconstruct 0x27b06f0";
}
// XP2 pending 0x27b0720
int32 GameCore::Cache::Lua::IUnitExperience::lGetExperienceForNextLevel(lua_State * L) {
    /* XP2 assembly
    0x27b0720: push   rbx
    0x27b0721: mov    rbx,rdi
    0x27b0724: mov    esi,0x1
    0x27b0729: mov    edx,0x1
    0x27b072e: call   1e4a750 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnitExperience, GameCore::Cache::Unit::Experience>::GetInstance(lua_State*, int, bool)@plt>
    0x27b0733: mov    rdi,rax
    0x27b0736: call   1f80080 <GameCore::Cache::Unit::Experience::GetExperienceForNextLevel() const@plt>
    0x27b073b: mov    rdi,rbx
    0x27b073e: mov    esi,eax
    0x27b0740: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27b0745: mov    eax,0x1
    0x27b074a: pop    rbx
    0x27b074b: ret
    */
    throw "TODO: reconstruct 0x27b0720";
}
// XP2 pending 0x27b0750
int32 GameCore::Cache::Lua::IUnitExperience::lGetLevel(lua_State * L) {
    /* XP2 assembly
    0x27b0750: push   rbx
    0x27b0751: mov    rbx,rdi
    0x27b0754: mov    esi,0x1
    0x27b0759: mov    edx,0x1
    0x27b075e: call   1e4a750 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnitExperience, GameCore::Cache::Unit::Experience>::GetInstance(lua_State*, int, bool)@plt>
    0x27b0763: mov    rdi,rax
    0x27b0766: call   1e46870 <GameCore::Cache::Unit::Experience::GetLevel() const@plt>
    0x27b076b: mov    rdi,rbx
    0x27b076e: mov    esi,eax
    0x27b0770: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27b0775: mov    eax,0x1
    0x27b077a: pop    rbx
    0x27b077b: ret
    */
    throw "TODO: reconstruct 0x27b0750";
}
// XP2 pending 0x27b0780
int32 GameCore::Cache::Lua::IUnitExperience::lHasPromotion(lua_State * L) {
    /* XP2 assembly
    0x27b0780: push   r14
    0x27b0782: push   rbx
    0x27b0783: push   rax
    0x27b0784: mov    rbx,rdi
    0x27b0787: mov    esi,0x1
    0x27b078c: mov    edx,0x1
    0x27b0791: call   1e4a750 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnitExperience, GameCore::Cache::Unit::Experience>::GetInstance(lua_State*, int, bool)@plt>
    0x27b0796: mov    r14,rax
    0x27b0799: mov    esi,0x2
    0x27b079e: mov    rdi,rbx
    0x27b07a1: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x27b07a6: mov    rdi,r14
    0x27b07a9: mov    esi,eax
    0x27b07ab: call   1e97d90 <GameCore::Cache::Unit::Experience::HasPromotion(GameCore::UnitPromotionTypes) const@plt>
    0x27b07b0: movzx  esi,al
    0x27b07b3: mov    rdi,rbx
    0x27b07b6: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x27b07bb: mov    eax,0x1
    0x27b07c0: add    rsp,0x8
    0x27b07c4: pop    rbx
    0x27b07c5: pop    r14
    0x27b07c7: ret
    */
    throw "TODO: reconstruct 0x27b0780";
}
// XP2 pending 0x27b07d0
int32 GameCore::Cache::Lua::IUnitExperience::lGetPromotions(lua_State * L) {
    /* XP2 assembly
    0x27b07d0: push   rbp
    0x27b07d1: push   r15
    0x27b07d3: push   r14
    0x27b07d5: push   rbx
    0x27b07d6: sub    rsp,0x18
    0x27b07da: mov    r14,rdi
    0x27b07dd: mov    esi,0x1
    0x27b07e2: mov    edx,0x1
    0x27b07e7: call   1e4a750 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnitExperience, GameCore::Cache::Unit::Experience>::GetInstance(lua_State*, int, bool)@plt>
    0x27b07ec: mov    rbx,rax
    0x27b07ef: mov    rbp,rsp
    0x27b07f2: mov    rdi,rbp
    0x27b07f5: call   1eef2a0 <Types::Vector<GameCore::UnitPromotionTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x27b07fa: mov    rdi,rbx
    0x27b07fd: mov    rsi,rbp
    0x27b0800: call   1faeb30 <GameCore::Cache::Unit::Experience::GetPromotions(Types::Vector<GameCore::UnitPromotionTypes, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x27b0805: mov    rdi,rsp
    0x27b0808: call   1e67270 <Types::Vector<GameCore::UnitPromotionTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x27b080d: xor    edx,edx
    0x27b080f: mov    rdi,r14
    0x27b0812: mov    esi,eax
    0x27b0814: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27b0819: mov    rbp,rsp
    0x27b081c: mov    rdi,rbp
    0x27b081f: call   1e405d0 <Types::Vector<GameCore::UnitPromotionTypes, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x27b0824: mov    rbx,rax
    0x27b0827: mov    rdi,rbp
    0x27b082a: call   1edb530 <Types::Vector<GameCore::UnitPromotionTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x27b082f: mov    r15,rax
    0x27b0832: cmp    rbx,r15
    0x27b0835: je     27b0865
    0x27b0837: mov    ebp,0x1
    0x27b083c: nop    DWORD PTR [rax+0x0]
    0x27b0840: mov    esi,DWORD PTR [rbx]
    0x27b0842: mov    rdi,r14
    0x27b0845: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27b084a: mov    esi,0xfffffffe
    0x27b084f: mov    rdi,r14
    0x27b0852: mov    edx,ebp
    0x27b0854: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x27b0859: add    ebp,0x1
    0x27b085c: add    rbx,0x4
    0x27b0860: cmp    r15,rbx
    0x27b0863: jne    27b0840
    0x27b0865: mov    rdi,rsp
    0x27b0868: call   1eb7f90 <Types::Vector<GameCore::UnitPromotionTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27b086d: mov    eax,0x1
    0x27b0872: add    rsp,0x18
    0x27b0876: pop    rbx
    0x27b0877: pop    r14
    0x27b0879: pop    r15
    0x27b087b: pop    rbp
    0x27b087c: ret
    0x27b087d: jmp    27b087f
    0x27b087f: mov    rbx,rax
    0x27b0882: mov    rdi,rsp
    0x27b0885: call   1eb7f90 <Types::Vector<GameCore::UnitPromotionTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27b088a: mov    rdi,rbx
    0x27b088d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27b07d0";
}
// XP2 pending 0x27b08a0
int32 GameCore::Cache::Lua::IUnitExperience::lGetVeteranName(lua_State * L) {
    /* XP2 assembly
    0x27b08a0: push   rbx
    0x27b08a1: mov    rbx,rdi
    0x27b08a4: mov    esi,0x1
    0x27b08a9: mov    edx,0x1
    0x27b08ae: call   1e4a750 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnitExperience, GameCore::Cache::Unit::Experience>::GetInstance(lua_State*, int, bool)@plt>
    0x27b08b3: mov    rdi,rax
    0x27b08b6: call   1e9c2e0 <GameCore::Cache::Unit::Experience::GetVeteranName() const@plt>
    0x27b08bb: mov    rdi,rbx
    0x27b08be: mov    rsi,rax
    0x27b08c1: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27b08c6: mov    eax,0x1
    0x27b08cb: pop    rbx
    0x27b08cc: ret
    */
    throw "TODO: reconstruct 0x27b08a0";
}
#endif // XP2 scaffold
