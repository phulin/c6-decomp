
#if 0 // XP2 scaffold
// GameCore::AI::AdjustAllianceEnvoysEffect
// XP2 pending 0x20dbbc0
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustAllianceEnvoysEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20dbbc0: push   rbp
    0x20dbbc1: push   rbx
    0x20dbbc2: sub    rsp,0x58
    0x20dbbc6: xorps  xmm0,xmm0
    0x20dbbc9: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20dbbce: lea    rdi,[rsp+0x38]
    0x20dbbd3: lea    rdx,[rsp+0x10]
    0x20dbbd8: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20dbbdd: lea    rdi,[rsp+0x10]
    0x20dbbe2: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20dbbe7: lea    rsi,[rip+0xdbcfc8]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20dbbee: lea    rdi,[rsp+0x28]
    0x20dbbf3: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20dbbf8: lea    rdi,[rsp+0x8]
    0x20dbbfd: xor    esi,esi
    0x20dbbff: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20dbc04: mov    rdx,QWORD PTR [rsp+0x28]
    0x20dbc09: mov    rcx,QWORD PTR [rsp+0x30]
    0x20dbc0e: lea    rdi,[rsp+0x10]
    0x20dbc13: lea    rsi,[rsp+0x38]
    0x20dbc18: lea    r8,[rsp+0x8]
    0x20dbc1d: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20dbc22: lea    rdi,[rsp+0x10]
    0x20dbc27: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20dbc2c: mov    ebp,eax
    0x20dbc2e: test   ebp,ebp
    0x20dbc30: je     20dbc68
    0x20dbc32: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20dbc37: lea    rdx,[rip+0xd2f1aa]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20dbc3e: mov    edi,0x10
    0x20dbc43: mov    ecx,0x2222
    0x20dbc48: mov    r8d,0x33
    0x20dbc4e: xor    r9d,r9d
    0x20dbc51: mov    esi,eax
    0x20dbc53: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20dbc58: mov    rbx,rax
    0x20dbc5b: mov    rdi,rbx
    0x20dbc5e: call   1e800c0 <GameCore::AI::AdjustAllianceEnvoysEffect::AllianceEnvoysData::AllianceEnvoysData()@plt>
    0x20dbc63: mov    DWORD PTR [rbx+0x8],ebp
    0x20dbc66: jmp    20dbc6a
    0x20dbc68: xor    ebx,ebx
    0x20dbc6a: lea    rdi,[rsp+0x38]
    0x20dbc6f: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20dbc74: mov    rax,rbx
    0x20dbc77: add    rsp,0x58
    0x20dbc7b: pop    rbx
    0x20dbc7c: pop    rbp
    0x20dbc7d: ret
    0x20dbc7e: jmp    20dbc97
    0x20dbc80: mov    rbx,rax
    0x20dbc83: lea    rdi,[rsp+0x10]
    0x20dbc88: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20dbc8d: mov    rdi,rbx
    0x20dbc90: call   1f76d40 <_Unwind_Resume@plt>
    0x20dbc95: jmp    20dbc97
    0x20dbc97: mov    rbx,rax
    0x20dbc9a: lea    rdi,[rsp+0x38]
    0x20dbc9f: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20dbca4: mov    rdi,rbx
    0x20dbca7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20dbbc0";
}
// XP2 pending 0x20dbcb0
bool GameCore::AI::AdjustAllianceEnvoysEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20dbcb0: push   r15
    0x20dbcb2: push   r14
    0x20dbcb4: push   r12
    0x20dbcb6: push   rbx
    0x20dbcb7: sub    rsp,0x28
    0x20dbcbb: mov    rbx,rdx
    0x20dbcbe: mov    r14,rsi
    0x20dbcc1: test   rbx,rbx
    0x20dbcc4: je     20dbd93
    0x20dbcca: mov    al,0x1
    0x20dbccc: cmp    QWORD PTR [r14+0x80],0x0
    0x20dbcd4: je     20dbd95
    0x20dbcda: cmp    DWORD PTR [r14+0x40],0xffffffff
    0x20dbcdf: je     20dbd95
    0x20dbce5: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x20dbcea: mov    esi,DWORD PTR [r14+0x40]
    0x20dbcee: mov    rdi,rax
    0x20dbcf1: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x20dbcf6: mov    rdi,rax
    0x20dbcf9: call   1e05e60 <GameCore::Player::Instance::GetInfluence() const@plt>
    0x20dbcfe: mov    rdi,rax
    0x20dbd01: call   1e017a0 <GameCore::Player::Influence::CountTributaries() const@plt>
    0x20dbd06: imul   eax,DWORD PTR [rbx+0x8]
    0x20dbd0a: lea    r15,[rsp+0x18]
    0x20dbd0f: mov    rdi,r15
    0x20dbd12: mov    esi,eax
    0x20dbd14: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20dbd19: mov    rax,QWORD PTR [rip+0x1a2d418]        # 3b09138 <GameCore::PSEUDOYIELD_INFLUENCE-0xf75c4>
    0x20dbd20: mov    edx,DWORD PTR [rax]
    0x20dbd22: mov    rcx,QWORD PTR [r14+0x80]
    0x20dbd29: lea    rbx,[rsp+0x20]
    0x20dbd2e: mov    r8d,0xffffffff
    0x20dbd34: mov    rdi,rbx
    0x20dbd37: mov    rsi,r15
    0x20dbd3a: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x20dbd3f: lea    r15,[rsp+0x8]
    0x20dbd44: mov    rdi,r15
    0x20dbd47: mov    rsi,rbx
    0x20dbd4a: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20dbd4f: movss  xmm0,DWORD PTR [r14+0xbc]
    0x20dbd58: mov    r12,rsp
    0x20dbd5b: mov    rdi,r12
    0x20dbd5e: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20dbd63: mov    ecx,DWORD PTR [r14+0xb4]
    0x20dbd6a: mov    r8d,DWORD PTR [r14+0xb8]
    0x20dbd71: lea    rbx,[rsp+0x10]
    0x20dbd76: mov    rdi,rbx
    0x20dbd79: mov    rsi,r15
    0x20dbd7c: mov    rdx,r12
    0x20dbd7f: call   1ea41f0 <GameCore::AI::ValueManager::DiscountTimedIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int, int)@plt>
    0x20dbd84: mov    rdi,rbx
    0x20dbd87: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20dbd8c: test   eax,eax
    0x20dbd8e: setne  al
    0x20dbd91: jmp    20dbd95
    0x20dbd93: xor    eax,eax
    0x20dbd95: add    rsp,0x28
    0x20dbd99: pop    rbx
    0x20dbd9a: pop    r12
    0x20dbd9c: pop    r14
    0x20dbd9e: pop    r15
    0x20dbda0: ret
    */
    throw "TODO: reconstruct 0x20dbcb0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustAllianceEnvoysEffect::AllianceEnvoysData
// XP2 pending 0x20e0b20
GameCore::AI::AdjustAllianceEnvoysEffect::AllianceEnvoysData::AllianceEnvoysData() {
    /* XP2 assembly
    0x20e0b20: push   rbx
    0x20e0b21: mov    rbx,rdi
    0x20e0b24: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20e0b29: mov    rax,QWORD PTR [rip+0x1a2ec70]        # 3b0f7a0 <vtable for GameCore::AI::AdjustAllianceEnvoysEffect::AllianceEnvoysData+0xfb8d8>
    0x20e0b30: add    rax,0x10
    0x20e0b34: mov    QWORD PTR [rbx],rax
    0x20e0b37: pop    rbx
    0x20e0b38: ret
    */
    throw "TODO: reconstruct 0x20e0b20";
}
// XP2 pending 0x20e2af0
GameCore::AI::AdjustAllianceEnvoysEffect::AllianceEnvoysData::~AllianceEnvoysData() {
    /* XP2 assembly
    0x20e2af0: push   rbx
    0x20e2af1: mov    rbx,rdi
    0x20e2af4: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e2af9: mov    rdi,rbx
    0x20e2afc: pop    rbx
    0x20e2afd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e2af0";
}
#endif // XP2 scaffold
