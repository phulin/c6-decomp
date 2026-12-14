
#if 0 // XP2 scaffold
// GameCore::AI::AdjustPlayerYieldPerTributaryModEffect
// XP2 pending 0x20da000
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustPlayerYieldPerTributaryModEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20da000: push   rbp
    0x20da001: push   r15
    0x20da003: push   r14
    0x20da005: push   rbx
    0x20da006: sub    rsp,0x68
    0x20da00a: xorps  xmm0,xmm0
    0x20da00d: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20da012: lea    rdi,[rsp+0x48]
    0x20da017: lea    rdx,[rsp+0x10]
    0x20da01c: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20da021: lea    rdi,[rsp+0x10]
    0x20da026: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20da02b: lea    rsi,[rip+0xdbeb84]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20da032: lea    rdi,[rsp+0x38]
    0x20da037: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20da03c: lea    rdi,[rsp+0x8]
    0x20da041: xor    esi,esi
    0x20da043: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20da048: mov    rdx,QWORD PTR [rsp+0x38]
    0x20da04d: mov    rcx,QWORD PTR [rsp+0x40]
    0x20da052: lea    rdi,[rsp+0x10]
    0x20da057: lea    rsi,[rsp+0x48]
    0x20da05c: lea    r8,[rsp+0x8]
    0x20da061: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20da066: lea    rdi,[rsp+0x10]
    0x20da06b: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20da070: mov    r14d,eax
    0x20da073: lea    rsi,[rip+0xdbd09a]        # 2e97114 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x19e4>
    0x20da07a: lea    rdi,[rsp+0x28]
    0x20da07f: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20da084: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x20da089: mov    rsi,QWORD PTR [rsp+0x28]
    0x20da08e: mov    rdx,QWORD PTR [rsp+0x30]
    0x20da093: lea    rdi,[rsp+0x48]
    0x20da098: mov    r8d,0xffffffff
    0x20da09e: mov    rcx,rax
    0x20da0a1: call   1f04d70 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&, unsigned int) const@plt>
    0x20da0a6: mov    ebp,eax
    0x20da0a8: xor    ebx,ebx
    0x20da0aa: test   r14d,r14d
    0x20da0ad: je     20da105
    0x20da0af: cmp    ebp,0xffffffff
    0x20da0b2: je     20da105
    0x20da0b4: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20da0b9: mov    r15d,eax
    0x20da0bc: lea    rdx,[rip+0xd30d25]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20da0c3: mov    edi,0x10
    0x20da0c8: mov    ecx,0x2055
    0x20da0cd: mov    r8d,0x33
    0x20da0d3: xor    r9d,r9d
    0x20da0d6: mov    esi,r15d
    0x20da0d9: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20da0de: mov    rbx,rax
    0x20da0e1: mov    rdi,rbx
    0x20da0e4: call   1e6ef60 <GameCore::AI::AdjustPlayerYieldPerTributaryModEffect::YieldChangeData::YieldChangeData()@plt>
    0x20da0e9: cvtsi2ss xmm0,r14d
    0x20da0ee: mulss  xmm0,DWORD PTR [rip+0xd23a8e]        # 2dfdb84 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x54>
    0x20da0f6: mov    rdi,rbx
    0x20da0f9: add    rdi,0x8
    0x20da0fd: call   1f49130 <FixedPointT<8u>::operator=(float)@plt>
    0x20da102: mov    DWORD PTR [rbx+0xc],ebp
    0x20da105: lea    rdi,[rsp+0x48]
    0x20da10a: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20da10f: mov    rax,rbx
    0x20da112: add    rsp,0x68
    0x20da116: pop    rbx
    0x20da117: pop    r14
    0x20da119: pop    r15
    0x20da11b: pop    rbp
    0x20da11c: ret
    0x20da11d: mov    rbp,rax
    0x20da120: lea    rdx,[rip+0xd30cc1]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20da127: mov    ecx,0x2055
    0x20da12c: mov    r8d,0x33
    0x20da132: xor    r9d,r9d
    0x20da135: mov    rdi,rbx
    0x20da138: mov    esi,r15d
    0x20da13b: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x20da140: jmp    20da15e
    0x20da142: jmp    20da15b
    0x20da144: mov    rbp,rax
    0x20da147: lea    rdi,[rsp+0x10]
    0x20da14c: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20da151: mov    rdi,rbp
    0x20da154: call   1f76d40 <_Unwind_Resume@plt>
    0x20da159: jmp    20da15b
    0x20da15b: mov    rbp,rax
    0x20da15e: lea    rdi,[rsp+0x48]
    0x20da163: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20da168: mov    rdi,rbp
    0x20da16b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20da000";
}
// XP2 pending 0x20da170
bool GameCore::AI::AdjustPlayerYieldPerTributaryModEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20da170: push   rbp
    0x20da171: push   r15
    0x20da173: push   r14
    0x20da175: push   r13
    0x20da177: push   r12
    0x20da179: push   rbx
    0x20da17a: sub    rsp,0x38
    0x20da17e: mov    rbp,rdx
    0x20da181: mov    rbx,rsi
    0x20da184: test   rbp,rbp
    0x20da187: je     20da287
    0x20da18d: mov    rdi,QWORD PTR [rbx+0x80]
    0x20da194: mov    r14b,0x1
    0x20da197: test   rdi,rdi
    0x20da19a: je     20da28a
    0x20da1a0: mov    eax,DWORD PTR [rbx+0x64]
    0x20da1a3: cmp    eax,0xffffffff
    0x20da1a6: je     20da1b1
    0x20da1a8: cmp    eax,DWORD PTR [rbp+0xc]
    0x20da1ab: jne    20da28a
    0x20da1b1: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x20da1b6: mov    edx,DWORD PTR [rbp+0xc]
    0x20da1b9: lea    r15,[rsp+0x30]
    0x20da1be: mov    ecx,0x1
    0x20da1c3: mov    rdi,r15
    0x20da1c6: mov    rsi,rax
    0x20da1c9: call   1eba5f0 <GameCore::Player::Stats::GetYield(GameCore::YieldTypes, bool) const@plt>
    0x20da1ce: mov    rdi,QWORD PTR [rbx+0x80]
    0x20da1d5: call   1e05e60 <GameCore::Player::Instance::GetInfluence() const@plt>
    0x20da1da: mov    rdi,rax
    0x20da1dd: call   1e017a0 <GameCore::Player::Influence::CountTributaries() const@plt>
    0x20da1e2: mov    r12d,eax
    0x20da1e5: lea    rsi,[rbp+0x8]
    0x20da1e9: lea    r13,[rsp+0x18]
    0x20da1ee: mov    rdi,r13
    0x20da1f1: mov    rdx,r15
    0x20da1f4: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20da1f9: mov    r15,rsp
    0x20da1fc: mov    rdi,r15
    0x20da1ff: mov    esi,r12d
    0x20da202: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20da207: lea    r12,[rsp+0x20]
    0x20da20c: mov    rdi,r12
    0x20da20f: mov    rsi,r13
    0x20da212: mov    rdx,r15
    0x20da215: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20da21a: mov    edx,DWORD PTR [rbp+0xc]
    0x20da21d: mov    rcx,QWORD PTR [rbx+0x80]
    0x20da224: lea    rbp,[rsp+0x28]
    0x20da229: mov    rdi,rbp
    0x20da22c: mov    rsi,r12
    0x20da22f: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x20da234: lea    r15,[rsp+0x10]
    0x20da239: mov    rdi,r15
    0x20da23c: mov    rsi,rbp
    0x20da23f: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20da244: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20da24c: lea    r12,[rsp+0x8]
    0x20da251: mov    rdi,r12
    0x20da254: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20da259: mov    ecx,DWORD PTR [rbx+0xb4]
    0x20da25f: mov    r8d,DWORD PTR [rbx+0xb8]
    0x20da266: mov    rbp,rsp
    0x20da269: mov    rdi,rbp
    0x20da26c: mov    rsi,r15
    0x20da26f: mov    rdx,r12
    0x20da272: call   1ea41f0 <GameCore::AI::ValueManager::DiscountTimedIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int, int)@plt>
    0x20da277: mov    rdi,rbp
    0x20da27a: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20da27f: add    DWORD PTR [rbx+0xc0],eax
    0x20da285: jmp    20da28a
    0x20da287: xor    r14d,r14d
    0x20da28a: mov    eax,r14d
    0x20da28d: add    rsp,0x38
    0x20da291: pop    rbx
    0x20da292: pop    r12
    0x20da294: pop    r13
    0x20da296: pop    r14
    0x20da298: pop    r15
    0x20da29a: pop    rbp
    0x20da29b: ret
    */
    throw "TODO: reconstruct 0x20da170";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustPlayerYieldPerTributaryModEffect::YieldChangeData
