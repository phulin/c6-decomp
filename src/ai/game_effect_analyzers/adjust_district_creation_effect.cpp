
#if 0 // XP2 scaffold
// GameCore::AI::AdjustDistrictCreationEffect
// XP2 pending 0x20c6df0
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustDistrictCreationEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20c6df0: push   rbp
    0x20c6df1: push   r15
    0x20c6df3: push   r14
    0x20c6df5: push   rbx
    0x20c6df6: sub    rsp,0xa8
    0x20c6dfd: xorps  xmm0,xmm0
    0x20c6e00: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20c6e05: lea    rdi,[rsp+0x28]
    0x20c6e0a: lea    rdx,[rsp+0x10]
    0x20c6e0f: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20c6e14: lea    rdi,[rsp+0x10]
    0x20c6e19: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c6e1e: lea    rsi,[rip+0xdd1d91]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20c6e25: lea    rdi,[rsp+0x98]
    0x20c6e2d: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20c6e32: lea    rdi,[rsp+0x8]
    0x20c6e37: xor    esi,esi
    0x20c6e39: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c6e3e: mov    rdx,QWORD PTR [rsp+0x98]
    0x20c6e46: mov    rcx,QWORD PTR [rsp+0xa0]
    0x20c6e4e: lea    rdi,[rsp+0x10]
    0x20c6e53: lea    rsi,[rsp+0x28]
    0x20c6e58: lea    r8,[rsp+0x8]
    0x20c6e5d: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20c6e62: lea    rdi,[rsp+0x10]
    0x20c6e67: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c6e6c: mov    r14d,eax
    0x20c6e6f: lea    rsi,[rip+0xdd029e]        # 2e97114 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x19e4>
    0x20c6e76: lea    rdi,[rsp+0x88]
    0x20c6e7e: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20c6e83: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x20c6e88: mov    rsi,QWORD PTR [rsp+0x88]
    0x20c6e90: mov    rdx,QWORD PTR [rsp+0x90]
    0x20c6e98: lea    rdi,[rsp+0x28]
    0x20c6e9d: mov    r8d,0xffffffff
    0x20c6ea3: mov    rcx,rax
    0x20c6ea6: call   1f04d70 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&, unsigned int) const@plt>
    0x20c6eab: mov    r15d,eax
    0x20c6eae: lea    rsi,[rip+0xe69cd3]        # 2f30b88 <Serialization::CurrentVersion+0x80>
    0x20c6eb5: lea    rdi,[rsp+0x78]
    0x20c6eba: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20c6ebf: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x20c6ec4: mov    rsi,QWORD PTR [rsp+0x78]
    0x20c6ec9: mov    rdx,QWORD PTR [rsp+0x80]
    0x20c6ed1: lea    rdi,[rsp+0x28]
    0x20c6ed6: mov    r8d,0xffffffff
    0x20c6edc: mov    rcx,rax
    0x20c6edf: call   1f470e0 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> const&, unsigned int) const@plt>
    0x20c6ee4: mov    ebp,eax
    0x20c6ee6: xor    ebx,ebx
    0x20c6ee8: test   r14d,r14d
    0x20c6eeb: je     20c6fd0
    0x20c6ef1: cmp    r15d,0xffffffff
    0x20c6ef5: je     20c6fd0
    0x20c6efb: cmp    ebp,0xffffffff
    0x20c6efe: je     20c6fd0
    0x20c6f04: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20c6f09: lea    rdx,[rip+0xd43ed8]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20c6f10: mov    edi,0x20
    0x20c6f15: mov    ecx,0xc50
    0x20c6f1a: mov    r8d,0x33
    0x20c6f20: xor    r9d,r9d
    0x20c6f23: mov    esi,eax
    0x20c6f25: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20c6f2a: mov    rbx,rax
    0x20c6f2d: mov    rdi,rbx
    0x20c6f30: call   1e6c430 <GameCore::AI::AdjustDistrictCreationEffect::DistrictCreationData::DistrictCreationData()@plt>
    0x20c6f35: mov    DWORD PTR [rbx+0x10],r14d
    0x20c6f39: mov    DWORD PTR [rbx+0x8],r15d
    0x20c6f3d: mov    DWORD PTR [rbx+0xc],ebp
    0x20c6f40: lea    rsi,[rip+0xd758d1]        # 2e3c818 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x6bf8>
    0x20c6f47: lea    rdi,[rsp+0x68]
    0x20c6f4c: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20c6f51: call   1ef55e0 <GameCore::Definitions::GetImprovementDefinitions()@plt>
    0x20c6f56: mov    rsi,QWORD PTR [rsp+0x68]
    0x20c6f5b: mov    rdx,QWORD PTR [rsp+0x70]
    0x20c6f60: lea    rdi,[rsp+0x28]
    0x20c6f65: mov    r8d,0xffffffff
    0x20c6f6b: mov    rcx,rax
    0x20c6f6e: call   1f85500 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> const&, unsigned int) const@plt>
    0x20c6f73: mov    DWORD PTR [rbx+0x18],eax
    0x20c6f76: lea    rsi,[rip+0xd43f67]        # 2e0aee4 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x144>
    0x20c6f7d: lea    rdi,[rsp+0x58]
    0x20c6f82: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20c6f87: mov    rsi,QWORD PTR [rsp+0x58]
    0x20c6f8c: mov    rdx,QWORD PTR [rsp+0x60]
    0x20c6f91: lea    rdi,[rsp+0x28]
    0x20c6f96: mov    ecx,0x1
    0x20c6f9b: call   1f73f40 <GameEffects::ArgumentProcessor::GetBooleanValue(eastl::basic_string_view<char>, bool) const@plt>
    0x20c6fa0: mov    BYTE PTR [rbx+0x14],al
    0x20c6fa3: lea    rsi,[rip+0xd43f4d]        # 2e0aef7 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x157>
    0x20c6faa: lea    rdi,[rsp+0x48]
    0x20c6faf: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20c6fb4: mov    rsi,QWORD PTR [rsp+0x48]
    0x20c6fb9: mov    rdx,QWORD PTR [rsp+0x50]
    0x20c6fbe: lea    rdi,[rsp+0x28]
    0x20c6fc3: mov    ecx,0x1
    0x20c6fc8: call   1f73f40 <GameEffects::ArgumentProcessor::GetBooleanValue(eastl::basic_string_view<char>, bool) const@plt>
    0x20c6fcd: mov    BYTE PTR [rbx+0x15],al
    0x20c6fd0: lea    rdi,[rsp+0x28]
    0x20c6fd5: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c6fda: mov    rax,rbx
    0x20c6fdd: add    rsp,0xa8
    0x20c6fe4: pop    rbx
    0x20c6fe5: pop    r14
    0x20c6fe7: pop    r15
    0x20c6fe9: pop    rbp
    0x20c6fea: ret
    0x20c6feb: jmp    20c7006
    0x20c6fed: mov    rbx,rax
    0x20c6ff0: lea    rdi,[rsp+0x10]
    0x20c6ff5: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c6ffa: mov    rdi,rbx
    0x20c6ffd: call   1f76d40 <_Unwind_Resume@plt>
    0x20c7002: jmp    20c7006
    0x20c7004: jmp    20c7006
    0x20c7006: mov    rbx,rax
    0x20c7009: lea    rdi,[rsp+0x28]
    0x20c700e: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c7013: mov    rdi,rbx
    0x20c7016: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20c6df0";
}
// XP2 pending 0x20c7020
bool GameCore::AI::AdjustDistrictCreationEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20c7020: push   rbp
    0x20c7021: push   r15
    0x20c7023: push   r14
    0x20c7025: push   r13
    0x20c7027: push   r12
    0x20c7029: push   rbx
    0x20c702a: sub    rsp,0x38
    0x20c702e: mov    r14,rdx
    0x20c7031: mov    r15,rsi
    0x20c7034: test   r14,r14
    0x20c7037: je     20c719a
    0x20c703d: mov    rdi,QWORD PTR [r15+0x80]
    0x20c7044: mov    al,0x1
    0x20c7046: test   rdi,rdi
    0x20c7049: je     20c719c
    0x20c704f: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x20c7054: mov    rdi,rax
    0x20c7057: call   1f08c80 <GameCore::Player::Cities::Begin() const@plt>
    0x20c705c: mov    QWORD PTR [rsp+0x10],rax
    0x20c7061: mov    rdi,QWORD PTR [r15+0x80]
    0x20c7068: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x20c706d: mov    rdi,rax
    0x20c7070: call   1e216b0 <GameCore::Player::Cities::End() const@plt>
    0x20c7075: mov    QWORD PTR [rsp+0x8],rax
    0x20c707a: lea    rdi,[rsp+0x10]
    0x20c707f: lea    rsi,[rsp+0x8]
    0x20c7084: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x20c7089: test   al,al
    0x20c708b: je     20c7196
    0x20c7091: lea    rbp,[rsp+0x10]
    0x20c7096: lea    rbx,[rsp+0x8]
    0x20c709b: nop    DWORD PTR [rax+rax*1+0x0]
    0x20c70a0: mov    rdi,rbp
    0x20c70a3: call   1e402a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator->() const@plt>
    0x20c70a8: mov    rdi,rax
    0x20c70ab: call   1fb6920 <GameCore::City::Instance::GetCityBuildAI() const@plt>
    0x20c70b0: mov    esi,DWORD PTR [r14+0xc]
    0x20c70b4: xor    edx,edx
    0x20c70b6: mov    rdi,rax
    0x20c70b9: call   1f9c410 <GameCore::AI::CityBuild::GetBestLocationFor(GameCore::DistrictTypes, bool) const@plt>
    0x20c70be: mov    r13,rax
    0x20c70c1: test   r13,r13
    0x20c70c4: je     20c7162
    0x20c70ca: mov    DWORD PTR [rsp+0x8],0xffffffff
    0x20c70d2: mov    rdi,QWORD PTR [r15+0x80]
    0x20c70d9: call   1e16f80 <GameCore::Player::Instance::GetDistricts() const@plt>
    0x20c70de: mov    edx,DWORD PTR [r14+0xc]
    0x20c70e2: mov    rdi,rax
    0x20c70e5: mov    rsi,rbx
    0x20c70e8: mov    rcx,r13
    0x20c70eb: call   1e55b30 <GameCore::Player::Districts::GetDistrictCreationYield(GameCore::YieldTypes&, GameCore::DistrictTypes, GameCore::Map::Plot::Instance const*) const@plt>
    0x20c70f0: test   eax,eax
    0x20c70f2: jle    20c7162
    0x20c70f4: lea    rbx,[rsp+0x20]
    0x20c70f9: mov    rdi,rbx
    0x20c70fc: mov    esi,eax
    0x20c70fe: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c7103: mov    edx,DWORD PTR [rsp+0x8]
    0x20c7107: mov    rcx,QWORD PTR [r15+0x80]
    0x20c710e: lea    r13,[rsp+0x28]
    0x20c7113: mov    rdi,r13
    0x20c7116: mov    rsi,rbx
    0x20c7119: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x20c711e: movss  xmm0,DWORD PTR [r15+0xbc]
    0x20c7127: lea    rbx,[rsp+0x18]
    0x20c712c: mov    rdi,rbx
    0x20c712f: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20c7134: mov    ecx,DWORD PTR [r15+0xb4]
    0x20c713b: lea    r12,[rsp+0x30]
    0x20c7140: mov    rdi,r12
    0x20c7143: mov    rsi,r13
    0x20c7146: mov    rdx,rbx
    0x20c7149: lea    rbx,[rsp+0x8]
    0x20c714e: call   1e6abf0 <GameCore::AI::ValueManager::DiscountFixedAmount(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x20c7153: mov    rdi,r12
    0x20c7156: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c715b: add    DWORD PTR [r15+0xc0],eax
    0x20c7162: mov    rdi,rbp
    0x20c7165: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x20c716a: mov    rdi,QWORD PTR [r15+0x80]
    0x20c7171: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x20c7176: mov    rdi,rax
    0x20c7179: call   1e216b0 <GameCore::Player::Cities::End() const@plt>
    0x20c717e: mov    QWORD PTR [rsp+0x8],rax
    0x20c7183: mov    rdi,rbp
    0x20c7186: mov    rsi,rbx
    0x20c7189: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x20c718e: test   al,al
    0x20c7190: jne    20c70a0
    0x20c7196: mov    al,0x1
    0x20c7198: jmp    20c719c
    0x20c719a: xor    eax,eax
    0x20c719c: add    rsp,0x38
    0x20c71a0: pop    rbx
    0x20c71a1: pop    r12
    0x20c71a3: pop    r13
    0x20c71a5: pop    r14
    0x20c71a7: pop    r15
    0x20c71a9: pop    rbp
    0x20c71aa: ret
    */
    throw "TODO: reconstruct 0x20c7020";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustDistrictCreationEffect::DistrictCreationData
// XP2 pending 0x20de8b0
GameCore::AI::AdjustDistrictCreationEffect::DistrictCreationData::DistrictCreationData() {
    /* XP2 assembly
    0x20de8b0: push   rbx
    0x20de8b1: mov    rbx,rdi
    0x20de8b4: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20de8b9: mov    rax,QWORD PTR [rip+0x1a2c678]        # 3b0af38 <vtable for GameCore::AI::AdjustDistrictCreationEffect::DistrictCreationData+0xf8f70>
    0x20de8c0: add    rax,0x10
    0x20de8c4: mov    QWORD PTR [rbx],rax
    0x20de8c7: pop    rbx
    0x20de8c8: ret
    */
    throw "TODO: reconstruct 0x20de8b0";
}
// XP2 pending 0x20e1550
GameCore::AI::AdjustDistrictCreationEffect::DistrictCreationData::~DistrictCreationData() {
    /* XP2 assembly
    0x20e1550: push   rbx
    0x20e1551: mov    rbx,rdi
    0x20e1554: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e1559: mov    rdi,rbx
    0x20e155c: pop    rbx
    0x20e155d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e1550";
}
#endif // XP2 scaffold
