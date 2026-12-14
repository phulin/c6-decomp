
#if 0 // XP2 scaffold
// GameCore::AI::AdjustResourceAccumulationEffect
// XP2 pending 0x20d6c60
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustResourceAccumulationEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20d6c60: push   rbp
    0x20d6c61: push   r14
    0x20d6c63: push   rbx
    0x20d6c64: sub    rsp,0x60
    0x20d6c68: xorps  xmm0,xmm0
    0x20d6c6b: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20d6c70: lea    rdi,[rsp+0x40]
    0x20d6c75: lea    rdx,[rsp+0x10]
    0x20d6c7a: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20d6c7f: lea    rdi,[rsp+0x10]
    0x20d6c84: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d6c89: lea    rsi,[rip+0xdc1f26]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20d6c90: lea    rdi,[rsp+0x30]
    0x20d6c95: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20d6c9a: lea    rdi,[rsp+0x8]
    0x20d6c9f: xor    esi,esi
    0x20d6ca1: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20d6ca6: mov    rdx,QWORD PTR [rsp+0x30]
    0x20d6cab: mov    rcx,QWORD PTR [rsp+0x38]
    0x20d6cb0: lea    rdi,[rsp+0x10]
    0x20d6cb5: lea    rsi,[rsp+0x40]
    0x20d6cba: lea    r8,[rsp+0x8]
    0x20d6cbf: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20d6cc4: lea    rdi,[rsp+0x10]
    0x20d6cc9: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20d6cce: mov    ebx,eax
    0x20d6cd0: lea    rsi,[rip+0xeaa01c]        # 2f80cf3 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x533>
    0x20d6cd7: lea    rdi,[rsp+0x20]
    0x20d6cdc: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20d6ce1: call   1e4bf70 <GameCore::Definitions::GetResourceDefinitions()@plt>
    0x20d6ce6: mov    rsi,QWORD PTR [rsp+0x20]
    0x20d6ceb: mov    rdx,QWORD PTR [rsp+0x28]
    0x20d6cf0: lea    rdi,[rsp+0x40]
    0x20d6cf5: mov    r8d,0xffffffff
    0x20d6cfb: mov    rcx,rax
    0x20d6cfe: call   1f6def0 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> const&, unsigned int) const@plt>
    0x20d6d03: mov    r14d,eax
    0x20d6d06: test   ebx,ebx
    0x20d6d08: je     20d6d44
    0x20d6d0a: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20d6d0f: lea    rdx,[rip+0xd340d2]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20d6d16: mov    edi,0x10
    0x20d6d1b: mov    ecx,0x1ce2
    0x20d6d20: mov    r8d,0x33
    0x20d6d26: xor    r9d,r9d
    0x20d6d29: mov    esi,eax
    0x20d6d2b: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20d6d30: mov    rbp,rax
    0x20d6d33: mov    rdi,rbp
    0x20d6d36: call   1e89de0 <GameCore::AI::AdjustResourceAccumulationEffect::PlayerResourceAccumulationtData::PlayerResourceAccumulationtData()@plt>
    0x20d6d3b: mov    DWORD PTR [rbp+0x8],ebx
    0x20d6d3e: mov    DWORD PTR [rbp+0xc],r14d
    0x20d6d42: jmp    20d6d46
    0x20d6d44: xor    ebp,ebp
    0x20d6d46: lea    rdi,[rsp+0x40]
    0x20d6d4b: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d6d50: mov    rax,rbp
    0x20d6d53: add    rsp,0x60
    0x20d6d57: pop    rbx
    0x20d6d58: pop    r14
    0x20d6d5a: pop    rbp
    0x20d6d5b: ret
    0x20d6d5c: jmp    20d6d75
    0x20d6d5e: mov    rbx,rax
    0x20d6d61: lea    rdi,[rsp+0x10]
    0x20d6d66: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d6d6b: mov    rdi,rbx
    0x20d6d6e: call   1f76d40 <_Unwind_Resume@plt>
    0x20d6d73: jmp    20d6d75
    0x20d6d75: mov    rbx,rax
    0x20d6d78: lea    rdi,[rsp+0x40]
    0x20d6d7d: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d6d82: mov    rdi,rbx
    0x20d6d85: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20d6c60";
}
// XP2 pending 0x20d6d90
bool GameCore::AI::AdjustResourceAccumulationEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20d6d90: push   rbp
    0x20d6d91: push   r15
    0x20d6d93: push   r14
    0x20d6d95: push   r13
    0x20d6d97: push   r12
    0x20d6d99: push   rbx
    0x20d6d9a: sub    rsp,0x38
    0x20d6d9e: mov    rbx,rdx
    0x20d6da1: mov    r12,rsi
    0x20d6da4: test   rbx,rbx
    0x20d6da7: je     20d6e43
    0x20d6dad: mov    rdi,QWORD PTR [r12+0x80]
    0x20d6db5: mov    al,0x1
    0x20d6db7: test   rdi,rdi
    0x20d6dba: je     20d6f5f
    0x20d6dc0: call   1f32e70 <GameCore::Player::Instance::GetResources() const@plt>
    0x20d6dc5: mov    esi,DWORD PTR [rbx+0xc]
    0x20d6dc8: cmp    esi,0xffffffff
    0x20d6dcb: je     20d6e4a
    0x20d6dcd: xor    edx,edx
    0x20d6dcf: mov    ecx,0x1
    0x20d6dd4: mov    rdi,rax
    0x20d6dd7: call   1f5c170 <GameCore::Player::Resources::GetResourceAmount(GameCore::ResourceTypes, GameCore::ResourceOwnershipTypes, bool) const@plt>
    0x20d6ddc: mov    ebp,eax
    0x20d6dde: imul   ebp,DWORD PTR [rbx+0x8]
    0x20d6de2: mov    r15,QWORD PTR [r12+0x80]
    0x20d6dea: mov    ebx,DWORD PTR [rbx+0xc]
    0x20d6ded: movss  xmm0,DWORD PTR [r12+0xbc]
    0x20d6df7: lea    r14,[rsp+0x30]
    0x20d6dfc: mov    rdi,r14
    0x20d6dff: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20d6e04: mov    r9d,DWORD PTR [r12+0xb4]
    0x20d6e0c: mov    eax,DWORD PTR [r12+0xb8]
    0x20d6e14: mov    DWORD PTR [rsp],eax
    0x20d6e17: lea    r13,[rsp+0x10]
    0x20d6e1c: mov    rdi,r13
    0x20d6e1f: mov    rsi,r15
    0x20d6e22: mov    edx,ebx
    0x20d6e24: mov    ecx,ebp
    0x20d6e26: mov    r8,r14
    0x20d6e29: call   1ea13b0 <GameCore::AI::ValueManager::GainResourceValue(GameCore::Player::Instance const&, GameCore::ResourceTypes, int, FixedPointT<8u>, int, int)@plt>
    0x20d6e2e: mov    rdi,r13
    0x20d6e31: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20d6e36: add    DWORD PTR [r12+0xc0],eax
    0x20d6e3e: jmp    20d6f5d
    0x20d6e43: xor    eax,eax
    0x20d6e45: jmp    20d6f5f
    0x20d6e4a: mov    QWORD PTR [rsp+0x20],rax
    0x20d6e4f: mov    QWORD PTR [rsp+0x28],rbx
    0x20d6e54: call   1e4bf70 <GameCore::Definitions::GetResourceDefinitions()@plt>
    0x20d6e59: mov    r15,rax
    0x20d6e5c: mov    rdi,r15
    0x20d6e5f: call   1e03ba0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::begin() const@plt>
    0x20d6e64: mov    rbp,rax
    0x20d6e67: mov    rdi,r15
    0x20d6e6a: call   1e2dd70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::end() const@plt>
    0x20d6e6f: mov    r13,rax
    0x20d6e72: cmp    rbp,r13
    0x20d6e75: je     20d6f5d
    0x20d6e7b: nop    DWORD PTR [rax+rax*1+0x0]
    0x20d6e80: mov    r15,QWORD PTR [rbp+0x0]
    0x20d6e84: test   r15,r15
    0x20d6e87: je     20d6f50
    0x20d6e8d: call   1e34ab0 <GameCore::Definitions::GetResource_ConsumptionDefinitions()@plt>
    0x20d6e92: mov    r14,rax
    0x20d6e95: mov    rdi,r15
    0x20d6e98: call   1ecc690 <GameCore::Definition::Resource::GetTypeHash() const@plt>
    0x20d6e9d: mov    rdi,r14
    0x20d6ea0: mov    esi,eax
    0x20d6ea2: call   1e5a430 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Consumption>::Find(unsigned int) const@plt>
    0x20d6ea7: test   rax,rax
    0x20d6eaa: je     20d6f50
    0x20d6eb0: mov    rdi,rax
    0x20d6eb3: call   1f23cd0 <GameCore::Definition::Resource_Consumption::IsAccumulate() const@plt>
    0x20d6eb8: test   al,al
    0x20d6eba: je     20d6f50
    0x20d6ec0: mov    rdi,r15
    0x20d6ec3: call   1f90ed0 <GameCore::Definition::Resource::GetCollectionIndex() const@plt>
    0x20d6ec8: xor    edx,edx
    0x20d6eca: mov    ecx,0x1
    0x20d6ecf: mov    rdi,QWORD PTR [rsp+0x20]
    0x20d6ed4: mov    esi,eax
    0x20d6ed6: call   1f5c170 <GameCore::Player::Resources::GetResourceAmount(GameCore::ResourceTypes, GameCore::ResourceOwnershipTypes, bool) const@plt>
    0x20d6edb: mov    ebx,eax
    0x20d6edd: mov    rax,QWORD PTR [rsp+0x28]
    0x20d6ee2: imul   ebx,DWORD PTR [rax+0x8]
    0x20d6ee6: mov    r14,QWORD PTR [r12+0x80]
    0x20d6eee: mov    rdi,r15
    0x20d6ef1: call   1f90ed0 <GameCore::Definition::Resource::GetCollectionIndex() const@plt>
    0x20d6ef6: mov    r15d,eax
    0x20d6ef9: movss  xmm0,DWORD PTR [r12+0xbc]
    0x20d6f03: lea    rax,[rsp+0x18]
    0x20d6f08: mov    rdi,rax
    0x20d6f0b: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20d6f10: mov    r9d,DWORD PTR [r12+0xb4]
    0x20d6f18: mov    eax,DWORD PTR [r12+0xb8]
    0x20d6f20: mov    DWORD PTR [rsp],eax
    0x20d6f23: lea    rax,[rsp+0x10]
    0x20d6f28: mov    rdi,rax
    0x20d6f2b: mov    rsi,r14
    0x20d6f2e: mov    edx,r15d
    0x20d6f31: mov    ecx,ebx
    0x20d6f33: lea    r8,[rsp+0x18]
    0x20d6f38: call   1ea13b0 <GameCore::AI::ValueManager::GainResourceValue(GameCore::Player::Instance const&, GameCore::ResourceTypes, int, FixedPointT<8u>, int, int)@plt>
    0x20d6f3d: lea    rdi,[rsp+0x10]
    0x20d6f42: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20d6f47: add    DWORD PTR [r12+0xc0],eax
    0x20d6f4f: nop
    0x20d6f50: add    rbp,0x8
    0x20d6f54: cmp    r13,rbp
    0x20d6f57: jne    20d6e80
    0x20d6f5d: mov    al,0x1
    0x20d6f5f: add    rsp,0x38
    0x20d6f63: pop    rbx
    0x20d6f64: pop    r12
    0x20d6f66: pop    r13
    0x20d6f68: pop    r14
    0x20d6f6a: pop    r15
    0x20d6f6c: pop    rbp
    0x20d6f6d: ret
    */
    throw "TODO: reconstruct 0x20d6d90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustResourceAccumulationEffect::PlayerResourceAccumulationtData
// XP2 pending 0x20e0200
GameCore::AI::AdjustResourceAccumulationEffect::PlayerResourceAccumulationtData::PlayerResourceAccumulationtData() {
    /* XP2 assembly
    0x20e0200: push   rbx
    0x20e0201: mov    rbx,rdi
    0x20e0204: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20e0209: mov    rax,QWORD PTR [rip+0x1a41898]        # 3b21aa8 <vtable for GameCore::AI::AdjustResourceAccumulationEffect::PlayerResourceAccumulationtData+0x10e320>
    0x20e0210: add    rax,0x10
    0x20e0214: mov    QWORD PTR [rbx],rax
    0x20e0217: pop    rbx
    0x20e0218: ret
    */
    throw "TODO: reconstruct 0x20e0200";
}
// XP2 pending 0x20e22a0
GameCore::AI::AdjustResourceAccumulationEffect::PlayerResourceAccumulationtData::~PlayerResourceAccumulationtData() {
    /* XP2 assembly
    0x20e22a0: push   rbx
    0x20e22a1: mov    rbx,rdi
    0x20e22a4: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e22a9: mov    rdi,rbx
    0x20e22ac: pop    rbx
    0x20e22ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e22a0";
}
#endif // XP2 scaffold
