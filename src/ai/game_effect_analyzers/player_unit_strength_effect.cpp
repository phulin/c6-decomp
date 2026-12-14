
#if 0 // XP2 scaffold
// GameCore::AI::PlayerUnitStrengthEffect
// XP2 pending 0x20ca9d0
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::PlayerUnitStrengthEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20ca9d0: push   rbp
    0x20ca9d1: push   rbx
    0x20ca9d2: sub    rsp,0x58
    0x20ca9d6: xorps  xmm0,xmm0
    0x20ca9d9: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20ca9de: lea    rdi,[rsp+0x38]
    0x20ca9e3: lea    rdx,[rsp+0x10]
    0x20ca9e8: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20ca9ed: lea    rdi,[rsp+0x10]
    0x20ca9f2: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20ca9f7: lea    rsi,[rip+0xdce1b8]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20ca9fe: lea    rdi,[rsp+0x28]
    0x20caa03: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20caa08: lea    rdi,[rsp+0x8]
    0x20caa0d: xor    esi,esi
    0x20caa0f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20caa14: mov    rdx,QWORD PTR [rsp+0x28]
    0x20caa19: mov    rcx,QWORD PTR [rsp+0x30]
    0x20caa1e: lea    rdi,[rsp+0x10]
    0x20caa23: lea    rsi,[rsp+0x38]
    0x20caa28: lea    r8,[rsp+0x8]
    0x20caa2d: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20caa32: lea    rdi,[rsp+0x10]
    0x20caa37: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20caa3c: mov    ebp,eax
    0x20caa3e: test   ebp,ebp
    0x20caa40: je     20caa78
    0x20caa42: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20caa47: lea    rdx,[rip+0xd4039a]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20caa4e: mov    edi,0x10
    0x20caa53: mov    ecx,0xfcd
    0x20caa58: mov    r8d,0x33
    0x20caa5e: xor    r9d,r9d
    0x20caa61: mov    esi,eax
    0x20caa63: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20caa68: mov    rbx,rax
    0x20caa6b: mov    rdi,rbx
    0x20caa6e: call   1ebaf30 <GameCore::AI::PlayerUnitStrengthEffect::UnitCombatStrengthData::UnitCombatStrengthData()@plt>
    0x20caa73: mov    DWORD PTR [rbx+0x8],ebp
    0x20caa76: jmp    20caa7a
    0x20caa78: xor    ebx,ebx
    0x20caa7a: lea    rdi,[rsp+0x38]
    0x20caa7f: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20caa84: mov    rax,rbx
    0x20caa87: add    rsp,0x58
    0x20caa8b: pop    rbx
    0x20caa8c: pop    rbp
    0x20caa8d: ret
    0x20caa8e: jmp    20caaa7
    0x20caa90: mov    rbx,rax
    0x20caa93: lea    rdi,[rsp+0x10]
    0x20caa98: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20caa9d: mov    rdi,rbx
    0x20caaa0: call   1f76d40 <_Unwind_Resume@plt>
    0x20caaa5: jmp    20caaa7
    0x20caaa7: mov    rbx,rax
    0x20caaaa: lea    rdi,[rsp+0x38]
    0x20caaaf: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20caab4: mov    rdi,rbx
    0x20caab7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20ca9d0";
}
// XP2 pending 0x20caac0
bool GameCore::AI::PlayerUnitStrengthEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20caac0: push   rbp
    0x20caac1: push   r15
    0x20caac3: push   r14
    0x20caac5: push   rbx
    0x20caac6: push   rax
    0x20caac7: mov    rbp,rdx
    0x20caaca: mov    rbx,rsi
    0x20caacd: test   rbp,rbp
    0x20caad0: je     20cac03
    0x20caad6: mov    r14b,0x1
    0x20caad9: cmp    QWORD PTR [rbx+0x90],0x0
    0x20caae1: je     20cac06
    0x20caae7: cmp    DWORD PTR [rbx+0x5c],0xffffffff
    0x20caaeb: je     20cac06
    0x20caaf1: cmp    DWORD PTR [rbx+0x8],0x0
    0x20caaf5: jle    20cac06
    0x20caafb: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x20cab00: mov    esi,DWORD PTR [rbx+0x5c]
    0x20cab03: mov    rdi,rax
    0x20cab06: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x20cab0b: mov    r15,rax
    0x20cab0e: mov    rdi,r15
    0x20cab11: call   1f5b350 <GameCore::Definition::Unit::GetCombat() const@plt>
    0x20cab16: test   eax,eax
    0x20cab18: jle    20cac06
    0x20cab1e: cvtsi2ss xmm0,DWORD PTR [rbx+0x8]
    0x20cab23: movss  DWORD PTR [rsp+0x4],xmm0
    0x20cab29: mov    rdi,QWORD PTR [rbx+0x90]
    0x20cab30: xor    esi,esi
    0x20cab32: call   1f0cb90 <GameCore::Unit::Instance::GetCombat(bool) const@plt>
    0x20cab37: xorps  xmm0,xmm0
    0x20cab3a: cvtsi2ss xmm0,eax
    0x20cab3e: movss  DWORD PTR [rsp],xmm0
    0x20cab43: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x20cab48: mov    rdi,rax
    0x20cab4b: call   1e49ea0 <GameCore::Game::GlobalParameters::COMBAT_POWER_SCALING() const@plt>
    0x20cab50: cvtsi2ss xmm1,DWORD PTR [rbp+0x8]
    0x20cab55: mulss  xmm1,xmm0
    0x20cab59: addss  xmm1,DWORD PTR [rsp]
    0x20cab5e: movss  DWORD PTR [rsp],xmm1
    0x20cab63: mov    rdi,r15
    0x20cab66: call   1f5b350 <GameCore::Definition::Unit::GetCombat() const@plt>
    0x20cab6b: xorps  xmm0,xmm0
    0x20cab6e: cvtsi2ss xmm0,eax
    0x20cab72: movss  xmm1,DWORD PTR [rsp]
    0x20cab77: subss  xmm1,xmm0
    0x20cab7b: xorps  xmm0,xmm0
    0x20cab7e: ucomiss xmm0,xmm1
    0x20cab81: ja     20cabdb
    0x20cab83: mov    rdi,QWORD PTR [rbx+0x90]
    0x20cab8a: xor    esi,esi
    0x20cab8c: call   1f0cb90 <GameCore::Unit::Instance::GetCombat(bool) const@plt>
    0x20cab91: xorps  xmm0,xmm0
    0x20cab94: cvtsi2ss xmm0,eax
    0x20cab98: movss  DWORD PTR [rsp],xmm0
    0x20cab9d: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x20caba2: mov    rdi,rax
    0x20caba5: call   1e49ea0 <GameCore::Game::GlobalParameters::COMBAT_POWER_SCALING() const@plt>
    0x20cabaa: xorps  xmm1,xmm1
    0x20cabad: cvtsi2ss xmm1,DWORD PTR [rbp+0x8]
    0x20cabb2: mulss  xmm1,xmm0
    0x20cabb6: addss  xmm1,DWORD PTR [rsp]
    0x20cabbb: movss  DWORD PTR [rsp],xmm1
    0x20cabc0: mov    rdi,r15
    0x20cabc3: call   1f5b350 <GameCore::Definition::Unit::GetCombat() const@plt>
    0x20cabc8: xorps  xmm0,xmm0
    0x20cabcb: cvtsi2ss xmm0,eax
    0x20cabcf: movss  xmm1,DWORD PTR [rsp]
    0x20cabd4: subss  xmm1,xmm0
    0x20cabd8: movaps xmm0,xmm1
    0x20cabdb: mulss  xmm0,DWORD PTR [rsp+0x4]
    0x20cabe1: cvttss2si eax,xmm0
    0x20cabe5: cmp    eax,0xb
    0x20cabe8: mov    ecx,0xa
    0x20cabed: cmovl  ecx,eax
    0x20cabf0: mov    eax,DWORD PTR [rbx+0xc0]
    0x20cabf6: cmp    eax,ecx
    0x20cabf8: cmovge ecx,eax
    0x20cabfb: mov    DWORD PTR [rbx+0xc0],ecx
    0x20cac01: jmp    20cac06
    0x20cac03: xor    r14d,r14d
    0x20cac06: mov    eax,r14d
    0x20cac09: add    rsp,0x8
    0x20cac0d: pop    rbx
    0x20cac0e: pop    r14
    0x20cac10: pop    r15
    0x20cac12: pop    rbp
    0x20cac13: ret
    */
    throw "TODO: reconstruct 0x20caac0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlayerUnitStrengthEffect::UnitCombatStrengthData
// XP2 pending 0x20debe0
GameCore::AI::PlayerUnitStrengthEffect::UnitCombatStrengthData::UnitCombatStrengthData() {
    /* XP2 assembly
    0x20debe0: push   rbx
    0x20debe1: mov    rbx,rdi
    0x20debe4: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20debe9: mov    rax,QWORD PTR [rip+0x1a2e838]        # 3b0d428 <vtable for GameCore::AI::PlayerUnitStrengthEffect::UnitCombatStrengthData+0xfafa0>
    0x20debf0: add    rax,0x10
    0x20debf4: mov    QWORD PTR [rbx],rax
    0x20debf7: pop    rbx
    0x20debf8: ret
    */
    throw "TODO: reconstruct 0x20debe0";
}
// XP2 pending 0x20e17b0
GameCore::AI::PlayerUnitStrengthEffect::UnitCombatStrengthData::~UnitCombatStrengthData() {
    /* XP2 assembly
    0x20e17b0: push   rbx
    0x20e17b1: mov    rbx,rdi
    0x20e17b4: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e17b9: mov    rdi,rbx
    0x20e17bc: pop    rbx
    0x20e17bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e17b0";
}
#endif // XP2 scaffold
