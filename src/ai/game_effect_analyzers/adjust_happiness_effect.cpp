
#if 0 // XP2 scaffold
// GameCore::AI::AdjustHappinessEffect
// XP2 pending 0x20c9510
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustHappinessEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20c9510: push   rbp
    0x20c9511: push   rbx
    0x20c9512: sub    rsp,0x58
    0x20c9516: xorps  xmm0,xmm0
    0x20c9519: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20c951e: lea    rdi,[rsp+0x38]
    0x20c9523: lea    rdx,[rsp+0x10]
    0x20c9528: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20c952d: lea    rdi,[rsp+0x10]
    0x20c9532: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c9537: lea    rsi,[rip+0xdcf678]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20c953e: lea    rdi,[rsp+0x28]
    0x20c9543: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20c9548: lea    rdi,[rsp+0x8]
    0x20c954d: xor    esi,esi
    0x20c954f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c9554: mov    rdx,QWORD PTR [rsp+0x28]
    0x20c9559: mov    rcx,QWORD PTR [rsp+0x30]
    0x20c955e: lea    rdi,[rsp+0x10]
    0x20c9563: lea    rsi,[rsp+0x38]
    0x20c9568: lea    r8,[rsp+0x8]
    0x20c956d: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20c9572: lea    rdi,[rsp+0x10]
    0x20c9577: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c957c: mov    ebp,eax
    0x20c957e: test   ebp,ebp
    0x20c9580: je     20c95b8
    0x20c9582: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20c9587: lea    rdx,[rip+0xd4185a]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20c958e: mov    edi,0x10
    0x20c9593: mov    ecx,0xe6a
    0x20c9598: mov    r8d,0x33
    0x20c959e: xor    r9d,r9d
    0x20c95a1: mov    esi,eax
    0x20c95a3: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20c95a8: mov    rbx,rax
    0x20c95ab: mov    rdi,rbx
    0x20c95ae: call   1ed9340 <GameCore::AI::AdjustHappinessEffect::HappyData::HappyData()@plt>
    0x20c95b3: mov    DWORD PTR [rbx+0x8],ebp
    0x20c95b6: jmp    20c95ba
    0x20c95b8: xor    ebx,ebx
    0x20c95ba: lea    rdi,[rsp+0x38]
    0x20c95bf: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c95c4: mov    rax,rbx
    0x20c95c7: add    rsp,0x58
    0x20c95cb: pop    rbx
    0x20c95cc: pop    rbp
    0x20c95cd: ret
    0x20c95ce: jmp    20c95e7
    0x20c95d0: mov    rbx,rax
    0x20c95d3: lea    rdi,[rsp+0x10]
    0x20c95d8: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c95dd: mov    rdi,rbx
    0x20c95e0: call   1f76d40 <_Unwind_Resume@plt>
    0x20c95e5: jmp    20c95e7
    0x20c95e7: mov    rbx,rax
    0x20c95ea: lea    rdi,[rsp+0x38]
    0x20c95ef: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c95f4: mov    rdi,rbx
    0x20c95f7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20c9510";
}
// XP2 pending 0x20c9600
bool GameCore::AI::AdjustHappinessEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20c9600: push   rbp
    0x20c9601: push   r15
    0x20c9603: push   r14
    0x20c9605: push   r13
    0x20c9607: push   r12
    0x20c9609: push   rbx
    0x20c960a: sub    rsp,0x48
    0x20c960e: mov    rbx,rsi
    0x20c9611: test   rdx,rdx
    0x20c9614: je     20c96f7
    0x20c961a: mov    r13b,0x1
    0x20c961d: cmp    QWORD PTR [rbx+0x80],0x0
    0x20c9625: je     20c96fa
    0x20c962b: mov    esi,DWORD PTR [rdx+0x8]
    0x20c962e: sar    esi,1
    0x20c9630: lea    r14,[rsp+0x38]
    0x20c9635: mov    rdi,r14
    0x20c9638: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c963d: mov    rax,QWORD PTR [rip+0x1a4d16c]        # 3b167b0 <GameCore::YIELD_FOOD-0xf1148>
    0x20c9644: mov    edx,DWORD PTR [rax]
    0x20c9646: mov    rcx,QWORD PTR [rbx+0x80]
    0x20c964d: lea    r15,[rsp+0x40]
    0x20c9652: mov    rdi,r15
    0x20c9655: mov    rsi,r14
    0x20c9658: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x20c965d: lea    r14,[rsp+0x28]
    0x20c9662: mov    rdi,r14
    0x20c9665: mov    rsi,r15
    0x20c9668: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20c966d: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20c9675: lea    r12,[rsp+0x20]
    0x20c967a: mov    rdi,r12
    0x20c967d: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20c9682: mov    ecx,DWORD PTR [rbx+0xb8]
    0x20c9688: mov    rdi,rsp
    0x20c968b: mov    rsi,r14
    0x20c968e: mov    rdx,r12
    0x20c9691: call   1f41710 <GameCore::AI::ValueManager::DiscountIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x20c9696: lea    r14,[rsp+0x10]
    0x20c969b: mov    rdi,r14
    0x20c969e: mov    rsi,r15
    0x20c96a1: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20c96a6: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20c96ae: lea    r15,[rsp+0x8]
    0x20c96b3: mov    rdi,r15
    0x20c96b6: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20c96bb: mov    ecx,DWORD PTR [rbx+0xb4]
    0x20c96c1: lea    r12,[rsp+0x18]
    0x20c96c6: mov    rdi,r12
    0x20c96c9: mov    rsi,r14
    0x20c96cc: mov    rdx,r15
    0x20c96cf: call   1f41710 <GameCore::AI::ValueManager::DiscountIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x20c96d4: lea    rbp,[rsp+0x30]
    0x20c96d9: mov    rdi,rbp
    0x20c96dc: mov    rsi,rsp
    0x20c96df: mov    rdx,r12
    0x20c96e2: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x20c96e7: mov    rdi,rbp
    0x20c96ea: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c96ef: add    DWORD PTR [rbx+0xc0],eax
    0x20c96f5: jmp    20c96fa
    0x20c96f7: xor    r13d,r13d
    0x20c96fa: mov    eax,r13d
    0x20c96fd: add    rsp,0x48
    0x20c9701: pop    rbx
    0x20c9702: pop    r12
    0x20c9704: pop    r13
    0x20c9706: pop    r14
    0x20c9708: pop    r15
    0x20c970a: pop    rbp
    0x20c970b: ret
    */
    throw "TODO: reconstruct 0x20c9600";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustHappinessEffect::HappyData
// XP2 pending 0x20deac0
GameCore::AI::AdjustHappinessEffect::HappyData::HappyData() {
    /* XP2 assembly
    0x20deac0: push   rbx
    0x20deac1: mov    rbx,rdi
    0x20deac4: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20deac9: mov    rax,QWORD PTR [rip+0x1a2dbe0]        # 3b0c6b0 <vtable for GameCore::AI::AdjustHappinessEffect::HappyData+0xfa468>
    0x20dead0: add    rax,0x10
    0x20dead4: mov    QWORD PTR [rbx],rax
    0x20dead7: pop    rbx
    0x20dead8: ret
    */
    throw "TODO: reconstruct 0x20deac0";
}
// XP2 pending 0x20e1690
GameCore::AI::AdjustHappinessEffect::HappyData::~HappyData() {
    /* XP2 assembly
    0x20e1690: push   rbx
    0x20e1691: mov    rbx,rdi
    0x20e1694: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e1699: mov    rdi,rbx
    0x20e169c: pop    rbx
    0x20e169d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e1690";
}
#endif // XP2 scaffold
