
#if 0 // XP2 scaffold
// GameCore::AI::AdjustCitySpyYieldEffect
// XP2 pending 0x20d9470
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustCitySpyYieldEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20d9470: push   rbp
    0x20d9471: push   r15
    0x20d9473: push   r14
    0x20d9475: push   rbx
    0x20d9476: sub    rsp,0x68
    0x20d947a: xorps  xmm0,xmm0
    0x20d947d: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20d9482: lea    rdi,[rsp+0x48]
    0x20d9487: lea    rdx,[rsp+0x10]
    0x20d948c: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20d9491: lea    rdi,[rsp+0x10]
    0x20d9496: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d949b: lea    rsi,[rip+0xe84c1b]        # 2f5e0bd <GameCore::INVALID_ID+0xd9>
    0x20d94a2: lea    rdi,[rsp+0x38]
    0x20d94a7: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20d94ac: lea    rdi,[rsp+0x8]
    0x20d94b1: xor    esi,esi
    0x20d94b3: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20d94b8: mov    rdx,QWORD PTR [rsp+0x38]
    0x20d94bd: mov    rcx,QWORD PTR [rsp+0x40]
    0x20d94c2: lea    rdi,[rsp+0x10]
    0x20d94c7: lea    rsi,[rsp+0x48]
    0x20d94cc: lea    r8,[rsp+0x8]
    0x20d94d1: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20d94d6: lea    rdi,[rsp+0x10]
    0x20d94db: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20d94e0: mov    ebp,eax
    0x20d94e2: test   ebp,ebp
    0x20d94e4: je     20d9572
    0x20d94ea: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20d94ef: mov    r15d,eax
    0x20d94f2: lea    rdx,[rip+0xd318ef]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20d94f9: mov    edi,0x10
    0x20d94fe: mov    ecx,0x1f8a
    0x20d9503: mov    r8d,0x33
    0x20d9509: xor    r9d,r9d
    0x20d950c: mov    esi,r15d
    0x20d950f: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20d9514: mov    rbx,rax
    0x20d9517: mov    rdi,rbx
    0x20d951a: call   1eb9870 <GameCore::AI::AdjustCitySpyYieldEffect::SpyYieldData::SpyYieldData()@plt>
    0x20d951f: xorps  xmm0,xmm0
    0x20d9522: cvtsi2ss xmm0,ebp
    0x20d9526: mulss  xmm0,DWORD PTR [rip+0xd24656]        # 2dfdb84 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x54>
    0x20d952e: mov    rdi,rbx
    0x20d9531: add    rdi,0x8
    0x20d9535: call   1f49130 <FixedPointT<8u>::operator=(float)@plt>
    0x20d953a: lea    rsi,[rip+0xdbdbd3]        # 2e97114 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x19e4>
    0x20d9541: lea    rdi,[rsp+0x28]
    0x20d9546: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20d954b: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x20d9550: mov    rsi,QWORD PTR [rsp+0x28]
    0x20d9555: mov    rdx,QWORD PTR [rsp+0x30]
    0x20d955a: lea    rdi,[rsp+0x48]
    0x20d955f: mov    r8d,0xffffffff
    0x20d9565: mov    rcx,rax
    0x20d9568: call   1f04d70 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&, unsigned int) const@plt>
    0x20d956d: mov    DWORD PTR [rbx+0xc],eax
    0x20d9570: jmp    20d9574
    0x20d9572: xor    ebx,ebx
    0x20d9574: lea    rdi,[rsp+0x48]
    0x20d9579: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d957e: mov    rax,rbx
    0x20d9581: add    rsp,0x68
    0x20d9585: pop    rbx
    0x20d9586: pop    r14
    0x20d9588: pop    r15
    0x20d958a: pop    rbp
    0x20d958b: ret
    0x20d958c: mov    r14,rax
    0x20d958f: lea    rdx,[rip+0xd31852]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20d9596: mov    ecx,0x1f8a
    0x20d959b: mov    r8d,0x33
    0x20d95a1: xor    r9d,r9d
    0x20d95a4: mov    rdi,rbx
    0x20d95a7: mov    esi,r15d
    0x20d95aa: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x20d95af: jmp    20d95cd
    0x20d95b1: jmp    20d95ca
    0x20d95b3: mov    r14,rax
    0x20d95b6: lea    rdi,[rsp+0x10]
    0x20d95bb: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d95c0: mov    rdi,r14
    0x20d95c3: call   1f76d40 <_Unwind_Resume@plt>
    0x20d95c8: jmp    20d95ca
    0x20d95ca: mov    r14,rax
    0x20d95cd: lea    rdi,[rsp+0x48]
    0x20d95d2: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d95d7: mov    rdi,r14
    0x20d95da: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20d9470";
}
// XP2 pending 0x20d95e0
bool GameCore::AI::AdjustCitySpyYieldEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20d95e0: push   rbp
    0x20d95e1: push   r15
    0x20d95e3: push   r14
    0x20d95e5: push   r13
    0x20d95e7: push   r12
    0x20d95e9: push   rbx
    0x20d95ea: sub    rsp,0x18
    0x20d95ee: mov    rbp,rdx
    0x20d95f1: mov    rbx,rsi
    0x20d95f4: test   rbp,rbp
    0x20d95f7: je     20d9657
    0x20d95f9: mov    r14b,0x1
    0x20d95fc: cmp    QWORD PTR [rbx+0x80],0x0
    0x20d9604: je     20d965a
    0x20d9606: lea    r15,[rbp+0x8]
    0x20d960a: mov    r12,rsp
    0x20d960d: mov    esi,0x64
    0x20d9612: mov    rdi,r12
    0x20d9615: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20d961a: lea    r13,[rsp+0x8]
    0x20d961f: mov    rdi,r13
    0x20d9622: mov    rsi,r15
    0x20d9625: mov    rdx,r12
    0x20d9628: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20d962d: mov    edx,DWORD PTR [rbp+0xc]
    0x20d9630: mov    rcx,QWORD PTR [rbx+0x80]
    0x20d9637: lea    rbp,[rsp+0x10]
    0x20d963c: mov    rdi,rbp
    0x20d963f: mov    rsi,r13
    0x20d9642: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x20d9647: mov    rdi,rbp
    0x20d964a: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20d964f: add    DWORD PTR [rbx+0xc0],eax
    0x20d9655: jmp    20d965a
    0x20d9657: xor    r14d,r14d
    0x20d965a: mov    eax,r14d
    0x20d965d: add    rsp,0x18
    0x20d9661: pop    rbx
    0x20d9662: pop    r12
    0x20d9664: pop    r13
    0x20d9666: pop    r14
    0x20d9668: pop    r15
    0x20d966a: pop    rbp
    0x20d966b: ret
    */
    throw "TODO: reconstruct 0x20d95e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustCitySpyYieldEffect::SpyYieldData
// XP2 pending 0x20e0750
GameCore::AI::AdjustCitySpyYieldEffect::SpyYieldData::SpyYieldData() {
    /* XP2 assembly
    0x20e0750: push   rbx
    0x20e0751: mov    rbx,rdi
    0x20e0754: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20e0759: mov    rax,QWORD PTR [rip+0x1a3d788]        # 3b1dee8 <vtable for GameCore::AI::AdjustCitySpyYieldEffect::SpyYieldData+0x10a3e0>
    0x20e0760: add    rax,0x10
    0x20e0764: mov    QWORD PTR [rbx],rax
    0x20e0767: add    rbx,0x8
    0x20e076b: mov    rdi,rbx
    0x20e076e: pop    rbx
    0x20e076f: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    throw "TODO: reconstruct 0x20e0750";
}
// XP2 pending 0x20e2910
GameCore::AI::AdjustCitySpyYieldEffect::SpyYieldData::~SpyYieldData() {
    /* XP2 assembly
    0x20e2910: push   rbx
    0x20e2911: mov    rbx,rdi
    0x20e2914: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e2919: mov    rdi,rbx
    0x20e291c: pop    rbx
    0x20e291d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e2910";
}
#endif // XP2 scaffold
