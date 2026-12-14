
#if 0 // XP2 scaffold
// GameCore::AI::AdjustUnitSightEffect
// XP2 pending 0x20d0250
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustUnitSightEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20d0250: push   rbp
    0x20d0251: push   rbx
    0x20d0252: sub    rsp,0x58
    0x20d0256: xorps  xmm0,xmm0
    0x20d0259: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20d025e: lea    rdi,[rsp+0x38]
    0x20d0263: lea    rdx,[rsp+0x10]
    0x20d0268: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20d026d: lea    rdi,[rsp+0x10]
    0x20d0272: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d0277: lea    rsi,[rip+0xdc8938]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20d027e: lea    rdi,[rsp+0x28]
    0x20d0283: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20d0288: lea    rdi,[rsp+0x8]
    0x20d028d: xor    esi,esi
    0x20d028f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20d0294: mov    rdx,QWORD PTR [rsp+0x28]
    0x20d0299: mov    rcx,QWORD PTR [rsp+0x30]
    0x20d029e: lea    rdi,[rsp+0x10]
    0x20d02a3: lea    rsi,[rsp+0x38]
    0x20d02a8: lea    r8,[rsp+0x8]
    0x20d02ad: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20d02b2: lea    rdi,[rsp+0x10]
    0x20d02b7: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20d02bc: mov    ebp,eax
    0x20d02be: test   ebp,ebp
    0x20d02c0: je     20d02f8
    0x20d02c2: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20d02c7: lea    rdx,[rip+0xd3ab1a]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20d02ce: mov    edi,0x10
    0x20d02d3: mov    ecx,0x1587
    0x20d02d8: mov    r8d,0x33
    0x20d02de: xor    r9d,r9d
    0x20d02e1: mov    esi,eax
    0x20d02e3: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20d02e8: mov    rbx,rax
    0x20d02eb: mov    rdi,rbx
    0x20d02ee: call   1ef50a0 <GameCore::AI::AdjustUnitSightEffect::SightData::SightData()@plt>
    0x20d02f3: mov    DWORD PTR [rbx+0x8],ebp
    0x20d02f6: jmp    20d02fa
    0x20d02f8: xor    ebx,ebx
    0x20d02fa: lea    rdi,[rsp+0x38]
    0x20d02ff: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d0304: mov    rax,rbx
    0x20d0307: add    rsp,0x58
    0x20d030b: pop    rbx
    0x20d030c: pop    rbp
    0x20d030d: ret
    0x20d030e: jmp    20d0327
    0x20d0310: mov    rbx,rax
    0x20d0313: lea    rdi,[rsp+0x10]
    0x20d0318: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d031d: mov    rdi,rbx
    0x20d0320: call   1f76d40 <_Unwind_Resume@plt>
    0x20d0325: jmp    20d0327
    0x20d0327: mov    rbx,rax
    0x20d032a: lea    rdi,[rsp+0x38]
    0x20d032f: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d0334: mov    rdi,rbx
    0x20d0337: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20d0250";
}
// XP2 pending 0x20d0340
bool GameCore::AI::AdjustUnitSightEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20d0340: push   rbp
    0x20d0341: push   r15
    0x20d0343: push   r14
    0x20d0345: push   r12
    0x20d0347: push   rbx
    0x20d0348: sub    rsp,0x30
    0x20d034c: mov    rbp,rdx
    0x20d034f: mov    rbx,rsi
    0x20d0352: test   rbp,rbp
    0x20d0355: je     20d043d
    0x20d035b: mov    r14b,0x1
    0x20d035e: cmp    QWORD PTR [rbx+0x90],0x0
    0x20d0366: je     20d0440
    0x20d036c: mov    rdi,QWORD PTR [rbx+0x80]
    0x20d0373: test   rdi,rdi
    0x20d0376: je     20d0440
    0x20d037c: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x20d0381: mov    r15,rax
    0x20d0384: mov    rdi,QWORD PTR [rbx+0x90]
    0x20d038b: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x20d0390: mov    rdi,r15
    0x20d0393: mov    esi,eax
    0x20d0395: call   1e30680 <GameCore::Player::Units::GetCost(GameCore::UnitTypes) const@plt>
    0x20d039a: cvtsi2ss xmm0,eax
    0x20d039e: cvtsi2ss xmm1,DWORD PTR [rbp+0x8]
    0x20d03a3: mulss  xmm0,DWORD PTR [rip+0xd2a8b9]        # 2dfac64 <_fini+0xc90>
    0x20d03ab: mulss  xmm1,xmm0
    0x20d03af: movss  DWORD PTR [rsp+0xc],xmm1
    0x20d03b5: mov    rdi,QWORD PTR [rbx+0x90]
    0x20d03bc: call   1fa5bb0 <GameCore::Unit::Instance::GetSightRange() const@plt>
    0x20d03c1: xorps  xmm1,xmm1
    0x20d03c4: cvtsi2ss xmm1,eax
    0x20d03c8: movss  xmm0,DWORD PTR [rsp+0xc]
    0x20d03ce: divss  xmm0,xmm1
    0x20d03d2: lea    rbp,[rsp+0x18]
    0x20d03d7: mov    rdi,rbp
    0x20d03da: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20d03df: mov    rax,QWORD PTR [rip+0x1a3c472]        # 3b0c858 <GameCore::YIELD_PRODUCTION-0xfb0a8>
    0x20d03e6: mov    edx,DWORD PTR [rax]
    0x20d03e8: mov    rcx,QWORD PTR [rbx+0x80]
    0x20d03ef: lea    r15,[rsp+0x20]
    0x20d03f4: mov    rdi,r15
    0x20d03f7: mov    rsi,rbp
    0x20d03fa: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x20d03ff: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20d0407: lea    r12,[rsp+0x10]
    0x20d040c: mov    rdi,r12
    0x20d040f: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20d0414: mov    ecx,DWORD PTR [rbx+0xb4]
    0x20d041a: lea    rbp,[rsp+0x28]
    0x20d041f: mov    rdi,rbp
    0x20d0422: mov    rsi,r15
    0x20d0425: mov    rdx,r12
    0x20d0428: call   1e6abf0 <GameCore::AI::ValueManager::DiscountFixedAmount(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x20d042d: mov    rdi,rbp
    0x20d0430: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20d0435: add    DWORD PTR [rbx+0xc0],eax
    0x20d043b: jmp    20d0440
    0x20d043d: xor    r14d,r14d
    0x20d0440: mov    eax,r14d
    0x20d0443: add    rsp,0x30
    0x20d0447: pop    rbx
    0x20d0448: pop    r12
    0x20d044a: pop    r14
    0x20d044c: pop    r15
    0x20d044e: pop    rbp
    0x20d044f: ret
    */
    throw "TODO: reconstruct 0x20d0340";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustUnitSightEffect::SightData
// XP2 pending 0x20df3e0
GameCore::AI::AdjustUnitSightEffect::SightData::SightData() {
    /* XP2 assembly
    0x20df3e0: push   rbx
    0x20df3e1: mov    rbx,rdi
    0x20df3e4: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20df3e9: mov    rax,QWORD PTR [rip+0x1a40d80]        # 3b20170 <vtable for GameCore::AI::AdjustUnitSightEffect::SightData+0x10d4a8>
    0x20df3f0: add    rax,0x10
    0x20df3f4: mov    QWORD PTR [rbx],rax
    0x20df3f7: pop    rbx
    0x20df3f8: ret
    */
    throw "TODO: reconstruct 0x20df3e0";
}
// XP2 pending 0x20e1be0
GameCore::AI::AdjustUnitSightEffect::SightData::~SightData() {
    /* XP2 assembly
    0x20e1be0: push   rbx
    0x20e1be1: mov    rbx,rdi
    0x20e1be4: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e1be9: mov    rdi,rbx
    0x20e1bec: pop    rbx
    0x20e1bed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e1be0";
}
#endif // XP2 scaffold
