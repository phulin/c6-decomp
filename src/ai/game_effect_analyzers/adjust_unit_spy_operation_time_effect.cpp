
#if 0 // XP2 scaffold
// GameCore::AI::AdjustUnitSpyOperationTimeEffect
// XP2 pending 0x20db050
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustUnitSpyOperationTimeEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20db050: push   rbp
    0x20db051: push   r14
    0x20db053: push   rbx
    0x20db054: sub    rsp,0x60
    0x20db058: xorps  xmm0,xmm0
    0x20db05b: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20db060: lea    rdi,[rsp+0x40]
    0x20db065: lea    rdx,[rsp+0x10]
    0x20db06a: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20db06f: lea    rdi,[rsp+0x10]
    0x20db074: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20db079: lea    rsi,[rip+0xdbdb36]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20db080: lea    rdi,[rsp+0x30]
    0x20db085: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20db08a: lea    rdi,[rsp+0x8]
    0x20db08f: xor    esi,esi
    0x20db091: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20db096: mov    rdx,QWORD PTR [rsp+0x30]
    0x20db09b: mov    rcx,QWORD PTR [rsp+0x38]
    0x20db0a0: lea    rdi,[rsp+0x10]
    0x20db0a5: lea    rsi,[rsp+0x40]
    0x20db0aa: lea    r8,[rsp+0x8]
    0x20db0af: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20db0b4: lea    rdi,[rsp+0x10]
    0x20db0b9: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20db0be: mov    r14d,eax
    0x20db0c1: lea    rsi,[rip+0xea7a5c]        # 2f82b24 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x224>
    0x20db0c8: lea    rdi,[rsp+0x20]
    0x20db0cd: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20db0d2: call   1ebfbe0 <GameCore::Definitions::GetUnitOperationDefinitions()@plt>
    0x20db0d7: mov    rsi,QWORD PTR [rsp+0x20]
    0x20db0dc: mov    rdx,QWORD PTR [rsp+0x28]
    0x20db0e1: lea    rdi,[rsp+0x40]
    0x20db0e6: mov    r8d,0xffffffff
    0x20db0ec: mov    rcx,rax
    0x20db0ef: call   1efde60 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation> const&, unsigned int) const@plt>
    0x20db0f4: mov    ebp,eax
    0x20db0f6: xor    ebx,ebx
    0x20db0f8: test   r14d,r14d
    0x20db0fb: je     20db13a
    0x20db0fd: cmp    ebp,0xffffffff
    0x20db100: je     20db13a
    0x20db102: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20db107: lea    rdx,[rip+0xd2fcda]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20db10e: mov    edi,0x10
    0x20db113: mov    ecx,0x216b
    0x20db118: mov    r8d,0x33
    0x20db11e: xor    r9d,r9d
    0x20db121: mov    esi,eax
    0x20db123: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20db128: mov    rbx,rax
    0x20db12b: mov    rdi,rbx
    0x20db12e: call   1e333e0 <GameCore::AI::AdjustUnitSpyOperationTimeEffect::OperationData::OperationData()@plt>
    0x20db133: mov    DWORD PTR [rbx+0xc],r14d
    0x20db137: mov    DWORD PTR [rbx+0x8],ebp
    0x20db13a: lea    rdi,[rsp+0x40]
    0x20db13f: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20db144: mov    rax,rbx
    0x20db147: add    rsp,0x60
    0x20db14b: pop    rbx
    0x20db14c: pop    r14
    0x20db14e: pop    rbp
    0x20db14f: ret
    0x20db150: jmp    20db169
    0x20db152: mov    rbx,rax
    0x20db155: lea    rdi,[rsp+0x10]
    0x20db15a: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20db15f: mov    rdi,rbx
    0x20db162: call   1f76d40 <_Unwind_Resume@plt>
    0x20db167: jmp    20db169
    0x20db169: mov    rbx,rax
    0x20db16c: lea    rdi,[rsp+0x40]
    0x20db171: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20db176: mov    rdi,rbx
    0x20db179: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20db050";
}
// XP2 pending 0x20db180
bool GameCore::AI::AdjustUnitSpyOperationTimeEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20db180: push   rbp
    0x20db181: push   r15
    0x20db183: push   r14
    0x20db185: push   r12
    0x20db187: push   rbx
    0x20db188: sub    rsp,0x30
    0x20db18c: mov    rbp,rdx
    0x20db18f: mov    rbx,rsi
    0x20db192: test   rbp,rbp
    0x20db195: je     20db287
    0x20db19b: mov    rdi,QWORD PTR [rbx+0x90]
    0x20db1a2: mov    r14b,0x1
    0x20db1a5: test   rdi,rdi
    0x20db1a8: je     20db28a
    0x20db1ae: cmp    DWORD PTR [rbp+0x8],0xffffffff
    0x20db1b2: je     20db28a
    0x20db1b8: call   1e17790 <GameCore::Unit::Instance::GetEspionage() const@plt>
    0x20db1bd: mov    rdi,rax
    0x20db1c0: call   1fb0a50 <GameCore::Unit::Espionage::GetOperation() const@plt>
    0x20db1c5: xor    ecx,ecx
    0x20db1c7: cmp    eax,DWORD PTR [rbp+0x8]
    0x20db1ca: sete   cl
    0x20db1cd: mov    eax,DWORD PTR [rbp+0xc]
    0x20db1d0: cvtsi2ss xmm0,eax
    0x20db1d4: lea    rax,[rip+0xd2fc05]        # 2e0ade0 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x40>
    0x20db1db: mulss  xmm0,DWORD PTR [rax+rcx*4]
    0x20db1e0: mulss  xmm0,DWORD PTR [rip+0xd2299c]        # 2dfdb84 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x54>
    0x20db1e8: lea    r15,[rsp+0x20]
    0x20db1ed: mov    rdi,r15
    0x20db1f0: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20db1f5: mov    rax,QWORD PTR [rip+0x1a3091c]        # 3b0bb18 <GameCore::PSEUDOYIELD_UNIT_SPY-0xf4c14>
    0x20db1fc: mov    r12d,DWORD PTR [rax]
    0x20db1ff: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x20db204: mov    rbp,rax
    0x20db207: mov    rdi,QWORD PTR [rbx+0x90]
    0x20db20e: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x20db213: mov    rdi,rbp
    0x20db216: mov    esi,eax
    0x20db218: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x20db21d: lea    rbp,[rsp+0x28]
    0x20db222: mov    r8d,0xffffffff
    0x20db228: mov    rdi,rbp
    0x20db22b: mov    rsi,r15
    0x20db22e: mov    edx,r12d
    0x20db231: mov    rcx,rax
    0x20db234: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x20db239: lea    r15,[rsp+0x10]
    0x20db23e: mov    rdi,r15
    0x20db241: mov    rsi,rbp
    0x20db244: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20db249: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20db251: lea    r12,[rsp+0x8]
    0x20db256: mov    rdi,r12
    0x20db259: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20db25e: mov    ecx,DWORD PTR [rbx+0xb4]
    0x20db264: lea    rbp,[rsp+0x18]
    0x20db269: mov    rdi,rbp
    0x20db26c: mov    rsi,r15
    0x20db26f: mov    rdx,r12
    0x20db272: call   1e6abf0 <GameCore::AI::ValueManager::DiscountFixedAmount(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x20db277: mov    rdi,rbp
    0x20db27a: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20db27f: add    DWORD PTR [rbx+0xc0],eax
    0x20db285: jmp    20db28a
    0x20db287: xor    r14d,r14d
    0x20db28a: mov    eax,r14d
    0x20db28d: add    rsp,0x30
    0x20db291: pop    rbx
    0x20db292: pop    r12
    0x20db294: pop    r14
    0x20db296: pop    r15
    0x20db298: pop    rbp
    0x20db299: ret
    */
    throw "TODO: reconstruct 0x20db180";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustUnitSpyOperationTimeEffect::OperationData
// XP2 pending 0x20e0aa0
GameCore::AI::AdjustUnitSpyOperationTimeEffect::OperationData::OperationData() {
    /* XP2 assembly
    0x20e0aa0: push   rbx
    0x20e0aa1: mov    rbx,rdi
    0x20e0aa4: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20e0aa9: mov    rax,QWORD PTR [rip+0x1a26d18]        # 3b077c8 <vtable for GameCore::AI::AdjustUnitSpyOperationTimeEffect::OperationData+0xf3a00>
    0x20e0ab0: add    rax,0x10
    0x20e0ab4: mov    QWORD PTR [rbx],rax
    0x20e0ab7: pop    rbx
    0x20e0ab8: ret
    */
    throw "TODO: reconstruct 0x20e0aa0";
}
// XP2 pending 0x20e2a70
GameCore::AI::AdjustUnitSpyOperationTimeEffect::OperationData::~OperationData() {
    /* XP2 assembly
    0x20e2a70: push   rbx
    0x20e2a71: mov    rbx,rdi
    0x20e2a74: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e2a79: mov    rdi,rbx
    0x20e2a7c: pop    rbx
    0x20e2a7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e2a70";
}
#endif // XP2 scaffold
