
#if 0 // XP2 scaffold
// GameEffects::Requirements::UnitHasAbility
// XP2 pending 0x2396e30
GameEffects::Requirements::UnitHasAbility::~UnitHasAbility() {
    /* XP2 assembly
    0x2396e30: push   r15
    0x2396e32: push   r14
    0x2396e34: push   rbx
    0x2396e35: mov    r15,rdi
    0x2396e38: mov    rax,QWORD PTR [rip+0x1789721]        # 3b20560 <vtable for GameEffects::Requirements::UnitHasAbility+0xf04b0>
    0x2396e3f: add    rax,0x10
    0x2396e43: mov    QWORD PTR [r15],rax
    0x2396e46: lea    r14,[r15+0x88]
    0x2396e4d: mov    rdi,r14
    0x2396e50: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2396e55: lea    rbx,[r15+0x98]
    0x2396e5c: mov    rdi,rbx
    0x2396e5f: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2396e64: mov    rdi,rbx
    0x2396e67: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2396e6c: mov    rdi,r14
    0x2396e6f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2396e74: mov    rdi,r15
    0x2396e77: pop    rbx
    0x2396e78: pop    r14
    0x2396e7a: pop    r15
    0x2396e7c: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2396e81: mov    rbx,rax
    0x2396e84: lea    rdi,[r15+0x98]
    0x2396e8b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2396e90: mov    rdi,r14
    0x2396e93: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2396e98: mov    rdi,r15
    0x2396e9b: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2396ea0: mov    rdi,rbx
    0x2396ea3: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2396e30";
}
// XP2 pending 0x2396eb0
GameEffects::Requirements::UnitHasAbility::~UnitHasAbility() {
    /* XP2 assembly
    0x2396eb0: push   rbx
    0x2396eb1: mov    rbx,rdi
    0x2396eb4: call   1ea3210 <GameEffects::Requirements::UnitHasAbility::~UnitHasAbility()@plt>
    0x2396eb9: mov    rdi,rbx
    0x2396ebc: pop    rbx
    0x2396ebd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2396eb0";
}
// XP2 pending 0x2396cb0
void GameEffects::Requirements::UnitHasAbility::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2396cb0: ret
    */
    throw "TODO: reconstruct 0x2396cb0";
}
// XP2 pending 0x2396cc0
bool GameEffects::Requirements::UnitHasAbility::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    /* XP2 assembly
    0x2396cc0: push   r15
    0x2396cc2: push   r14
    0x2396cc4: push   rbx
    0x2396cc5: sub    rsp,0xa0
    0x2396ccc: mov    r14,rdi
    0x2396ccf: lea    rdi,[rsp+0x20]
    0x2396cd4: call   1e2fde0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::RequirementParameters const&)@plt>
    0x2396cd9: lea    rsi,[rip+0xb04ad0]        # 2e9b7b0 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x6080>
    0x2396ce0: lea    rdi,[rsp+0x10]
    0x2396ce5: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x2396cea: call   1ee3480 <GameCore::Definitions::GetUnitAbilityDefinitions()@plt>
    0x2396cef: mov    rsi,QWORD PTR [rsp+0x10]
    0x2396cf4: mov    rdx,QWORD PTR [rsp+0x18]
    0x2396cf9: lea    rdi,[rsp+0x20]
    0x2396cfe: mov    r8d,0xffffffff
    0x2396d04: mov    rcx,rax
    0x2396d07: call   1eeec00 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAbility> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAbility> const&, unsigned int) const@plt>
    0x2396d0c: mov    DWORD PTR [r14+0xa8],eax
    0x2396d13: call   1e3b090 <GameEffects::Instance::GetSignals()@plt>
    0x2396d18: mov    rbx,rax
    0x2396d1b: lea    r15,[rsp+0x70]
    0x2396d20: mov    rdi,r15
    0x2396d23: mov    rsi,r14
    0x2396d26: call   2396e10 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::UnitAbilityTypes)>::function<GameEffects::Requirements::UnitHasAbility::OnInitialize(GameEffects::RequirementParameters const&)::$_309, void>(GameEffects::Requirements::UnitHasAbility::OnInitialize(GameEffects::RequirementParameters const&)::$_309)>
    0x2396d2b: lea    rsi,[rbx+0x1560]
    0x2396d32: mov    rdi,rsp
    0x2396d35: mov    rdx,r15
    0x2396d38: call   1e7ef40 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::UnitAbilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Unit::Instance*, GameCore::UnitAbilityTypes)>)@plt>
    0x2396d3d: lea    rdi,[r14+0x88]
    0x2396d44: mov    rsi,rsp
    0x2396d47: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2396d4c: mov    rdi,rsp
    0x2396d4f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2396d54: lea    rdi,[rsp+0x70]
    0x2396d59: call   1e3dee0 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::UnitAbilityTypes)>::~function()@plt>
    0x2396d5e: call   1e3b090 <GameEffects::Instance::GetSignals()@plt>
    0x2396d63: mov    rbx,rax
    0x2396d66: lea    r15,[rsp+0x40]
    0x2396d6b: mov    rdi,r15
    0x2396d6e: mov    rsi,r14
    0x2396d71: call   2396e10 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::UnitAbilityTypes)>::function<GameEffects::Requirements::UnitHasAbility::OnInitialize(GameEffects::RequirementParameters const&)::$_309, void>(GameEffects::Requirements::UnitHasAbility::OnInitialize(GameEffects::RequirementParameters const&)::$_309)>
    0x2396d76: lea    rsi,[rbx+0x1578]
    0x2396d7d: mov    rdi,rsp
    0x2396d80: mov    rdx,r15
    0x2396d83: call   1e7ef40 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::UnitAbilityTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Unit::Instance*, GameCore::UnitAbilityTypes)>)@plt>
    0x2396d88: add    r14,0x98
    0x2396d8f: mov    rsi,rsp
    0x2396d92: mov    rdi,r14
    0x2396d95: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2396d9a: mov    rdi,rsp
    0x2396d9d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2396da2: lea    rdi,[rsp+0x40]
    0x2396da7: call   1e3dee0 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::UnitAbilityTypes)>::~function()@plt>
    0x2396dac: lea    rdi,[rsp+0x20]
    0x2396db1: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x2396db6: mov    al,0x1
    0x2396db8: add    rsp,0xa0
    0x2396dbf: pop    rbx
    0x2396dc0: pop    r14
    0x2396dc2: pop    r15
    0x2396dc4: ret
    0x2396dc5: mov    rbx,rax
    0x2396dc8: mov    rdi,rsp
    0x2396dcb: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2396dd0: jmp    2396dd5
    0x2396dd2: mov    rbx,rax
    0x2396dd5: lea    rdi,[rsp+0x40]
    0x2396dda: jmp    2396df1
    0x2396ddc: mov    rbx,rax
    0x2396ddf: mov    rdi,rsp
    0x2396de2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2396de7: jmp    2396dec
    0x2396de9: mov    rbx,rax
    0x2396dec: lea    rdi,[rsp+0x70]
    0x2396df1: call   1e3dee0 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::UnitAbilityTypes)>::~function()@plt>
    0x2396df6: jmp    2396dfb
    0x2396df8: mov    rbx,rax
    0x2396dfb: lea    rdi,[rsp+0x20]
    0x2396e00: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x2396e05: mov    rdi,rbx
    0x2396e08: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2396cc0";
}
// XP2 pending 0x2396ed0
GameEffects::RequirementState GameEffects::Requirements::UnitHasAbility::Test() {
    /* XP2 assembly
    0x2396ed0: push   rbx
    0x2396ed1: mov    rbx,rdi
    0x2396ed4: call   1f74420 <GameEffects::Requirements::SimpleRequirement::GetSubject() const@plt>
    0x2396ed9: mov    rdi,QWORD PTR [rax]
    0x2396edc: call   1e5e290 <GameEffects::IUnitInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IUnitInterface>()@plt>
    0x2396ee1: mov    rcx,rax
    0x2396ee4: mov    eax,0x1
    0x2396ee9: test   rcx,rcx
    0x2396eec: je     2396f17
    0x2396eee: mov    rax,QWORD PTR [rcx]
    0x2396ef1: mov    rdi,rcx
    0x2396ef4: call   QWORD PTR [rax+0x8]
    0x2396ef7: test   rax,rax
    0x2396efa: je     2396f12
    0x2396efc: mov    esi,DWORD PTR [rbx+0xa8]
    0x2396f02: mov    rdi,rax
    0x2396f05: call   1f496d0 <GameCore::Unit::Instance::HasAbility(GameCore::UnitAbilityTypes) const@plt>
    0x2396f0a: mov    ecx,eax
    0x2396f0c: xor    eax,eax
    0x2396f0e: test   cl,cl
    0x2396f10: jne    2396f17
    0x2396f12: mov    eax,0x1
    0x2396f17: pop    rbx
    0x2396f18: ret
    */
    throw "TODO: reconstruct 0x2396ed0";
}
// XP2 pending 0x2396f20
void GameEffects::Requirements::UnitHasAbility::OnUnitAbilityChanged(GameEffects::UnitReference unit, GameCore::UnitAbilityTypes ability) {
    /* XP2 assembly
    0x2396f20: push   rbp
    0x2396f21: push   r15
    0x2396f23: push   r14
    0x2396f25: push   r12
    0x2396f27: push   rbx
    0x2396f28: sub    rsp,0x10
    0x2396f2c: mov    r14d,edx
    0x2396f2f: mov    rbp,rsi
    0x2396f32: mov    rbx,rdi
    0x2396f35: call   1f74420 <GameEffects::Requirements::SimpleRequirement::GetSubject() const@plt>
    0x2396f3a: mov    rdi,QWORD PTR [rax]
    0x2396f3d: call   1e5e290 <GameEffects::IUnitInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IUnitInterface>()@plt>
    0x2396f42: test   rbp,rbp
    0x2396f45: je     2396f98
    0x2396f47: test   rax,rax
    0x2396f4a: je     2396f98
    0x2396f4c: mov    rcx,QWORD PTR [rax]
    0x2396f4f: mov    rdi,rax
    0x2396f52: call   QWORD PTR [rcx+0x8]
    0x2396f55: test   rax,rax
    0x2396f58: je     2396f98
    0x2396f5a: lea    r15,[rsp+0x8]
    0x2396f5f: mov    rdi,r15
    0x2396f62: mov    rsi,rax
    0x2396f65: call   1f16bf0 <GameCore::Unit::IInstance::GetComponentID() const@plt>
    0x2396f6a: mov    r12,rsp
    0x2396f6d: mov    rdi,r12
    0x2396f70: mov    rsi,rbp
    0x2396f73: call   1f16bf0 <GameCore::Unit::IInstance::GetComponentID() const@plt>
    0x2396f78: mov    rdi,r15
    0x2396f7b: mov    rsi,r12
    0x2396f7e: call   1f814a0 <GameCore::Player::ComponentID::operator==(GameCore::Player::ComponentID const&) const@plt>
    0x2396f83: test   al,al
    0x2396f85: je     2396f98
    0x2396f87: cmp    DWORD PTR [rbx+0xa8],r14d
    0x2396f8e: jne    2396f98
    0x2396f90: mov    rdi,rbx
    0x2396f93: call   1e7f7a0 <GameEffects::Requirements::SimpleRequirement::Invalidate()@plt>
    0x2396f98: add    rsp,0x10
    0x2396f9c: pop    rbx
    0x2396f9d: pop    r12
    0x2396f9f: pop    r14
    0x2396fa1: pop    r15
    0x2396fa3: pop    rbp
    0x2396fa4: ret
    */
    throw "TODO: reconstruct 0x2396f20";
}
#endif // XP2 scaffold
