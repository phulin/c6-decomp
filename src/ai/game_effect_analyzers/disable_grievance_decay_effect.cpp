
#if 0 // XP2 scaffold
// GameCore::AI::DisableGrievanceDecayEffect
// XP2 pending 0x20d17f0
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::DisableGrievanceDecayEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20d17f0: push   rbp
    0x20d17f1: push   rbx
    0x20d17f2: sub    rsp,0x48
    0x20d17f6: xorps  xmm0,xmm0
    0x20d17f9: movaps XMMWORD PTR [rsp],xmm0
    0x20d17fd: lea    rdi,[rsp+0x28]
    0x20d1802: mov    rdx,rsp
    0x20d1805: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20d180a: mov    rdi,rsp
    0x20d180d: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d1812: lea    rsi,[rip+0xd39744]        # 2e0af5d <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x1bd>
    0x20d1819: lea    rdi,[rsp+0x18]
    0x20d181e: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20d1823: mov    rsi,QWORD PTR [rsp+0x18]
    0x20d1828: mov    rdx,QWORD PTR [rsp+0x20]
    0x20d182d: lea    rdi,[rsp+0x28]
    0x20d1832: xor    ecx,ecx
    0x20d1834: call   1f73f40 <GameEffects::ArgumentProcessor::GetBooleanValue(eastl::basic_string_view<char>, bool) const@plt>
    0x20d1839: mov    ebp,eax
    0x20d183b: test   bpl,bpl
    0x20d183e: je     20d1877
    0x20d1840: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20d1845: lea    rdx,[rip+0xd3959c]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20d184c: mov    edi,0x10
    0x20d1851: mov    ecx,0x16ee
    0x20d1856: mov    r8d,0x33
    0x20d185c: xor    r9d,r9d
    0x20d185f: mov    esi,eax
    0x20d1861: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20d1866: mov    rbx,rax
    0x20d1869: mov    rdi,rbx
    0x20d186c: call   1ecdca0 <GameCore::AI::DisableGrievanceDecayEffect::GrievanceDecayData::GrievanceDecayData()@plt>
    0x20d1871: mov    BYTE PTR [rbx+0x8],bpl
    0x20d1875: jmp    20d1879
    0x20d1877: xor    ebx,ebx
    0x20d1879: lea    rdi,[rsp+0x28]
    0x20d187e: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d1883: mov    rax,rbx
    0x20d1886: add    rsp,0x48
    0x20d188a: pop    rbx
    0x20d188b: pop    rbp
    0x20d188c: ret
    0x20d188d: mov    rbx,rax
    0x20d1890: mov    rdi,rsp
    0x20d1893: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d1898: mov    rdi,rbx
    0x20d189b: call   1f76d40 <_Unwind_Resume@plt>
    0x20d18a0: mov    rbx,rax
    0x20d18a3: lea    rdi,[rsp+0x28]
    0x20d18a8: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d18ad: mov    rdi,rbx
    0x20d18b0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20d17f0";
}
// XP2 pending 0x20d18c0
bool GameCore::AI::DisableGrievanceDecayEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20d18c0: push   rbp
    0x20d18c1: push   r15
    0x20d18c3: push   r14
    0x20d18c5: push   r13
    0x20d18c7: push   r12
    0x20d18c9: push   rbx
    0x20d18ca: sub    rsp,0x38
    0x20d18ce: mov    QWORD PTR [rsp+0x8],rdx
    0x20d18d3: mov    r15,rsi
    0x20d18d6: cmp    QWORD PTR [r15+0x80],0x0
    0x20d18de: je     20d1a14
    0x20d18e4: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x20d18e9: mov    rdi,rax
    0x20d18ec: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x20d18f1: mov    rbp,rax
    0x20d18f4: mov    rdi,rbp
    0x20d18f7: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x20d18fc: mov    rbx,rax
    0x20d18ff: mov    rdi,rbp
    0x20d1902: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x20d1907: mov    r13,rax
    0x20d190a: cmp    rbx,r13
    0x20d190d: je     20d1a14
    0x20d1913: xor    r12d,r12d
    0x20d1916: cs nop WORD PTR [rax+rax*1+0x0]
    0x20d1920: mov    rbp,QWORD PTR [rbx]
    0x20d1923: mov    rdi,rbp
    0x20d1926: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20d192b: mov    r14d,eax
    0x20d192e: mov    rdi,QWORD PTR [r15+0x80]
    0x20d1935: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20d193a: cmp    r14d,eax
    0x20d193d: je     20d1963
    0x20d193f: mov    rdi,rbp
    0x20d1942: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x20d1947: mov    rbp,rax
    0x20d194a: mov    rdi,QWORD PTR [r15+0x80]
    0x20d1951: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20d1956: mov    rdi,rbp
    0x20d1959: mov    esi,eax
    0x20d195b: call   1f5a4f0 <GameCore::Player::Diplomacy::GetGrievancesFromPlayer(GameCore::PlayerTypes) const@plt>
    0x20d1960: add    r12d,eax
    0x20d1963: add    rbx,0x8
    0x20d1967: cmp    r13,rbx
    0x20d196a: jne    20d1920
    0x20d196c: test   r12d,r12d
    0x20d196f: jle    20d1a14
    0x20d1975: mov    rax,QWORD PTR [rsp+0x8]
    0x20d197a: cmp    BYTE PTR [rax+0x8],0x0
    0x20d197e: je     20d1a14
    0x20d1984: lea    rbp,[rsp+0x28]
    0x20d1989: mov    rdi,rbp
    0x20d198c: mov    esi,r12d
    0x20d198f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20d1994: mov    rax,QWORD PTR [rip+0x1a3b29d]        # 3b0cc38 <GameCore::PSEUDOYIELD_DIPLOMATIC_GRIEVANCE-0xf3a8c>
    0x20d199b: mov    edx,DWORD PTR [rax]
    0x20d199d: mov    rcx,QWORD PTR [r15+0x80]
    0x20d19a4: lea    r12,[rsp+0x30]
    0x20d19a9: mov    r8d,0xffffffff
    0x20d19af: mov    rdi,r12
    0x20d19b2: mov    rsi,rbp
    0x20d19b5: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x20d19ba: lea    r14,[rsp+0x18]
    0x20d19bf: mov    rdi,r14
    0x20d19c2: mov    rsi,r12
    0x20d19c5: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20d19ca: movss  xmm0,DWORD PTR [r15+0xbc]
    0x20d19d3: lea    rbp,[rsp+0x10]
    0x20d19d8: mov    rdi,rbp
    0x20d19db: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20d19e0: mov    ecx,DWORD PTR [r15+0xb4]
    0x20d19e7: lea    rbx,[rsp+0x20]
    0x20d19ec: mov    rdi,rbx
    0x20d19ef: mov    rsi,r14
    0x20d19f2: mov    rdx,rbp
    0x20d19f5: call   1e6abf0 <GameCore::AI::ValueManager::DiscountFixedAmount(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x20d19fa: mov    rdi,r12
    0x20d19fd: mov    rsi,rbx
    0x20d1a00: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x20d1a05: mov    rdi,r12
    0x20d1a08: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20d1a0d: add    DWORD PTR [r15+0xc0],eax
    0x20d1a14: mov    al,0x1
    0x20d1a16: add    rsp,0x38
    0x20d1a1a: pop    rbx
    0x20d1a1b: pop    r12
    0x20d1a1d: pop    r13
    0x20d1a1f: pop    r14
    0x20d1a21: pop    r15
    0x20d1a23: pop    rbp
    0x20d1a24: ret
    */
    throw "TODO: reconstruct 0x20d18c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::DisableGrievanceDecayEffect::GrievanceDecayData
// XP2 pending 0x20df970
GameCore::AI::DisableGrievanceDecayEffect::GrievanceDecayData::GrievanceDecayData() {
    /* XP2 assembly
    0x20df970: push   rbx
    0x20df971: mov    rbx,rdi
    0x20df974: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20df979: mov    rax,QWORD PTR [rip+0x1a2ec18]        # 3b0e598 <vtable for GameCore::AI::DisableGrievanceDecayEffect::GrievanceDecayData+0xfb650>
    0x20df980: add    rax,0x10
    0x20df984: mov    QWORD PTR [rbx],rax
    0x20df987: pop    rbx
    0x20df988: ret
    */
    throw "TODO: reconstruct 0x20df970";
}
// XP2 pending 0x20e1e20
GameCore::AI::DisableGrievanceDecayEffect::GrievanceDecayData::~GrievanceDecayData() {
    /* XP2 assembly
    0x20e1e20: push   rbx
    0x20e1e21: mov    rbx,rdi
    0x20e1e24: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e1e29: mov    rdi,rbx
    0x20e1e2c: pop    rbx
    0x20e1e2d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e1e20";
}
#endif // XP2 scaffold
