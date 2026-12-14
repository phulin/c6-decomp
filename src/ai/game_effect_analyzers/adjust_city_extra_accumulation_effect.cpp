
#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityExtraAccumulationEffect
// XP2 pending 0x20c0830
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustCityExtraAccumulationEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20c0830: push   rbp
    0x20c0831: push   rbx
    0x20c0832: sub    rsp,0x58
    0x20c0836: xorps  xmm0,xmm0
    0x20c0839: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20c083e: lea    rdi,[rsp+0x38]
    0x20c0843: lea    rdx,[rsp+0x10]
    0x20c0848: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20c084d: lea    rdi,[rsp+0x10]
    0x20c0852: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c0857: lea    rsi,[rip+0xdd8358]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20c085e: lea    rdi,[rsp+0x28]
    0x20c0863: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20c0868: lea    rdi,[rsp+0x8]
    0x20c086d: xor    esi,esi
    0x20c086f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c0874: mov    rdx,QWORD PTR [rsp+0x28]
    0x20c0879: mov    rcx,QWORD PTR [rsp+0x30]
    0x20c087e: lea    rdi,[rsp+0x10]
    0x20c0883: lea    rsi,[rsp+0x38]
    0x20c0888: lea    r8,[rsp+0x8]
    0x20c088d: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20c0892: lea    rdi,[rsp+0x10]
    0x20c0897: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c089c: mov    ebp,eax
    0x20c089e: test   ebp,ebp
    0x20c08a0: je     20c08d8
    0x20c08a2: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20c08a7: lea    rdx,[rip+0xd4a53a]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20c08ae: mov    edi,0x10
    0x20c08b3: mov    ecx,0x4ea
    0x20c08b8: mov    r8d,0x33
    0x20c08be: xor    r9d,r9d
    0x20c08c1: mov    esi,eax
    0x20c08c3: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20c08c8: mov    rbx,rax
    0x20c08cb: mov    rdi,rbx
    0x20c08ce: call   1f58240 <GameCore::AI::AdjustCityExtraAccumulationEffect::CityAccumulationData::CityAccumulationData()@plt>
    0x20c08d3: mov    DWORD PTR [rbx+0x8],ebp
    0x20c08d6: jmp    20c08da
    0x20c08d8: xor    ebx,ebx
    0x20c08da: lea    rdi,[rsp+0x38]
    0x20c08df: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c08e4: mov    rax,rbx
    0x20c08e7: add    rsp,0x58
    0x20c08eb: pop    rbx
    0x20c08ec: pop    rbp
    0x20c08ed: ret
    0x20c08ee: jmp    20c0907
    0x20c08f0: mov    rbx,rax
    0x20c08f3: lea    rdi,[rsp+0x10]
    0x20c08f8: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c08fd: mov    rdi,rbx
    0x20c0900: call   1f76d40 <_Unwind_Resume@plt>
    0x20c0905: jmp    20c0907
    0x20c0907: mov    rbx,rax
    0x20c090a: lea    rdi,[rsp+0x38]
    0x20c090f: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c0914: mov    rdi,rbx
    0x20c0917: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20c0830";
}
// XP2 pending 0x20c0920
bool GameCore::AI::AdjustCityExtraAccumulationEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20c0920: push   rbp
    0x20c0921: push   r15
    0x20c0923: push   r14
    0x20c0925: push   r13
    0x20c0927: push   r12
    0x20c0929: push   rbx
    0x20c092a: sub    rsp,0x28
    0x20c092e: mov    r12,rsi
    0x20c0931: mov    QWORD PTR [rsp+0x20],rdx
    0x20c0936: test   rdx,rdx
    0x20c0939: je     20c0a7a
    0x20c093f: mov    rdi,QWORD PTR [r12+0x70]
    0x20c0944: test   rdi,rdi
    0x20c0947: je     20c0a7a
    0x20c094d: cmp    QWORD PTR [r12+0x80],0x0
    0x20c0956: je     20c0a7a
    0x20c095c: call   1f3fc80 <GameCore::City::Instance::GetResources() const@plt>
    0x20c0961: mov    r14,rax
    0x20c0964: call   1e4bf70 <GameCore::Definitions::GetResourceDefinitions()@plt>
    0x20c0969: mov    r15,rax
    0x20c096c: mov    rdi,r15
    0x20c096f: call   1e03ba0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::begin() const@plt>
    0x20c0974: mov    rbp,rax
    0x20c0977: mov    rdi,r15
    0x20c097a: call   1e2dd70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::end() const@plt>
    0x20c097f: mov    rbx,rax
    0x20c0982: mov    al,0x1
    0x20c0984: cmp    rbp,rbx
    0x20c0987: je     20c0a7c
    0x20c098d: mov    QWORD PTR [rsp+0x18],rbx
    0x20c0992: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20c09a0: mov    rdi,QWORD PTR [rbp+0x0]
    0x20c09a4: call   1e5b5a0 <GameCore::Definition::Resource::GetResourceClassTypeHash() const@plt>
    0x20c09a9: cmp    eax,0xc163880a
    0x20c09ae: jne    20c0a69
    0x20c09b4: mov    rdi,QWORD PTR [rbp+0x0]
    0x20c09b8: call   1f90ed0 <GameCore::Definition::Resource::GetCollectionIndex() const@plt>
    0x20c09bd: xor    edx,edx
    0x20c09bf: mov    rdi,r14
    0x20c09c2: mov    esi,eax
    0x20c09c4: call   1e9f090 <GameCore::City::Resources::CountLocalResourceTypes(GameCore::ResourceTypes, bool) const@plt>
    0x20c09c9: test   eax,eax
    0x20c09cb: jle    20c0a69
    0x20c09d1: mov    rdi,QWORD PTR [rbp+0x0]
    0x20c09d5: call   1f90ed0 <GameCore::Definition::Resource::GetCollectionIndex() const@plt>
    0x20c09da: xor    edx,edx
    0x20c09dc: mov    rdi,r14
    0x20c09df: mov    esi,eax
    0x20c09e1: call   1e9f090 <GameCore::City::Resources::CountLocalResourceTypes(GameCore::ResourceTypes, bool) const@plt>
    0x20c09e6: mov    r15d,eax
    0x20c09e9: mov    rax,QWORD PTR [rsp+0x20]
    0x20c09ee: imul   r15d,DWORD PTR [rax+0x8]
    0x20c09f3: mov    rbx,r14
    0x20c09f6: mov    r14,QWORD PTR [r12+0x80]
    0x20c09fe: mov    rdi,QWORD PTR [rbp+0x0]
    0x20c0a02: call   1f90ed0 <GameCore::Definition::Resource::GetCollectionIndex() const@plt>
    0x20c0a07: mov    r13d,eax
    0x20c0a0a: movss  xmm0,DWORD PTR [r12+0xbc]
    0x20c0a14: lea    rax,[rsp+0x8]
    0x20c0a19: mov    rdi,rax
    0x20c0a1c: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20c0a21: mov    r9d,DWORD PTR [r12+0xb4]
    0x20c0a29: mov    eax,DWORD PTR [r12+0xb8]
    0x20c0a31: mov    DWORD PTR [rsp],eax
    0x20c0a34: lea    rax,[rsp+0x10]
    0x20c0a39: mov    rdi,rax
    0x20c0a3c: mov    rsi,r14
    0x20c0a3f: mov    r14,rbx
    0x20c0a42: mov    edx,r13d
    0x20c0a45: mov    ecx,r15d
    0x20c0a48: mov    rbx,QWORD PTR [rsp+0x18]
    0x20c0a4d: lea    r8,[rsp+0x8]
    0x20c0a52: call   1ea13b0 <GameCore::AI::ValueManager::GainResourceValue(GameCore::Player::Instance const&, GameCore::ResourceTypes, int, FixedPointT<8u>, int, int)@plt>
    0x20c0a57: lea    rdi,[rsp+0x10]
    0x20c0a5c: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c0a61: add    DWORD PTR [r12+0xc0],eax
    0x20c0a69: add    rbp,0x8
    0x20c0a6d: cmp    rbx,rbp
    0x20c0a70: jne    20c09a0
    0x20c0a76: mov    al,0x1
    0x20c0a78: jmp    20c0a7c
    0x20c0a7a: xor    eax,eax
    0x20c0a7c: add    rsp,0x28
    0x20c0a80: pop    rbx
    0x20c0a81: pop    r12
    0x20c0a83: pop    r13
    0x20c0a85: pop    r14
    0x20c0a87: pop    r15
    0x20c0a89: pop    rbp
    0x20c0a8a: ret
    */
    throw "TODO: reconstruct 0x20c0920";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityExtraAccumulationEffect::CityAccumulationData
// XP2 pending 0x20ddc40
GameCore::AI::AdjustCityExtraAccumulationEffect::CityAccumulationData::CityAccumulationData() {
    /* XP2 assembly
    0x20ddc40: push   rbx
    0x20ddc41: mov    rbx,rdi
    0x20ddc44: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20ddc49: mov    rax,QWORD PTR [rip+0x1a3b328]        # 3b18f78 <vtable for GameCore::AI::AdjustCityExtraAccumulationEffect::CityAccumulationData+0x107b30>
    0x20ddc50: add    rax,0x10
    0x20ddc54: mov    QWORD PTR [rbx],rax
    0x20ddc57: pop    rbx
    0x20ddc58: ret
    */
    throw "TODO: reconstruct 0x20ddc40";
}
// XP2 pending 0x20e0f10
GameCore::AI::AdjustCityExtraAccumulationEffect::CityAccumulationData::~CityAccumulationData() {
    /* XP2 assembly
    0x20e0f10: push   rbx
    0x20e0f11: mov    rbx,rdi
    0x20e0f14: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e0f19: mov    rdi,rbx
    0x20e0f1c: pop    rbx
    0x20e0f1d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e0f10";
}
#endif // XP2 scaffold
