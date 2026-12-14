
#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerEnvironment
// XP2 pending 0x237ddb0
GameEffects::Requirements::PlayerEnvironment::~PlayerEnvironment() {
    /* XP2 assembly
    0x237ddb0: push   r15
    0x237ddb2: push   r14
    0x237ddb4: push   rbx
    0x237ddb5: mov    rbx,rdi
    0x237ddb8: mov    rax,QWORD PTR [rip+0x1795911]        # 3b136d0 <vtable for GameEffects::Requirements::PlayerEnvironment+0xe7880>
    0x237ddbf: add    rax,0x10
    0x237ddc3: mov    QWORD PTR [rbx],rax
    0x237ddc6: lea    r14,[rbx+0xa0]
    0x237ddcd: mov    rdi,r14
    0x237ddd0: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x237ddd5: mov    rdi,r14
    0x237ddd8: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x237dddd: mov    rdi,rbx
    0x237dde0: pop    rbx
    0x237dde1: pop    r14
    0x237dde3: pop    r15
    0x237dde5: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x237ddea: mov    r15,rax
    0x237dded: mov    rdi,r14
    0x237ddf0: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x237ddf5: mov    rdi,rbx
    0x237ddf8: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x237ddfd: mov    rdi,r15
    0x237de00: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x237ddb0";
}
// XP2 pending 0x237de10
GameEffects::Requirements::PlayerEnvironment::~PlayerEnvironment() {
    /* XP2 assembly
    0x237de10: push   rbx
    0x237de11: mov    rbx,rdi
    0x237de14: call   1e74fc0 <GameEffects::Requirements::PlayerEnvironment::~PlayerEnvironment()@plt>
    0x237de19: mov    rdi,rbx
    0x237de1c: pop    rbx
    0x237de1d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x237de10";
}
// XP2 pending 0x237db30
void GameEffects::Requirements::PlayerEnvironment::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x237db30: ret
    */
    throw "TODO: reconstruct 0x237db30";
}
// XP2 pending 0x237db40
bool GameEffects::Requirements::PlayerEnvironment::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    /* XP2 assembly
    0x237db40: push   r15
    0x237db42: push   r14
    0x237db44: push   rbx
    0x237db45: sub    rsp,0xc0
    0x237db4c: mov    r14,rdi
    0x237db4f: lea    rdi,[rsp+0x20]
    0x237db54: call   1e2fde0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::RequirementParameters const&)@plt>
    0x237db59: lea    rsi,[rip+0xb1e831]        # 2e9c391 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x6c61>
    0x237db60: lea    rdi,[rsp+0x80]
    0x237db68: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x237db6d: lea    rdi,[rsp+0x8]
    0x237db72: mov    esi,0x5
    0x237db77: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x237db7c: mov    rdx,QWORD PTR [rsp+0x80]
    0x237db84: mov    rcx,QWORD PTR [rsp+0x88]
    0x237db8c: lea    rdi,[rsp+0x10]
    0x237db91: lea    rsi,[rsp+0x20]
    0x237db96: lea    r8,[rsp+0x8]
    0x237db9b: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x237dba0: lea    rdi,[rsp+0x10]
    0x237dba5: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x237dbaa: mov    DWORD PTR [r14+0x88],eax
    0x237dbb1: lea    rsi,[rip+0xb1e7f2]        # 2e9c3aa <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x6c7a>
    0x237dbb8: lea    rdi,[rsp+0x70]
    0x237dbbd: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x237dbc2: lea    rdi,[rsp+0x8]
    0x237dbc7: mov    esi,0x5
    0x237dbcc: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x237dbd1: mov    rdx,QWORD PTR [rsp+0x70]
    0x237dbd6: mov    rcx,QWORD PTR [rsp+0x78]
    0x237dbdb: lea    rdi,[rsp+0x10]
    0x237dbe0: lea    rsi,[rsp+0x20]
    0x237dbe5: lea    r8,[rsp+0x8]
    0x237dbea: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x237dbef: lea    rdi,[rsp+0x10]
    0x237dbf4: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x237dbf9: mov    DWORD PTR [r14+0x8c],eax
    0x237dc00: lea    rsi,[rip+0xb1c2ca]        # 2e99ed1 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x47a1>
    0x237dc07: lea    rdi,[rsp+0x60]
    0x237dc0c: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x237dc11: lea    rdi,[rsp+0x8]
    0x237dc16: mov    esi,0x5
    0x237dc1b: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x237dc20: mov    rdx,QWORD PTR [rsp+0x60]
    0x237dc25: mov    rcx,QWORD PTR [rsp+0x68]
    0x237dc2a: lea    rdi,[rsp+0x10]
    0x237dc2f: lea    rsi,[rsp+0x20]
    0x237dc34: lea    r8,[rsp+0x8]
    0x237dc39: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x237dc3e: lea    rdi,[rsp+0x10]
    0x237dc43: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x237dc48: mov    DWORD PTR [r14+0x90],eax
    0x237dc4f: lea    rsi,[rip+0xb1e4e8]        # 2e9c13e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x6a0e>
    0x237dc56: lea    rdi,[rsp+0x50]
    0x237dc5b: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x237dc60: lea    rdi,[rsp+0x8]
    0x237dc65: mov    esi,0x32
    0x237dc6a: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x237dc6f: mov    rdx,QWORD PTR [rsp+0x50]
    0x237dc74: mov    rcx,QWORD PTR [rsp+0x58]
    0x237dc79: lea    rdi,[rsp+0x10]
    0x237dc7e: lea    rsi,[rsp+0x20]
    0x237dc83: lea    r8,[rsp+0x8]
    0x237dc88: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x237dc8d: lea    rdi,[rsp+0x10]
    0x237dc92: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x237dc97: mov    DWORD PTR [r14+0x94],eax
    0x237dc9e: lea    rsi,[rip+0xb1e4ad]        # 2e9c152 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x6a22>
    0x237dca5: lea    rdi,[rsp+0x40]
    0x237dcaa: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x237dcaf: mov    rsi,QWORD PTR [rsp+0x40]
    0x237dcb4: mov    rdx,QWORD PTR [rsp+0x48]
    0x237dcb9: lea    rdi,[rsp+0x20]
    0x237dcbe: xor    ecx,ecx
    0x237dcc0: call   1f73f40 <GameEffects::ArgumentProcessor::GetBooleanValue(eastl::basic_string_view<char>, bool) const@plt>
    0x237dcc5: mov    BYTE PTR [r14+0x98],al
    0x237dccc: call   1e3b090 <GameEffects::Instance::GetSignals()@plt>
    0x237dcd1: mov    rbx,rax
    0x237dcd4: lea    r15,[rsp+0x90]
    0x237dcdc: mov    rdi,r15
    0x237dcdf: mov    rsi,r14
    0x237dce2: call   237dd90 <std::__1::function<void (GameCore::Player::Instance*)>::function<GameEffects::Requirements::PlayerEnvironment::OnInitialize(GameEffects::RequirementParameters const&)::$_137, void>(GameEffects::Requirements::PlayerEnvironment::OnInitialize(GameEffects::RequirementParameters const&)::$_137)>
    0x237dce7: lea    rsi,[rbx+0x990]
    0x237dcee: lea    rdi,[rsp+0x10]
    0x237dcf3: mov    rdx,r15
    0x237dcf6: call   1f5dc00 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Player::Instance*)>)@plt>
    0x237dcfb: add    r14,0xa0
    0x237dd02: lea    rsi,[rsp+0x10]
    0x237dd07: mov    rdi,r14
    0x237dd0a: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x237dd0f: lea    rdi,[rsp+0x10]
    0x237dd14: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x237dd19: lea    rdi,[rsp+0x90]
    0x237dd21: call   1e855e0 <std::__1::function<void (GameCore::Player::Instance*)>::~function()@plt>
    0x237dd26: lea    rdi,[rsp+0x20]
    0x237dd2b: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x237dd30: mov    al,0x1
    0x237dd32: add    rsp,0xc0
    0x237dd39: pop    rbx
    0x237dd3a: pop    r14
    0x237dd3c: pop    r15
    0x237dd3e: ret
    0x237dd3f: mov    rbx,rax
    0x237dd42: lea    rdi,[rsp+0x10]
    0x237dd47: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x237dd4c: jmp    237dd51
    0x237dd4e: mov    rbx,rax
    0x237dd51: lea    rdi,[rsp+0x90]
    0x237dd59: call   1e855e0 <std::__1::function<void (GameCore::Player::Instance*)>::~function()@plt>
    0x237dd5e: jmp    237dd73
    0x237dd60: jmp    237dd70
    0x237dd62: jmp    237dd70
    0x237dd64: jmp    237dd70
    0x237dd66: jmp    237dd70
    0x237dd68: jmp    237dd70
    0x237dd6a: jmp    237dd70
    0x237dd6c: jmp    237dd70
    0x237dd6e: jmp    237dd70
    0x237dd70: mov    rbx,rax
    0x237dd73: lea    rdi,[rsp+0x20]
    0x237dd78: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x237dd7d: mov    rdi,rbx
    0x237dd80: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x237db40";
}
// XP2 pending 0x237de30
GameEffects::RequirementState GameEffects::Requirements::PlayerEnvironment::Test() {
    /* XP2 assembly
    0x237de30: push   rbp
    0x237de31: push   r15
    0x237de33: push   r14
    0x237de35: push   r13
    0x237de37: push   r12
    0x237de39: push   rbx
    0x237de3a: push   rax
    0x237de3b: mov    r13,rdi
    0x237de3e: call   1e0c690 <GameEffects::Requirements::SimpleRequirement::GetContext() const@plt>
    0x237de43: mov    rdi,QWORD PTR [rax]
    0x237de46: call   1eafba0 <GameEffects::IPlayerInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IPlayerInterface>()@plt>
    0x237de4b: mov    rcx,QWORD PTR [rax]
    0x237de4e: mov    rdi,rax
    0x237de51: call   QWORD PTR [rcx+0x8]
    0x237de54: mov    r14,rax
    0x237de57: mov    rdi,r13
    0x237de5a: call   1f74420 <GameEffects::Requirements::SimpleRequirement::GetSubject() const@plt>
    0x237de5f: mov    rdi,QWORD PTR [rax]
    0x237de62: call   1eafba0 <GameEffects::IPlayerInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IPlayerInterface>()@plt>
    0x237de67: mov    rcx,QWORD PTR [rax]
    0x237de6a: mov    rdi,rax
    0x237de6d: call   QWORD PTR [rcx+0x8]
    0x237de70: mov    r15,rax
    0x237de73: mov    rdi,r14
    0x237de76: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x237de7b: mov    ebp,eax
    0x237de7d: mov    rdi,r15
    0x237de80: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x237de85: mov    ecx,eax
    0x237de87: mov    eax,0x1
    0x237de8c: cmp    ebp,ecx
    0x237de8e: je     237df29
    0x237de94: mov    rdi,r14
    0x237de97: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x237de9c: mov    rbp,rax
    0x237de9f: mov    rdi,r15
    0x237dea2: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x237dea7: mov    rdi,rbp
    0x237deaa: mov    esi,eax
    0x237deac: call   1f04860 <GameCore::Player::Stats::GetMetOtherPlayerPlotFeatureRemovedCount(GameCore::PlayerTypes) const@plt>
    0x237deb1: mov    ebp,eax
    0x237deb3: imul   ebp,DWORD PTR [r13+0x88]
    0x237debb: mov    rdi,r14
    0x237debe: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x237dec3: mov    r12,rax
    0x237dec6: mov    rdi,r15
    0x237dec9: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x237dece: mov    rdi,r12
    0x237ded1: mov    esi,eax
    0x237ded3: call   1e24410 <GameCore::Player::Stats::GetMetOtherPlayerParkConstructedCount(GameCore::PlayerTypes) const@plt>
    0x237ded8: mov    ebx,eax
    0x237deda: imul   ebx,DWORD PTR [r13+0x8c]
    0x237dee2: sub    ebx,ebp
    0x237dee4: mov    rdi,r14
    0x237dee7: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x237deec: mov    rbp,rax
    0x237deef: mov    rdi,r15
    0x237def2: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x237def7: mov    rdi,rbp
    0x237defa: mov    esi,eax
    0x237defc: call   1e49f60 <GameCore::Player::Stats::GetMetOtherPlayerPlacedForestCount(GameCore::PlayerTypes) const@plt>
    0x237df01: mov    ecx,eax
    0x237df03: imul   ecx,DWORD PTR [r13+0x90]
    0x237df0b: add    ecx,ebx
    0x237df0d: cmp    BYTE PTR [r13+0x98],0x0
    0x237df15: mov    edx,DWORD PTR [r13+0x94]
    0x237df1c: je     237df38
    0x237df1e: xor    eax,eax
    0x237df20: cmp    ecx,edx
    0x237df22: jl     237df29
    0x237df24: mov    eax,0x1
    0x237df29: add    rsp,0x8
    0x237df2d: pop    rbx
    0x237df2e: pop    r12
    0x237df30: pop    r13
    0x237df32: pop    r14
    0x237df34: pop    r15
    0x237df36: pop    rbp
    0x237df37: ret
    0x237df38: xor    eax,eax
    0x237df3a: cmp    ecx,edx
    0x237df3c: jle    237df24
    0x237df3e: jmp    237df29
    */
    throw "TODO: reconstruct 0x237de30";
}
// XP2 pending 0x237df40
void GameEffects::Requirements::PlayerEnvironment::OnTurnStarted(const GameEffects::PlayerReference player) {
    /* XP2 assembly
    0x237df40: push   rbp
    0x237df41: push   r14
    0x237df43: push   rbx
    0x237df44: mov    r14,rsi
    0x237df47: mov    rbx,rdi
    0x237df4a: call   1e0c690 <GameEffects::Requirements::SimpleRequirement::GetContext() const@plt>
    0x237df4f: mov    rdi,QWORD PTR [rax]
    0x237df52: call   1eafba0 <GameEffects::IPlayerInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IPlayerInterface>()@plt>
    0x237df57: mov    rcx,QWORD PTR [rax]
    0x237df5a: mov    rdi,rax
    0x237df5d: call   QWORD PTR [rcx+0x8]
    0x237df60: mov    rdi,rax
    0x237df63: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x237df68: mov    ebp,eax
    0x237df6a: mov    rdi,r14
    0x237df6d: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x237df72: cmp    ebp,eax
    0x237df74: jne    237df82
    0x237df76: mov    rdi,rbx
    0x237df79: pop    rbx
    0x237df7a: pop    r14
    0x237df7c: pop    rbp
    0x237df7d: jmp    1e7f7a0 <GameEffects::Requirements::SimpleRequirement::Invalidate()@plt>
    0x237df82: pop    rbx
    0x237df83: pop    r14
    0x237df85: pop    rbp
    0x237df86: ret
    */
    throw "TODO: reconstruct 0x237df40";
}
#endif // XP2 scaffold
