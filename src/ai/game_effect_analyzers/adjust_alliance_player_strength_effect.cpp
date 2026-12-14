
#if 0 // XP2 scaffold
// GameCore::AI::AdjustAlliancePlayerStrengthEffect
// XP2 pending 0x20dbdb0
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustAlliancePlayerStrengthEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20dbdb0: push   rbp
    0x20dbdb1: push   rbx
    0x20dbdb2: sub    rsp,0x58
    0x20dbdb6: xorps  xmm0,xmm0
    0x20dbdb9: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20dbdbe: lea    rdi,[rsp+0x38]
    0x20dbdc3: lea    rdx,[rsp+0x10]
    0x20dbdc8: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20dbdcd: lea    rdi,[rsp+0x10]
    0x20dbdd2: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20dbdd7: lea    rsi,[rip+0xdbcdd8]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20dbdde: lea    rdi,[rsp+0x28]
    0x20dbde3: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20dbde8: lea    rdi,[rsp+0x8]
    0x20dbded: xor    esi,esi
    0x20dbdef: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20dbdf4: mov    rdx,QWORD PTR [rsp+0x28]
    0x20dbdf9: mov    rcx,QWORD PTR [rsp+0x30]
    0x20dbdfe: lea    rdi,[rsp+0x10]
    0x20dbe03: lea    rsi,[rsp+0x38]
    0x20dbe08: lea    r8,[rsp+0x8]
    0x20dbe0d: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20dbe12: lea    rdi,[rsp+0x10]
    0x20dbe17: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20dbe1c: mov    ebp,eax
    0x20dbe1e: test   ebp,ebp
    0x20dbe20: je     20dbe58
    0x20dbe22: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20dbe27: lea    rdx,[rip+0xd2efba]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20dbe2e: mov    edi,0x10
    0x20dbe33: mov    ecx,0x2245
    0x20dbe38: mov    r8d,0x33
    0x20dbe3e: xor    r9d,r9d
    0x20dbe41: mov    esi,eax
    0x20dbe43: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20dbe48: mov    rbx,rax
    0x20dbe4b: mov    rdi,rbx
    0x20dbe4e: call   1e73020 <GameCore::AI::AdjustAlliancePlayerStrengthEffect::AllianceStrengthData::AllianceStrengthData()@plt>
    0x20dbe53: mov    DWORD PTR [rbx+0x8],ebp
    0x20dbe56: jmp    20dbe5a
    0x20dbe58: xor    ebx,ebx
    0x20dbe5a: lea    rdi,[rsp+0x38]
    0x20dbe5f: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20dbe64: mov    rax,rbx
    0x20dbe67: add    rsp,0x58
    0x20dbe6b: pop    rbx
    0x20dbe6c: pop    rbp
    0x20dbe6d: ret
    0x20dbe6e: jmp    20dbe87
    0x20dbe70: mov    rbx,rax
    0x20dbe73: lea    rdi,[rsp+0x10]
    0x20dbe78: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20dbe7d: mov    rdi,rbx
    0x20dbe80: call   1f76d40 <_Unwind_Resume@plt>
    0x20dbe85: jmp    20dbe87
    0x20dbe87: mov    rbx,rax
    0x20dbe8a: lea    rdi,[rsp+0x38]
    0x20dbe8f: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20dbe94: mov    rdi,rbx
    0x20dbe97: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20dbdb0";
}
// XP2 pending 0x20dbea0
bool GameCore::AI::AdjustAlliancePlayerStrengthEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20dbea0: push   rbp
    0x20dbea1: push   r15
    0x20dbea3: push   r14
    0x20dbea5: push   rbx
    0x20dbea6: push   rax
    0x20dbea7: mov    rbp,rdx
    0x20dbeaa: mov    rbx,rsi
    0x20dbead: test   rbp,rbp
    0x20dbeb0: je     20dbfcd
    0x20dbeb6: mov    r14b,0x1
    0x20dbeb9: cmp    QWORD PTR [rbx+0x90],0x0
    0x20dbec1: je     20dbfd0
    0x20dbec7: cmp    DWORD PTR [rbx+0x5c],0xffffffff
    0x20dbecb: je     20dbfd0
    0x20dbed1: cmp    DWORD PTR [rbx+0x8],0x0
    0x20dbed5: jle    20dbfd0
    0x20dbedb: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x20dbee0: mov    esi,DWORD PTR [rbx+0x5c]
    0x20dbee3: mov    rdi,rax
    0x20dbee6: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x20dbeeb: mov    r15,rax
    0x20dbeee: mov    rdi,r15
    0x20dbef1: call   1f5b350 <GameCore::Definition::Unit::GetCombat() const@plt>
    0x20dbef6: test   eax,eax
    0x20dbef8: jle    20dbfd0
    0x20dbefe: cvtsi2ss xmm0,DWORD PTR [rbx+0x8]
    0x20dbf03: movss  DWORD PTR [rsp+0x4],xmm0
    0x20dbf09: mov    rdi,QWORD PTR [rbx+0x90]
    0x20dbf10: xor    esi,esi
    0x20dbf12: call   1f0cb90 <GameCore::Unit::Instance::GetCombat(bool) const@plt>
    0x20dbf17: xorps  xmm0,xmm0
    0x20dbf1a: cvtsi2ss xmm0,eax
    0x20dbf1e: movss  DWORD PTR [rsp],xmm0
    0x20dbf23: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x20dbf28: mov    rdi,rax
    0x20dbf2b: call   1e49ea0 <GameCore::Game::GlobalParameters::COMBAT_POWER_SCALING() const@plt>
    0x20dbf30: cvtsi2ss xmm1,DWORD PTR [rbp+0x8]
    0x20dbf35: mulss  xmm1,xmm0
    0x20dbf39: addss  xmm1,DWORD PTR [rsp]
    0x20dbf3e: movss  DWORD PTR [rsp],xmm1
    0x20dbf43: mov    rdi,r15
    0x20dbf46: call   1f5b350 <GameCore::Definition::Unit::GetCombat() const@plt>
    0x20dbf4b: xorps  xmm0,xmm0
    0x20dbf4e: cvtsi2ss xmm0,eax
    0x20dbf52: movss  xmm1,DWORD PTR [rsp]
    0x20dbf57: subss  xmm1,xmm0
    0x20dbf5b: xorps  xmm0,xmm0
    0x20dbf5e: ucomiss xmm0,xmm1
    0x20dbf61: ja     20dbfbb
    0x20dbf63: mov    rdi,QWORD PTR [rbx+0x90]
    0x20dbf6a: xor    esi,esi
    0x20dbf6c: call   1f0cb90 <GameCore::Unit::Instance::GetCombat(bool) const@plt>
    0x20dbf71: xorps  xmm0,xmm0
    0x20dbf74: cvtsi2ss xmm0,eax
    0x20dbf78: movss  DWORD PTR [rsp],xmm0
    0x20dbf7d: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x20dbf82: mov    rdi,rax
    0x20dbf85: call   1e49ea0 <GameCore::Game::GlobalParameters::COMBAT_POWER_SCALING() const@plt>
    0x20dbf8a: xorps  xmm1,xmm1
    0x20dbf8d: cvtsi2ss xmm1,DWORD PTR [rbp+0x8]
    0x20dbf92: mulss  xmm1,xmm0
    0x20dbf96: addss  xmm1,DWORD PTR [rsp]
    0x20dbf9b: movss  DWORD PTR [rsp],xmm1
    0x20dbfa0: mov    rdi,r15
    0x20dbfa3: call   1f5b350 <GameCore::Definition::Unit::GetCombat() const@plt>
    0x20dbfa8: xorps  xmm0,xmm0
    0x20dbfab: cvtsi2ss xmm0,eax
    0x20dbfaf: movss  xmm1,DWORD PTR [rsp]
    0x20dbfb4: subss  xmm1,xmm0
    0x20dbfb8: movaps xmm0,xmm1
    0x20dbfbb: mulss  xmm0,DWORD PTR [rsp+0x4]
    0x20dbfc1: cvttss2si eax,xmm0
    0x20dbfc5: add    DWORD PTR [rbx+0xc0],eax
    0x20dbfcb: jmp    20dbfd0
    0x20dbfcd: xor    r14d,r14d
    0x20dbfd0: mov    eax,r14d
    0x20dbfd3: add    rsp,0x8
    0x20dbfd7: pop    rbx
    0x20dbfd8: pop    r14
    0x20dbfda: pop    r15
    0x20dbfdc: pop    rbp
    0x20dbfdd: ret
    */
    throw "TODO: reconstruct 0x20dbea0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustAlliancePlayerStrengthEffect::AllianceStrengthData
// XP2 pending 0x20e0b40
GameCore::AI::AdjustAlliancePlayerStrengthEffect::AllianceStrengthData::AllianceStrengthData() {
    /* XP2 assembly
    0x20e0b40: push   rbx
    0x20e0b41: mov    rbx,rdi
    0x20e0b44: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20e0b49: mov    rax,QWORD PTR [rip+0x1a3bbb0]        # 3b1c700 <vtable for GameCore::AI::AdjustAlliancePlayerStrengthEffect::AllianceStrengthData+0x1087f8>
    0x20e0b50: add    rax,0x10
    0x20e0b54: mov    QWORD PTR [rbx],rax
    0x20e0b57: pop    rbx
    0x20e0b58: ret
    */
    throw "TODO: reconstruct 0x20e0b40";
}
// XP2 pending 0x20e2b10
GameCore::AI::AdjustAlliancePlayerStrengthEffect::AllianceStrengthData::~AllianceStrengthData() {
    /* XP2 assembly
    0x20e2b10: push   rbx
    0x20e2b11: mov    rbx,rdi
    0x20e2b14: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e2b19: mov    rdi,rbx
    0x20e2b1c: pop    rbx
    0x20e2b1d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e2b10";
}
#endif // XP2 scaffold
