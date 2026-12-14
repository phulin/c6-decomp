
#if 0 // XP2 scaffold
// GameCore::AI::AdjustUnitGrantExperienceEffect
// XP2 pending 0x20cdd60
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustUnitGrantExperienceEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20cdd60: push   rbp
    0x20cdd61: push   r14
    0x20cdd63: push   rbx
    0x20cdd64: sub    rsp,0x50
    0x20cdd68: xorps  xmm0,xmm0
    0x20cdd6b: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20cdd70: lea    rdi,[rsp+0x30]
    0x20cdd75: lea    rdx,[rsp+0x10]
    0x20cdd7a: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20cdd7f: lea    rdi,[rsp+0x10]
    0x20cdd84: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20cdd89: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20cdd8e: mov    ebp,eax
    0x20cdd90: lea    rdx,[rip+0xd3d051]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20cdd97: mov    edi,0x10
    0x20cdd9c: mov    ecx,0x1346
    0x20cdda1: mov    r8d,0x33
    0x20cdda7: xor    r9d,r9d
    0x20cddaa: mov    esi,ebp
    0x20cddac: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20cddb1: mov    rbx,rax
    0x20cddb4: mov    rdi,rbx
    0x20cddb7: call   1f64280 <GameCore::AI::AdjustUnitGrantExperienceEffect::XpData::XpData()@plt>
    0x20cddbc: lea    rsi,[rip+0xdcadf3]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20cddc3: lea    rdi,[rsp+0x20]
    0x20cddc8: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20cddcd: lea    rdi,[rsp+0x8]
    0x20cddd2: xor    esi,esi
    0x20cddd4: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20cddd9: mov    rdx,QWORD PTR [rsp+0x20]
    0x20cddde: mov    rcx,QWORD PTR [rsp+0x28]
    0x20cdde3: lea    rdi,[rsp+0x10]
    0x20cdde8: lea    rsi,[rsp+0x30]
    0x20cdded: lea    r8,[rsp+0x8]
    0x20cddf2: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20cddf7: lea    rdi,[rsp+0x10]
    0x20cddfc: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20cde01: mov    rdi,rbx
    0x20cde04: add    rdi,0x8
    0x20cde08: mov    esi,eax
    0x20cde0a: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x20cde0f: lea    rdi,[rsp+0x30]
    0x20cde14: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20cde19: mov    rax,rbx
    0x20cde1c: add    rsp,0x50
    0x20cde20: pop    rbx
    0x20cde21: pop    r14
    0x20cde23: pop    rbp
    0x20cde24: ret
    0x20cde25: jmp    20cde62
    0x20cde27: mov    r14,rax
    0x20cde2a: lea    rdx,[rip+0xd3cfb7]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20cde31: mov    ecx,0x1346
    0x20cde36: mov    r8d,0x33
    0x20cde3c: xor    r9d,r9d
    0x20cde3f: mov    rdi,rbx
    0x20cde42: mov    esi,ebp
    0x20cde44: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x20cde49: jmp    20cde65
    0x20cde4b: mov    r14,rax
    0x20cde4e: lea    rdi,[rsp+0x10]
    0x20cde53: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20cde58: mov    rdi,r14
    0x20cde5b: call   1f76d40 <_Unwind_Resume@plt>
    0x20cde60: jmp    20cde62
    0x20cde62: mov    r14,rax
    0x20cde65: lea    rdi,[rsp+0x30]
    0x20cde6a: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20cde6f: mov    rdi,r14
    0x20cde72: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20cdd60";
}
// XP2 pending 0x20cde80
bool GameCore::AI::AdjustUnitGrantExperienceEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20cde80: push   rbp
    0x20cde81: push   r15
    0x20cde83: push   r14
    0x20cde85: push   r13
    0x20cde87: push   r12
    0x20cde89: push   rbx
    0x20cde8a: sub    rsp,0x78
    0x20cde8e: mov    r13,rdx
    0x20cde91: mov    rbp,rsi
    0x20cde94: test   r13,r13
    0x20cde97: je     20cdedb
    0x20cde99: mov    rdi,QWORD PTR [rbp+0x90]
    0x20cdea0: test   rdi,rdi
    0x20cdea3: je     20cdee2
    0x20cdea5: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x20cdeaa: cmp    eax,0xffffffff
    0x20cdead: je     20cdeea
    0x20cdeaf: cmp    QWORD PTR [rbp+0x80],0x0
    0x20cdeb7: je     20cdeea
    0x20cdeb9: mov    rdi,QWORD PTR [rbp+0x90]
    0x20cdec0: test   rdi,rdi
    0x20cdec3: je     20ce11a
    0x20cdec9: call   1f52b00 <GameCore::Unit::Instance::GetExperience() const@plt>
    0x20cdece: mov    rdi,rax
    0x20cded1: call   1fb9348 <GameCore::Unit::Experience::GetExperienceForNextLevel() const@plt>
    0x20cded6: jmp    20ce124
    0x20cdedb: xor    ebx,ebx
    0x20cdedd: jmp    20ce24d
    0x20cdee2: mov    eax,DWORD PTR [rbp+0x5c]
    0x20cdee5: cmp    eax,0xffffffff
    0x20cdee8: jne    20cdeaf
    0x20cdeea: mov    bl,0x1
    0x20cdeec: cmp    QWORD PTR [rbp+0x80],0x0
    0x20cdef4: je     20ce24d
    0x20cdefa: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x20cdeff: mov    r14,rax
    0x20cdf02: mov    rdi,r14
    0x20cdf05: call   1f2fb40 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::begin() const@plt>
    0x20cdf0a: mov    r15,rax
    0x20cdf0d: mov    rdi,r14
    0x20cdf10: call   1fb51e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::end() const@plt>
    0x20cdf15: mov    rcx,r15
    0x20cdf18: mov    QWORD PTR [rsp+0x48],rax
    0x20cdf1d: cmp    rcx,rax
    0x20cdf20: je     20ce24d
    0x20cdf26: add    r13,0x8
    0x20cdf2a: mov    QWORD PTR [rsp+0x38],r13
    0x20cdf2f: lea    rbx,[rsp+0x8]
    0x20cdf34: lea    r15,[rsp+0x18]
    0x20cdf39: lea    r14,[rsp+0x28]
    0x20cdf3e: lea    r12,[rsp+0x30]
    0x20cdf43: mov    QWORD PTR [rsp+0x40],rbp
    0x20cdf48: nop    DWORD PTR [rax+rax*1+0x0]
    0x20cdf50: mov    QWORD PTR [rsp+0x50],rcx
    0x20cdf55: mov    rdi,QWORD PTR [rcx]
    0x20cdf58: call   1f94000 <GameCore::Definition::Unit::GetCollectionIndex() const@plt>
    0x20cdf5d: mov    r13d,eax
    0x20cdf60: xor    esi,esi
    0x20cdf62: mov    rdi,rbx
    0x20cdf65: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20cdf6a: mov    rdi,QWORD PTR [rbp+0x80]
    0x20cdf71: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x20cdf76: mov    rbp,rax
    0x20cdf79: mov    rdi,rbp
    0x20cdf7c: call   1f00c70 <GameCore::Player::Cities::begin() const@plt>
    0x20cdf81: mov    QWORD PTR [rsp+0x18],rax
    0x20cdf86: mov    rdi,rbp
    0x20cdf89: call   1f27f60 <GameCore::Player::Cities::end() const@plt>
    0x20cdf8e: mov    QWORD PTR [rsp+0x28],rax
    0x20cdf93: jmp    20cdfe2
    0x20cdf95: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20cdfa0: mov    rdi,r15
    0x20cdfa3: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x20cdfa8: mov    rdi,rax
    0x20cdfab: call   1fb6920 <GameCore::City::Instance::GetCityBuildAI() const@plt>
    0x20cdfb0: mov    rdi,r12
    0x20cdfb3: mov    rsi,rax
    0x20cdfb6: mov    edx,r13d
    0x20cdfb9: call   1eb8df0 <GameCore::AI::CityBuild::CachedPresentValueOf(GameCore::UnitTypes) const@plt>
    0x20cdfbe: mov    rdi,rbx
    0x20cdfc1: mov    rsi,r12
    0x20cdfc4: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x20cdfc9: test   al,al
    0x20cdfcb: mov    rsi,rbx
    0x20cdfce: cmovne rsi,r12
    0x20cdfd2: mov    rdi,rbx
    0x20cdfd5: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x20cdfda: mov    rdi,r15
    0x20cdfdd: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x20cdfe2: mov    rdi,r15
    0x20cdfe5: mov    rsi,r14
    0x20cdfe8: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x20cdfed: test   al,al
    0x20cdfef: jne    20cdfa0
    0x20cdff1: xor    esi,esi
    0x20cdff3: mov    rdi,r15
    0x20cdff6: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20cdffb: mov    rdi,rbx
    0x20cdffe: mov    rsi,r15
    0x20ce001: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x20ce006: test   al,al
    0x20ce008: mov    rbp,QWORD PTR [rsp+0x40]
    0x20ce00d: je     20ce101
    0x20ce013: mov    edi,0x1
    0x20ce018: call   1f0de30 <GameCore::Unit::Experience::GetExperienceForLevel(int)@plt>
    0x20ce01d: mov    DWORD PTR [rsp+0x34],eax
    0x20ce021: xor    esi,esi
    0x20ce023: mov    rdi,r14
    0x20ce026: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20ce02b: mov    r13,QWORD PTR [rsp+0x38]
    0x20ce030: mov    rdi,r13
    0x20ce033: mov    rsi,r14
    0x20ce036: call   1f46d50 <FixedPointT<8u>::operator>=(FixedPointT<8u> const&) const@plt>
    0x20ce03b: test   al,al
    0x20ce03d: je     20ce090
    0x20ce03f: lea    rax,[rsp+0x10]
    0x20ce044: mov    rdi,rax
    0x20ce047: mov    esi,DWORD PTR [rsp+0x34]
    0x20ce04b: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20ce050: mov    rdi,r12
    0x20ce053: mov    rsi,r13
    0x20ce056: lea    rdx,[rsp+0x10]
    0x20ce05b: call   1dff260 <FixedPointT<8u>::operator/(FixedPointT<8u> const&) const@plt>
    0x20ce060: mov    esi,0x1
    0x20ce065: lea    r13,[rsp+0x60]
    0x20ce06a: mov    rdi,r13
    0x20ce06d: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20ce072: mov    rdi,r13
    0x20ce075: mov    rsi,r12
    0x20ce078: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x20ce07d: test   al,al
    0x20ce07f: mov    rsi,r12
    0x20ce082: cmovne rsi,r13
    0x20ce086: mov    rdi,r15
    0x20ce089: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20ce08e: jmp    20ce09d
    0x20ce090: mov    esi,0x1
    0x20ce095: mov    rdi,r15
    0x20ce098: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20ce09d: mov    esi,0x1
    0x20ce0a2: mov    rdi,r12
    0x20ce0a5: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20ce0aa: mov    rdi,r14
    0x20ce0ad: mov    rsi,r15
    0x20ce0b0: mov    rdx,r12
    0x20ce0b3: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20ce0b8: lea    r13,[rsp+0x20]
    0x20ce0bd: mov    rdi,r13
    0x20ce0c0: mov    rsi,r14
    0x20ce0c3: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20ce0c8: movss  xmm0,DWORD PTR [rbp+0xbc]
    0x20ce0d0: lea    r13,[rsp+0x58]
    0x20ce0d5: mov    rdi,r13
    0x20ce0d8: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20ce0dd: mov    ecx,DWORD PTR [rbp+0xb4]
    0x20ce0e3: mov    rdi,r12
    0x20ce0e6: lea    rsi,[rsp+0x20]
    0x20ce0eb: mov    rdx,r13
    0x20ce0ee: call   1e6abf0 <GameCore::AI::ValueManager::DiscountFixedAmount(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x20ce0f3: mov    rdi,r12
    0x20ce0f6: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20ce0fb: add    DWORD PTR [rbp+0xc0],eax
    0x20ce101: mov    rcx,QWORD PTR [rsp+0x50]
    0x20ce106: add    rcx,0x8
    0x20ce10a: cmp    rcx,QWORD PTR [rsp+0x48]
    0x20ce10f: jne    20cdf50
    0x20ce115: jmp    20ce24b
    0x20ce11a: mov    edi,0x1
    0x20ce11f: call   1f0de30 <GameCore::Unit::Experience::GetExperienceForLevel(int)@plt>
    0x20ce124: mov    r14d,eax
    0x20ce127: mov    rdi,QWORD PTR [rbp+0x90]
    0x20ce12e: mov    r12,rbp
    0x20ce131: test   rdi,rdi
    0x20ce134: je     20ce148
    0x20ce136: call   1f52b00 <GameCore::Unit::Instance::GetExperience() const@plt>
    0x20ce13b: mov    rdi,rax
    0x20ce13e: call   1f5d1b0 <GameCore::Unit::Experience::GetLevel() const@plt>
    0x20ce143: mov    r15d,eax
    0x20ce146: jmp    20ce14e
    0x20ce148: mov    r15d,0x1
    0x20ce14e: add    r13,0x8
    0x20ce152: lea    rbp,[rsp+0x28]
    0x20ce157: xor    esi,esi
    0x20ce159: mov    rdi,rbp
    0x20ce15c: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20ce161: mov    rdi,r13
    0x20ce164: mov    rsi,rbp
    0x20ce167: call   1f46d50 <FixedPointT<8u>::operator>=(FixedPointT<8u> const&) const@plt>
    0x20ce16c: test   al,al
    0x20ce16e: je     20ce1c5
    0x20ce170: lea    rbp,[rsp+0x30]
    0x20ce175: mov    rdi,rbp
    0x20ce178: mov    esi,r14d
    0x20ce17b: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20ce180: lea    rbx,[rsp+0x8]
    0x20ce185: mov    rdi,rbx
    0x20ce188: mov    rsi,r13
    0x20ce18b: mov    rdx,rbp
    0x20ce18e: call   1dff260 <FixedPointT<8u>::operator/(FixedPointT<8u> const&) const@plt>
    0x20ce193: lea    rbp,[rsp+0x10]
    0x20ce198: mov    esi,0x1
    0x20ce19d: mov    rdi,rbp
    0x20ce1a0: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20ce1a5: mov    rdi,rbp
    0x20ce1a8: mov    rsi,rbx
    0x20ce1ab: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x20ce1b0: test   al,al
    0x20ce1b2: cmovne rbx,rbp
    0x20ce1b6: lea    rdi,[rsp+0x18]
    0x20ce1bb: mov    rsi,rbx
    0x20ce1be: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20ce1c3: jmp    20ce1d4
    0x20ce1c5: lea    rdi,[rsp+0x18]
    0x20ce1ca: mov    esi,0x1
    0x20ce1cf: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20ce1d4: lea    rbx,[rsp+0x8]
    0x20ce1d9: mov    rdi,rbx
    0x20ce1dc: mov    esi,r15d
    0x20ce1df: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20ce1e4: lea    rbp,[rsp+0x28]
    0x20ce1e9: lea    rsi,[rsp+0x18]
    0x20ce1ee: mov    rdi,rbp
    0x20ce1f1: mov    rdx,rbx
    0x20ce1f4: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20ce1f9: lea    r14,[rsp+0x70]
    0x20ce1fe: mov    rdi,r14
    0x20ce201: mov    rsi,rbp
    0x20ce204: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20ce209: movss  xmm0,DWORD PTR [r12+0xbc]
    0x20ce213: lea    rbp,[rsp+0x68]
    0x20ce218: mov    rdi,rbp
    0x20ce21b: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20ce220: mov    ecx,DWORD PTR [r12+0xb4]
    0x20ce228: lea    rbx,[rsp+0x8]
    0x20ce22d: mov    rdi,rbx
    0x20ce230: mov    rsi,r14
    0x20ce233: mov    rdx,rbp
    0x20ce236: call   1e6abf0 <GameCore::AI::ValueManager::DiscountFixedAmount(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x20ce23b: mov    rdi,rbx
    0x20ce23e: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20ce243: add    DWORD PTR [r12+0xc0],eax
    0x20ce24b: mov    bl,0x1
    0x20ce24d: mov    eax,ebx
    0x20ce24f: add    rsp,0x78
    0x20ce253: pop    rbx
    0x20ce254: pop    r12
    0x20ce256: pop    r13
    0x20ce258: pop    r14
    0x20ce25a: pop    r15
    0x20ce25c: pop    rbp
    0x20ce25d: ret
    */
    throw "TODO: reconstruct 0x20cde80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustUnitGrantExperienceEffect::XpData
// XP2 pending 0x20df0e0
GameCore::AI::AdjustUnitGrantExperienceEffect::XpData::XpData() {
    /* XP2 assembly
    0x20df0e0: push   rbx
    0x20df0e1: mov    rbx,rdi
    0x20df0e4: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20df0e9: mov    rax,QWORD PTR [rip+0x1a40c00]        # 3b1fcf0 <vtable for GameCore::AI::AdjustUnitGrantExperienceEffect::XpData+0x10d368>
    0x20df0f0: add    rax,0x10
    0x20df0f4: mov    QWORD PTR [rbx],rax
    0x20df0f7: add    rbx,0x8
    0x20df0fb: mov    rdi,rbx
    0x20df0fe: pop    rbx
    0x20df0ff: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    throw "TODO: reconstruct 0x20df0e0";
}
// XP2 pending 0x20e1a40
GameCore::AI::AdjustUnitGrantExperienceEffect::XpData::~XpData() {
    /* XP2 assembly
    0x20e1a40: push   rbx
    0x20e1a41: mov    rbx,rdi
    0x20e1a44: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e1a49: mov    rdi,rbx
    0x20e1a4c: pop    rbx
    0x20e1a4d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e1a40";
}
#endif // XP2 scaffold
