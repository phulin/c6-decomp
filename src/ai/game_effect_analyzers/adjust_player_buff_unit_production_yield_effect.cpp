
#if 0 // XP2 scaffold
// GameCore::AI::AdjustPlayerBuffUnitProductionYieldEffect
// XP2 pending 0x20d38f0
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustPlayerBuffUnitProductionYieldEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20d38f0: push   rbp
    0x20d38f1: push   rbx
    0x20d38f2: sub    rsp,0x68
    0x20d38f6: xorps  xmm0,xmm0
    0x20d38f9: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20d38fe: lea    rdi,[rsp+0x48]
    0x20d3903: lea    rdx,[rsp+0x10]
    0x20d3908: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20d390d: lea    rdi,[rsp+0x10]
    0x20d3912: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d3917: lea    rsi,[rip+0xdc5298]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20d391e: lea    rdi,[rsp+0x38]
    0x20d3923: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20d3928: lea    rdi,[rsp+0x8]
    0x20d392d: xor    esi,esi
    0x20d392f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20d3934: mov    rdx,QWORD PTR [rsp+0x38]
    0x20d3939: mov    rcx,QWORD PTR [rsp+0x40]
    0x20d393e: lea    rdi,[rsp+0x10]
    0x20d3943: lea    rsi,[rsp+0x48]
    0x20d3948: lea    r8,[rsp+0x8]
    0x20d394d: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20d3952: lea    rdi,[rsp+0x10]
    0x20d3957: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20d395c: mov    ebp,eax
    0x20d395e: test   ebp,ebp
    0x20d3960: je     20d39ce
    0x20d3962: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20d3967: lea    rdx,[rip+0xd3747a]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20d396e: mov    edi,0x10
    0x20d3973: mov    ecx,0x1902
    0x20d3978: mov    r8d,0x33
    0x20d397e: xor    r9d,r9d
    0x20d3981: mov    esi,eax
    0x20d3983: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20d3988: mov    rbx,rax
    0x20d398b: mov    rdi,rbx
    0x20d398e: call   1f09520 <GameCore::AI::AdjustPlayerBuffUnitProductionYieldEffect::ProductionYieldData::ProductionYieldData()@plt>
    0x20d3993: lea    rsi,[rip+0xdc377a]        # 2e97114 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x19e4>
    0x20d399a: lea    rdi,[rsp+0x28]
    0x20d399f: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20d39a4: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x20d39a9: mov    rsi,QWORD PTR [rsp+0x28]
    0x20d39ae: mov    rdx,QWORD PTR [rsp+0x30]
    0x20d39b3: lea    rdi,[rsp+0x48]
    0x20d39b8: mov    r8d,0xffffffff
    0x20d39be: mov    rcx,rax
    0x20d39c1: call   1f04d70 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&, unsigned int) const@plt>
    0x20d39c6: mov    DWORD PTR [rbx+0x8],eax
    0x20d39c9: mov    DWORD PTR [rbx+0xc],ebp
    0x20d39cc: jmp    20d39d0
    0x20d39ce: xor    ebx,ebx
    0x20d39d0: lea    rdi,[rsp+0x48]
    0x20d39d5: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d39da: mov    rax,rbx
    0x20d39dd: add    rsp,0x68
    0x20d39e1: pop    rbx
    0x20d39e2: pop    rbp
    0x20d39e3: ret
    0x20d39e4: jmp    20d39fd
    0x20d39e6: mov    rbx,rax
    0x20d39e9: lea    rdi,[rsp+0x10]
    0x20d39ee: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d39f3: mov    rdi,rbx
    0x20d39f6: call   1f76d40 <_Unwind_Resume@plt>
    0x20d39fb: jmp    20d39fd
    0x20d39fd: mov    rbx,rax
    0x20d3a00: lea    rdi,[rsp+0x48]
    0x20d3a05: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d3a0a: mov    rdi,rbx
    0x20d3a0d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20d38f0";
}
// XP2 pending 0x20d3a20
bool GameCore::AI::AdjustPlayerBuffUnitProductionYieldEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20d3a20: push   rbp
    0x20d3a21: push   r15
    0x20d3a23: push   r14
    0x20d3a25: push   r13
    0x20d3a27: push   r12
    0x20d3a29: push   rbx
    0x20d3a2a: sub    rsp,0x58
    0x20d3a2e: mov    rbx,rdx
    0x20d3a31: mov    r15,rsi
    0x20d3a34: test   rbx,rbx
    0x20d3a37: je     20d3b5f
    0x20d3a3d: mov    ebp,DWORD PTR [rbx+0x8]
    0x20d3a40: cmp    ebp,0xffffffff
    0x20d3a43: jne    20d3a52
    0x20d3a45: mov    ebp,DWORD PTR [r15+0x64]
    0x20d3a49: cmp    ebp,0xffffffff
    0x20d3a4c: je     20d3b5f
    0x20d3a52: mov    eax,DWORD PTR [rbx+0xc]
    0x20d3a55: test   eax,eax
    0x20d3a57: jle    20d3b6a
    0x20d3a5d: mov    rdi,QWORD PTR [r15+0x80]
    0x20d3a64: test   rdi,rdi
    0x20d3a67: je     20d3b67
    0x20d3a6d: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20d3a72: cmp    eax,DWORD PTR [r15+0x40]
    0x20d3a76: jne    20d3b67
    0x20d3a7c: mov    rdi,QWORD PTR [r15+0x80]
    0x20d3a83: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x20d3a88: mov    r14,rsp
    0x20d3a8b: mov    ecx,0x1
    0x20d3a90: mov    rdi,r14
    0x20d3a93: mov    rsi,rax
    0x20d3a96: mov    edx,ebp
    0x20d3a98: call   1eba5f0 <GameCore::Player::Stats::GetYield(GameCore::YieldTypes, bool) const@plt>
    0x20d3a9d: mov    esi,DWORD PTR [rbx+0xc]
    0x20d3aa0: lea    r12,[rsp+0x10]
    0x20d3aa5: mov    rdi,r12
    0x20d3aa8: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20d3aad: lea    rbx,[rsp+0x50]
    0x20d3ab2: xor    ecx,ecx
    0x20d3ab4: mov    rdi,rbx
    0x20d3ab7: mov    rsi,r14
    0x20d3aba: mov    rdx,r12
    0x20d3abd: call   1e7c870 <FixedPointT<8u>::ScaleByPercentage(FixedPointT<8u> const&, bool*) const@plt>
    0x20d3ac2: mov    rcx,QWORD PTR [r15+0x80]
    0x20d3ac9: lea    r14,[rsp+0x48]
    0x20d3ace: mov    rdi,r14
    0x20d3ad1: mov    rsi,rbx
    0x20d3ad4: mov    edx,ebp
    0x20d3ad6: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x20d3adb: lea    rbx,[rsp+0x40]
    0x20d3ae0: movss  xmm0,DWORD PTR [rip+0xd2886c]        # 2dfc354 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xa4>
    0x20d3ae8: mov    rdi,rbx
    0x20d3aeb: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20d3af0: lea    rbp,[rsp+0x8]
    0x20d3af5: mov    rdi,rbp
    0x20d3af8: mov    rsi,r14
    0x20d3afb: mov    rdx,rbx
    0x20d3afe: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20d3b03: lea    r14,[rsp+0x38]
    0x20d3b08: mov    rdi,r14
    0x20d3b0b: mov    rsi,rbp
    0x20d3b0e: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20d3b13: movss  xmm0,DWORD PTR [r15+0xbc]
    0x20d3b1c: lea    rbp,[rsp+0x30]
    0x20d3b21: mov    rdi,rbp
    0x20d3b24: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20d3b29: mov    ecx,DWORD PTR [r15+0xb4]
    0x20d3b30: mov    r8d,DWORD PTR [r15+0xb8]
    0x20d3b37: mov    rbx,rsp
    0x20d3b3a: mov    rdi,rbx
    0x20d3b3d: mov    rsi,r14
    0x20d3b40: mov    rdx,rbp
    0x20d3b43: call   1ea41f0 <GameCore::AI::ValueManager::DiscountTimedIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int, int)@plt>
    0x20d3b48: mov    rdi,rbx
    0x20d3b4b: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20d3b50: add    DWORD PTR [r15+0xc0],eax
    0x20d3b57: mov    r14b,0x1
    0x20d3b5a: jmp    20d3d11
    0x20d3b5f: xor    r14d,r14d
    0x20d3b62: jmp    20d3d11
    0x20d3b67: mov    eax,DWORD PTR [rbx+0xc]
    0x20d3b6a: mov    r14b,0x1
    0x20d3b6d: test   eax,eax
    0x20d3b6f: jns    20d3d11
    0x20d3b75: mov    rdi,QWORD PTR [r15+0x80]
    0x20d3b7c: test   rdi,rdi
    0x20d3b7f: je     20d3b90
    0x20d3b81: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20d3b86: cmp    eax,DWORD PTR [r15+0x40]
    0x20d3b8a: je     20d3d11
    0x20d3b90: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x20d3b95: mov    esi,DWORD PTR [r15+0x40]
    0x20d3b99: mov    rdi,rax
    0x20d3b9c: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x20d3ba1: mov    rdi,rax
    0x20d3ba4: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x20d3ba9: mov    r12,rsp
    0x20d3bac: mov    ecx,0x1
    0x20d3bb1: mov    rdi,r12
    0x20d3bb4: mov    rsi,rax
    0x20d3bb7: mov    edx,ebp
    0x20d3bb9: call   1eba5f0 <GameCore::Player::Stats::GetYield(GameCore::YieldTypes, bool) const@plt>
    0x20d3bbe: mov    esi,DWORD PTR [rbx+0xc]
    0x20d3bc1: lea    r13,[rsp+0x10]
    0x20d3bc6: mov    rdi,r13
    0x20d3bc9: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20d3bce: lea    rbx,[rsp+0x28]
    0x20d3bd3: xor    ecx,ecx
    0x20d3bd5: mov    rdi,rbx
    0x20d3bd8: mov    rsi,r12
    0x20d3bdb: mov    rdx,r13
    0x20d3bde: call   1e7c870 <FixedPointT<8u>::ScaleByPercentage(FixedPointT<8u> const&, bool*) const@plt>
    0x20d3be3: mov    rcx,QWORD PTR [r15+0x80]
    0x20d3bea: lea    rdi,[rsp+0x8]
    0x20d3bef: mov    rsi,rbx
    0x20d3bf2: mov    edx,ebp
    0x20d3bf4: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x20d3bf9: mov    rdi,QWORD PTR [r15+0x80]
    0x20d3c00: test   rdi,rdi
    0x20d3c03: je     20d3c82
    0x20d3c05: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x20d3c0a: mov    esi,DWORD PTR [r15+0x40]
    0x20d3c0e: mov    rdi,rax
    0x20d3c11: call   1fb8b98 <GameCore::Player::Diplomacy::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x20d3c16: test   al,al
    0x20d3c18: je     20d3c82
    0x20d3c1a: mov    rdi,QWORD PTR [r15+0x80]
    0x20d3c21: test   rdi,rdi
    0x20d3c24: je     20d3c8f
    0x20d3c26: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x20d3c2b: xor    ebx,ebx
    0x20d3c2d: cmp    ebp,0x2
    0x20d3c30: setne  bl
    0x20d3c33: mov    esi,0xffffffff
    0x20d3c38: mov    rdi,rax
    0x20d3c3b: mov    edx,ebx
    0x20d3c3d: call   1ee8610 <GameCore::Player::Stats::GetMilitaryStrength(GameCore::DomainTypes, bool) const@plt>
    0x20d3c42: mov    ebp,eax
    0x20d3c44: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x20d3c49: mov    esi,DWORD PTR [r15+0x40]
    0x20d3c4d: mov    rdi,rax
    0x20d3c50: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x20d3c55: mov    rdi,rax
    0x20d3c58: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x20d3c5d: mov    esi,0xffffffff
    0x20d3c62: mov    rdi,rax
    0x20d3c65: mov    edx,ebx
    0x20d3c67: call   1ee8610 <GameCore::Player::Stats::GetMilitaryStrength(GameCore::DomainTypes, bool) const@plt>
    0x20d3c6c: cmp    ebp,eax
    0x20d3c6e: jle    20d3c8f
    0x20d3c70: mov    rbx,rsp
    0x20d3c73: mov    esi,0x2
    0x20d3c78: mov    rdi,rbx
    0x20d3c7b: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20d3c80: jmp    20d3ca2
    0x20d3c82: mov    rbx,rsp
    0x20d3c85: movss  xmm0,DWORD PTR [rip+0xd37147]        # 2e0add4 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x34>
    0x20d3c8d: jmp    20d3c9a
    0x20d3c8f: mov    rbx,rsp
    0x20d3c92: movss  xmm0,DWORD PTR [rip+0xd26fca]        # 2dfac64 <_fini+0xc90>
    0x20d3c9a: mov    rdi,rbx
    0x20d3c9d: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20d3ca2: lea    rdi,[rsp+0x8]
    0x20d3ca7: mov    rsi,rbx
    0x20d3caa: call   1f43590 <FixedPointT<8u>::operator*=(FixedPointT<8u> const&)@plt>
    0x20d3caf: lea    r12,[rsp+0x20]
    0x20d3cb4: lea    rsi,[rsp+0x8]
    0x20d3cb9: mov    rdi,r12
    0x20d3cbc: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20d3cc1: movss  xmm0,DWORD PTR [r15+0xbc]
    0x20d3cca: lea    rbp,[rsp+0x18]
    0x20d3ccf: mov    rdi,rbp
    0x20d3cd2: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20d3cd7: mov    ecx,DWORD PTR [r15+0xb4]
    0x20d3cde: mov    r8d,DWORD PTR [r15+0xb8]
    0x20d3ce5: mov    rbx,rsp
    0x20d3ce8: mov    rdi,rbx
    0x20d3ceb: mov    rsi,r12
    0x20d3cee: mov    rdx,rbp
    0x20d3cf1: call   1ea41f0 <GameCore::AI::ValueManager::DiscountTimedIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int, int)@plt>
    0x20d3cf6: mov    rdi,rbx
    0x20d3cf9: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20d3cfe: mov    ecx,DWORD PTR [r15+0xc0]
    0x20d3d05: cmp    ecx,eax
    0x20d3d07: cmovl  ecx,eax
    0x20d3d0a: mov    DWORD PTR [r15+0xc0],ecx
    0x20d3d11: mov    eax,r14d
    0x20d3d14: add    rsp,0x58
    0x20d3d18: pop    rbx
    0x20d3d19: pop    r12
    0x20d3d1b: pop    r13
    0x20d3d1d: pop    r14
    0x20d3d1f: pop    r15
    0x20d3d21: pop    rbp
    0x20d3d22: ret
    */
    throw "TODO: reconstruct 0x20d3a20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustPlayerBuffUnitProductionYieldEffect::ProductionYieldData
