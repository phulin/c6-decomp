
#if 0 // XP2 scaffold
// GameCore::AI::AdjustDiplomaticFavorEffect
// XP2 pending 0x20c74b0
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustDiplomaticFavorEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20c74b0: push   r14
    0x20c74b2: push   rbx
    0x20c74b3: sub    rsp,0x58
    0x20c74b7: mov    r14,rsi
    0x20c74ba: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20c74bf: lea    rdx,[rip+0xd43922]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20c74c6: mov    edi,0x10
    0x20c74cb: mov    ecx,0xcad
    0x20c74d0: mov    r8d,0x33
    0x20c74d6: xor    r9d,r9d
    0x20c74d9: mov    esi,eax
    0x20c74db: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20c74e0: mov    rbx,rax
    0x20c74e3: mov    rdi,rbx
    0x20c74e6: call   1f80c50 <GameCore::AI::AdjustDiplomaticFavorEffect::PlayerFavorData::PlayerFavorData()@plt>
    0x20c74eb: xorps  xmm0,xmm0
    0x20c74ee: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20c74f3: lea    rdi,[rsp+0x38]
    0x20c74f8: lea    rdx,[rsp+0x10]
    0x20c74fd: mov    rsi,r14
    0x20c7500: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20c7505: lea    rdi,[rsp+0x10]
    0x20c750a: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c750f: lea    rsi,[rip+0xdd16a0]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20c7516: lea    rdi,[rsp+0x28]
    0x20c751b: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20c7520: lea    rdi,[rsp+0x8]
    0x20c7525: xor    esi,esi
    0x20c7527: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c752c: mov    rdx,QWORD PTR [rsp+0x28]
    0x20c7531: mov    rcx,QWORD PTR [rsp+0x30]
    0x20c7536: lea    rdi,[rsp+0x10]
    0x20c753b: lea    rsi,[rsp+0x38]
    0x20c7540: lea    r8,[rsp+0x8]
    0x20c7545: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20c754a: lea    rdi,[rsp+0x10]
    0x20c754f: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c7554: mov    DWORD PTR [rbx+0x8],eax
    0x20c7557: lea    rdi,[rsp+0x38]
    0x20c755c: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c7561: mov    rax,rbx
    0x20c7564: add    rsp,0x58
    0x20c7568: pop    rbx
    0x20c7569: pop    r14
    0x20c756b: ret
    0x20c756c: jmp    20c7583
    0x20c756e: mov    rbx,rax
    0x20c7571: lea    rdi,[rsp+0x10]
    0x20c7576: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c757b: mov    rdi,rbx
    0x20c757e: call   1f76d40 <_Unwind_Resume@plt>
    0x20c7583: mov    rbx,rax
    0x20c7586: lea    rdi,[rsp+0x38]
    0x20c758b: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c7590: mov    rdi,rbx
    0x20c7593: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20c74b0";
}
// XP2 pending 0x20c75a0
bool GameCore::AI::AdjustDiplomaticFavorEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20c75a0: push   rbp
    0x20c75a1: push   r15
    0x20c75a3: push   r14
    0x20c75a5: push   r12
    0x20c75a7: push   rbx
    0x20c75a8: sub    rsp,0x30
    0x20c75ac: mov    rbx,rsi
    0x20c75af: test   rdx,rdx
    0x20c75b2: je     20c7654
    0x20c75b8: mov    bpl,0x1
    0x20c75bb: cmp    QWORD PTR [rbx+0x80],0x0
    0x20c75c3: je     20c7656
    0x20c75c9: mov    esi,DWORD PTR [rdx+0x8]
    0x20c75cc: lea    r14,[rsp+0x20]
    0x20c75d1: mov    rdi,r14
    0x20c75d4: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c75d9: mov    rax,QWORD PTR [rip+0x1a4bb50]        # 3b13130 <GameCore::PSEUDOYIELD_DIPLOMATIC_FAVOR-0xed590>
    0x20c75e0: mov    edx,DWORD PTR [rax]
    0x20c75e2: mov    rcx,QWORD PTR [rbx+0x80]
    0x20c75e9: lea    r15,[rsp+0x28]
    0x20c75ee: mov    r8d,0xffffffff
    0x20c75f4: mov    rdi,r15
    0x20c75f7: mov    rsi,r14
    0x20c75fa: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x20c75ff: lea    r14,[rsp+0x10]
    0x20c7604: mov    rdi,r14
    0x20c7607: mov    rsi,r15
    0x20c760a: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20c760f: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20c7617: lea    r15,[rsp+0x8]
    0x20c761c: mov    rdi,r15
    0x20c761f: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20c7624: mov    ecx,DWORD PTR [rbx+0xb4]
    0x20c762a: mov    r8d,DWORD PTR [rbx+0xb8]
    0x20c7631: lea    r12,[rsp+0x18]
    0x20c7636: mov    rdi,r12
    0x20c7639: mov    rsi,r14
    0x20c763c: mov    rdx,r15
    0x20c763f: call   1ea41f0 <GameCore::AI::ValueManager::DiscountTimedIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int, int)@plt>
    0x20c7644: mov    rdi,r12
    0x20c7647: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c764c: add    DWORD PTR [rbx+0xc0],eax
    0x20c7652: jmp    20c7656
    0x20c7654: xor    ebp,ebp
    0x20c7656: mov    eax,ebp
    0x20c7658: add    rsp,0x30
    0x20c765c: pop    rbx
    0x20c765d: pop    r12
    0x20c765f: pop    r14
    0x20c7661: pop    r15
    0x20c7663: pop    rbp
    0x20c7664: ret
    */
    throw "TODO: reconstruct 0x20c75a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustDiplomaticFavorEffect::PlayerFavorData
// XP2 pending 0x20de8f0
GameCore::AI::AdjustDiplomaticFavorEffect::PlayerFavorData::PlayerFavorData() {
    /* XP2 assembly
    0x20de8f0: push   rbx
    0x20de8f1: mov    rbx,rdi
    0x20de8f4: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20de8f9: mov    rax,QWORD PTR [rip+0x1a2be48]        # 3b0a748 <vtable for GameCore::AI::AdjustDiplomaticFavorEffect::PlayerFavorData+0xf8700>
    0x20de900: add    rax,0x10
    0x20de904: mov    QWORD PTR [rbx],rax
    0x20de907: pop    rbx
    0x20de908: ret
    */
    throw "TODO: reconstruct 0x20de8f0";
}
// XP2 pending 0x20e1590
GameCore::AI::AdjustDiplomaticFavorEffect::PlayerFavorData::~PlayerFavorData() {
    /* XP2 assembly
    0x20e1590: push   rbx
    0x20e1591: mov    rbx,rdi
    0x20e1594: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e1599: mov    rdi,rbx
    0x20e159c: pop    rbx
    0x20e159d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e1590";
}
#endif // XP2 scaffold
