
#if 0 // XP2 scaffold
// GameCore::AI::AdjustPlayerYieldPerGreatPersonEffect
// XP2 pending 0x20d7c80
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustPlayerYieldPerGreatPersonEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20d7c80: push   rbp
    0x20d7c81: push   r14
    0x20d7c83: push   rbx
    0x20d7c84: sub    rsp,0x80
    0x20d7c8b: xorps  xmm0,xmm0
    0x20d7c8e: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20d7c93: lea    rdi,[rsp+0x20]
    0x20d7c98: lea    rdx,[rsp+0x10]
    0x20d7c9d: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20d7ca2: lea    rdi,[rsp+0x10]
    0x20d7ca7: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d7cac: lea    rsi,[rip+0xdc0f03]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20d7cb3: lea    rdi,[rsp+0x70]
    0x20d7cb8: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20d7cbd: lea    rdi,[rsp+0x8]
    0x20d7cc2: xor    esi,esi
    0x20d7cc4: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20d7cc9: mov    rdx,QWORD PTR [rsp+0x70]
    0x20d7cce: mov    rcx,QWORD PTR [rsp+0x78]
    0x20d7cd3: lea    rdi,[rsp+0x10]
    0x20d7cd8: lea    rsi,[rsp+0x20]
    0x20d7cdd: lea    r8,[rsp+0x8]
    0x20d7ce2: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20d7ce7: lea    rdi,[rsp+0x10]
    0x20d7cec: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20d7cf1: mov    r14d,eax
    0x20d7cf4: lea    rsi,[rip+0xdbf419]        # 2e97114 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x19e4>
    0x20d7cfb: lea    rdi,[rsp+0x60]
    0x20d7d00: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20d7d05: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x20d7d0a: mov    rsi,QWORD PTR [rsp+0x60]
    0x20d7d0f: mov    rdx,QWORD PTR [rsp+0x68]
    0x20d7d14: lea    rdi,[rsp+0x20]
    0x20d7d19: mov    r8d,0xffffffff
    0x20d7d1f: mov    rcx,rax
    0x20d7d22: call   1f04d70 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&, unsigned int) const@plt>
    0x20d7d27: mov    ebp,eax
    0x20d7d29: xor    ebx,ebx
    0x20d7d2b: test   r14d,r14d
    0x20d7d2e: je     20d7de1
    0x20d7d34: cmp    ebp,0xffffffff
    0x20d7d37: je     20d7de1
    0x20d7d3d: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20d7d42: lea    rdx,[rip+0xd3309f]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20d7d49: mov    edi,0x18
    0x20d7d4e: mov    ecx,0x1dd3
    0x20d7d53: mov    r8d,0x33
    0x20d7d59: xor    r9d,r9d
    0x20d7d5c: mov    esi,eax
    0x20d7d5e: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20d7d63: mov    rbx,rax
    0x20d7d66: mov    rdi,rbx
    0x20d7d69: call   1f9e4f0 <GameCore::AI::AdjustPlayerYieldPerGreatPersonEffect::YieldChangeData::YieldChangeData()@plt>
    0x20d7d6e: mov    DWORD PTR [rbx+0x8],r14d
    0x20d7d72: mov    DWORD PTR [rbx+0xc],ebp
    0x20d7d75: lea    rsi,[rip+0xea8f77]        # 2f80cf3 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x533>
    0x20d7d7c: lea    rdi,[rsp+0x50]
    0x20d7d81: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20d7d86: call   1e4bf70 <GameCore::Definitions::GetResourceDefinitions()@plt>
    0x20d7d8b: mov    rsi,QWORD PTR [rsp+0x50]
    0x20d7d90: mov    rdx,QWORD PTR [rsp+0x58]
    0x20d7d95: lea    rdi,[rsp+0x20]
    0x20d7d9a: mov    r8d,0xffffffff
    0x20d7da0: mov    rcx,rax
    0x20d7da3: call   1f6def0 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> const&, unsigned int) const@plt>
    0x20d7da8: mov    DWORD PTR [rbx+0x10],eax
    0x20d7dab: lea    rsi,[rip+0xd33102]        # 2e0aeb4 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x114>
    0x20d7db2: lea    rdi,[rsp+0x40]
    0x20d7db7: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20d7dbc: call   1f8abd0 <GameCore::Definitions::GetGreatPersonClassDefinitions()@plt>
    0x20d7dc1: mov    rsi,QWORD PTR [rsp+0x40]
    0x20d7dc6: mov    rdx,QWORD PTR [rsp+0x48]
    0x20d7dcb: lea    rdi,[rsp+0x20]
    0x20d7dd0: mov    r8d,0xffffffff
    0x20d7dd6: mov    rcx,rax
    0x20d7dd9: call   1e6ed90 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass> const&, unsigned int) const@plt>
    0x20d7dde: mov    DWORD PTR [rbx+0x14],eax
    0x20d7de1: lea    rdi,[rsp+0x20]
    0x20d7de6: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d7deb: mov    rax,rbx
    0x20d7dee: add    rsp,0x80
    0x20d7df5: pop    rbx
    0x20d7df6: pop    r14
    0x20d7df8: pop    rbp
    0x20d7df9: ret
    0x20d7dfa: jmp    20d7e13
    0x20d7dfc: mov    rbx,rax
    0x20d7dff: lea    rdi,[rsp+0x10]
    0x20d7e04: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d7e09: mov    rdi,rbx
    0x20d7e0c: call   1f76d40 <_Unwind_Resume@plt>
    0x20d7e11: jmp    20d7e13
    0x20d7e13: mov    rbx,rax
    0x20d7e16: lea    rdi,[rsp+0x20]
    0x20d7e1b: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d7e20: mov    rdi,rbx
    0x20d7e23: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20d7c80";
}
// XP2 pending 0x20d7e30
bool GameCore::AI::AdjustPlayerYieldPerGreatPersonEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20d7e30: push   rbp
    0x20d7e31: push   r15
    0x20d7e33: push   r14
    0x20d7e35: push   r13
    0x20d7e37: push   r12
    0x20d7e39: push   rbx
    0x20d7e3a: sub    rsp,0x48
    0x20d7e3e: mov    rbp,rdx
    0x20d7e41: mov    rbx,rsi
    0x20d7e44: test   rbp,rbp
    0x20d7e47: je     20d7f4d
    0x20d7e4d: mov    rdi,QWORD PTR [rbx+0x80]
    0x20d7e54: mov    r14b,0x1
    0x20d7e57: test   rdi,rdi
    0x20d7e5a: je     20d7f50
    0x20d7e60: mov    eax,DWORD PTR [rbx+0x64]
    0x20d7e63: cmp    eax,0xffffffff
    0x20d7e66: je     20d7e71
    0x20d7e68: cmp    eax,DWORD PTR [rbp+0xc]
    0x20d7e6b: jne    20d7f50
    0x20d7e71: call   1f32e70 <GameCore::Player::Instance::GetResources() const@plt>
    0x20d7e76: mov    esi,DWORD PTR [rbp+0x10]
    0x20d7e79: xor    edx,edx
    0x20d7e7b: mov    ecx,0x1
    0x20d7e80: mov    rdi,rax
    0x20d7e83: call   1f5c170 <GameCore::Player::Resources::GetResourceAmount(GameCore::ResourceTypes, GameCore::ResourceOwnershipTypes, bool) const@plt>
    0x20d7e88: imul   eax,DWORD PTR [rbp+0x8]
    0x20d7e8c: lea    r15,[rsp+0x38]
    0x20d7e91: mov    rdi,r15
    0x20d7e94: mov    esi,eax
    0x20d7e96: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20d7e9b: mov    edx,DWORD PTR [rbp+0xc]
    0x20d7e9e: lea    r12,[rsp+0x40]
    0x20d7ea3: xor    ecx,ecx
    0x20d7ea5: mov    rdi,r12
    0x20d7ea8: mov    rsi,r15
    0x20d7eab: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x20d7eb0: lea    r15,[rsp+0x28]
    0x20d7eb5: mov    rdi,r15
    0x20d7eb8: mov    rsi,r12
    0x20d7ebb: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20d7ec0: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20d7ec8: lea    rbp,[rsp+0x20]
    0x20d7ecd: mov    rdi,rbp
    0x20d7ed0: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20d7ed5: mov    ecx,DWORD PTR [rbx+0xb8]
    0x20d7edb: lea    r13,[rsp+0x18]
    0x20d7ee0: mov    rdi,r13
    0x20d7ee3: mov    rsi,r15
    0x20d7ee6: mov    rdx,rbp
    0x20d7ee9: call   1f41710 <GameCore::AI::ValueManager::DiscountIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x20d7eee: lea    r15,[rsp+0x8]
    0x20d7ef3: mov    rdi,r15
    0x20d7ef6: mov    rsi,r12
    0x20d7ef9: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20d7efe: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20d7f06: mov    rbp,rsp
    0x20d7f09: mov    rdi,rbp
    0x20d7f0c: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20d7f11: mov    ecx,DWORD PTR [rbx+0xb4]
    0x20d7f17: lea    r12,[rsp+0x10]
    0x20d7f1c: mov    rdi,r12
    0x20d7f1f: mov    rsi,r15
    0x20d7f22: mov    rdx,rbp
    0x20d7f25: call   1f41710 <GameCore::AI::ValueManager::DiscountIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x20d7f2a: lea    rbp,[rsp+0x30]
    0x20d7f2f: mov    rdi,rbp
    0x20d7f32: mov    rsi,r13
    0x20d7f35: mov    rdx,r12
    0x20d7f38: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x20d7f3d: mov    rdi,rbp
    0x20d7f40: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20d7f45: add    DWORD PTR [rbx+0xc0],eax
    0x20d7f4b: jmp    20d7f50
    0x20d7f4d: xor    r14d,r14d
    0x20d7f50: mov    eax,r14d
    0x20d7f53: add    rsp,0x48
    0x20d7f57: pop    rbx
    0x20d7f58: pop    r12
    0x20d7f5a: pop    r13
    0x20d7f5c: pop    r14
    0x20d7f5e: pop    r15
    0x20d7f60: pop    rbp
    0x20d7f61: ret
    */
    throw "TODO: reconstruct 0x20d7e30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustPlayerYieldPerGreatPersonEffect::YieldChangeData
// XP2 pending 0x20e0300
GameCore::AI::AdjustPlayerYieldPerGreatPersonEffect::YieldChangeData::YieldChangeData() {
    /* XP2 assembly
    0x20e0300: push   rbx
    0x20e0301: mov    rbx,rdi
    0x20e0304: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20e0309: mov    rax,QWORD PTR [rip+0x1a3e468]        # 3b1e778 <vtable for GameCore::AI::AdjustPlayerYieldPerGreatPersonEffect::YieldChangeData+0x10aef0>
    0x20e0310: add    rax,0x10
    0x20e0314: mov    QWORD PTR [rbx],rax
    0x20e0317: pop    rbx
    0x20e0318: ret
    */
    throw "TODO: reconstruct 0x20e0300";
}
// XP2 pending 0x20e2320
GameCore::AI::AdjustPlayerYieldPerGreatPersonEffect::YieldChangeData::~YieldChangeData() {
    /* XP2 assembly
    0x20e2320: push   rbx
    0x20e2321: mov    rbx,rdi
    0x20e2324: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e2329: mov    rdi,rbx
    0x20e232c: pop    rbx
    0x20e232d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e2320";
}
#endif // XP2 scaffold
