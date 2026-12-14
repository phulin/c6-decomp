
#if 0 // XP2 scaffold
// GameCore::AI::AdjustGrievanceGenerationEffect
// XP2 pending 0x20c8330
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustGrievanceGenerationEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20c8330: push   rbp
    0x20c8331: push   rbx
    0x20c8332: sub    rsp,0x58
    0x20c8336: xorps  xmm0,xmm0
    0x20c8339: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20c833e: lea    rdi,[rsp+0x38]
    0x20c8343: lea    rdx,[rsp+0x10]
    0x20c8348: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20c834d: lea    rdi,[rsp+0x10]
    0x20c8352: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c8357: lea    rsi,[rip+0xdd0858]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20c835e: lea    rdi,[rsp+0x28]
    0x20c8363: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20c8368: lea    rdi,[rsp+0x8]
    0x20c836d: xor    esi,esi
    0x20c836f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c8374: mov    rdx,QWORD PTR [rsp+0x28]
    0x20c8379: mov    rcx,QWORD PTR [rsp+0x30]
    0x20c837e: lea    rdi,[rsp+0x10]
    0x20c8383: lea    rsi,[rsp+0x38]
    0x20c8388: lea    r8,[rsp+0x8]
    0x20c838d: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20c8392: lea    rdi,[rsp+0x10]
    0x20c8397: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c839c: mov    ebp,eax
    0x20c839e: test   ebp,ebp
    0x20c83a0: je     20c83d8
    0x20c83a2: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20c83a7: lea    rdx,[rip+0xd42a3a]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20c83ae: mov    edi,0x10
    0x20c83b3: mov    ecx,0xd9f
    0x20c83b8: mov    r8d,0x33
    0x20c83be: xor    r9d,r9d
    0x20c83c1: mov    esi,eax
    0x20c83c3: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20c83c8: mov    rbx,rax
    0x20c83cb: mov    rdi,rbx
    0x20c83ce: call   1e42fa0 <GameCore::AI::AdjustGrievanceGenerationEffect::GrievanceData::GrievanceData()@plt>
    0x20c83d3: mov    DWORD PTR [rbx+0x8],ebp
    0x20c83d6: jmp    20c83da
    0x20c83d8: xor    ebx,ebx
    0x20c83da: lea    rdi,[rsp+0x38]
    0x20c83df: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c83e4: mov    rax,rbx
    0x20c83e7: add    rsp,0x58
    0x20c83eb: pop    rbx
    0x20c83ec: pop    rbp
    0x20c83ed: ret
    0x20c83ee: jmp    20c8407
    0x20c83f0: mov    rbx,rax
    0x20c83f3: lea    rdi,[rsp+0x10]
    0x20c83f8: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c83fd: mov    rdi,rbx
    0x20c8400: call   1f76d40 <_Unwind_Resume@plt>
    0x20c8405: jmp    20c8407
    0x20c8407: mov    rbx,rax
    0x20c840a: lea    rdi,[rsp+0x38]
    0x20c840f: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c8414: mov    rdi,rbx
    0x20c8417: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20c8330";
}
// XP2 pending 0x20c8420
bool GameCore::AI::AdjustGrievanceGenerationEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20c8420: push   rbp
    0x20c8421: push   r15
    0x20c8423: push   r14
    0x20c8425: push   r13
    0x20c8427: push   r12
    0x20c8429: push   rbx
    0x20c842a: sub    rsp,0x58
    0x20c842e: mov    r12,rdx
    0x20c8431: mov    rbx,rsi
    0x20c8434: test   r12,r12
    0x20c8437: je     20c85cd
    0x20c843d: mov    rdi,QWORD PTR [rbx+0x80]
    0x20c8444: mov    bpl,0x1
    0x20c8447: test   rdi,rdi
    0x20c844a: je     20c85cf
    0x20c8450: cmp    DWORD PTR [rbx+0x40],0xffffffff
    0x20c8454: je     20c85cf
    0x20c845a: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20c845f: cmp    eax,DWORD PTR [rbx+0x40]
    0x20c8462: jne    20c85e0
    0x20c8468: mov    QWORD PTR [rsp+0x20],rbx
    0x20c846d: mov    rdi,QWORD PTR [rbx+0x80]
    0x20c8474: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x20c8479: mov    r13,rax
    0x20c847c: lea    rdi,[rsp+0x8]
    0x20c8481: xor    esi,esi
    0x20c8483: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c8488: cmp    DWORD PTR [r12+0x8],0x0
    0x20c848e: jle    20c84f9
    0x20c8490: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x20c8495: mov    rdi,rax
    0x20c8498: call   1f67580 <GameCore::Player::Manager::GetAliveMajorIDs() const@plt>
    0x20c849d: mov    rbx,rax
    0x20c84a0: mov    rdi,rbx
    0x20c84a3: call   1e93750 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x20c84a8: mov    rbp,rax
    0x20c84ab: mov    rdi,rbx
    0x20c84ae: call   1e53530 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x20c84b3: mov    rbx,rax
    0x20c84b6: cmp    rbp,rbx
    0x20c84b9: je     20c84f9
    0x20c84bb: lea    r14,[rsp+0x18]
    0x20c84c0: lea    r15,[rsp+0x8]
    0x20c84c5: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20c84d0: mov    esi,DWORD PTR [rbp+0x0]
    0x20c84d3: mov    rdi,r13
    0x20c84d6: call   1f5a4f0 <GameCore::Player::Diplomacy::GetGrievancesFromPlayer(GameCore::PlayerTypes) const@plt>
    0x20c84db: mov    rdi,r14
    0x20c84de: mov    esi,eax
    0x20c84e0: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c84e5: mov    rdi,r15
    0x20c84e8: mov    rsi,r14
    0x20c84eb: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x20c84f0: add    rbp,0x4
    0x20c84f4: cmp    rbx,rbp
    0x20c84f7: jne    20c84d0
    0x20c84f9: lea    rbx,[rsp+0x18]
    0x20c84fe: xor    esi,esi
    0x20c8500: mov    rdi,rbx
    0x20c8503: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c8508: lea    rdi,[rsp+0x8]
    0x20c850d: mov    rsi,rbx
    0x20c8510: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x20c8515: test   al,al
    0x20c8517: je     20c85c8
    0x20c851d: mov    esi,DWORD PTR [r12+0x8]
    0x20c8522: lea    rbx,[rsp+0x10]
    0x20c8527: mov    rdi,rbx
    0x20c852a: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c852f: lea    r14,[rsp+0x50]
    0x20c8534: lea    rsi,[rsp+0x8]
    0x20c8539: xor    ecx,ecx
    0x20c853b: mov    rdi,r14
    0x20c853e: mov    rdx,rbx
    0x20c8541: call   1e7c870 <FixedPointT<8u>::ScaleByPercentage(FixedPointT<8u> const&, bool*) const@plt>
    0x20c8546: mov    rax,QWORD PTR [rip+0x1a446eb]        # 3b0cc38 <GameCore::PSEUDOYIELD_DIPLOMATIC_GRIEVANCE-0xf3a8c>
    0x20c854d: mov    edx,DWORD PTR [rax]
    0x20c854f: mov    rbp,QWORD PTR [rsp+0x20]
    0x20c8554: mov    rcx,QWORD PTR [rbp+0x80]
    0x20c855b: lea    r15,[rsp+0x18]
    0x20c8560: mov    r8d,0xffffffff
    0x20c8566: mov    rdi,r15
    0x20c8569: mov    rsi,r14
    0x20c856c: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x20c8571: lea    r14,[rsp+0x48]
    0x20c8576: mov    rdi,r14
    0x20c8579: mov    rsi,r15
    0x20c857c: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20c8581: movss  xmm0,DWORD PTR [rbp+0xbc]
    0x20c8589: lea    r12,[rsp+0x40]
    0x20c858e: mov    rdi,r12
    0x20c8591: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20c8596: mov    ecx,DWORD PTR [rbp+0xb4]
    0x20c859c: lea    rbx,[rsp+0x10]
    0x20c85a1: mov    rdi,rbx
    0x20c85a4: mov    rsi,r14
    0x20c85a7: mov    rdx,r12
    0x20c85aa: call   1e6abf0 <GameCore::AI::ValueManager::DiscountFixedAmount(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x20c85af: mov    rdi,r15
    0x20c85b2: mov    rsi,rbx
    0x20c85b5: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x20c85ba: mov    rdi,r15
    0x20c85bd: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c85c2: add    DWORD PTR [rbp+0xc0],eax
    0x20c85c8: mov    bpl,0x1
    0x20c85cb: jmp    20c85cf
    0x20c85cd: xor    ebp,ebp
    0x20c85cf: mov    eax,ebp
    0x20c85d1: add    rsp,0x58
    0x20c85d5: pop    rbx
    0x20c85d6: pop    r12
    0x20c85d8: pop    r13
    0x20c85da: pop    r14
    0x20c85dc: pop    r15
    0x20c85de: pop    rbp
    0x20c85df: ret
    0x20c85e0: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x20c85e5: mov    esi,DWORD PTR [rbx+0x40]
    0x20c85e8: mov    rdi,rax
    0x20c85eb: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x20c85f0: mov    rdi,rax
    0x20c85f3: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x20c85f8: mov    r14,rax
    0x20c85fb: cmp    DWORD PTR [r12+0x8],0x0
    0x20c8601: jns    20c85cf
    0x20c8603: mov    rdi,QWORD PTR [rbx+0x80]
    0x20c860a: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20c860f: mov    rdi,r14
    0x20c8612: mov    esi,eax
    0x20c8614: call   1f5a4f0 <GameCore::Player::Diplomacy::GetGrievancesFromPlayer(GameCore::PlayerTypes) const@plt>
    0x20c8619: lea    r15,[rsp+0x8]
    0x20c861e: mov    rdi,r15
    0x20c8621: mov    esi,eax
    0x20c8623: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c8628: mov    esi,DWORD PTR [r12+0x8]
    0x20c862d: lea    r12,[rsp+0x10]
    0x20c8632: mov    rdi,r12
    0x20c8635: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c863a: lea    r14,[rsp+0x38]
    0x20c863f: xor    ecx,ecx
    0x20c8641: mov    rdi,r14
    0x20c8644: mov    rsi,r15
    0x20c8647: mov    rdx,r12
    0x20c864a: call   1e7c870 <FixedPointT<8u>::ScaleByPercentage(FixedPointT<8u> const&, bool*) const@plt>
    0x20c864f: mov    rax,QWORD PTR [rip+0x1a445e2]        # 3b0cc38 <GameCore::PSEUDOYIELD_DIPLOMATIC_GRIEVANCE-0xf3a8c>
    0x20c8656: mov    edx,DWORD PTR [rax]
    0x20c8658: mov    rcx,QWORD PTR [rbx+0x80]
    0x20c865f: lea    r15,[rsp+0x18]
    0x20c8664: mov    r8d,0xffffffff
    0x20c866a: mov    rdi,r15
    0x20c866d: mov    rsi,r14
    0x20c8670: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x20c8675: lea    r14,[rsp+0x30]
    0x20c867a: mov    rdi,r14
    0x20c867d: mov    rsi,r15
    0x20c8680: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20c8685: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20c868d: lea    r12,[rsp+0x28]
    0x20c8692: mov    rdi,r12
    0x20c8695: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20c869a: mov    ecx,DWORD PTR [rbx+0xb4]
    0x20c86a0: lea    r13,[rsp+0x10]
    0x20c86a5: mov    rdi,r13
    0x20c86a8: mov    rsi,r14
    0x20c86ab: mov    rdx,r12
    0x20c86ae: call   1e6abf0 <GameCore::AI::ValueManager::DiscountFixedAmount(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x20c86b3: mov    rdi,r15
    0x20c86b6: mov    rsi,r13
    0x20c86b9: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x20c86be: mov    rdi,r15
    0x20c86c1: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c86c6: add    DWORD PTR [rbx+0xc0],eax
    0x20c86cc: jmp    20c85cf
    */
    throw "TODO: reconstruct 0x20c8420";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustGrievanceGenerationEffect::GrievanceData
// XP2 pending 0x20dea50
GameCore::AI::AdjustGrievanceGenerationEffect::GrievanceData::GrievanceData() {
    /* XP2 assembly
    0x20dea50: push   rbx
    0x20dea51: mov    rbx,rdi
    0x20dea54: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20dea59: mov    rax,QWORD PTR [rip+0x1a3dcf0]        # 3b1c750 <vtable for GameCore::AI::AdjustGrievanceGenerationEffect::GrievanceData+0x10a588>
    0x20dea60: add    rax,0x10
    0x20dea64: mov    QWORD PTR [rbx],rax
    0x20dea67: pop    rbx
    0x20dea68: ret
    */
    throw "TODO: reconstruct 0x20dea50";
}
// XP2 pending 0x20e1650
GameCore::AI::AdjustGrievanceGenerationEffect::GrievanceData::~GrievanceData() {
    /* XP2 assembly
    0x20e1650: push   rbx
    0x20e1651: mov    rbx,rdi
    0x20e1654: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e1659: mov    rdi,rbx
    0x20e165c: pop    rbx
    0x20e165d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e1650";
}
#endif // XP2 scaffold
