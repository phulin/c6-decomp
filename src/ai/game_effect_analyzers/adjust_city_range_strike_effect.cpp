
#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityRangeStrikeEffect
// XP2 pending 0x20c20f0
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustCityRangeStrikeEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20c20f0: push   rbp
    0x20c20f1: push   rbx
    0x20c20f2: sub    rsp,0x58
    0x20c20f6: xorps  xmm0,xmm0
    0x20c20f9: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20c20fe: lea    rdi,[rsp+0x38]
    0x20c2103: lea    rdx,[rsp+0x10]
    0x20c2108: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20c210d: lea    rdi,[rsp+0x10]
    0x20c2112: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c2117: lea    rsi,[rip+0xdd6a98]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20c211e: lea    rdi,[rsp+0x28]
    0x20c2123: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20c2128: lea    rdi,[rsp+0x8]
    0x20c212d: xor    esi,esi
    0x20c212f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c2134: mov    rdx,QWORD PTR [rsp+0x28]
    0x20c2139: mov    rcx,QWORD PTR [rsp+0x30]
    0x20c213e: lea    rdi,[rsp+0x10]
    0x20c2143: lea    rsi,[rsp+0x38]
    0x20c2148: lea    r8,[rsp+0x8]
    0x20c214d: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20c2152: lea    rdi,[rsp+0x10]
    0x20c2157: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c215c: mov    ebp,eax
    0x20c215e: test   ebp,ebp
    0x20c2160: je     20c2198
    0x20c2162: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20c2167: lea    rdx,[rip+0xd48c7a]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20c216e: mov    edi,0x10
    0x20c2173: mov    ecx,0x6b4
    0x20c2178: mov    r8d,0x33
    0x20c217e: xor    r9d,r9d
    0x20c2181: mov    esi,eax
    0x20c2183: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20c2188: mov    rbx,rax
    0x20c218b: mov    rdi,rbx
    0x20c218e: call   1f8f350 <GameCore::AI::AdjustCityRangeStrikeEffect::CityRangeStrikeData::CityRangeStrikeData()@plt>
    0x20c2193: mov    DWORD PTR [rbx+0x8],ebp
    0x20c2196: jmp    20c219a
    0x20c2198: xor    ebx,ebx
    0x20c219a: lea    rdi,[rsp+0x38]
    0x20c219f: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c21a4: mov    rax,rbx
    0x20c21a7: add    rsp,0x58
    0x20c21ab: pop    rbx
    0x20c21ac: pop    rbp
    0x20c21ad: ret
    0x20c21ae: jmp    20c21c7
    0x20c21b0: mov    rbx,rax
    0x20c21b3: lea    rdi,[rsp+0x10]
    0x20c21b8: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c21bd: mov    rdi,rbx
    0x20c21c0: call   1f76d40 <_Unwind_Resume@plt>
    0x20c21c5: jmp    20c21c7
    0x20c21c7: mov    rbx,rax
    0x20c21ca: lea    rdi,[rsp+0x38]
    0x20c21cf: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c21d4: mov    rdi,rbx
    0x20c21d7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20c20f0";
}
// XP2 pending 0x20c21e0
bool GameCore::AI::AdjustCityRangeStrikeEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20c21e0: push   rbp
    0x20c21e1: push   r15
    0x20c21e3: push   r14
    0x20c21e5: push   rbx
    0x20c21e6: sub    rsp,0x18
    0x20c21ea: mov    rbp,rdx
    0x20c21ed: mov    rbx,rsi
    0x20c21f0: test   rbp,rbp
    0x20c21f3: je     20c226d
    0x20c21f5: mov    rdi,QWORD PTR [rbx+0x70]
    0x20c21f9: mov    r14b,0x1
    0x20c21fc: test   rdi,rdi
    0x20c21ff: je     20c2270
    0x20c2201: call   1e3de70 <GameCore::City::Instance::GetDistrict() const@plt>
    0x20c2206: lea    r15,[rsp+0x10]
    0x20c220b: xor    edx,edx
    0x20c220d: mov    rdi,r15
    0x20c2210: mov    rsi,rax
    0x20c2213: call   1e76b50 <GameCore::District::Instance::GetAttackStrength(bool) const@plt>
    0x20c2218: mov    rdi,r15
    0x20c221b: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c2220: test   eax,eax
    0x20c2222: jle    20c2270
    0x20c2224: mov    r15d,DWORD PTR [rbp+0x8]
    0x20c2228: mov    rdi,QWORD PTR [rbx+0x70]
    0x20c222c: call   1e3de70 <GameCore::City::Instance::GetDistrict() const@plt>
    0x20c2231: lea    rbp,[rsp+0x8]
    0x20c2236: xor    edx,edx
    0x20c2238: mov    rdi,rbp
    0x20c223b: mov    rsi,rax
    0x20c223e: call   1e76b50 <GameCore::District::Instance::GetAttackStrength(bool) const@plt>
    0x20c2243: mov    rdi,rbp
    0x20c2246: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c224b: imul   eax,r15d
    0x20c224f: cdqe
    0x20c2251: imul   rax,rax,0x51eb851f
    0x20c2258: mov    rcx,rax
    0x20c225b: shr    rcx,0x3f
    0x20c225f: sar    rax,0x25
    0x20c2263: add    eax,ecx
    0x20c2265: add    DWORD PTR [rbx+0xc0],eax
    0x20c226b: jmp    20c2270
    0x20c226d: xor    r14d,r14d
    0x20c2270: mov    eax,r14d
    0x20c2273: add    rsp,0x18
    0x20c2277: pop    rbx
    0x20c2278: pop    r14
    0x20c227a: pop    r15
    0x20c227c: pop    rbp
    0x20c227d: ret
    */
    throw "TODO: reconstruct 0x20c21e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityRangeStrikeEffect::CityRangeStrikeData
// XP2 pending 0x20dde70
GameCore::AI::AdjustCityRangeStrikeEffect::CityRangeStrikeData::CityRangeStrikeData() {
    /* XP2 assembly
    0x20dde70: push   rbx
    0x20dde71: mov    rbx,rdi
    0x20dde74: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20dde79: mov    rax,QWORD PTR [rip+0x1a2e798]        # 3b0c618 <vtable for GameCore::AI::AdjustCityRangeStrikeEffect::CityRangeStrikeData+0xfae90>
    0x20dde80: add    rax,0x10
    0x20dde84: mov    QWORD PTR [rbx],rax
    0x20dde87: pop    rbx
    0x20dde88: ret
    */
    throw "TODO: reconstruct 0x20dde70";
}
// XP2 pending 0x20e1130
GameCore::AI::AdjustCityRangeStrikeEffect::CityRangeStrikeData::~CityRangeStrikeData() {
    /* XP2 assembly
    0x20e1130: push   rbx
    0x20e1131: mov    rbx,rdi
    0x20e1134: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e1139: mov    rdi,rbx
    0x20e113c: pop    rbx
    0x20e113d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e1130";
}
#endif // XP2 scaffold
