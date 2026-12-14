
#if 0 // XP2 scaffold
// GameCore::AI::AdjustPlayerYieldPerTributaryEffect
// XP2 pending 0x20d7f70
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustPlayerYieldPerTributaryEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20d7f70: push   rbp
    0x20d7f71: push   r14
    0x20d7f73: push   rbx
    0x20d7f74: sub    rsp,0x60
    0x20d7f78: xorps  xmm0,xmm0
    0x20d7f7b: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20d7f80: lea    rdi,[rsp+0x40]
    0x20d7f85: lea    rdx,[rsp+0x10]
    0x20d7f8a: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20d7f8f: lea    rdi,[rsp+0x10]
    0x20d7f94: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d7f99: lea    rsi,[rip+0xdc0c16]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20d7fa0: lea    rdi,[rsp+0x30]
    0x20d7fa5: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20d7faa: lea    rdi,[rsp+0x8]
    0x20d7faf: xor    esi,esi
    0x20d7fb1: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20d7fb6: mov    rdx,QWORD PTR [rsp+0x30]
    0x20d7fbb: mov    rcx,QWORD PTR [rsp+0x38]
    0x20d7fc0: lea    rdi,[rsp+0x10]
    0x20d7fc5: lea    rsi,[rsp+0x40]
    0x20d7fca: lea    r8,[rsp+0x8]
    0x20d7fcf: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20d7fd4: lea    rdi,[rsp+0x10]
    0x20d7fd9: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20d7fde: mov    r14d,eax
    0x20d7fe1: lea    rsi,[rip+0xdbf12c]        # 2e97114 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x19e4>
    0x20d7fe8: lea    rdi,[rsp+0x20]
    0x20d7fed: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20d7ff2: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x20d7ff7: mov    rsi,QWORD PTR [rsp+0x20]
    0x20d7ffc: mov    rdx,QWORD PTR [rsp+0x28]
    0x20d8001: lea    rdi,[rsp+0x40]
    0x20d8006: mov    r8d,0xffffffff
    0x20d800c: mov    rcx,rax
    0x20d800f: call   1f04d70 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&, unsigned int) const@plt>
    0x20d8014: mov    ebp,eax
    0x20d8016: xor    ebx,ebx
    0x20d8018: test   r14d,r14d
    0x20d801b: je     20d805a
    0x20d801d: cmp    ebp,0xffffffff
    0x20d8020: je     20d805a
    0x20d8022: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20d8027: lea    rdx,[rip+0xd32dba]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20d802e: mov    edi,0x10
    0x20d8033: mov    ecx,0x1dfb
    0x20d8038: mov    r8d,0x33
    0x20d803e: xor    r9d,r9d
    0x20d8041: mov    esi,eax
    0x20d8043: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20d8048: mov    rbx,rax
    0x20d804b: mov    rdi,rbx
    0x20d804e: call   1ecc160 <GameCore::AI::AdjustPlayerYieldPerTributaryEffect::YieldChangeData::YieldChangeData()@plt>
    0x20d8053: mov    DWORD PTR [rbx+0x8],r14d
    0x20d8057: mov    DWORD PTR [rbx+0xc],ebp
    0x20d805a: lea    rdi,[rsp+0x40]
    0x20d805f: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d8064: mov    rax,rbx
    0x20d8067: add    rsp,0x60
    0x20d806b: pop    rbx
    0x20d806c: pop    r14
    0x20d806e: pop    rbp
    0x20d806f: ret
    0x20d8070: jmp    20d8089
    0x20d8072: mov    rbx,rax
    0x20d8075: lea    rdi,[rsp+0x10]
    0x20d807a: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d807f: mov    rdi,rbx
    0x20d8082: call   1f76d40 <_Unwind_Resume@plt>
    0x20d8087: jmp    20d8089
    0x20d8089: mov    rbx,rax
    0x20d808c: lea    rdi,[rsp+0x40]
    0x20d8091: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d8096: mov    rdi,rbx
    0x20d8099: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20d7f70";
}
// XP2 pending 0x20d80a0
bool GameCore::AI::AdjustPlayerYieldPerTributaryEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20d80a0: push   rbp
    0x20d80a1: push   r15
    0x20d80a3: push   r14
    0x20d80a5: push   r13
    0x20d80a7: push   r12
    0x20d80a9: push   rbx
    0x20d80aa: sub    rsp,0x48
    0x20d80ae: mov    rbp,rdx
    0x20d80b1: mov    rbx,rsi
    0x20d80b4: test   rbp,rbp
    0x20d80b7: je     20d81b8
    0x20d80bd: mov    rdi,QWORD PTR [rbx+0x80]
    0x20d80c4: mov    r14b,0x1
    0x20d80c7: test   rdi,rdi
    0x20d80ca: je     20d81bb
    0x20d80d0: mov    eax,DWORD PTR [rbx+0x64]
    0x20d80d3: cmp    eax,0xffffffff
    0x20d80d6: je     20d80e1
    0x20d80d8: cmp    eax,DWORD PTR [rbp+0xc]
    0x20d80db: jne    20d81bb
    0x20d80e1: call   1e05e60 <GameCore::Player::Instance::GetInfluence() const@plt>
    0x20d80e6: mov    rdi,rax
    0x20d80e9: call   1e017a0 <GameCore::Player::Influence::CountTributaries() const@plt>
    0x20d80ee: imul   eax,DWORD PTR [rbp+0x8]
    0x20d80f2: lea    r15,[rsp+0x38]
    0x20d80f7: mov    rdi,r15
    0x20d80fa: mov    esi,eax
    0x20d80fc: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20d8101: mov    edx,DWORD PTR [rbp+0xc]
    0x20d8104: mov    rcx,QWORD PTR [rbx+0x80]
    0x20d810b: lea    r12,[rsp+0x40]
    0x20d8110: mov    rdi,r12
    0x20d8113: mov    rsi,r15
    0x20d8116: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x20d811b: lea    r15,[rsp+0x28]
    0x20d8120: mov    rdi,r15
    0x20d8123: mov    rsi,r12
    0x20d8126: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20d812b: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20d8133: lea    rbp,[rsp+0x20]
    0x20d8138: mov    rdi,rbp
    0x20d813b: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20d8140: mov    ecx,DWORD PTR [rbx+0xb8]
    0x20d8146: lea    r13,[rsp+0x18]
    0x20d814b: mov    rdi,r13
    0x20d814e: mov    rsi,r15
    0x20d8151: mov    rdx,rbp
    0x20d8154: call   1f41710 <GameCore::AI::ValueManager::DiscountIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x20d8159: lea    r15,[rsp+0x8]
    0x20d815e: mov    rdi,r15
    0x20d8161: mov    rsi,r12
    0x20d8164: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20d8169: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20d8171: mov    rbp,rsp
    0x20d8174: mov    rdi,rbp
    0x20d8177: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20d817c: mov    ecx,DWORD PTR [rbx+0xb4]
    0x20d8182: lea    r12,[rsp+0x10]
    0x20d8187: mov    rdi,r12
    0x20d818a: mov    rsi,r15
    0x20d818d: mov    rdx,rbp
    0x20d8190: call   1f41710 <GameCore::AI::ValueManager::DiscountIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x20d8195: lea    rbp,[rsp+0x30]
    0x20d819a: mov    rdi,rbp
    0x20d819d: mov    rsi,r13
    0x20d81a0: mov    rdx,r12
    0x20d81a3: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x20d81a8: mov    rdi,rbp
    0x20d81ab: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20d81b0: add    DWORD PTR [rbx+0xc0],eax
    0x20d81b6: jmp    20d81bb
    0x20d81b8: xor    r14d,r14d
    0x20d81bb: mov    eax,r14d
    0x20d81be: add    rsp,0x48
    0x20d81c2: pop    rbx
    0x20d81c3: pop    r12
    0x20d81c5: pop    r13
    0x20d81c7: pop    r14
    0x20d81c9: pop    r15
    0x20d81cb: pop    rbp
    0x20d81cc: ret
    */
    throw "TODO: reconstruct 0x20d80a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustPlayerYieldPerTributaryEffect::YieldChangeData
// XP2 pending 0x20e0320
GameCore::AI::AdjustPlayerYieldPerTributaryEffect::YieldChangeData::YieldChangeData() {
    /* XP2 assembly
    0x20e0320: push   rbx
    0x20e0321: mov    rbx,rdi
    0x20e0324: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20e0329: mov    rax,QWORD PTR [rip+0x1a3fab0]        # 3b1fde0 <vtable for GameCore::AI::AdjustPlayerYieldPerTributaryEffect::YieldChangeData+0x10c518>
    0x20e0330: add    rax,0x10
    0x20e0334: mov    QWORD PTR [rbx],rax
    0x20e0337: pop    rbx
    0x20e0338: ret
    */
    throw "TODO: reconstruct 0x20e0320";
}
// XP2 pending 0x20e2350
GameCore::AI::AdjustPlayerYieldPerTributaryEffect::YieldChangeData::~YieldChangeData() {
    /* XP2 assembly
    0x20e2350: push   rbx
    0x20e2351: mov    rbx,rdi
    0x20e2354: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e2359: mov    rdi,rbx
    0x20e235c: pop    rbx
    0x20e235d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e2350";
}
#endif // XP2 scaffold
