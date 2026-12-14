
#if 0 // XP2 scaffold
// GameCore::AI::AdjustIgnoreZocEffect
// XP2 pending 0x20cea20
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustIgnoreZocEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20cea20: push   rbx
    0x20cea21: sub    rsp,0x40
    0x20cea25: xorps  xmm0,xmm0
    0x20cea28: movaps XMMWORD PTR [rsp],xmm0
    0x20cea2c: lea    rdi,[rsp+0x20]
    0x20cea31: mov    rdx,rsp
    0x20cea34: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20cea39: mov    rdi,rsp
    0x20cea3c: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20cea41: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20cea46: lea    rdx,[rip+0xd3c39b]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20cea4d: mov    edi,0x10
    0x20cea52: mov    ecx,0x13f8
    0x20cea57: mov    r8d,0x33
    0x20cea5d: xor    r9d,r9d
    0x20cea60: mov    esi,eax
    0x20cea62: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20cea67: mov    rbx,rax
    0x20cea6a: mov    rdi,rbx
    0x20cea6d: call   1e98840 <GameCore::AI::AdjustIgnoreZocEffect::IgnoreData::IgnoreData()@plt>
    0x20cea72: lea    rsi,[rip+0xd3c3dd]        # 2e0ae56 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0xb6>
    0x20cea79: lea    rdi,[rsp+0x10]
    0x20cea7e: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20cea83: mov    rsi,QWORD PTR [rsp+0x10]
    0x20cea88: mov    rdx,QWORD PTR [rsp+0x18]
    0x20cea8d: lea    rdi,[rsp+0x20]
    0x20cea92: mov    ecx,0x1
    0x20cea97: call   1f73f40 <GameEffects::ArgumentProcessor::GetBooleanValue(eastl::basic_string_view<char>, bool) const@plt>
    0x20cea9c: mov    BYTE PTR [rbx+0x8],al
    0x20cea9f: lea    rdi,[rsp+0x20]
    0x20ceaa4: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20ceaa9: mov    rax,rbx
    0x20ceaac: add    rsp,0x40
    0x20ceab0: pop    rbx
    0x20ceab1: ret
    0x20ceab2: mov    rbx,rax
    0x20ceab5: mov    rdi,rsp
    0x20ceab8: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20ceabd: mov    rdi,rbx
    0x20ceac0: call   1f76d40 <_Unwind_Resume@plt>
    0x20ceac5: mov    rbx,rax
    0x20ceac8: lea    rdi,[rsp+0x20]
    0x20ceacd: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20cead2: mov    rdi,rbx
    0x20cead5: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20cea20";
}
// XP2 pending 0x20ceae0
bool GameCore::AI::AdjustIgnoreZocEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20ceae0: push   rbp
    0x20ceae1: push   r15
    0x20ceae3: push   r14
    0x20ceae5: push   r12
    0x20ceae7: push   rbx
    0x20ceae8: sub    rsp,0x30
    0x20ceaec: mov    rbp,rdx
    0x20ceaef: mov    rbx,rsi
    0x20ceaf2: test   rbp,rbp
    0x20ceaf5: je     20cebe0
    0x20ceafb: mov    rdi,QWORD PTR [rbx+0x90]
    0x20ceb02: mov    r14b,0x1
    0x20ceb05: test   rdi,rdi
    0x20ceb08: je     20cebe3
    0x20ceb0e: cmp    QWORD PTR [rbx+0x80],0x0
    0x20ceb16: je     20cebe3
    0x20ceb1c: call   1eeee90 <GameCore::Unit::Instance::IgnoresZOC() const@plt>
    0x20ceb21: test   al,al
    0x20ceb23: jne    20cebe3
    0x20ceb29: cmp    BYTE PTR [rbp+0x8],0x0
    0x20ceb2d: je     20cebe3
    0x20ceb33: mov    rdi,QWORD PTR [rbx+0x80]
    0x20ceb3a: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x20ceb3f: mov    rbp,rax
    0x20ceb42: mov    rdi,QWORD PTR [rbx+0x90]
    0x20ceb49: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x20ceb4e: mov    rdi,rbp
    0x20ceb51: mov    esi,eax
    0x20ceb53: call   1e30680 <GameCore::Player::Units::GetCost(GameCore::UnitTypes) const@plt>
    0x20ceb58: cvtsi2ss xmm0,eax
    0x20ceb5c: movss  DWORD PTR [rsp+0xc],xmm0
    0x20ceb62: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x20ceb67: mov    rdi,rax
    0x20ceb6a: call   1e63a20 <GameCore::Game::GlobalParameters::AI_ZONE_OF_CONTROL_DISCOUNT() const@plt>
    0x20ceb6f: mulss  xmm0,DWORD PTR [rsp+0xc]
    0x20ceb75: lea    rbp,[rsp+0x18]
    0x20ceb7a: mov    rdi,rbp
    0x20ceb7d: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20ceb82: mov    rax,QWORD PTR [rip+0x1a3dccf]        # 3b0c858 <GameCore::YIELD_PRODUCTION-0xfb0a8>
    0x20ceb89: mov    edx,DWORD PTR [rax]
    0x20ceb8b: mov    rcx,QWORD PTR [rbx+0x80]
    0x20ceb92: lea    r15,[rsp+0x20]
    0x20ceb97: mov    rdi,r15
    0x20ceb9a: mov    rsi,rbp
    0x20ceb9d: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x20ceba2: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20cebaa: lea    r12,[rsp+0x10]
    0x20cebaf: mov    rdi,r12
    0x20cebb2: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20cebb7: mov    ecx,DWORD PTR [rbx+0xb4]
    0x20cebbd: lea    rbp,[rsp+0x28]
    0x20cebc2: mov    rdi,rbp
    0x20cebc5: mov    rsi,r15
    0x20cebc8: mov    rdx,r12
    0x20cebcb: call   1e6abf0 <GameCore::AI::ValueManager::DiscountFixedAmount(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x20cebd0: mov    rdi,rbp
    0x20cebd3: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20cebd8: add    DWORD PTR [rbx+0xc0],eax
    0x20cebde: jmp    20cebe3
    0x20cebe0: xor    r14d,r14d
    0x20cebe3: mov    eax,r14d
    0x20cebe6: add    rsp,0x30
    0x20cebea: pop    rbx
    0x20cebeb: pop    r12
    0x20cebed: pop    r14
    0x20cebef: pop    r15
    0x20cebf1: pop    rbp
    0x20cebf2: ret
    */
    throw "TODO: reconstruct 0x20ceae0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustIgnoreZocEffect::IgnoreData
// XP2 pending 0x20df170
GameCore::AI::AdjustIgnoreZocEffect::IgnoreData::IgnoreData() {
    /* XP2 assembly
    0x20df170: push   rbx
    0x20df171: mov    rbx,rdi
    0x20df174: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20df179: mov    rax,QWORD PTR [rip+0x1a27098]        # 3b06218 <vtable for GameCore::AI::AdjustIgnoreZocEffect::IgnoreData+0xf37d0>
    0x20df180: add    rax,0x10
    0x20df184: mov    QWORD PTR [rbx],rax
    0x20df187: pop    rbx
    0x20df188: ret
    */
    throw "TODO: reconstruct 0x20df170";
}
// XP2 pending 0x20e1aa0
GameCore::AI::AdjustIgnoreZocEffect::IgnoreData::~IgnoreData() {
    /* XP2 assembly
    0x20e1aa0: push   rbx
    0x20e1aa1: mov    rbx,rdi
    0x20e1aa4: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e1aa9: mov    rdi,rbx
    0x20e1aac: pop    rbx
    0x20e1aad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e1aa0";
}
#endif // XP2 scaffold
