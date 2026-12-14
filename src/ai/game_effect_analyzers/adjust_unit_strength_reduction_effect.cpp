
#if 0 // XP2 scaffold
// GameCore::AI::AdjustUnitStrengthReductionEffect
// XP2 pending 0x20db2a0
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustUnitStrengthReductionEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20db2a0: push   rbp
    0x20db2a1: push   rbx
    0x20db2a2: sub    rsp,0x58
    0x20db2a6: xorps  xmm0,xmm0
    0x20db2a9: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20db2ae: lea    rdi,[rsp+0x38]
    0x20db2b3: lea    rdx,[rsp+0x10]
    0x20db2b8: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20db2bd: lea    rdi,[rsp+0x10]
    0x20db2c2: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20db2c7: lea    rsi,[rip+0xdbd8e8]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20db2ce: lea    rdi,[rsp+0x28]
    0x20db2d3: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20db2d8: lea    rdi,[rsp+0x8]
    0x20db2dd: xor    esi,esi
    0x20db2df: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20db2e4: mov    rdx,QWORD PTR [rsp+0x28]
    0x20db2e9: mov    rcx,QWORD PTR [rsp+0x30]
    0x20db2ee: lea    rdi,[rsp+0x10]
    0x20db2f3: lea    rsi,[rsp+0x38]
    0x20db2f8: lea    r8,[rsp+0x8]
    0x20db2fd: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20db302: lea    rdi,[rsp+0x10]
    0x20db307: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20db30c: mov    ebp,eax
    0x20db30e: test   ebp,ebp
    0x20db310: je     20db348
    0x20db312: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20db317: lea    rdx,[rip+0xd2faca]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20db31e: mov    edi,0x10
    0x20db323: mov    ecx,0x218f
    0x20db328: mov    r8d,0x33
    0x20db32e: xor    r9d,r9d
    0x20db331: mov    esi,eax
    0x20db333: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20db338: mov    rbx,rax
    0x20db33b: mov    rdi,rbx
    0x20db33e: call   1e719a0 <GameCore::AI::AdjustUnitStrengthReductionEffect::StengthData::StengthData()@plt>
    0x20db343: mov    DWORD PTR [rbx+0x8],ebp
    0x20db346: jmp    20db34a
    0x20db348: xor    ebx,ebx
    0x20db34a: lea    rdi,[rsp+0x38]
    0x20db34f: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20db354: mov    rax,rbx
    0x20db357: add    rsp,0x58
    0x20db35b: pop    rbx
    0x20db35c: pop    rbp
    0x20db35d: ret
    0x20db35e: jmp    20db377
    0x20db360: mov    rbx,rax
    0x20db363: lea    rdi,[rsp+0x10]
    0x20db368: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20db36d: mov    rdi,rbx
    0x20db370: call   1f76d40 <_Unwind_Resume@plt>
    0x20db375: jmp    20db377
    0x20db377: mov    rbx,rax
    0x20db37a: lea    rdi,[rsp+0x38]
    0x20db37f: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20db384: mov    rdi,rbx
    0x20db387: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20db2a0";
}
// XP2 pending 0x20db390
bool GameCore::AI::AdjustUnitStrengthReductionEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20db390: push   rbp
    0x20db391: push   r15
    0x20db393: push   r14
    0x20db395: push   r12
    0x20db397: push   rbx
    0x20db398: sub    rsp,0x30
    0x20db39c: mov    rbp,rdx
    0x20db39f: mov    rbx,rsi
    0x20db3a2: test   rbp,rbp
    0x20db3a5: je     20db4cb
    0x20db3ab: mov    rdi,QWORD PTR [rbx+0x90]
    0x20db3b2: mov    r14b,0x1
    0x20db3b5: test   rdi,rdi
    0x20db3b8: je     20db4ce
    0x20db3be: xor    esi,esi
    0x20db3c0: call   1f0cb90 <GameCore::Unit::Instance::GetCombat(bool) const@plt>
    0x20db3c5: cvtsi2ss xmm0,eax
    0x20db3c9: movss  DWORD PTR [rsp+0x4],xmm0
    0x20db3cf: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x20db3d4: mov    r15,rax
    0x20db3d7: mov    rdi,QWORD PTR [rbx+0x90]
    0x20db3de: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x20db3e3: mov    rdi,r15
    0x20db3e6: mov    esi,eax
    0x20db3e8: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x20db3ed: mov    rdi,rax
    0x20db3f0: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x20db3f5: mov    rdi,rax
    0x20db3f8: call   1e57970 <GameCore::Player::Stats::GetMaxMeleeStrengthTrained() const@plt>
    0x20db3fd: xorps  xmm0,xmm0
    0x20db400: cvtsi2ss xmm0,eax
    0x20db404: movss  xmm1,DWORD PTR [rsp+0x4]
    0x20db40a: divss  xmm1,xmm0
    0x20db40e: mulss  xmm1,DWORD PTR [rip+0xd20f3e]        # 2dfc354 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xa4>
    0x20db416: mov    eax,DWORD PTR [rbp+0x8]
    0x20db419: xorps  xmm0,xmm0
    0x20db41c: cvtsi2ss xmm0,eax
    0x20db420: mulss  xmm0,xmm1
    0x20db424: mulss  xmm0,DWORD PTR [rip+0xd22758]        # 2dfdb84 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x54>
    0x20db42c: lea    r15,[rsp+0x20]
    0x20db431: mov    rdi,r15
    0x20db434: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20db439: mov    rax,QWORD PTR [rip+0x1a2d688]        # 3b08ac8 <GameCore::PSEUDOYIELD_UNIT_COMBAT-0xf7c48>
    0x20db440: mov    r12d,DWORD PTR [rax]
    0x20db443: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x20db448: mov    rbp,rax
    0x20db44b: mov    rdi,QWORD PTR [rbx+0x90]
    0x20db452: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x20db457: mov    rdi,rbp
    0x20db45a: mov    esi,eax
    0x20db45c: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x20db461: lea    rbp,[rsp+0x28]
    0x20db466: mov    r8d,0xffffffff
    0x20db46c: mov    rdi,rbp
    0x20db46f: mov    rsi,r15
    0x20db472: mov    edx,r12d
    0x20db475: mov    rcx,rax
    0x20db478: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x20db47d: lea    r15,[rsp+0x10]
    0x20db482: mov    rdi,r15
    0x20db485: mov    rsi,rbp
    0x20db488: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20db48d: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20db495: lea    r12,[rsp+0x8]
    0x20db49a: mov    rdi,r12
    0x20db49d: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20db4a2: mov    ecx,DWORD PTR [rbx+0xb4]
    0x20db4a8: lea    rbp,[rsp+0x18]
    0x20db4ad: mov    rdi,rbp
    0x20db4b0: mov    rsi,r15
    0x20db4b3: mov    rdx,r12
    0x20db4b6: call   1e6abf0 <GameCore::AI::ValueManager::DiscountFixedAmount(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x20db4bb: mov    rdi,rbp
    0x20db4be: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20db4c3: add    DWORD PTR [rbx+0xc0],eax
    0x20db4c9: jmp    20db4ce
    0x20db4cb: xor    r14d,r14d
    0x20db4ce: mov    eax,r14d
    0x20db4d1: add    rsp,0x30
    0x20db4d5: pop    rbx
    0x20db4d6: pop    r12
    0x20db4d8: pop    r14
    0x20db4da: pop    r15
    0x20db4dc: pop    rbp
    0x20db4dd: ret
    */
    throw "TODO: reconstruct 0x20db390";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustUnitStrengthReductionEffect::StengthData
// XP2 pending 0x20e0ac0
GameCore::AI::AdjustUnitStrengthReductionEffect::StengthData::StengthData() {
    /* XP2 assembly
    0x20e0ac0: push   rbx
    0x20e0ac1: mov    rbx,rdi
    0x20e0ac4: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20e0ac9: mov    rax,QWORD PTR [rip+0x1a3e978]        # 3b1f448 <vtable for GameCore::AI::AdjustUnitStrengthReductionEffect::StengthData+0x10b640>
    0x20e0ad0: add    rax,0x10
    0x20e0ad4: mov    QWORD PTR [rbx],rax
    0x20e0ad7: pop    rbx
    0x20e0ad8: ret
    */
    throw "TODO: reconstruct 0x20e0ac0";
}
// XP2 pending 0x20e2a90
GameCore::AI::AdjustUnitStrengthReductionEffect::StengthData::~StengthData() {
    /* XP2 assembly
    0x20e2a90: push   rbx
    0x20e2a91: mov    rbx,rdi
    0x20e2a94: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e2a99: mov    rdi,rbx
    0x20e2a9c: pop    rbx
    0x20e2a9d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e2a90";
}
#endif // XP2 scaffold
