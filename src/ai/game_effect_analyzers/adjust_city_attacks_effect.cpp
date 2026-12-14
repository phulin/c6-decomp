
#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityAttacksEffect
// XP2 pending 0x20bfc60
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustCityAttacksEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20bfc60: push   rbp
    0x20bfc61: push   rbx
    0x20bfc62: sub    rsp,0x58
    0x20bfc66: xorps  xmm0,xmm0
    0x20bfc69: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20bfc6e: lea    rdi,[rsp+0x38]
    0x20bfc73: lea    rdx,[rsp+0x10]
    0x20bfc78: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20bfc7d: lea    rdi,[rsp+0x10]
    0x20bfc82: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20bfc87: lea    rsi,[rip+0xdd8f28]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20bfc8e: lea    rdi,[rsp+0x28]
    0x20bfc93: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20bfc98: lea    rdi,[rsp+0x8]
    0x20bfc9d: xor    esi,esi
    0x20bfc9f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20bfca4: mov    rdx,QWORD PTR [rsp+0x28]
    0x20bfca9: mov    rcx,QWORD PTR [rsp+0x30]
    0x20bfcae: lea    rdi,[rsp+0x10]
    0x20bfcb3: lea    rsi,[rsp+0x38]
    0x20bfcb8: lea    r8,[rsp+0x8]
    0x20bfcbd: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20bfcc2: lea    rdi,[rsp+0x10]
    0x20bfcc7: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20bfccc: mov    ebp,eax
    0x20bfcce: test   ebp,ebp
    0x20bfcd0: je     20bfd08
    0x20bfcd2: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20bfcd7: lea    rdx,[rip+0xd4b10a]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20bfcde: mov    edi,0x10
    0x20bfce3: mov    ecx,0x40e
    0x20bfce8: mov    r8d,0x33
    0x20bfcee: xor    r9d,r9d
    0x20bfcf1: mov    esi,eax
    0x20bfcf3: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20bfcf8: mov    rbx,rax
    0x20bfcfb: mov    rdi,rbx
    0x20bfcfe: call   1fa2240 <GameCore::AI::AdjustCityAttacksEffect::CityAttacksData::CityAttacksData()@plt>
    0x20bfd03: mov    DWORD PTR [rbx+0x8],ebp
    0x20bfd06: jmp    20bfd0a
    0x20bfd08: xor    ebx,ebx
    0x20bfd0a: lea    rdi,[rsp+0x38]
    0x20bfd0f: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20bfd14: mov    rax,rbx
    0x20bfd17: add    rsp,0x58
    0x20bfd1b: pop    rbx
    0x20bfd1c: pop    rbp
    0x20bfd1d: ret
    0x20bfd1e: jmp    20bfd37
    0x20bfd20: mov    rbx,rax
    0x20bfd23: lea    rdi,[rsp+0x10]
    0x20bfd28: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20bfd2d: mov    rdi,rbx
    0x20bfd30: call   1f76d40 <_Unwind_Resume@plt>
    0x20bfd35: jmp    20bfd37
    0x20bfd37: mov    rbx,rax
    0x20bfd3a: lea    rdi,[rsp+0x38]
    0x20bfd3f: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20bfd44: mov    rdi,rbx
    0x20bfd47: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20bfc60";
}
// XP2 pending 0x20bfd50
bool GameCore::AI::AdjustCityAttacksEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20bfd50: push   rbp
    0x20bfd51: push   r15
    0x20bfd53: push   r14
    0x20bfd55: push   r13
    0x20bfd57: push   r12
    0x20bfd59: push   rbx
    0x20bfd5a: sub    rsp,0x28
    0x20bfd5e: mov    r13,rsi
    0x20bfd61: test   rdx,rdx
    0x20bfd64: je     20bfe1b
    0x20bfd6a: mov    rdi,QWORD PTR [r13+0x80]
    0x20bfd71: test   rdi,rdi
    0x20bfd74: je     20bfe1b
    0x20bfd7a: mov    bpl,0x1
    0x20bfd7d: cmp    QWORD PTR [r13+0x70],0x0
    0x20bfd82: je     20bff13
    0x20bfd88: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x20bfd8d: mov    rdi,rax
    0x20bfd90: call   1ef03a0 <GameCore::AI::Targets::GetKnowledgeBase() const@plt>
    0x20bfd95: mov    rbx,rax
    0x20bfd98: mov    rsi,QWORD PTR [r13+0x70]
    0x20bfd9c: lea    r14,[rsp+0x20]
    0x20bfda1: mov    rdi,r14
    0x20bfda4: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x20bfda9: mov    rdi,rbx
    0x20bfdac: mov    rsi,r14
    0x20bfdaf: call   1f2e2e0 <GameCore::AI::CivKnowledge::GetKnownCity(GameCore::Player::CityID) const@plt>
    0x20bfdb4: test   rax,rax
    0x20bfdb7: je     20bff13
    0x20bfdbd: mov    rdx,QWORD PTR [r13+0x80]
    0x20bfdc4: lea    rbx,[rsp+0x18]
    0x20bfdc9: mov    rdi,rbx
    0x20bfdcc: mov    rsi,rax
    0x20bfdcf: call   1e08a70 <GameCore::AI::ValueManager::CityValue(GameCore::AI::CityKnowledge const&, GameCore::Player::Instance const*)@plt>
    0x20bfdd4: lea    rbp,[rsp+0x8]
    0x20bfdd9: movss  xmm0,DWORD PTR [rip+0xd3dda3]        # 2dfdb84 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x54>
    0x20bfde1: mov    rdi,rbp
    0x20bfde4: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20bfde9: mov    rdi,rsp
    0x20bfdec: mov    rsi,rbx
    0x20bfdef: mov    rdx,rbp
    0x20bfdf2: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20bfdf7: mov    rdi,QWORD PTR [r13+0x70]
    0x20bfdfb: call   1fb6920 <GameCore::City::Instance::GetCityBuildAI() const@plt>
    0x20bfe00: mov    rdi,rax
    0x20bfe03: call   1e066f0 <GameCore::AI::CityBuild::IsUnderThreat() const@plt>
    0x20bfe08: test   al,al
    0x20bfe0a: je     20bfe22
    0x20bfe0c: lea    rbx,[rsp+0x8]
    0x20bfe11: mov    esi,0x14
    0x20bfe16: jmp    20bfeee
    0x20bfe1b: xor    ebp,ebp
    0x20bfe1d: jmp    20bff13
    0x20bfe22: mov    rdi,QWORD PTR [r13+0x80]
    0x20bfe29: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x20bfe2e: mov    r12,rax
    0x20bfe31: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x20bfe36: mov    QWORD PTR [rsp+0x10],rax
    0x20bfe3b: mov    rdi,QWORD PTR [r13+0x80]
    0x20bfe42: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x20bfe47: mov    rdi,rax
    0x20bfe4a: call   1ef03a0 <GameCore::AI::Targets::GetKnowledgeBase() const@plt>
    0x20bfe4f: mov    rdi,rax
    0x20bfe52: call   1e99320 <GameCore::AI::CivKnowledge::GetKnownCities() const@plt>
    0x20bfe57: mov    rbx,rax
    0x20bfe5a: mov    rdi,rbx
    0x20bfe5d: call   1f70f00 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x20bfe62: mov    rbp,rax
    0x20bfe65: mov    rdi,rbx
    0x20bfe68: call   1e71510 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x20bfe6d: mov    rbx,rax
    0x20bfe70: cmp    rbp,rbx
    0x20bfe73: je     20bff01
    0x20bfe79: mov    r14d,0xffffffff
    0x20bfe7f: nop
    0x20bfe80: mov    rdi,rbp
    0x20bfe83: call   1ecc860 <GameCore::AI::CityKnowledge::GetOwner() const@plt>
    0x20bfe88: mov    rdi,r12
    0x20bfe8b: mov    esi,eax
    0x20bfe8d: call   1fb8b98 <GameCore::Player::Diplomacy::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x20bfe92: test   al,al
    0x20bfe94: je     20bfecc
    0x20bfe96: mov    rdi,QWORD PTR [r13+0x70]
    0x20bfe9a: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x20bfe9f: mov    r15,rax
    0x20bfea2: mov    rdi,rbp
    0x20bfea5: call   1edc700 <GameCore::AI::CityKnowledge::GetLocation() const@plt>
    0x20bfeaa: mov    rdi,QWORD PTR [rsp+0x10]
    0x20bfeaf: mov    rsi,r15
    0x20bfeb2: mov    rdx,rax
    0x20bfeb5: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x20bfeba: cmp    eax,r14d
    0x20bfebd: mov    ecx,r14d
    0x20bfec0: cmovle ecx,eax
    0x20bfec3: test   r14d,r14d
    0x20bfec6: cmovs  ecx,eax
    0x20bfec9: mov    r14d,ecx
    0x20bfecc: add    rbp,0xe0
    0x20bfed3: cmp    rbx,rbp
    0x20bfed6: jne    20bfe80
    0x20bfed8: lea    eax,[r14-0x1]
    0x20bfedc: cmp    eax,0x13
    0x20bfedf: jae    20bff01
    0x20bfee1: mov    esi,0x14
    0x20bfee6: sub    esi,r14d
    0x20bfee9: lea    rbx,[rsp+0x8]
    0x20bfeee: mov    rdi,rbx
    0x20bfef1: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20bfef6: mov    rdi,rsp
    0x20bfef9: mov    rsi,rbx
    0x20bfefc: call   1f43590 <FixedPointT<8u>::operator*=(FixedPointT<8u> const&)@plt>
    0x20bff01: mov    rdi,rsp
    0x20bff04: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20bff09: add    DWORD PTR [r13+0xc0],eax
    0x20bff10: mov    bpl,0x1
    0x20bff13: mov    eax,ebp
    0x20bff15: add    rsp,0x28
    0x20bff19: pop    rbx
    0x20bff1a: pop    r12
    0x20bff1c: pop    r13
    0x20bff1e: pop    r14
    0x20bff20: pop    r15
    0x20bff22: pop    rbp
    0x20bff23: ret
    */
    throw "TODO: reconstruct 0x20bfd50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityAttacksEffect::CityAttacksData
// XP2 pending 0x20ddb80
GameCore::AI::AdjustCityAttacksEffect::CityAttacksData::CityAttacksData() {
    /* XP2 assembly
    0x20ddb80: push   rbx
    0x20ddb81: mov    rbx,rdi
    0x20ddb84: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20ddb89: mov    rax,QWORD PTR [rip+0x1a3fb60]        # 3b1d6f0 <vtable for GameCore::AI::AdjustCityAttacksEffect::CityAttacksData+0x10c3e8>
    0x20ddb90: add    rax,0x10
    0x20ddb94: mov    QWORD PTR [rbx],rax
    0x20ddb97: pop    rbx
    0x20ddb98: ret
    */
    throw "TODO: reconstruct 0x20ddb80";
}
// XP2 pending 0x20e0e70
GameCore::AI::AdjustCityAttacksEffect::CityAttacksData::~CityAttacksData() {
    /* XP2 assembly
    0x20e0e70: push   rbx
    0x20e0e71: mov    rbx,rdi
    0x20e0e74: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e0e79: mov    rdi,rbx
    0x20e0e7c: pop    rbx
    0x20e0e7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e0e70";
}
#endif // XP2 scaffold
