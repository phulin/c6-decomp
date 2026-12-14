
#if 0 // XP2 scaffold
// GameCore::AI::AdjustResourcePowerGovernorEffect
// XP2 pending 0x20cb990
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustResourcePowerGovernorEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20cb990: push   rbp
    0x20cb991: push   rbx
    0x20cb992: sub    rsp,0x58
    0x20cb996: xorps  xmm0,xmm0
    0x20cb999: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20cb99e: lea    rdi,[rsp+0x38]
    0x20cb9a3: lea    rdx,[rsp+0x10]
    0x20cb9a8: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20cb9ad: lea    rdi,[rsp+0x10]
    0x20cb9b2: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20cb9b7: lea    rsi,[rip+0xdcd1f8]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20cb9be: lea    rdi,[rsp+0x28]
    0x20cb9c3: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20cb9c8: lea    rdi,[rsp+0x8]
    0x20cb9cd: xor    esi,esi
    0x20cb9cf: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20cb9d4: mov    rdx,QWORD PTR [rsp+0x28]
    0x20cb9d9: mov    rcx,QWORD PTR [rsp+0x30]
    0x20cb9de: lea    rdi,[rsp+0x10]
    0x20cb9e3: lea    rsi,[rsp+0x38]
    0x20cb9e8: lea    r8,[rsp+0x8]
    0x20cb9ed: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20cb9f2: lea    rdi,[rsp+0x10]
    0x20cb9f7: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20cb9fc: mov    ebp,eax
    0x20cb9fe: test   ebp,ebp
    0x20cba00: je     20cba38
    0x20cba02: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20cba07: lea    rdx,[rip+0xd3f3da]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20cba0e: mov    edi,0x10
    0x20cba13: mov    ecx,0x10cf
    0x20cba18: mov    r8d,0x33
    0x20cba1e: xor    r9d,r9d
    0x20cba21: mov    esi,eax
    0x20cba23: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20cba28: mov    rbx,rax
    0x20cba2b: mov    rdi,rbx
    0x20cba2e: call   1f9c0b0 <GameCore::AI::AdjustResourcePowerGovernorEffect::ResourcePowerGovernorData::ResourcePowerGovernorData()@plt>
    0x20cba33: mov    DWORD PTR [rbx+0x8],ebp
    0x20cba36: jmp    20cba3a
    0x20cba38: xor    ebx,ebx
    0x20cba3a: lea    rdi,[rsp+0x38]
    0x20cba3f: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20cba44: mov    rax,rbx
    0x20cba47: add    rsp,0x58
    0x20cba4b: pop    rbx
    0x20cba4c: pop    rbp
    0x20cba4d: ret
    0x20cba4e: jmp    20cba67
    0x20cba50: mov    rbx,rax
    0x20cba53: lea    rdi,[rsp+0x10]
    0x20cba58: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20cba5d: mov    rdi,rbx
    0x20cba60: call   1f76d40 <_Unwind_Resume@plt>
    0x20cba65: jmp    20cba67
    0x20cba67: mov    rbx,rax
    0x20cba6a: lea    rdi,[rsp+0x38]
    0x20cba6f: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20cba74: mov    rdi,rbx
    0x20cba77: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20cb990";
}
// XP2 pending 0x20cba80
bool GameCore::AI::AdjustResourcePowerGovernorEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20cba80: push   rbp
    0x20cba81: push   r15
    0x20cba83: push   r14
    0x20cba85: push   r13
    0x20cba87: push   r12
    0x20cba89: push   rbx
    0x20cba8a: sub    rsp,0x28
    0x20cba8e: mov    r12,rdx
    0x20cba91: mov    r13,rsi
    0x20cba94: test   r12,r12
    0x20cba97: je     20cbbf2
    0x20cba9d: cmp    QWORD PTR [r13+0x80],0x0
    0x20cbaa5: je     20cbbf2
    0x20cbaab: mov    rdi,QWORD PTR [r13+0x70]
    0x20cbaaf: mov    bpl,0x1
    0x20cbab2: test   rdi,rdi
    0x20cbab5: je     20cbbf4
    0x20cbabb: call   1f3fc80 <GameCore::City::Instance::GetResources() const@plt>
    0x20cbac0: mov    QWORD PTR [rsp+0x18],rax
    0x20cbac5: call   1e34ab0 <GameCore::Definitions::GetResource_ConsumptionDefinitions()@plt>
    0x20cbaca: mov    r14,rax
    0x20cbacd: mov    rdi,r14
    0x20cbad0: call   1ec30c0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Consumption>::begin() const@plt>
    0x20cbad5: mov    rbx,rax
    0x20cbad8: mov    rdi,r14
    0x20cbadb: call   1f20a00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Consumption>::end() const@plt>
    0x20cbae0: mov    r15,rax
    0x20cbae3: cmp    rbx,r15
    0x20cbae6: je     20cbbf4
    0x20cbaec: nop    DWORD PTR [rax+0x0]
    0x20cbaf0: mov    rbp,QWORD PTR [rbx]
    0x20cbaf3: test   rbp,rbp
    0x20cbaf6: je     20cbbe0
    0x20cbafc: mov    rdi,rbp
    0x20cbaff: call   1e26570 <GameCore::Definition::Resource_Consumption::GetPowerProvided() const@plt>
    0x20cbb04: test   eax,eax
    0x20cbb06: jle    20cbbe0
    0x20cbb0c: call   1e4bf70 <GameCore::Definitions::GetResourceDefinitions()@plt>
    0x20cbb11: mov    r14,rax
    0x20cbb14: mov    rdi,rbp
    0x20cbb17: call   1e4ddd0 <GameCore::Definition::Resource_Consumption::GetResourceTypeHash() const@plt>
    0x20cbb1c: mov    rdi,r14
    0x20cbb1f: mov    esi,eax
    0x20cbb21: call   1f88380 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::Find(unsigned int) const@plt>
    0x20cbb26: mov    r14,rax
    0x20cbb29: test   r14,r14
    0x20cbb2c: je     20cbbe0
    0x20cbb32: mov    rdi,r14
    0x20cbb35: call   1f90ed0 <GameCore::Definition::Resource::GetCollectionIndex() const@plt>
    0x20cbb3a: mov    edx,0x1
    0x20cbb3f: mov    rdi,QWORD PTR [rsp+0x18]
    0x20cbb44: mov    esi,eax
    0x20cbb46: call   1e9f090 <GameCore::City::Resources::CountLocalResourceTypes(GameCore::ResourceTypes, bool) const@plt>
    0x20cbb4b: test   eax,eax
    0x20cbb4d: jle    20cbbe0
    0x20cbb53: mov    rdi,r14
    0x20cbb56: call   1f90ed0 <GameCore::Definition::Resource::GetCollectionIndex() const@plt>
    0x20cbb5b: mov    edx,0x1
    0x20cbb60: mov    rdi,QWORD PTR [rsp+0x18]
    0x20cbb65: mov    esi,eax
    0x20cbb67: call   1e9f090 <GameCore::City::Resources::CountLocalResourceTypes(GameCore::ResourceTypes, bool) const@plt>
    0x20cbb6c: mov    ebp,eax
    0x20cbb6e: imul   ebp,DWORD PTR [r12+0x8]
    0x20cbb74: mov    rax,QWORD PTR [r13+0x70]
    0x20cbb78: mov    QWORD PTR [rsp+0x20],rax
    0x20cbb7d: mov    r14,r12
    0x20cbb80: mov    r12,QWORD PTR [r13+0x80]
    0x20cbb87: movss  xmm0,DWORD PTR [r13+0xbc]
    0x20cbb90: lea    rax,[rsp+0x8]
    0x20cbb95: mov    rdi,rax
    0x20cbb98: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20cbb9d: mov    r9d,DWORD PTR [r13+0xb4]
    0x20cbba4: mov    eax,DWORD PTR [r13+0xb8]
    0x20cbbab: mov    DWORD PTR [rsp],eax
    0x20cbbae: lea    rax,[rsp+0x10]
    0x20cbbb3: mov    rdi,rax
    0x20cbbb6: mov    rsi,r12
    0x20cbbb9: mov    r12,r14
    0x20cbbbc: mov    rdx,QWORD PTR [rsp+0x20]
    0x20cbbc1: mov    ecx,ebp
    0x20cbbc3: lea    r8,[rsp+0x8]
    0x20cbbc8: call   1ea76c0 <GameCore::AI::ValueManager::PowerValue(GameCore::Player::Instance const&, GameCore::City::Instance const&, int, FixedPointT<8u>, int, int)@plt>
    0x20cbbcd: lea    rdi,[rsp+0x10]
    0x20cbbd2: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20cbbd7: add    DWORD PTR [r13+0xc0],eax
    0x20cbbde: xchg   ax,ax
    0x20cbbe0: add    rbx,0x8
    0x20cbbe4: cmp    r15,rbx
    0x20cbbe7: jne    20cbaf0
    0x20cbbed: mov    bpl,0x1
    0x20cbbf0: jmp    20cbbf4
    0x20cbbf2: xor    ebp,ebp
    0x20cbbf4: mov    eax,ebp
    0x20cbbf6: add    rsp,0x28
    0x20cbbfa: pop    rbx
    0x20cbbfb: pop    r12
    0x20cbbfd: pop    r13
    0x20cbbff: pop    r14
    0x20cbc01: pop    r15
    0x20cbc03: pop    rbp
    0x20cbc04: ret
    */
    throw "TODO: reconstruct 0x20cba80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustResourcePowerGovernorEffect::ResourcePowerGovernorData
// XP2 pending 0x20ded00
GameCore::AI::AdjustResourcePowerGovernorEffect::ResourcePowerGovernorData::ResourcePowerGovernorData() {
    /* XP2 assembly
    0x20ded00: push   rbx
    0x20ded01: mov    rbx,rdi
    0x20ded04: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20ded09: mov    rax,QWORD PTR [rip+0x1a3fed8]        # 3b1ebe8 <vtable for GameCore::AI::AdjustResourcePowerGovernorEffect::ResourcePowerGovernorData+0x10c5e0>
    0x20ded10: add    rax,0x10
    0x20ded14: mov    QWORD PTR [rbx],rax
    0x20ded17: pop    rbx
    0x20ded18: ret
    */
    throw "TODO: reconstruct 0x20ded00";
}
// XP2 pending 0x20e1870
GameCore::AI::AdjustResourcePowerGovernorEffect::ResourcePowerGovernorData::~ResourcePowerGovernorData() {
    /* XP2 assembly
    0x20e1870: push   rbx
    0x20e1871: mov    rbx,rdi
    0x20e1874: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e1879: mov    rdi,rbx
    0x20e187c: pop    rbx
    0x20e187d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e1870";
}
#endif // XP2 scaffold