// XP2 pending 0x20dfda0
GameCore::AI::AdjustPlayerBuffUnitProductionYieldEffect::ProductionYieldData::ProductionYieldData() {
    /* XP2 assembly
    0x20dfda0: push   rbx
    0x20dfda1: mov    rbx,rdi
    0x20dfda4: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20dfda9: mov    rax,QWORD PTR [rip+0x1a3b298]        # 3b1b048 <vtable for GameCore::AI::AdjustPlayerBuffUnitProductionYieldEffect::ProductionYieldData+0x107e80>
    0x20dfdb0: add    rax,0x10
    0x20dfdb4: mov    QWORD PTR [rbx],rax
    0x20dfdb7: pop    rbx
    0x20dfdb8: ret
    */
    throw "TODO: reconstruct 0x20dfda0";
}
// XP2 pending 0x20e1fc0
GameCore::AI::AdjustPlayerBuffUnitProductionYieldEffect::ProductionYieldData::~ProductionYieldData() {
    /* XP2 assembly
    0x20e1fc0: push   rbx
    0x20e1fc1: mov    rbx,rdi
    0x20e1fc4: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e1fc9: mov    rdi,rbx
    0x20e1fcc: pop    rbx
    0x20e1fcd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e1fc0";
}
#endif // XP2 scaffold
