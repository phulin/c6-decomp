
#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityInnerDefenseEffect
// XP2 pending 0x20c1590
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustCityInnerDefenseEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20c1590: push   rbp
    0x20c1591: push   rbx
    0x20c1592: sub    rsp,0x58
    0x20c1596: xorps  xmm0,xmm0
    0x20c1599: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20c159e: lea    rdi,[rsp+0x38]
    0x20c15a3: lea    rdx,[rsp+0x10]
    0x20c15a8: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20c15ad: lea    rdi,[rsp+0x10]
    0x20c15b2: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c15b7: lea    rsi,[rip+0xdd75f8]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20c15be: lea    rdi,[rsp+0x28]
    0x20c15c3: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20c15c8: lea    rdi,[rsp+0x8]
    0x20c15cd: xor    esi,esi
    0x20c15cf: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c15d4: mov    rdx,QWORD PTR [rsp+0x28]
    0x20c15d9: mov    rcx,QWORD PTR [rsp+0x30]
    0x20c15de: lea    rdi,[rsp+0x10]
    0x20c15e3: lea    rsi,[rsp+0x38]
    0x20c15e8: lea    r8,[rsp+0x8]
    0x20c15ed: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20c15f2: lea    rdi,[rsp+0x10]
    0x20c15f7: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c15fc: mov    ebp,eax
    0x20c15fe: test   ebp,ebp
    0x20c1600: je     20c1638
    0x20c1602: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20c1607: lea    rdx,[rip+0xd497da]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20c160e: mov    edi,0x10
    0x20c1613: mov    ecx,0x5cb
    0x20c1618: mov    r8d,0x33
    0x20c161e: xor    r9d,r9d
    0x20c1621: mov    esi,eax
    0x20c1623: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20c1628: mov    rbx,rax
    0x20c162b: mov    rdi,rbx
    0x20c162e: call   1ea3130 <GameCore::AI::AdjustCityInnerDefenseEffect::InnerDefenseData::InnerDefenseData()@plt>
    0x20c1633: mov    DWORD PTR [rbx+0x8],ebp
    0x20c1636: jmp    20c163a
    0x20c1638: xor    ebx,ebx
    0x20c163a: lea    rdi,[rsp+0x38]
    0x20c163f: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c1644: mov    rax,rbx
    0x20c1647: add    rsp,0x58
    0x20c164b: pop    rbx
    0x20c164c: pop    rbp
    0x20c164d: ret
    0x20c164e: jmp    20c1667
    0x20c1650: mov    rbx,rax
    0x20c1653: lea    rdi,[rsp+0x10]
    0x20c1658: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c165d: mov    rdi,rbx
    0x20c1660: call   1f76d40 <_Unwind_Resume@plt>
    0x20c1665: jmp    20c1667
    0x20c1667: mov    rbx,rax
    0x20c166a: lea    rdi,[rsp+0x38]
    0x20c166f: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c1674: mov    rdi,rbx
    0x20c1677: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20c1590";
}
// XP2 pending 0x20c1680
bool GameCore::AI::AdjustCityInnerDefenseEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20c1680: push   rbp
    0x20c1681: push   r15
    0x20c1683: push   r14
    0x20c1685: push   r12
    0x20c1687: push   rbx
    0x20c1688: sub    rsp,0x20
    0x20c168c: mov    rbp,rdx
    0x20c168f: mov    rbx,rsi
    0x20c1692: test   rbp,rbp
    0x20c1695: je     20c170a
    0x20c1697: mov    rdi,QWORD PTR [rbx+0x70]
    0x20c169b: mov    r14b,0x1
    0x20c169e: test   rdi,rdi
    0x20c16a1: je     20c170d
    0x20c16a3: call   1e3de70 <GameCore::City::Instance::GetDistrict() const@plt>
    0x20c16a8: lea    r15,[rsp+0x18]
    0x20c16ad: xor    edx,edx
    0x20c16af: mov    rdi,r15
    0x20c16b2: mov    rsi,rax
    0x20c16b5: call   1e76b50 <GameCore::District::Instance::GetAttackStrength(bool) const@plt>
    0x20c16ba: lea    r12,[rsp+0x10]
    0x20c16bf: xor    esi,esi
    0x20c16c1: mov    rdi,r12
    0x20c16c4: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c16c9: mov    rdi,r15
    0x20c16cc: mov    rsi,r12
    0x20c16cf: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x20c16d4: test   al,al
    0x20c16d6: je     20c170d
    0x20c16d8: mov    rdi,QWORD PTR [rbx+0x70]
    0x20c16dc: call   1e3de70 <GameCore::City::Instance::GetDistrict() const@plt>
    0x20c16e1: lea    r15,[rsp+0x8]
    0x20c16e6: xor    edx,edx
    0x20c16e8: mov    rdi,r15
    0x20c16eb: mov    rsi,rax
    0x20c16ee: call   1fabdd0 <GameCore::District::Instance::GetDefenseStrength(bool) const@plt>
    0x20c16f3: mov    rdi,r15
    0x20c16f6: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c16fb: test   eax,eax
    0x20c16fd: jle    20c170d
    0x20c16ff: mov    eax,DWORD PTR [rbp+0x8]
    0x20c1702: add    DWORD PTR [rbx+0xc0],eax
    0x20c1708: jmp    20c170d
    0x20c170a: xor    r14d,r14d
    0x20c170d: mov    eax,r14d
    0x20c1710: add    rsp,0x20
    0x20c1714: pop    rbx
    0x20c1715: pop    r12
    0x20c1717: pop    r14
    0x20c1719: pop    r15
    0x20c171b: pop    rbp
    0x20c171c: ret
    */
    throw "TODO: reconstruct 0x20c1680";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityInnerDefenseEffect::InnerDefenseData
// XP2 pending 0x20ddd90
GameCore::AI::AdjustCityInnerDefenseEffect::InnerDefenseData::InnerDefenseData() {
    /* XP2 assembly
    0x20ddd90: push   rbx
    0x20ddd91: mov    rbx,rdi
    0x20ddd94: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20ddd99: mov    rax,QWORD PTR [rip+0x1a3dd90]        # 3b1bb30 <vtable for GameCore::AI::AdjustCityInnerDefenseEffect::InnerDefenseData+0x10a568>
    0x20ddda0: add    rax,0x10
    0x20ddda4: mov    QWORD PTR [rbx],rax
    0x20ddda7: pop    rbx
    0x20ddda8: ret
    */
    throw "TODO: reconstruct 0x20ddd90";
}
// XP2 pending 0x20e1050
GameCore::AI::AdjustCityInnerDefenseEffect::InnerDefenseData::~InnerDefenseData() {
    /* XP2 assembly
    0x20e1050: push   rbx
    0x20e1051: mov    rbx,rdi
    0x20e1054: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e1059: mov    rdi,rbx
    0x20e105c: pop    rbx
    0x20e105d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e1050";
}
#endif // XP2 scaffold
