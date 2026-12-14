
#if 0 // XP2 scaffold
// GameCore::AI::AdjustDiplomaticFavorPerTurnEffect
// XP2 pending 0x20c7670
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustDiplomaticFavorPerTurnEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20c7670: push   r14
    0x20c7672: push   rbx
    0x20c7673: sub    rsp,0x58
    0x20c7677: mov    r14,rsi
    0x20c767a: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20c767f: lea    rdx,[rip+0xd43762]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20c7686: mov    edi,0x10
    0x20c768b: mov    ecx,0xcc8
    0x20c7690: mov    r8d,0x33
    0x20c7696: xor    r9d,r9d
    0x20c7699: mov    esi,eax
    0x20c769b: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20c76a0: mov    rbx,rax
    0x20c76a3: mov    rdi,rbx
    0x20c76a6: call   1f5eb80 <GameCore::AI::AdjustDiplomaticFavorPerTurnEffect::FavorPerTurnData::FavorPerTurnData()@plt>
    0x20c76ab: xorps  xmm0,xmm0
    0x20c76ae: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20c76b3: lea    rdi,[rsp+0x38]
    0x20c76b8: lea    rdx,[rsp+0x10]
    0x20c76bd: mov    rsi,r14
    0x20c76c0: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20c76c5: lea    rdi,[rsp+0x10]
    0x20c76ca: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c76cf: lea    rsi,[rip+0xdd14e0]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20c76d6: lea    rdi,[rsp+0x28]
    0x20c76db: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20c76e0: lea    rdi,[rsp+0x8]
    0x20c76e5: xor    esi,esi
    0x20c76e7: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c76ec: mov    rdx,QWORD PTR [rsp+0x28]
    0x20c76f1: mov    rcx,QWORD PTR [rsp+0x30]
    0x20c76f6: lea    rdi,[rsp+0x10]
    0x20c76fb: lea    rsi,[rsp+0x38]
    0x20c7700: lea    r8,[rsp+0x8]
    0x20c7705: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20c770a: lea    rdi,[rsp+0x10]
    0x20c770f: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c7714: mov    DWORD PTR [rbx+0x8],eax
    0x20c7717: lea    rdi,[rsp+0x38]
    0x20c771c: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c7721: mov    rax,rbx
    0x20c7724: add    rsp,0x58
    0x20c7728: pop    rbx
    0x20c7729: pop    r14
    0x20c772b: ret
    0x20c772c: jmp    20c7743
    0x20c772e: mov    rbx,rax
    0x20c7731: lea    rdi,[rsp+0x10]
    0x20c7736: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c773b: mov    rdi,rbx
    0x20c773e: call   1f76d40 <_Unwind_Resume@plt>
    0x20c7743: mov    rbx,rax
    0x20c7746: lea    rdi,[rsp+0x38]
    0x20c774b: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c7750: mov    rdi,rbx
    0x20c7753: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20c7670";
}
// XP2 pending 0x20c7760
bool GameCore::AI::AdjustDiplomaticFavorPerTurnEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20c7760: push   rbp
    0x20c7761: push   r15
    0x20c7763: push   r14
    0x20c7765: push   r13
    0x20c7767: push   r12
    0x20c7769: push   rbx
    0x20c776a: sub    rsp,0x48
    0x20c776e: mov    rbx,rsi
    0x20c7771: test   rdx,rdx
    0x20c7774: je     20c785b
    0x20c777a: mov    r13b,0x1
    0x20c777d: cmp    QWORD PTR [rbx+0x80],0x0
    0x20c7785: je     20c785e
    0x20c778b: mov    esi,DWORD PTR [rdx+0x8]
    0x20c778e: lea    r14,[rsp+0x38]
    0x20c7793: mov    rdi,r14
    0x20c7796: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c779b: mov    rax,QWORD PTR [rip+0x1a4b98e]        # 3b13130 <GameCore::PSEUDOYIELD_DIPLOMATIC_FAVOR-0xed590>
    0x20c77a2: mov    edx,DWORD PTR [rax]
    0x20c77a4: mov    rcx,QWORD PTR [rbx+0x80]
    0x20c77ab: lea    r15,[rsp+0x40]
    0x20c77b0: mov    r8d,0xffffffff
    0x20c77b6: mov    rdi,r15
    0x20c77b9: mov    rsi,r14
    0x20c77bc: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x20c77c1: lea    r14,[rsp+0x28]
    0x20c77c6: mov    rdi,r14
    0x20c77c9: mov    rsi,r15
    0x20c77cc: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20c77d1: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20c77d9: lea    r12,[rsp+0x20]
    0x20c77de: mov    rdi,r12
    0x20c77e1: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20c77e6: mov    ecx,DWORD PTR [rbx+0xb8]
    0x20c77ec: mov    rdi,rsp
    0x20c77ef: mov    rsi,r14
    0x20c77f2: mov    rdx,r12
    0x20c77f5: call   1f41710 <GameCore::AI::ValueManager::DiscountIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x20c77fa: lea    r14,[rsp+0x10]
    0x20c77ff: mov    rdi,r14
    0x20c7802: mov    rsi,r15
    0x20c7805: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20c780a: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20c7812: lea    r15,[rsp+0x8]
    0x20c7817: mov    rdi,r15
    0x20c781a: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20c781f: mov    ecx,DWORD PTR [rbx+0xb4]
    0x20c7825: lea    r12,[rsp+0x18]
    0x20c782a: mov    rdi,r12
    0x20c782d: mov    rsi,r14
    0x20c7830: mov    rdx,r15
    0x20c7833: call   1f41710 <GameCore::AI::ValueManager::DiscountIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x20c7838: lea    rbp,[rsp+0x30]
    0x20c783d: mov    rdi,rbp
    0x20c7840: mov    rsi,rsp
    0x20c7843: mov    rdx,r12
    0x20c7846: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x20c784b: mov    rdi,rbp
    0x20c784e: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c7853: add    DWORD PTR [rbx+0xc0],eax
    0x20c7859: jmp    20c785e
    0x20c785b: xor    r13d,r13d
    0x20c785e: mov    eax,r13d
    0x20c7861: add    rsp,0x48
    0x20c7865: pop    rbx
    0x20c7866: pop    r12
    0x20c7868: pop    r13
    0x20c786a: pop    r14
    0x20c786c: pop    r15
    0x20c786e: pop    rbp
    0x20c786f: ret
    */
    throw "TODO: reconstruct 0x20c7760";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustDiplomaticFavorPerTurnEffect::FavorPerTurnData
// XP2 pending 0x20de910
GameCore::AI::AdjustDiplomaticFavorPerTurnEffect::FavorPerTurnData::FavorPerTurnData() {
    /* XP2 assembly
    0x20de910: push   rbx
    0x20de911: mov    rbx,rdi
    0x20de914: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20de919: mov    rax,QWORD PTR [rip+0x1a346b0]        # 3b12fd0 <vtable for GameCore::AI::AdjustDiplomaticFavorPerTurnEffect::FavorPerTurnData+0x100f48>
    0x20de920: add    rax,0x10
    0x20de924: mov    QWORD PTR [rbx],rax
    0x20de927: pop    rbx
    0x20de928: ret
    */
    throw "TODO: reconstruct 0x20de910";
}
// XP2 pending 0x20e15b0
GameCore::AI::AdjustDiplomaticFavorPerTurnEffect::FavorPerTurnData::~FavorPerTurnData() {
    /* XP2 assembly
    0x20e15b0: push   rbx
    0x20e15b1: mov    rbx,rdi
    0x20e15b4: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e15b9: mov    rdi,rbx
    0x20e15bc: pop    rbx
    0x20e15bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e15b0";
}
#endif // XP2 scaffold
