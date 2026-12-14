
#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityPopulationEffect
// XP2 pending 0x20c1860
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustCityPopulationEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20c1860: push   rbp
    0x20c1861: push   rbx
    0x20c1862: sub    rsp,0x58
    0x20c1866: xorps  xmm0,xmm0
    0x20c1869: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20c186e: lea    rdi,[rsp+0x38]
    0x20c1873: lea    rdx,[rsp+0x10]
    0x20c1878: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20c187d: lea    rdi,[rsp+0x10]
    0x20c1882: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c1887: lea    rsi,[rip+0xdd7328]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20c188e: lea    rdi,[rsp+0x28]
    0x20c1893: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20c1898: lea    rdi,[rsp+0x8]
    0x20c189d: xor    esi,esi
    0x20c189f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c18a4: mov    rdx,QWORD PTR [rsp+0x28]
    0x20c18a9: mov    rcx,QWORD PTR [rsp+0x30]
    0x20c18ae: lea    rdi,[rsp+0x10]
    0x20c18b3: lea    rsi,[rsp+0x38]
    0x20c18b8: lea    r8,[rsp+0x8]
    0x20c18bd: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20c18c2: lea    rdi,[rsp+0x10]
    0x20c18c7: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c18cc: mov    ebp,eax
    0x20c18ce: test   ebp,ebp
    0x20c18d0: je     20c1908
    0x20c18d2: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20c18d7: lea    rdx,[rip+0xd4950a]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20c18de: mov    edi,0x10
    0x20c18e3: mov    ecx,0x60d
    0x20c18e8: mov    r8d,0x33
    0x20c18ee: xor    r9d,r9d
    0x20c18f1: mov    esi,eax
    0x20c18f3: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20c18f8: mov    rbx,rax
    0x20c18fb: mov    rdi,rbx
    0x20c18fe: call   1f156f0 <GameCore::AI::AdjustCityPopulationEffect::CityPopData::CityPopData()@plt>
    0x20c1903: mov    DWORD PTR [rbx+0x8],ebp
    0x20c1906: jmp    20c190a
    0x20c1908: xor    ebx,ebx
    0x20c190a: lea    rdi,[rsp+0x38]
    0x20c190f: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c1914: mov    rax,rbx
    0x20c1917: add    rsp,0x58
    0x20c191b: pop    rbx
    0x20c191c: pop    rbp
    0x20c191d: ret
    0x20c191e: jmp    20c1937
    0x20c1920: mov    rbx,rax
    0x20c1923: lea    rdi,[rsp+0x10]
    0x20c1928: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c192d: mov    rdi,rbx
    0x20c1930: call   1f76d40 <_Unwind_Resume@plt>
    0x20c1935: jmp    20c1937
    0x20c1937: mov    rbx,rax
    0x20c193a: lea    rdi,[rsp+0x38]
    0x20c193f: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c1944: mov    rdi,rbx
    0x20c1947: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20c1860";
}
// XP2 pending 0x20c1950
bool GameCore::AI::AdjustCityPopulationEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20c1950: push   rbp
    0x20c1951: push   r15
    0x20c1953: push   r14
    0x20c1955: push   r13
    0x20c1957: push   r12
    0x20c1959: push   rbx
    0x20c195a: sub    rsp,0x28
    0x20c195e: mov    r12,rdx
    0x20c1961: mov    r15,rsi
    0x20c1964: test   r12,r12
    0x20c1967: je     20c19ba
    0x20c1969: mov    r14b,0x1
    0x20c196c: cmp    QWORD PTR [r15+0x70],0x0
    0x20c1971: je     20c1a2a
    0x20c1977: cmp    DWORD PTR [r12+0x8],0x0
    0x20c197d: jle    20c19bf
    0x20c197f: xor    ebp,ebp
    0x20c1981: xor    ebx,ebx
    0x20c1983: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20c1990: call   1ebcf10 <GameCore::Rules::Economic::Get()@plt>
    0x20c1995: mov    r13,rax
    0x20c1998: mov    rdi,QWORD PTR [r15+0x70]
    0x20c199c: call   1fb9540 <GameCore::City::Instance::GetPopulation() const@plt>
    0x20c19a1: lea    esi,[rax+rbp*1]
    0x20c19a4: mov    rdi,r13
    0x20c19a7: call   1e7c5f0 <GameCore::Rules::Economic::Instance::GetGrowthThreshold(int)@plt>
    0x20c19ac: add    ebx,eax
    0x20c19ae: add    ebp,0x1
    0x20c19b1: cmp    ebp,DWORD PTR [r12+0x8]
    0x20c19b6: jl     20c1990
    0x20c19b8: jmp    20c19c1
    0x20c19ba: xor    r14d,r14d
    0x20c19bd: jmp    20c1a2a
    0x20c19bf: xor    ebx,ebx
    0x20c19c1: lea    rbp,[rsp+0x10]
    0x20c19c6: mov    rdi,rbp
    0x20c19c9: mov    esi,ebx
    0x20c19cb: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c19d0: mov    rax,QWORD PTR [rip+0x1a54dd9]        # 3b167b0 <GameCore::YIELD_FOOD-0xf1148>
    0x20c19d7: mov    edx,DWORD PTR [rax]
    0x20c19d9: lea    r12,[rsp+0x18]
    0x20c19de: xor    ecx,ecx
    0x20c19e0: mov    rdi,r12
    0x20c19e3: mov    rsi,rbp
    0x20c19e6: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x20c19eb: movss  xmm0,DWORD PTR [r15+0xbc]
    0x20c19f4: lea    rbp,[rsp+0x8]
    0x20c19f9: mov    rdi,rbp
    0x20c19fc: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20c1a01: mov    ecx,DWORD PTR [r15+0xb4]
    0x20c1a08: lea    rbx,[rsp+0x20]
    0x20c1a0d: mov    rdi,rbx
    0x20c1a10: mov    rsi,r12
    0x20c1a13: mov    rdx,rbp
    0x20c1a16: call   1e6abf0 <GameCore::AI::ValueManager::DiscountFixedAmount(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x20c1a1b: mov    rdi,rbx
    0x20c1a1e: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c1a23: add    DWORD PTR [r15+0xc0],eax
    0x20c1a2a: mov    eax,r14d
    0x20c1a2d: add    rsp,0x28
    0x20c1a31: pop    rbx
    0x20c1a32: pop    r12
    0x20c1a34: pop    r13
    0x20c1a36: pop    r14
    0x20c1a38: pop    r15
    0x20c1a3a: pop    rbp
    0x20c1a3b: ret
    */
    throw "TODO: reconstruct 0x20c1950";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityPopulationEffect::CityPopData
// XP2 pending 0x20dddd0
GameCore::AI::AdjustCityPopulationEffect::CityPopData::CityPopData() {
    /* XP2 assembly
    0x20dddd0: push   rbx
    0x20dddd1: mov    rbx,rdi
    0x20dddd4: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20dddd9: mov    rax,QWORD PTR [rip+0x1a2b978]        # 3b09758 <vtable for GameCore::AI::AdjustCityPopulationEffect::CityPopData+0xf8110>
    0x20ddde0: add    rax,0x10
    0x20ddde4: mov    QWORD PTR [rbx],rax
    0x20ddde7: pop    rbx
    0x20ddde8: ret
    */
    throw "TODO: reconstruct 0x20dddd0";
}
// XP2 pending 0x20e1090
GameCore::AI::AdjustCityPopulationEffect::CityPopData::~CityPopData() {
    /* XP2 assembly
    0x20e1090: push   rbx
    0x20e1091: mov    rbx,rdi
    0x20e1094: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e1099: mov    rdi,rbx
    0x20e109c: pop    rbx
    0x20e109d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e1090";
}
#endif // XP2 scaffold
