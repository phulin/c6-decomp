
#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityFreePowerEffect
// XP2 pending 0x20c0c50
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustCityFreePowerEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20c0c50: push   rbp
    0x20c0c51: push   rbx
    0x20c0c52: sub    rsp,0x58
    0x20c0c56: xorps  xmm0,xmm0
    0x20c0c59: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20c0c5e: lea    rdi,[rsp+0x38]
    0x20c0c63: lea    rdx,[rsp+0x10]
    0x20c0c68: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20c0c6d: lea    rdi,[rsp+0x10]
    0x20c0c72: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c0c77: lea    rsi,[rip+0xdd7f38]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20c0c7e: lea    rdi,[rsp+0x28]
    0x20c0c83: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20c0c88: lea    rdi,[rsp+0x8]
    0x20c0c8d: xor    esi,esi
    0x20c0c8f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c0c94: mov    rdx,QWORD PTR [rsp+0x28]
    0x20c0c99: mov    rcx,QWORD PTR [rsp+0x30]
    0x20c0c9e: lea    rdi,[rsp+0x10]
    0x20c0ca3: lea    rsi,[rsp+0x38]
    0x20c0ca8: lea    r8,[rsp+0x8]
    0x20c0cad: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20c0cb2: lea    rdi,[rsp+0x10]
    0x20c0cb7: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c0cbc: mov    ebp,eax
    0x20c0cbe: test   ebp,ebp
    0x20c0cc0: je     20c0cf8
    0x20c0cc2: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20c0cc7: lea    rdx,[rip+0xd4a11a]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20c0cce: mov    edi,0x10
    0x20c0cd3: mov    ecx,0x532
    0x20c0cd8: mov    r8d,0x33
    0x20c0cde: xor    r9d,r9d
    0x20c0ce1: mov    esi,eax
    0x20c0ce3: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20c0ce8: mov    rbx,rax
    0x20c0ceb: mov    rdi,rbx
    0x20c0cee: call   1fb5190 <GameCore::AI::AdjustCityFreePowerEffect::FreePowerData::FreePowerData()@plt>
    0x20c0cf3: mov    DWORD PTR [rbx+0x8],ebp
    0x20c0cf6: jmp    20c0cfa
    0x20c0cf8: xor    ebx,ebx
    0x20c0cfa: lea    rdi,[rsp+0x38]
    0x20c0cff: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c0d04: mov    rax,rbx
    0x20c0d07: add    rsp,0x58
    0x20c0d0b: pop    rbx
    0x20c0d0c: pop    rbp
    0x20c0d0d: ret
    0x20c0d0e: jmp    20c0d27
    0x20c0d10: mov    rbx,rax
    0x20c0d13: lea    rdi,[rsp+0x10]
    0x20c0d18: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c0d1d: mov    rdi,rbx
    0x20c0d20: call   1f76d40 <_Unwind_Resume@plt>
    0x20c0d25: jmp    20c0d27
    0x20c0d27: mov    rbx,rax
    0x20c0d2a: lea    rdi,[rsp+0x38]
    0x20c0d2f: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c0d34: mov    rdi,rbx
    0x20c0d37: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20c0c50";
}
// XP2 pending 0x20c0d40
bool GameCore::AI::AdjustCityFreePowerEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20c0d40: push   rbp
    0x20c0d41: push   r15
    0x20c0d43: push   r14
    0x20c0d45: push   r13
    0x20c0d47: push   r12
    0x20c0d49: push   rbx
    0x20c0d4a: sub    rsp,0x18
    0x20c0d4e: mov    rbx,rsi
    0x20c0d51: test   rdx,rdx
    0x20c0d54: je     20c0dbf
    0x20c0d56: mov    rbp,QWORD PTR [rbx+0x80]
    0x20c0d5d: test   rbp,rbp
    0x20c0d60: je     20c0dbf
    0x20c0d62: mov    r15,QWORD PTR [rbx+0x70]
    0x20c0d66: mov    r14b,0x1
    0x20c0d69: test   r15,r15
    0x20c0d6c: je     20c0dc2
    0x20c0d6e: mov    r12d,DWORD PTR [rdx+0x8]
    0x20c0d72: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20c0d7a: lea    rdi,[rsp+0x8]
    0x20c0d7f: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20c0d84: mov    r9d,DWORD PTR [rbx+0xb4]
    0x20c0d8b: mov    eax,DWORD PTR [rbx+0xb8]
    0x20c0d91: mov    DWORD PTR [rsp],eax
    0x20c0d94: lea    r13,[rsp+0x10]
    0x20c0d99: mov    rdi,r13
    0x20c0d9c: mov    rsi,rbp
    0x20c0d9f: mov    rdx,r15
    0x20c0da2: mov    ecx,r12d
    0x20c0da5: lea    r8,[rsp+0x8]
    0x20c0daa: call   1ea76c0 <GameCore::AI::ValueManager::PowerValue(GameCore::Player::Instance const&, GameCore::City::Instance const&, int, FixedPointT<8u>, int, int)@plt>
    0x20c0daf: mov    rdi,r13
    0x20c0db2: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c0db7: add    DWORD PTR [rbx+0xc0],eax
    0x20c0dbd: jmp    20c0dc2
    0x20c0dbf: xor    r14d,r14d
    0x20c0dc2: mov    eax,r14d
    0x20c0dc5: add    rsp,0x18
    0x20c0dc9: pop    rbx
    0x20c0dca: pop    r12
    0x20c0dcc: pop    r13
    0x20c0dce: pop    r14
    0x20c0dd0: pop    r15
    0x20c0dd2: pop    rbp
    0x20c0dd3: ret
    */
    throw "TODO: reconstruct 0x20c0d40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityFreePowerEffect::FreePowerData
// XP2 pending 0x20ddc80
GameCore::AI::AdjustCityFreePowerEffect::FreePowerData::FreePowerData() {
    /* XP2 assembly
    0x20ddc80: push   rbx
    0x20ddc81: mov    rbx,rdi
    0x20ddc84: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20ddc89: mov    rax,QWORD PTR [rip+0x1a420b8]        # 3b1fd48 <vtable for GameCore::AI::AdjustCityFreePowerEffect::FreePowerData+0x10e880>
    0x20ddc90: add    rax,0x10
    0x20ddc94: mov    QWORD PTR [rbx],rax
    0x20ddc97: pop    rbx
    0x20ddc98: ret
    */
    throw "TODO: reconstruct 0x20ddc80";
}
// XP2 pending 0x20e0f50
GameCore::AI::AdjustCityFreePowerEffect::FreePowerData::~FreePowerData() {
    /* XP2 assembly
    0x20e0f50: push   rbx
    0x20e0f51: mov    rbx,rdi
    0x20e0f54: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e0f59: mov    rdi,rbx
    0x20e0f5c: pop    rbx
    0x20e0f5d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e0f50";
}
#endif // XP2 scaffold