// XP2 pending 0x20e0880
GameCore::AI::AdjustPlayerYieldPerTributaryModEffect::YieldChangeData::YieldChangeData() {
    /* XP2 assembly
    0x20e0880: push   rbx
    0x20e0881: mov    rbx,rdi
    0x20e0884: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20e0889: mov    rax,QWORD PTR [rip+0x1a2e7a0]        # 3b0f030 <vtable for GameCore::AI::AdjustPlayerYieldPerTributaryModEffect::YieldChangeData+0xfb3e8>
    0x20e0890: add    rax,0x10
    0x20e0894: mov    QWORD PTR [rbx],rax
    0x20e0897: add    rbx,0x8
    0x20e089b: mov    rdi,rbx
    0x20e089e: pop    rbx
    0x20e089f: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    throw "TODO: reconstruct 0x20e0880";
}
// XP2 pending 0x20e29b0
GameCore::AI::AdjustPlayerYieldPerTributaryModEffect::YieldChangeData::~YieldChangeData() {
    /* XP2 assembly
    0x20e29b0: push   rbx
    0x20e29b1: mov    rbx,rdi
    0x20e29b4: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e29b9: mov    rdi,rbx
    0x20e29bc: pop    rbx
    0x20e29bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e29b0";
}
#endif // XP2 scaffold
