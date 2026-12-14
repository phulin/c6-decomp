
#if 0 // XP2 scaffold
// GameCore::AI::GrantFaithFromFeature
// XP2 pending 0x20d5830
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::GrantFaithFromFeature::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20d5830: push   rbp
    0x20d5831: push   rbx
    0x20d5832: sub    rsp,0x58
    0x20d5836: xorps  xmm0,xmm0
    0x20d5839: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20d583e: lea    rdi,[rsp+0x38]
    0x20d5843: lea    rdx,[rsp+0x10]
    0x20d5848: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20d584d: lea    rdi,[rsp+0x10]
    0x20d5852: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d5857: lea    rsi,[rip+0xdc3358]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20d585e: lea    rdi,[rsp+0x28]
    0x20d5863: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20d5868: lea    rdi,[rsp+0x8]
    0x20d586d: xor    esi,esi
    0x20d586f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20d5874: mov    rdx,QWORD PTR [rsp+0x28]
    0x20d5879: mov    rcx,QWORD PTR [rsp+0x30]
    0x20d587e: lea    rdi,[rsp+0x10]
    0x20d5883: lea    rsi,[rsp+0x38]
    0x20d5888: lea    r8,[rsp+0x8]
    0x20d588d: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20d5892: lea    rdi,[rsp+0x10]
    0x20d5897: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20d589c: mov    ebp,eax
    0x20d589e: test   ebp,ebp
    0x20d58a0: je     20d58d8
    0x20d58a2: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20d58a7: lea    rdx,[rip+0xd3553a]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20d58ae: mov    edi,0x10
    0x20d58b3: mov    ecx,0x1b6d
    0x20d58b8: mov    r8d,0x33
    0x20d58be: xor    r9d,r9d
    0x20d58c1: mov    esi,eax
    0x20d58c3: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20d58c8: mov    rbx,rax
    0x20d58cb: mov    rdi,rbx
    0x20d58ce: call   1e7d8a0 <GameCore::AI::GrantFaithFromFeature::FaithData::FaithData()@plt>
    0x20d58d3: mov    DWORD PTR [rbx+0x8],ebp
    0x20d58d6: jmp    20d58da
    0x20d58d8: xor    ebx,ebx
    0x20d58da: lea    rdi,[rsp+0x38]
    0x20d58df: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d58e4: mov    rax,rbx
    0x20d58e7: add    rsp,0x58
    0x20d58eb: pop    rbx
    0x20d58ec: pop    rbp
    0x20d58ed: ret
    0x20d58ee: jmp    20d5907
    0x20d58f0: mov    rbx,rax
    0x20d58f3: lea    rdi,[rsp+0x10]
    0x20d58f8: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d58fd: mov    rdi,rbx
    0x20d5900: call   1f76d40 <_Unwind_Resume@plt>
    0x20d5905: jmp    20d5907
    0x20d5907: mov    rbx,rax
    0x20d590a: lea    rdi,[rsp+0x38]
    0x20d590f: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d5914: mov    rdi,rbx
    0x20d5917: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20d5830";
}
// XP2 pending 0x20d5920
bool GameCore::AI::GrantFaithFromFeature::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20d5920: push   r15
    0x20d5922: push   r14
    0x20d5924: push   r12
    0x20d5926: push   rbx
    0x20d5927: sub    rsp,0x28
    0x20d592b: mov    rbx,rsi
    0x20d592e: test   rdx,rdx
    0x20d5931: je     20d59a3
    0x20d5933: mov    esi,DWORD PTR [rdx+0x8]
    0x20d5936: lea    r14,[rsp+0x10]
    0x20d593b: mov    rdi,r14
    0x20d593e: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20d5943: mov    rax,QWORD PTR [rip+0x1a3a12e]        # 3b0fa78 <GameCore::YIELD_FAITH-0xf7e7c>
    0x20d594a: mov    edx,DWORD PTR [rax]
    0x20d594c: mov    rcx,QWORD PTR [rbx+0x80]
    0x20d5953: lea    r15,[rsp+0x18]
    0x20d5958: mov    rdi,r15
    0x20d595b: mov    rsi,r14
    0x20d595e: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x20d5963: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20d596b: lea    r14,[rsp+0x8]
    0x20d5970: mov    rdi,r14
    0x20d5973: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20d5978: mov    ecx,DWORD PTR [rbx+0xb4]
    0x20d597e: lea    r12,[rsp+0x20]
    0x20d5983: mov    rdi,r12
    0x20d5986: mov    rsi,r15
    0x20d5989: mov    rdx,r14
    0x20d598c: call   1e6abf0 <GameCore::AI::ValueManager::DiscountFixedAmount(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x20d5991: mov    rdi,r12
    0x20d5994: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20d5999: add    DWORD PTR [rbx+0xc0],eax
    0x20d599f: mov    al,0x1
    0x20d59a1: jmp    20d59a5
    0x20d59a3: xor    eax,eax
    0x20d59a5: add    rsp,0x28
    0x20d59a9: pop    rbx
    0x20d59aa: pop    r12
    0x20d59ac: pop    r14
    0x20d59ae: pop    r15
    0x20d59b0: ret
    */
    throw "TODO: reconstruct 0x20d5920";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::GrantFaithFromFeature::FaithData
// XP2 pending 0x20e00d0
GameCore::AI::GrantFaithFromFeature::FaithData::FaithData() {
    /* XP2 assembly
    0x20e00d0: push   rbx
    0x20e00d1: mov    rbx,rdi
    0x20e00d4: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20e00d9: mov    rax,QWORD PTR [rip+0x1a3d548]        # 3b1d628 <vtable for GameCore::AI::GrantFaithFromFeature::FaithData+0x10a0a0>
    0x20e00e0: add    rax,0x10
    0x20e00e4: mov    QWORD PTR [rbx],rax
    0x20e00e7: pop    rbx
    0x20e00e8: ret
    */
    throw "TODO: reconstruct 0x20e00d0";
}
// XP2 pending 0x20e21a0
GameCore::AI::GrantFaithFromFeature::FaithData::~FaithData() {
    /* XP2 assembly
    0x20e21a0: push   rbx
    0x20e21a1: mov    rbx,rdi
    0x20e21a4: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e21a9: mov    rdi,rbx
    0x20e21ac: pop    rbx
    0x20e21ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e21a0";
}
#endif // XP2 scaffold
