
#if 0 // XP2 scaffold
// GameCore::AI::AdjustMoveAndAttackEffect
// XP2 pending 0x20cf0e0
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustMoveAndAttackEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20cf0e0: push   rbx
    0x20cf0e1: sub    rsp,0x40
    0x20cf0e5: xorps  xmm0,xmm0
    0x20cf0e8: movaps XMMWORD PTR [rsp],xmm0
    0x20cf0ec: lea    rdi,[rsp+0x20]
    0x20cf0f1: mov    rdx,rsp
    0x20cf0f4: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20cf0f9: mov    rdi,rsp
    0x20cf0fc: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20cf101: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20cf106: lea    rdx,[rip+0xd3bcdb]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20cf10d: mov    edi,0x10
    0x20cf112: mov    ecx,0x145e
    0x20cf117: mov    r8d,0x33
    0x20cf11d: xor    r9d,r9d
    0x20cf120: mov    esi,eax
    0x20cf122: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20cf127: mov    rbx,rax
    0x20cf12a: mov    rdi,rbx
    0x20cf12d: call   1f76270 <GameCore::AI::AdjustMoveAndAttackEffect::AttackData::AttackData()@plt>
    0x20cf132: lea    rsi,[rip+0xe65a1d]        # 2f34b56 <GameCore::INVALID_ID+0x3e>
    0x20cf139: lea    rdi,[rsp+0x10]
    0x20cf13e: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20cf143: mov    rsi,QWORD PTR [rsp+0x10]
    0x20cf148: mov    rdx,QWORD PTR [rsp+0x18]
    0x20cf14d: lea    rdi,[rsp+0x20]
    0x20cf152: mov    ecx,0x1
    0x20cf157: call   1f73f40 <GameEffects::ArgumentProcessor::GetBooleanValue(eastl::basic_string_view<char>, bool) const@plt>
    0x20cf15c: mov    BYTE PTR [rbx+0x8],al
    0x20cf15f: lea    rdi,[rsp+0x20]
    0x20cf164: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20cf169: mov    rax,rbx
    0x20cf16c: add    rsp,0x40
    0x20cf170: pop    rbx
    0x20cf171: ret
    0x20cf172: mov    rbx,rax
    0x20cf175: mov    rdi,rsp
    0x20cf178: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20cf17d: mov    rdi,rbx
    0x20cf180: call   1f76d40 <_Unwind_Resume@plt>
    0x20cf185: mov    rbx,rax
    0x20cf188: lea    rdi,[rsp+0x20]
    0x20cf18d: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20cf192: mov    rdi,rbx
    0x20cf195: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20cf0e0";
}
// XP2 pending 0x20cf1a0
bool GameCore::AI::AdjustMoveAndAttackEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20cf1a0: push   rbp
    0x20cf1a1: push   r15
    0x20cf1a3: push   r14
    0x20cf1a5: push   r12
    0x20cf1a7: push   rbx
    0x20cf1a8: sub    rsp,0x30
    0x20cf1ac: mov    rbp,rdx
    0x20cf1af: mov    rbx,rsi
    0x20cf1b2: test   rbp,rbp
    0x20cf1b5: je     20cf2a0
    0x20cf1bb: mov    rdi,QWORD PTR [rbx+0x90]
    0x20cf1c2: mov    r14b,0x1
    0x20cf1c5: test   rdi,rdi
    0x20cf1c8: je     20cf2a3
    0x20cf1ce: cmp    QWORD PTR [rbx+0x80],0x0
    0x20cf1d6: je     20cf2a3
    0x20cf1dc: call   1e538e0 <GameCore::Unit::Instance::GetCanAttackAfterMoving() const@plt>
    0x20cf1e1: test   al,al
    0x20cf1e3: jne    20cf2a3
    0x20cf1e9: cmp    BYTE PTR [rbp+0x8],0x0
    0x20cf1ed: je     20cf2a3
    0x20cf1f3: mov    rdi,QWORD PTR [rbx+0x80]
    0x20cf1fa: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x20cf1ff: mov    rbp,rax
    0x20cf202: mov    rdi,QWORD PTR [rbx+0x90]
    0x20cf209: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x20cf20e: mov    rdi,rbp
    0x20cf211: mov    esi,eax
    0x20cf213: call   1e30680 <GameCore::Player::Units::GetCost(GameCore::UnitTypes) const@plt>
    0x20cf218: cvtsi2ss xmm0,eax
    0x20cf21c: movss  DWORD PTR [rsp+0xc],xmm0
    0x20cf222: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x20cf227: mov    rdi,rax
    0x20cf22a: call   1e63a20 <GameCore::Game::GlobalParameters::AI_ZONE_OF_CONTROL_DISCOUNT() const@plt>
    0x20cf22f: mulss  xmm0,DWORD PTR [rsp+0xc]
    0x20cf235: lea    rbp,[rsp+0x18]
    0x20cf23a: mov    rdi,rbp
    0x20cf23d: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20cf242: mov    rax,QWORD PTR [rip+0x1a3d60f]        # 3b0c858 <GameCore::YIELD_PRODUCTION-0xfb0a8>
    0x20cf249: mov    edx,DWORD PTR [rax]
    0x20cf24b: mov    rcx,QWORD PTR [rbx+0x80]
    0x20cf252: lea    r15,[rsp+0x20]
    0x20cf257: mov    rdi,r15
    0x20cf25a: mov    rsi,rbp
    0x20cf25d: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x20cf262: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20cf26a: lea    r12,[rsp+0x10]
    0x20cf26f: mov    rdi,r12
    0x20cf272: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20cf277: mov    ecx,DWORD PTR [rbx+0xb4]
    0x20cf27d: lea    rbp,[rsp+0x28]
    0x20cf282: mov    rdi,rbp
    0x20cf285: mov    rsi,r15
    0x20cf288: mov    rdx,r12
    0x20cf28b: call   1e6abf0 <GameCore::AI::ValueManager::DiscountFixedAmount(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x20cf290: mov    rdi,rbp
    0x20cf293: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20cf298: add    DWORD PTR [rbx+0xc0],eax
    0x20cf29e: jmp    20cf2a3
    0x20cf2a0: xor    r14d,r14d
    0x20cf2a3: mov    eax,r14d
    0x20cf2a6: add    rsp,0x30
    0x20cf2aa: pop    rbx
    0x20cf2ab: pop    r12
    0x20cf2ad: pop    r14
    0x20cf2af: pop    r15
    0x20cf2b1: pop    rbp
    0x20cf2b2: ret
    */
    throw "TODO: reconstruct 0x20cf1a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustMoveAndAttackEffect::AttackData
// XP2 pending 0x20df200
GameCore::AI::AdjustMoveAndAttackEffect::AttackData::AttackData() {
    /* XP2 assembly
    0x20df200: push   rbx
    0x20df201: mov    rbx,rdi
    0x20df204: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20df209: mov    rax,QWORD PTR [rip+0x1a35358]        # 3b14568 <vtable for GameCore::AI::AdjustMoveAndAttackEffect::AttackData+0x101a60>
    0x20df210: add    rax,0x10
    0x20df214: mov    QWORD PTR [rbx],rax
    0x20df217: pop    rbx
    0x20df218: ret
    */
    throw "TODO: reconstruct 0x20df200";
}
// XP2 pending 0x20e1b00
GameCore::AI::AdjustMoveAndAttackEffect::AttackData::~AttackData() {
    /* XP2 assembly
    0x20e1b00: push   rbx
    0x20e1b01: mov    rbx,rdi
    0x20e1b04: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e1b09: mov    rdi,rbx
    0x20e1b0c: pop    rbx
    0x20e1b0d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e1b00";
}
#endif // XP2 scaffold
