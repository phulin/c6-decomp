
#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityOuterDefenseEffect
// XP2 pending 0x20c1720
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustCityOuterDefenseEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20c1720: push   rbp
    0x20c1721: push   rbx
    0x20c1722: sub    rsp,0x58
    0x20c1726: xorps  xmm0,xmm0
    0x20c1729: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20c172e: lea    rdi,[rsp+0x38]
    0x20c1733: lea    rdx,[rsp+0x10]
    0x20c1738: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20c173d: lea    rdi,[rsp+0x10]
    0x20c1742: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c1747: lea    rsi,[rip+0xdd7468]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20c174e: lea    rdi,[rsp+0x28]
    0x20c1753: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20c1758: lea    rdi,[rsp+0x8]
    0x20c175d: xor    esi,esi
    0x20c175f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c1764: mov    rdx,QWORD PTR [rsp+0x28]
    0x20c1769: mov    rcx,QWORD PTR [rsp+0x30]
    0x20c176e: lea    rdi,[rsp+0x10]
    0x20c1773: lea    rsi,[rsp+0x38]
    0x20c1778: lea    r8,[rsp+0x8]
    0x20c177d: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20c1782: lea    rdi,[rsp+0x10]
    0x20c1787: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c178c: mov    ebp,eax
    0x20c178e: test   ebp,ebp
    0x20c1790: je     20c17c8
    0x20c1792: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20c1797: lea    rdx,[rip+0xd4964a]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20c179e: mov    edi,0x10
    0x20c17a3: mov    ecx,0x5ec
    0x20c17a8: mov    r8d,0x33
    0x20c17ae: xor    r9d,r9d
    0x20c17b1: mov    esi,eax
    0x20c17b3: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20c17b8: mov    rbx,rax
    0x20c17bb: mov    rdi,rbx
    0x20c17be: call   1f3b1f0 <GameCore::AI::AdjustCityOuterDefenseEffect::OuterDefenseData::OuterDefenseData()@plt>
    0x20c17c3: mov    DWORD PTR [rbx+0x8],ebp
    0x20c17c6: jmp    20c17ca
    0x20c17c8: xor    ebx,ebx
    0x20c17ca: lea    rdi,[rsp+0x38]
    0x20c17cf: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c17d4: mov    rax,rbx
    0x20c17d7: add    rsp,0x58
    0x20c17db: pop    rbx
    0x20c17dc: pop    rbp
    0x20c17dd: ret
    0x20c17de: jmp    20c17f7
    0x20c17e0: mov    rbx,rax
    0x20c17e3: lea    rdi,[rsp+0x10]
    0x20c17e8: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c17ed: mov    rdi,rbx
    0x20c17f0: call   1f76d40 <_Unwind_Resume@plt>
    0x20c17f5: jmp    20c17f7
    0x20c17f7: mov    rbx,rax
    0x20c17fa: lea    rdi,[rsp+0x38]
    0x20c17ff: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c1804: mov    rdi,rbx
    0x20c1807: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20c1720";
}
// XP2 pending 0x20c1810
bool GameCore::AI::AdjustCityOuterDefenseEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20c1810: push   rbp
    0x20c1811: push   r14
    0x20c1813: push   rbx
    0x20c1814: mov    rbp,rdx
    0x20c1817: mov    rbx,rsi
    0x20c181a: test   rbp,rbp
    0x20c181d: je     20c1847
    0x20c181f: mov    rdi,QWORD PTR [rbx+0x70]
    0x20c1823: mov    r14b,0x1
    0x20c1826: test   rdi,rdi
    0x20c1829: je     20c184a
    0x20c182b: call   1e3de70 <GameCore::City::Instance::GetDistrict() const@plt>
    0x20c1830: mov    rdi,rax
    0x20c1833: call   1f4cc70 <GameCore::District::Instance::HasWalls() const@plt>
    0x20c1838: test   al,al
    0x20c183a: je     20c184a
    0x20c183c: mov    eax,DWORD PTR [rbp+0x8]
    0x20c183f: add    DWORD PTR [rbx+0xc0],eax
    0x20c1845: jmp    20c184a
    0x20c1847: xor    r14d,r14d
    0x20c184a: mov    eax,r14d
    0x20c184d: pop    rbx
    0x20c184e: pop    r14
    0x20c1850: pop    rbp
    0x20c1851: ret
    */
    throw "TODO: reconstruct 0x20c1810";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityOuterDefenseEffect::OuterDefenseData
// XP2 pending 0x20dddb0
GameCore::AI::AdjustCityOuterDefenseEffect::OuterDefenseData::OuterDefenseData() {
    /* XP2 assembly
    0x20dddb0: push   rbx
    0x20dddb1: mov    rbx,rdi
    0x20dddb4: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20dddb9: mov    rax,QWORD PTR [rip+0x1a3f668]        # 3b1d428 <vtable for GameCore::AI::AdjustCityOuterDefenseEffect::OuterDefenseData+0x10be20>
    0x20dddc0: add    rax,0x10
    0x20dddc4: mov    QWORD PTR [rbx],rax
    0x20dddc7: pop    rbx
    0x20dddc8: ret
    */
    throw "TODO: reconstruct 0x20dddb0";
}
// XP2 pending 0x20e1070
GameCore::AI::AdjustCityOuterDefenseEffect::OuterDefenseData::~OuterDefenseData() {
    /* XP2 assembly
    0x20e1070: push   rbx
    0x20e1071: mov    rbx,rdi
    0x20e1074: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e1079: mov    rdi,rbx
    0x20e107c: pop    rbx
    0x20e107d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e1070";
}
#endif // XP2 scaffold
