
#if 0 // XP2 scaffold
// GameCore::AI::AdjustAllianceScienceEffect
// XP2 pending 0x20dc1c0
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustAllianceScienceEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20dc1c0: push   rbp
    0x20dc1c1: push   rbx
    0x20dc1c2: sub    rsp,0x58
    0x20dc1c6: xorps  xmm0,xmm0
    0x20dc1c9: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20dc1ce: lea    rdi,[rsp+0x38]
    0x20dc1d3: lea    rdx,[rsp+0x10]
    0x20dc1d8: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20dc1dd: lea    rdi,[rsp+0x10]
    0x20dc1e2: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20dc1e7: lea    rsi,[rip+0xdbc9c8]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20dc1ee: lea    rdi,[rsp+0x28]
    0x20dc1f3: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20dc1f8: lea    rdi,[rsp+0x8]
    0x20dc1fd: xor    esi,esi
    0x20dc1ff: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20dc204: mov    rdx,QWORD PTR [rsp+0x28]
    0x20dc209: mov    rcx,QWORD PTR [rsp+0x30]
    0x20dc20e: lea    rdi,[rsp+0x10]
    0x20dc213: lea    rsi,[rsp+0x38]
    0x20dc218: lea    r8,[rsp+0x8]
    0x20dc21d: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20dc222: lea    rdi,[rsp+0x10]
    0x20dc227: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20dc22c: mov    ebp,eax
    0x20dc22e: test   ebp,ebp
    0x20dc230: je     20dc268
    0x20dc232: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20dc237: lea    rdx,[rip+0xd2ebaa]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20dc23e: mov    edi,0x10
    0x20dc243: mov    ecx,0x2292
    0x20dc248: mov    r8d,0x33
    0x20dc24e: xor    r9d,r9d
    0x20dc251: mov    esi,eax
    0x20dc253: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20dc258: mov    rbx,rax
    0x20dc25b: mov    rdi,rbx
    0x20dc25e: call   1e8b290 <GameCore::AI::AdjustAllianceScienceEffect::AllianceScienceData::AllianceScienceData()@plt>
    0x20dc263: mov    DWORD PTR [rbx+0x8],ebp
    0x20dc266: jmp    20dc26a
    0x20dc268: xor    ebx,ebx
    0x20dc26a: lea    rdi,[rsp+0x38]
    0x20dc26f: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20dc274: mov    rax,rbx
    0x20dc277: add    rsp,0x58
    0x20dc27b: pop    rbx
    0x20dc27c: pop    rbp
    0x20dc27d: ret
    0x20dc27e: jmp    20dc297
    0x20dc280: mov    rbx,rax
    0x20dc283: lea    rdi,[rsp+0x10]
    0x20dc288: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20dc28d: mov    rdi,rbx
    0x20dc290: call   1f76d40 <_Unwind_Resume@plt>
    0x20dc295: jmp    20dc297
    0x20dc297: mov    rbx,rax
    0x20dc29a: lea    rdi,[rsp+0x38]
    0x20dc29f: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20dc2a4: mov    rdi,rbx
    0x20dc2a7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20dc1c0";
}
// XP2 pending 0x20dc2b0
bool GameCore::AI::AdjustAllianceScienceEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20dc2b0: push   rbp
    0x20dc2b1: push   r15
    0x20dc2b3: push   r14
    0x20dc2b5: push   r12
    0x20dc2b7: push   rbx
    0x20dc2b8: sub    rsp,0x30
    0x20dc2bc: mov    rbx,rsi
    0x20dc2bf: test   rdx,rdx
    0x20dc2c2: je     20dc38c
    0x20dc2c8: mov    bpl,0x1
    0x20dc2cb: cmp    QWORD PTR [rbx+0x80],0x0
    0x20dc2d3: je     20dc38e
    0x20dc2d9: cmp    DWORD PTR [rbx+0x40],0xffffffff
    0x20dc2dd: je     20dc38e
    0x20dc2e3: mov    esi,DWORD PTR [rdx+0x8]
    0x20dc2e6: lea    r14,[rsp+0x20]
    0x20dc2eb: mov    rdi,r14
    0x20dc2ee: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20dc2f3: mov    rax,QWORD PTR [rip+0x1a3774e]        # 3b13a48 <GameCore::YIELD_SCIENCE-0xf3ebc>
    0x20dc2fa: mov    edx,DWORD PTR [rax]
    0x20dc2fc: mov    rcx,QWORD PTR [rbx+0x80]
    0x20dc303: lea    r15,[rsp+0x18]
    0x20dc308: mov    rdi,r15
    0x20dc30b: mov    rsi,r14
    0x20dc30e: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x20dc313: mov    r14,rsp
    0x20dc316: movss  xmm0,DWORD PTR [rip+0xd20036]        # 2dfc354 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xa4>
    0x20dc31e: mov    rdi,r14
    0x20dc321: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20dc326: lea    r12,[rsp+0x28]
    0x20dc32b: mov    rdi,r12
    0x20dc32e: mov    rsi,r15
    0x20dc331: mov    rdx,r14
    0x20dc334: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20dc339: lea    r14,[rsp+0x10]
    0x20dc33e: mov    rdi,r14
    0x20dc341: mov    rsi,r12
    0x20dc344: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20dc349: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20dc351: lea    r15,[rsp+0x8]
    0x20dc356: mov    rdi,r15
    0x20dc359: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20dc35e: mov    ecx,DWORD PTR [rbx+0xb4]
    0x20dc364: mov    r8d,DWORD PTR [rbx+0xb8]
    0x20dc36b: mov    r12,rsp
    0x20dc36e: mov    rdi,r12
    0x20dc371: mov    rsi,r14
    0x20dc374: mov    rdx,r15
    0x20dc377: call   1ea41f0 <GameCore::AI::ValueManager::DiscountTimedIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int, int)@plt>
    0x20dc37c: mov    rdi,r12
    0x20dc37f: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20dc384: add    DWORD PTR [rbx+0xc0],eax
    0x20dc38a: jmp    20dc38e
    0x20dc38c: xor    ebp,ebp
    0x20dc38e: mov    eax,ebp
    0x20dc390: add    rsp,0x30
    0x20dc394: pop    rbx
    0x20dc395: pop    r12
    0x20dc397: pop    r14
    0x20dc399: pop    r15
    0x20dc39b: pop    rbp
    0x20dc39c: ret
    */
    throw "TODO: reconstruct 0x20dc2b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustAllianceScienceEffect::AllianceScienceData
// XP2 pending 0x20e0b80
GameCore::AI::AdjustAllianceScienceEffect::AllianceScienceData::AllianceScienceData() {
    /* XP2 assembly
    0x20e0b80: push   rbx
    0x20e0b81: mov    rbx,rdi
    0x20e0b84: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20e0b89: mov    rax,QWORD PTR [rip+0x1a41140]        # 3b21cd0 <vtable for GameCore::AI::AdjustAllianceScienceEffect::AllianceScienceData+0x10dd48>
    0x20e0b90: add    rax,0x10
    0x20e0b94: mov    QWORD PTR [rbx],rax
    0x20e0b97: pop    rbx
    0x20e0b98: ret
    */
    throw "TODO: reconstruct 0x20e0b80";
}
// XP2 pending 0x20e2b50
GameCore::AI::AdjustAllianceScienceEffect::AllianceScienceData::~AllianceScienceData() {
    /* XP2 assembly
    0x20e2b50: push   rbx
    0x20e2b51: mov    rbx,rdi
    0x20e2b54: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e2b59: mov    rdi,rbx
    0x20e2b5c: pop    rbx
    0x20e2b5d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e2b50";
}
#endif // XP2 scaffold
