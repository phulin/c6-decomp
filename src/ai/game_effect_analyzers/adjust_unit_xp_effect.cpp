
#if 0 // XP2 scaffold
// GameCore::AI::AdjustUnitXpEffect
// XP2 pending 0x20ccd60
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustUnitXpEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20ccd60: push   rbp
    0x20ccd61: push   r15
    0x20ccd63: push   r14
    0x20ccd65: push   rbx
    0x20ccd66: sub    rsp,0x58
    0x20ccd6a: xorps  xmm0,xmm0
    0x20ccd6d: movaps XMMWORD PTR [rsp],xmm0
    0x20ccd71: lea    rdi,[rsp+0x38]
    0x20ccd76: mov    rdx,rsp
    0x20ccd79: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20ccd7e: mov    rdi,rsp
    0x20ccd81: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20ccd86: lea    rsi,[rip+0xdcbe29]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20ccd8d: lea    rdi,[rsp+0x28]
    0x20ccd92: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20ccd97: lea    rdi,[rsp+0x20]
    0x20ccd9c: xor    esi,esi
    0x20ccd9e: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20ccda3: mov    rdx,QWORD PTR [rsp+0x28]
    0x20ccda8: mov    rcx,QWORD PTR [rsp+0x30]
    0x20ccdad: mov    rdi,rsp
    0x20ccdb0: lea    rsi,[rsp+0x38]
    0x20ccdb5: lea    r8,[rsp+0x20]
    0x20ccdba: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20ccdbf: mov    rdi,rsp
    0x20ccdc2: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20ccdc7: mov    ebp,eax
    0x20ccdc9: test   ebp,ebp
    0x20ccdcb: je     20cce44
    0x20ccdcd: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20ccdd2: mov    r15d,eax
    0x20ccdd5: lea    rdx,[rip+0xd3e00c]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20ccddc: mov    edi,0x10
    0x20ccde1: mov    ecx,0x1226
    0x20ccde6: mov    r8d,0x33
    0x20ccdec: xor    r9d,r9d
    0x20ccdef: mov    esi,r15d
    0x20ccdf2: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20ccdf7: mov    rbx,rax
    0x20ccdfa: mov    rdi,rbx
    0x20ccdfd: call   1e17c50 <GameCore::AI::AdjustUnitXpEffect::XpData::XpData()@plt>
    0x20cce02: xorps  xmm0,xmm0
    0x20cce05: cvtsi2ss xmm0,ebp
    0x20cce09: mulss  xmm0,DWORD PTR [rip+0xd30d73]        # 2dfdb84 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x54>
    0x20cce11: lea    rdi,[rsp+0x18]
    0x20cce16: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20cce1b: mov    rax,QWORD PTR [rip+0x1a3fbde]        # 3b0ca00 <GameCore::YIELD_GOLD-0xfaefc>
    0x20cce22: mov    edx,DWORD PTR [rax]
    0x20cce24: mov    rdi,rsp
    0x20cce27: lea    rsi,[rsp+0x18]
    0x20cce2c: xor    ecx,ecx
    0x20cce2e: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x20cce33: mov    rdi,rbx
    0x20cce36: add    rdi,0x8
    0x20cce3a: mov    rsi,rsp
    0x20cce3d: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x20cce42: jmp    20cce46
    0x20cce44: xor    ebx,ebx
    0x20cce46: lea    rdi,[rsp+0x38]
    0x20cce4b: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20cce50: mov    rax,rbx
    0x20cce53: add    rsp,0x58
    0x20cce57: pop    rbx
    0x20cce58: pop    r14
    0x20cce5a: pop    r15
    0x20cce5c: pop    rbp
    0x20cce5d: ret
    0x20cce5e: mov    r14,rax
    0x20cce61: lea    rdx,[rip+0xd3df80]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20cce68: mov    ecx,0x1226
    0x20cce6d: mov    r8d,0x33
    0x20cce73: xor    r9d,r9d
    0x20cce76: mov    rdi,rbx
    0x20cce79: mov    esi,r15d
    0x20cce7c: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x20cce81: jmp    20cce9f
    0x20cce83: jmp    20cce9c
    0x20cce85: mov    r14,rax
    0x20cce88: mov    rdi,rsp
    0x20cce8b: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20cce90: mov    rdi,r14
    0x20cce93: call   1f76d40 <_Unwind_Resume@plt>
    0x20cce98: jmp    20cce9c
    0x20cce9a: jmp    20cce9c
    0x20cce9c: mov    r14,rax
    0x20cce9f: lea    rdi,[rsp+0x38]
    0x20ccea4: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20ccea9: mov    rdi,r14
    0x20cceac: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20ccd60";
}
// XP2 pending 0x20ccec0
bool GameCore::AI::AdjustUnitXpEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20ccec0: push   rbp
    0x20ccec1: push   r15
    0x20ccec3: push   r14
    0x20ccec5: push   r12
    0x20ccec7: push   rbx
    0x20ccec8: sub    rsp,0x30
    0x20ccecc: mov    rbp,rdx
    0x20ccecf: mov    rbx,rsi
    0x20cced2: test   rbp,rbp
    0x20cced5: je     20ccf5f
    0x20ccedb: mov    rdi,QWORD PTR [rbx+0x90]
    0x20ccee2: test   rdi,rdi
    0x20ccee5: je     20ccf64
    0x20ccee7: call   1e094b0 <GameCore::Unit::Instance::IsCombat() const@plt>
    0x20cceec: mov    r14b,0x1
    0x20cceef: test   al,al
    0x20ccef1: je     20ccfde
    0x20ccef7: add    rbp,0x8
    0x20ccefb: mov    rdi,QWORD PTR [rbx+0x90]
    0x20ccf02: call   1f52b00 <GameCore::Unit::Instance::GetExperience() const@plt>
    0x20ccf07: mov    rdi,rax
    0x20ccf0a: call   1f5d1b0 <GameCore::Unit::Experience::GetLevel() const@plt>
    0x20ccf0f: mov    r15,rsp
    0x20ccf12: mov    rdi,r15
    0x20ccf15: mov    esi,eax
    0x20ccf17: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20ccf1c: lea    r12,[rsp+0x28]
    0x20ccf21: mov    rdi,r12
    0x20ccf24: mov    rsi,rbp
    0x20ccf27: mov    rdx,r15
    0x20ccf2a: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20ccf2f: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20ccf37: lea    r15,[rsp+0x20]
    0x20ccf3c: mov    rdi,r15
    0x20ccf3f: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20ccf44: mov    ecx,DWORD PTR [rbx+0xb8]
    0x20ccf4a: lea    rbp,[rsp+0x8]
    0x20ccf4f: mov    rdi,rbp
    0x20ccf52: mov    rsi,r12
    0x20ccf55: mov    rdx,r15
    0x20ccf58: call   1f41710 <GameCore::AI::ValueManager::DiscountIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x20ccf5d: jmp    20ccfd0
    0x20ccf5f: xor    r14d,r14d
    0x20ccf62: jmp    20ccfde
    0x20ccf64: mov    rsi,QWORD PTR [rbx+0x70]
    0x20ccf68: mov    r14b,0x1
    0x20ccf6b: test   rsi,rsi
    0x20ccf6e: je     20ccfde
    0x20ccf70: add    rbp,0x8
    0x20ccf74: mov    rax,QWORD PTR [rip+0x1a3f8dd]        # 3b0c858 <GameCore::YIELD_PRODUCTION-0xfb0a8>
    0x20ccf7b: mov    edx,DWORD PTR [rax]
    0x20ccf7d: mov    r15,rsp
    0x20ccf80: mov    rdi,r15
    0x20ccf83: call   1f88e80 <GameCore::City::Instance::GetYield(GameCore::YieldTypes) const@plt>
    0x20ccf88: lea    r12,[rsp+0x18]
    0x20ccf8d: mov    rdi,r12
    0x20ccf90: mov    rsi,rbp
    0x20ccf93: mov    rdx,r15
    0x20ccf96: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20ccf9b: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20ccfa3: lea    r15,[rsp+0x10]
    0x20ccfa8: mov    rdi,r15
    0x20ccfab: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20ccfb0: mov    ecx,DWORD PTR [rbx+0xb4]
    0x20ccfb6: mov    r8d,DWORD PTR [rbx+0xb8]
    0x20ccfbd: lea    rbp,[rsp+0x8]
    0x20ccfc2: mov    rdi,rbp
    0x20ccfc5: mov    rsi,r12
    0x20ccfc8: mov    rdx,r15
    0x20ccfcb: call   1ea41f0 <GameCore::AI::ValueManager::DiscountTimedIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int, int)@plt>
    0x20ccfd0: mov    rdi,rbp
    0x20ccfd3: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20ccfd8: add    DWORD PTR [rbx+0xc0],eax
    0x20ccfde: mov    eax,r14d
    0x20ccfe1: add    rsp,0x30
    0x20ccfe5: pop    rbx
    0x20ccfe6: pop    r12
    0x20ccfe8: pop    r14
    0x20ccfea: pop    r15
    0x20ccfec: pop    rbp
    0x20ccfed: ret
    */
    throw "TODO: reconstruct 0x20ccec0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustUnitXpEffect::XpData
// XP2 pending 0x20dee60
GameCore::AI::AdjustUnitXpEffect::XpData::XpData() {
    /* XP2 assembly
    0x20dee60: push   rbx
    0x20dee61: mov    rbx,rdi
    0x20dee64: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20dee69: mov    rax,QWORD PTR [rip+0x1a3b3c8]        # 3b1a238 <vtable for GameCore::AI::AdjustUnitXpEffect::XpData+0x107a70>
    0x20dee70: add    rax,0x10
    0x20dee74: mov    QWORD PTR [rbx],rax
    0x20dee77: add    rbx,0x8
    0x20dee7b: mov    rdi,rbx
    0x20dee7e: pop    rbx
    0x20dee7f: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    throw "TODO: reconstruct 0x20dee60";
}
// XP2 pending 0x20e1950
GameCore::AI::AdjustUnitXpEffect::XpData::~XpData() {
    /* XP2 assembly
    0x20e1950: push   rbx
    0x20e1951: mov    rbx,rdi
    0x20e1954: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e1959: mov    rdi,rbx
    0x20e195c: pop    rbx
    0x20e195d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e1950";
}
#endif // XP2 scaffold
