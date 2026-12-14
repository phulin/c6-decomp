
#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityTourismEffect
// XP2 pending 0x20c28a0
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustCityTourismEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20c28a0: push   rbp
    0x20c28a1: push   r15
    0x20c28a3: push   r14
    0x20c28a5: push   rbx
    0x20c28a6: sub    rsp,0x88
    0x20c28ad: xorps  xmm0,xmm0
    0x20c28b0: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20c28b5: lea    rdi,[rsp+0x28]
    0x20c28ba: lea    rdx,[rsp+0x10]
    0x20c28bf: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20c28c4: lea    rdi,[rsp+0x10]
    0x20c28c9: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c28ce: lea    rsi,[rip+0xd48588]        # 2e0ae5d <typeinfo name for GameCore::AI::GameCollectionAnalysis+0xbd>
    0x20c28d5: lea    rdi,[rsp+0x78]
    0x20c28da: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20c28df: lea    rdi,[rsp+0x8]
    0x20c28e4: xor    esi,esi
    0x20c28e6: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c28eb: mov    rdx,QWORD PTR [rsp+0x78]
    0x20c28f0: mov    rcx,QWORD PTR [rsp+0x80]
    0x20c28f8: lea    rdi,[rsp+0x10]
    0x20c28fd: lea    rsi,[rsp+0x28]
    0x20c2902: lea    r8,[rsp+0x8]
    0x20c2907: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20c290c: lea    rdi,[rsp+0x10]
    0x20c2911: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c2916: mov    ebp,eax
    0x20c2918: test   ebp,ebp
    0x20c291a: je     20c2a08
    0x20c2920: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20c2925: mov    r15d,eax
    0x20c2928: lea    rdx,[rip+0xd484b9]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20c292f: mov    edi,0x18
    0x20c2934: mov    ecx,0x74a
    0x20c2939: mov    r8d,0x33
    0x20c293f: xor    r9d,r9d
    0x20c2942: mov    esi,r15d
    0x20c2945: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20c294a: mov    rbx,rax
    0x20c294d: mov    rdi,rbx
    0x20c2950: call   1e81e40 <GameCore::AI::AdjustCityTourismEffect::CityTourismData::CityTourismData()@plt>
    0x20c2955: xorps  xmm0,xmm0
    0x20c2958: cvtsi2ss xmm0,ebp
    0x20c295c: mulss  xmm0,DWORD PTR [rip+0xd3b220]        # 2dfdb84 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x54>
    0x20c2964: mov    rdi,rbx
    0x20c2967: add    rdi,0x8
    0x20c296b: call   1f49130 <FixedPointT<8u>::operator=(float)@plt>
    0x20c2970: lea    rsi,[rip+0xd79ea1]        # 2e3c818 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x6bf8>
    0x20c2977: lea    rdi,[rsp+0x68]
    0x20c297c: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20c2981: call   1ef55e0 <GameCore::Definitions::GetImprovementDefinitions()@plt>
    0x20c2986: mov    rsi,QWORD PTR [rsp+0x68]
    0x20c298b: mov    rdx,QWORD PTR [rsp+0x70]
    0x20c2990: lea    rdi,[rsp+0x28]
    0x20c2995: mov    r8d,0xffffffff
    0x20c299b: mov    rcx,rax
    0x20c299e: call   1f85500 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> const&, unsigned int) const@plt>
    0x20c29a3: mov    DWORD PTR [rbx+0xc],eax
    0x20c29a6: lea    rsi,[rip+0xec5037]        # 2f879e4 <GameSummaryRepository_CurrentVersion+0x374>
    0x20c29ad: lea    rdi,[rsp+0x58]
    0x20c29b2: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20c29b7: call   1e72310 <GameCore::Definitions::GetGreatWorkObjectTypeDefinitions()@plt>
    0x20c29bc: mov    rsi,QWORD PTR [rsp+0x58]
    0x20c29c1: mov    rdx,QWORD PTR [rsp+0x60]
    0x20c29c6: lea    rdi,[rsp+0x28]
    0x20c29cb: mov    r8d,0xffffffff
    0x20c29d1: mov    rcx,rax
    0x20c29d4: call   1e1b4b0 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType> const&, unsigned int) const@plt>
    0x20c29d9: mov    DWORD PTR [rbx+0x10],eax
    0x20c29dc: lea    rsi,[rip+0xd48488]        # 2e0ae6b <typeinfo name for GameCore::AI::GameCollectionAnalysis+0xcb>
    0x20c29e3: lea    rdi,[rsp+0x48]
    0x20c29e8: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20c29ed: mov    rsi,QWORD PTR [rsp+0x48]
    0x20c29f2: mov    rdx,QWORD PTR [rsp+0x50]
    0x20c29f7: lea    rdi,[rsp+0x28]
    0x20c29fc: xor    ecx,ecx
    0x20c29fe: call   1f73f40 <GameEffects::ArgumentProcessor::GetBooleanValue(eastl::basic_string_view<char>, bool) const@plt>
    0x20c2a03: mov    BYTE PTR [rbx+0x14],al
    0x20c2a06: jmp    20c2a0a
    0x20c2a08: xor    ebx,ebx
    0x20c2a0a: lea    rdi,[rsp+0x28]
    0x20c2a0f: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c2a14: mov    rax,rbx
    0x20c2a17: add    rsp,0x88
    0x20c2a1e: pop    rbx
    0x20c2a1f: pop    r14
    0x20c2a21: pop    r15
    0x20c2a23: pop    rbp
    0x20c2a24: ret
    0x20c2a25: mov    r14,rax
    0x20c2a28: lea    rdx,[rip+0xd483b9]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20c2a2f: mov    ecx,0x74a
    0x20c2a34: mov    r8d,0x33
    0x20c2a3a: xor    r9d,r9d
    0x20c2a3d: mov    rdi,rbx
    0x20c2a40: mov    esi,r15d
    0x20c2a43: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x20c2a48: jmp    20c2a66
    0x20c2a4a: jmp    20c2a63
    0x20c2a4c: mov    r14,rax
    0x20c2a4f: lea    rdi,[rsp+0x10]
    0x20c2a54: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c2a59: mov    rdi,r14
    0x20c2a5c: call   1f76d40 <_Unwind_Resume@plt>
    0x20c2a61: jmp    20c2a63
    0x20c2a63: mov    r14,rax
    0x20c2a66: lea    rdi,[rsp+0x28]
    0x20c2a6b: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c2a70: mov    rdi,r14
    0x20c2a73: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20c28a0";
}
// XP2 pending 0x20c2a80
bool GameCore::AI::AdjustCityTourismEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20c2a80: push   rbp
    0x20c2a81: push   r15
    0x20c2a83: push   r14
    0x20c2a85: push   r12
    0x20c2a87: push   rbx
    0x20c2a88: sub    rsp,0x30
    0x20c2a8c: mov    rbp,rdx
    0x20c2a8f: mov    rbx,rsi
    0x20c2a92: test   rbp,rbp
    0x20c2a95: je     20c2bad
    0x20c2a9b: mov    r14b,0x1
    0x20c2a9e: cmp    QWORD PTR [rbx+0x70],0x0
    0x20c2aa3: je     20c2bb0
    0x20c2aa9: mov    rdi,rsp
    0x20c2aac: xor    esi,esi
    0x20c2aae: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c2ab3: cmp    DWORD PTR [rbp+0x10],0xffffffff
    0x20c2ab7: je     20c2b22
    0x20c2ab9: call   1e72310 <GameCore::Definitions::GetGreatWorkObjectTypeDefinitions()@plt>
    0x20c2abe: mov    rdi,QWORD PTR [rbx+0x70]
    0x20c2ac2: call   1f64d60 <GameCore::City::Instance::GetBuildings() const@plt>
    0x20c2ac7: mov    esi,DWORD PTR [rbp+0x10]
    0x20c2aca: mov    rdi,rax
    0x20c2acd: call   1ea78c0 <GameCore::City::Buildings::GetNumGreatWorks(GameCore::GreatWorkObjectTypes) const@plt>
    0x20c2ad2: mov    r15d,eax
    0x20c2ad5: test   r15d,r15d
    0x20c2ad8: jle    20c2b22
    0x20c2ada: mov    rdi,QWORD PTR [rbx+0x70]
    0x20c2ade: call   1f64d60 <GameCore::City::Instance::GetBuildings() const@plt>
    0x20c2ae3: xor    esi,esi
    0x20c2ae5: mov    rdi,rax
    0x20c2ae8: call   1f33d20 <GameCore::City::Buildings::GetTourismFromGreatWorks(bool) const@plt>
    0x20c2aed: cdq
    0x20c2aee: idiv   r15d
    0x20c2af1: add    rbp,0x8
    0x20c2af5: lea    r15,[rsp+0x8]
    0x20c2afa: mov    rdi,r15
    0x20c2afd: mov    esi,eax
    0x20c2aff: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c2b04: lea    r12,[rsp+0x10]
    0x20c2b09: mov    rdi,r12
    0x20c2b0c: mov    rsi,rbp
    0x20c2b0f: mov    rdx,r15
    0x20c2b12: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20c2b17: mov    rdi,rsp
    0x20c2b1a: mov    rsi,r12
    0x20c2b1d: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x20c2b22: lea    r15,[rsp+0x28]
    0x20c2b27: mov    rsi,rsp
    0x20c2b2a: mov    rdi,r15
    0x20c2b2d: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20c2b32: mov    rax,QWORD PTR [rip+0x1a5ac2f]        # 3b1d768 <GameCore::PSEUDOYIELD_TOURISM-0xe3010>
    0x20c2b39: mov    edx,DWORD PTR [rax]
    0x20c2b3b: mov    rcx,QWORD PTR [rbx+0x80]
    0x20c2b42: lea    rbp,[rsp+0x10]
    0x20c2b47: mov    r8d,0xffffffff
    0x20c2b4d: mov    rdi,rbp
    0x20c2b50: mov    rsi,r15
    0x20c2b53: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x20c2b58: lea    r15,[rsp+0x20]
    0x20c2b5d: mov    rdi,r15
    0x20c2b60: mov    rsi,rbp
    0x20c2b63: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20c2b68: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20c2b70: lea    r12,[rsp+0x18]
    0x20c2b75: mov    rdi,r12
    0x20c2b78: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20c2b7d: mov    ecx,DWORD PTR [rbx+0xb4]
    0x20c2b83: mov    r8d,DWORD PTR [rbx+0xb8]
    0x20c2b8a: lea    rbp,[rsp+0x8]
    0x20c2b8f: mov    rdi,rbp
    0x20c2b92: mov    rsi,r15
    0x20c2b95: mov    rdx,r12
    0x20c2b98: call   1ea41f0 <GameCore::AI::ValueManager::DiscountTimedIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int, int)@plt>
    0x20c2b9d: mov    rdi,rbp
    0x20c2ba0: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c2ba5: add    DWORD PTR [rbx+0xc0],eax
    0x20c2bab: jmp    20c2bb0
    0x20c2bad: xor    r14d,r14d
    0x20c2bb0: mov    eax,r14d
    0x20c2bb3: add    rsp,0x30
    0x20c2bb7: pop    rbx
    0x20c2bb8: pop    r12
    0x20c2bba: pop    r14
    0x20c2bbc: pop    r15
    0x20c2bbe: pop    rbp
    0x20c2bbf: ret
    */
    throw "TODO: reconstruct 0x20c2a80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityTourismEffect::CityTourismData
// XP2 pending 0x20ddf20
GameCore::AI::AdjustCityTourismEffect::CityTourismData::CityTourismData() {
    /* XP2 assembly
    0x20ddf20: push   rbx
    0x20ddf21: mov    rbx,rdi
    0x20ddf24: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20ddf29: mov    rax,QWORD PTR [rip+0x1a2d728]        # 3b0b658 <vtable for GameCore::AI::AdjustCityTourismEffect::CityTourismData+0xf9dd0>
    0x20ddf30: add    rax,0x10
    0x20ddf34: mov    QWORD PTR [rbx],rax
    0x20ddf37: add    rbx,0x8
    0x20ddf3b: mov    rdi,rbx
    0x20ddf3e: pop    rbx
    0x20ddf3f: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    throw "TODO: reconstruct 0x20ddf20";
}
// XP2 pending 0x20e11b0
GameCore::AI::AdjustCityTourismEffect::CityTourismData::~CityTourismData() {
    /* XP2 assembly
    0x20e11b0: push   rbx
    0x20e11b1: mov    rbx,rdi
    0x20e11b4: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e11b9: mov    rdi,rbx
    0x20e11bc: pop    rbx
    0x20e11bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e11b0";
}
#endif // XP2 scaffold
