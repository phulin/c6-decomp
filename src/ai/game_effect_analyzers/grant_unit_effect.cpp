
#if 0 // XP2 scaffold
// GameCore::AI::GrantUnitEffect
// XP2 pending 0x20d6420
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::GrantUnitEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20d6420: push   rbp
    0x20d6421: push   r14
    0x20d6423: push   rbx
    0x20d6424: sub    rsp,0x60
    0x20d6428: xorps  xmm0,xmm0
    0x20d642b: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20d6430: lea    rdi,[rsp+0x40]
    0x20d6435: lea    rdx,[rsp+0x10]
    0x20d643a: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20d643f: lea    rdi,[rsp+0x10]
    0x20d6444: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d6449: lea    rsi,[rip+0xdc2766]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20d6450: lea    rdi,[rsp+0x30]
    0x20d6455: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20d645a: lea    rdi,[rsp+0x8]
    0x20d645f: mov    esi,0x1
    0x20d6464: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20d6469: mov    rdx,QWORD PTR [rsp+0x30]
    0x20d646e: mov    rcx,QWORD PTR [rsp+0x38]
    0x20d6473: lea    rdi,[rsp+0x10]
    0x20d6478: lea    rsi,[rsp+0x40]
    0x20d647d: lea    r8,[rsp+0x8]
    0x20d6482: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20d6487: lea    rdi,[rsp+0x10]
    0x20d648c: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20d6491: mov    r14d,eax
    0x20d6494: lea    rsi,[rip+0xe335df]        # 2f09a7a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x21a>
    0x20d649b: lea    rdi,[rsp+0x20]
    0x20d64a0: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20d64a5: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x20d64aa: mov    rsi,QWORD PTR [rsp+0x20]
    0x20d64af: mov    rdx,QWORD PTR [rsp+0x28]
    0x20d64b4: lea    rdi,[rsp+0x40]
    0x20d64b9: mov    r8d,0xffffffff
    0x20d64bf: mov    rcx,rax
    0x20d64c2: call   1eb2a90 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> const&, unsigned int) const@plt>
    0x20d64c7: mov    ebp,eax
    0x20d64c9: xor    ebx,ebx
    0x20d64cb: test   r14d,r14d
    0x20d64ce: je     20d650d
    0x20d64d0: cmp    ebp,0xffffffff
    0x20d64d3: je     20d650d
    0x20d64d5: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20d64da: lea    rdx,[rip+0xd34907]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20d64e1: mov    edi,0x10
    0x20d64e6: mov    ecx,0x1c4d
    0x20d64eb: mov    r8d,0x33
    0x20d64f1: xor    r9d,r9d
    0x20d64f4: mov    esi,eax
    0x20d64f6: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20d64fb: mov    rbx,rax
    0x20d64fe: mov    rdi,rbx
    0x20d6501: call   1e33800 <GameCore::AI::GrantUnitEffect::GrantUnitData::GrantUnitData()@plt>
    0x20d6506: mov    DWORD PTR [rbx+0x8],r14d
    0x20d650a: mov    DWORD PTR [rbx+0xc],ebp
    0x20d650d: lea    rdi,[rsp+0x40]
    0x20d6512: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d6517: mov    rax,rbx
    0x20d651a: add    rsp,0x60
    0x20d651e: pop    rbx
    0x20d651f: pop    r14
    0x20d6521: pop    rbp
    0x20d6522: ret
    0x20d6523: jmp    20d653c
    0x20d6525: mov    rbx,rax
    0x20d6528: lea    rdi,[rsp+0x10]
    0x20d652d: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d6532: mov    rdi,rbx
    0x20d6535: call   1f76d40 <_Unwind_Resume@plt>
    0x20d653a: jmp    20d653c
    0x20d653c: mov    rbx,rax
    0x20d653f: lea    rdi,[rsp+0x40]
    0x20d6544: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d6549: mov    rdi,rbx
    0x20d654c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20d6420";
}
// XP2 pending 0x20d6560
bool GameCore::AI::GrantUnitEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20d6560: push   rbp
    0x20d6561: push   r15
    0x20d6563: push   r14
    0x20d6565: push   r13
    0x20d6567: push   r12
    0x20d6569: push   rbx
    0x20d656a: sub    rsp,0x28
    0x20d656e: mov    rbp,rdx
    0x20d6571: mov    rbx,rsi
    0x20d6574: test   rbp,rbp
    0x20d6577: je     20d6610
    0x20d657d: mov    r14b,0x1
    0x20d6580: cmp    QWORD PTR [rbx+0x70],0x0
    0x20d6585: je     20d6613
    0x20d658b: mov    rdi,QWORD PTR [rbx+0x80]
    0x20d6592: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x20d6597: mov    esi,DWORD PTR [rbp+0xc]
    0x20d659a: mov    rdi,rax
    0x20d659d: call   1e30680 <GameCore::Player::Units::GetCost(GameCore::UnitTypes) const@plt>
    0x20d65a2: mov    r15d,eax
    0x20d65a5: mov    eax,DWORD PTR [rbp+0x8]
    0x20d65a8: mov    DWORD PTR [rsp+0x14],eax
    0x20d65ac: mov    ebp,DWORD PTR [rbp+0xc]
    0x20d65af: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20d65b7: lea    r12,[rsp+0x18]
    0x20d65bc: mov    rdi,r12
    0x20d65bf: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20d65c4: mov    ecx,DWORD PTR [rbx+0xb4]
    0x20d65ca: mov    r8d,DWORD PTR [rbx+0xb8]
    0x20d65d1: mov    rax,QWORD PTR [rbx+0x70]
    0x20d65d5: mov    r9,QWORD PTR [rbx+0x80]
    0x20d65dc: mov    QWORD PTR [rsp],rax
    0x20d65e0: lea    r13,[rsp+0x20]
    0x20d65e5: mov    rdi,r13
    0x20d65e8: mov    esi,ebp
    0x20d65ea: mov    rdx,r12
    0x20d65ed: call   1e8edf0 <GameCore::AI::ValueManager::Value(GameCore::UnitTypes, FixedPointT<8u>, int, int, GameCore::Player::Instance const&, GameCore::City::Instance const&)@plt>
    0x20d65f2: mov    rdi,r13
    0x20d65f5: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20d65fa: cmp    r15d,eax
    0x20d65fd: cmovl  r15d,eax
    0x20d6601: imul   r15d,DWORD PTR [rsp+0x14]
    0x20d6607: add    DWORD PTR [rbx+0xc0],r15d
    0x20d660e: jmp    20d6613
    0x20d6610: xor    r14d,r14d
    0x20d6613: mov    eax,r14d
    0x20d6616: add    rsp,0x28
    0x20d661a: pop    rbx
    0x20d661b: pop    r12
    0x20d661d: pop    r13
    0x20d661f: pop    r14
    0x20d6621: pop    r15
    0x20d6623: pop    rbp
    0x20d6624: ret
    */
    throw "TODO: reconstruct 0x20d6560";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::GrantUnitEffect::GrantUnitData
// XP2 pending 0x20e0180
GameCore::AI::GrantUnitEffect::GrantUnitData::GrantUnitData() {
    /* XP2 assembly
    0x20e0180: push   rbx
    0x20e0181: mov    rbx,rdi
    0x20e0184: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20e0189: mov    rax,QWORD PTR [rip+0x1a32e68]        # 3b12ff8 <vtable for GameCore::AI::GrantUnitEffect::GrantUnitData+0xff970>
    0x20e0190: add    rax,0x10
    0x20e0194: mov    QWORD PTR [rbx],rax
    0x20e0197: pop    rbx
    0x20e0198: ret
    */
    throw "TODO: reconstruct 0x20e0180";
}
// XP2 pending 0x20e2220
GameCore::AI::GrantUnitEffect::GrantUnitData::~GrantUnitData() {
    /* XP2 assembly
    0x20e2220: push   rbx
    0x20e2221: mov    rbx,rdi
    0x20e2224: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e2229: mov    rdi,rbx
    0x20e222c: pop    rbx
    0x20e222d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e2220";
}
#endif // XP2 scaffold
