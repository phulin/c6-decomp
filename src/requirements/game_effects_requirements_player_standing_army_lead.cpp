
#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerStandingArmyLead
// XP2 pending 0x23890e0
GameEffects::Requirements::PlayerStandingArmyLead::~PlayerStandingArmyLead() {
    /* XP2 assembly
    0x23890e0: push   r15
    0x23890e2: push   r14
    0x23890e4: push   r12
    0x23890e6: push   rbx
    0x23890e7: push   rax
    0x23890e8: mov    r12,rdi
    0x23890eb: mov    rax,QWORD PTR [rip+0x17926be]        # 3b1b7b0 <vtable for GameEffects::Requirements::PlayerStandingArmyLead+0xeda80>
    0x23890f2: add    rax,0x10
    0x23890f6: mov    QWORD PTR [r12],rax
    0x23890fa: lea    r14,[r12+0x90]
    0x2389102: mov    rdi,r14
    0x2389105: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x238910a: lea    r15,[r12+0xa0]
    0x2389112: mov    rdi,r15
    0x2389115: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x238911a: lea    rbx,[r12+0xb0]
    0x2389122: mov    rdi,rbx
    0x2389125: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x238912a: mov    rdi,rbx
    0x238912d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2389132: mov    rdi,r15
    0x2389135: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238913a: mov    rdi,r14
    0x238913d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2389142: mov    rdi,r12
    0x2389145: add    rsp,0x8
    0x2389149: pop    rbx
    0x238914a: pop    r12
    0x238914c: pop    r14
    0x238914e: pop    r15
    0x2389150: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2389155: mov    rbx,rax
    0x2389158: lea    rdi,[r12+0xb0]
    0x2389160: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2389165: lea    rdi,[r12+0xa0]
    0x238916d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2389172: mov    rdi,r14
    0x2389175: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238917a: mov    rdi,r12
    0x238917d: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2389182: mov    rdi,rbx
    0x2389185: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x23890e0";
}
// XP2 pending 0x2389190
GameEffects::Requirements::PlayerStandingArmyLead::~PlayerStandingArmyLead() {
    /* XP2 assembly
    0x2389190: push   rbx
    0x2389191: mov    rbx,rdi
    0x2389194: call   1e88920 <GameEffects::Requirements::PlayerStandingArmyLead::~PlayerStandingArmyLead()@plt>
    0x2389199: mov    rdi,rbx
    0x238919c: pop    rbx
    0x238919d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2389190";
}
// XP2 pending 0x2388e10
void GameEffects::Requirements::PlayerStandingArmyLead::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2388e10: ret
    */
    throw "TODO: reconstruct 0x2388e10";
}
// XP2 pending 0x2388e20
bool GameEffects::Requirements::PlayerStandingArmyLead::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    /* XP2 assembly
    0x2388e20: push   r15
    0x2388e22: push   r14
    0x2388e24: push   rbx
    0x2388e25: sub    rsp,0xf0
    0x2388e2c: mov    r14,rdi
    0x2388e2f: lea    rdi,[rsp+0x40]
    0x2388e34: call   1e2fde0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::RequirementParameters const&)@plt>
    0x2388e39: lea    rsi,[rip+0xb13651]        # 2e9c491 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x6d61>
    0x2388e40: lea    rdi,[rsp+0x30]
    0x2388e45: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x2388e4a: lea    rdi,[rsp+0x18]
    0x2388e4f: mov    esi,0x5
    0x2388e54: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2388e59: mov    rdx,QWORD PTR [rsp+0x30]
    0x2388e5e: mov    rcx,QWORD PTR [rsp+0x38]
    0x2388e63: lea    rdi,[rsp+0x8]
    0x2388e68: lea    rsi,[rsp+0x40]
    0x2388e6d: lea    r8,[rsp+0x18]
    0x2388e72: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x2388e77: lea    rdi,[rsp+0x8]
    0x2388e7c: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2388e81: mov    ecx,eax
    0x2388e83: neg    ecx
    0x2388e85: cmovl  ecx,eax
    0x2388e88: mov    DWORD PTR [r14+0x88],ecx
    0x2388e8f: lea    rsi,[rip+0xb13dbb]        # 2e9cc51 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x7521>
    0x2388e96: lea    rdi,[rsp+0x20]
    0x2388e9b: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x2388ea0: lea    rdi,[rsp+0x18]
    0x2388ea5: xor    esi,esi
    0x2388ea7: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2388eac: mov    rdx,QWORD PTR [rsp+0x20]
    0x2388eb1: mov    rcx,QWORD PTR [rsp+0x28]
    0x2388eb6: lea    rdi,[rsp+0x8]
    0x2388ebb: lea    rsi,[rsp+0x40]
    0x2388ec0: lea    r8,[rsp+0x18]
    0x2388ec5: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x2388eca: lea    rdi,[rsp+0x8]
    0x2388ecf: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2388ed4: movss  DWORD PTR [r14+0x8c],xmm0
    0x2388edd: call   1e3b090 <GameEffects::Instance::GetSignals()@plt>
    0x2388ee2: mov    rbx,rax
    0x2388ee5: lea    r15,[rsp+0xc0]
    0x2388eed: mov    rdi,r15
    0x2388ef0: mov    rsi,r14
    0x2388ef3: call   2389080 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::City::Instance const*)>::function<GameEffects::Requirements::PlayerStandingArmyLead::OnInitialize(GameEffects::RequirementParameters const&)::$_225, void>(GameEffects::Requirements::PlayerStandingArmyLead::OnInitialize(GameEffects::RequirementParameters const&)::$_225)>
    0x2388ef8: lea    rsi,[rbx+0x1428]
    0x2388eff: lea    rdi,[rsp+0x8]
    0x2388f04: mov    rdx,r15
    0x2388f07: call   1f05340 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::City::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Unit::Instance*, GameCore::City::Instance const*)>)@plt>
    0x2388f0c: lea    rdi,[r14+0x90]
    0x2388f13: lea    rsi,[rsp+0x8]
    0x2388f18: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2388f1d: lea    rdi,[rsp+0x8]
    0x2388f22: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2388f27: lea    rdi,[rsp+0xc0]
    0x2388f2f: call   1f96ee0 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::City::Instance const*)>::~function()@plt>
    0x2388f34: call   1e3b090 <GameEffects::Instance::GetSignals()@plt>
    0x2388f39: mov    rbx,rax
    0x2388f3c: lea    r15,[rsp+0x90]
    0x2388f44: mov    rdi,r15
    0x2388f47: mov    rsi,r14
    0x2388f4a: call   23890a0 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::UnitPromotionTypes)>::function<GameEffects::Requirements::PlayerStandingArmyLead::OnInitialize(GameEffects::RequirementParameters const&)::$_226, void>(GameEffects::Requirements::PlayerStandingArmyLead::OnInitialize(GameEffects::RequirementParameters const&)::$_226)>
    0x2388f4f: lea    rsi,[rbx+0x1638]
    0x2388f56: lea    rdi,[rsp+0x8]
    0x2388f5b: mov    rdx,r15
    0x2388f5e: call   1f2d0c0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::UnitPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Unit::Instance*, GameCore::UnitPromotionTypes)>)@plt>
    0x2388f63: lea    rdi,[r14+0xa0]
    0x2388f6a: lea    rsi,[rsp+0x8]
    0x2388f6f: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2388f74: lea    rdi,[rsp+0x8]
    0x2388f79: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2388f7e: lea    rdi,[rsp+0x90]
    0x2388f86: call   1faa860 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::UnitPromotionTypes)>::~function()@plt>
    0x2388f8b: call   1e3b090 <GameEffects::Instance::GetSignals()@plt>
    0x2388f90: mov    rbx,rax
    0x2388f93: lea    r15,[rsp+0x60]
    0x2388f98: mov    rdi,r15
    0x2388f9b: mov    rsi,r14
    0x2388f9e: call   23890c0 <std::__1::function<void (GameCore::Unit::Instance*)>::function<GameEffects::Requirements::PlayerStandingArmyLead::OnInitialize(GameEffects::RequirementParameters const&)::$_227, void>(GameEffects::Requirements::PlayerStandingArmyLead::OnInitialize(GameEffects::RequirementParameters const&)::$_227)>
    0x2388fa3: lea    rsi,[rbx+0x1470]
    0x2388faa: lea    rdi,[rsp+0x8]
    0x2388faf: mov    rdx,r15
    0x2388fb2: call   1ea2e20 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Unit::Instance*)>)@plt>
    0x2388fb7: add    r14,0xb0
    0x2388fbe: lea    rsi,[rsp+0x8]
    0x2388fc3: mov    rdi,r14
    0x2388fc6: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2388fcb: lea    rdi,[rsp+0x8]
    0x2388fd0: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2388fd5: lea    rdi,[rsp+0x60]
    0x2388fda: call   1f2de20 <std::__1::function<void (GameCore::Unit::Instance*)>::~function()@plt>
    0x2388fdf: lea    rdi,[rsp+0x40]
    0x2388fe4: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x2388fe9: mov    al,0x1
    0x2388feb: add    rsp,0xf0
    0x2388ff2: pop    rbx
    0x2388ff3: pop    r14
    0x2388ff5: pop    r15
    0x2388ff7: ret
    0x2388ff8: mov    rbx,rax
    0x2388ffb: lea    rdi,[rsp+0x8]
    0x2389000: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2389005: jmp    238900a
    0x2389007: mov    rbx,rax
    0x238900a: lea    rdi,[rsp+0x60]
    0x238900f: call   1f2de20 <std::__1::function<void (GameCore::Unit::Instance*)>::~function()@plt>
    0x2389014: jmp    2389061
    0x2389016: mov    rbx,rax
    0x2389019: lea    rdi,[rsp+0x8]
    0x238901e: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2389023: jmp    2389028
    0x2389025: mov    rbx,rax
    0x2389028: lea    rdi,[rsp+0x90]
    0x2389030: call   1faa860 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::UnitPromotionTypes)>::~function()@plt>
    0x2389035: jmp    2389061
    0x2389037: mov    rbx,rax
    0x238903a: lea    rdi,[rsp+0x8]
    0x238903f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2389044: jmp    2389049
    0x2389046: mov    rbx,rax
    0x2389049: lea    rdi,[rsp+0xc0]
    0x2389051: call   1f96ee0 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::City::Instance const*)>::~function()@plt>
    0x2389056: jmp    2389061
    0x2389058: jmp    238905e
    0x238905a: jmp    238905e
    0x238905c: jmp    238905e
    0x238905e: mov    rbx,rax
    0x2389061: lea    rdi,[rsp+0x40]
    0x2389066: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x238906b: mov    rdi,rbx
    0x238906e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2388e20";
}
// XP2 pending 0x23891b0
GameEffects::RequirementState GameEffects::Requirements::PlayerStandingArmyLead::Test() {
    /* XP2 assembly
    0x23891b0: push   rbp
    0x23891b1: push   r14
    0x23891b3: push   rbx
    0x23891b4: mov    r14,rdi
    0x23891b7: call   1e0c690 <GameEffects::Requirements::SimpleRequirement::GetContext() const@plt>
    0x23891bc: mov    rdi,QWORD PTR [rax]
    0x23891bf: call   1eafba0 <GameEffects::IPlayerInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IPlayerInterface>()@plt>
    0x23891c4: mov    rcx,QWORD PTR [rax]
    0x23891c7: mov    rdi,rax
    0x23891ca: call   QWORD PTR [rcx+0x8]
    0x23891cd: mov    rbp,rax
    0x23891d0: mov    rdi,r14
    0x23891d3: call   1f74420 <GameEffects::Requirements::SimpleRequirement::GetSubject() const@plt>
    0x23891d8: mov    rdi,QWORD PTR [rax]
    0x23891db: call   1eafba0 <GameEffects::IPlayerInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IPlayerInterface>()@plt>
    0x23891e0: mov    rcx,QWORD PTR [rax]
    0x23891e3: mov    rdi,rax
    0x23891e6: call   QWORD PTR [rcx+0x8]
    0x23891e9: mov    rbx,rax
    0x23891ec: mov    rdi,rbp
    0x23891ef: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x23891f4: mov    esi,0x2
    0x23891f9: mov    edx,0x1
    0x23891fe: mov    rdi,rax
    0x2389201: call   1ee8610 <GameCore::Player::Stats::GetMilitaryStrength(GameCore::DomainTypes, bool) const@plt>
    0x2389206: mov    ebp,eax
    0x2389208: mov    rdi,rbx
    0x238920b: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x2389210: mov    esi,0x2
    0x2389215: mov    edx,0x1
    0x238921a: mov    rdi,rax
    0x238921d: call   1ee8610 <GameCore::Player::Stats::GetMilitaryStrength(GameCore::DomainTypes, bool) const@plt>
    0x2389222: test   ebp,ebp
    0x2389224: jg     238922a
    0x2389226: test   eax,eax
    0x2389228: jle    238927d
    0x238922a: mov    ecx,ebp
    0x238922c: sub    ecx,eax
    0x238922e: mov    edx,ecx
    0x2389230: neg    edx
    0x2389232: cmovl  edx,ecx
    0x2389235: cmp    edx,DWORD PTR [r14+0x88]
    0x238923c: jl     238927d
    0x238923e: movss  xmm0,DWORD PTR [r14+0x8c]
    0x2389247: xorps  xmm1,xmm1
    0x238924a: ucomiss xmm0,xmm1
    0x238924d: jbe    2389260
    0x238924f: xorps  xmm1,xmm1
    0x2389252: cvtsi2ss xmm1,eax
    0x2389256: cvtsi2ss xmm2,ebp
    0x238925a: mulss  xmm0,xmm2
    0x238925e: jmp    2389276
    0x2389260: xorps  xmm1,xmm1
    0x2389263: cvtsi2ss xmm1,ebp
    0x2389267: cvtsi2ss xmm2,eax
    0x238926b: mulss  xmm0,xmm2
    0x238926f: xorps  xmm0,XMMWORD PTR [rip+0xaa300a]        # 2e2c280 <typeinfo name for GameCore::Message::Slot<GameCore::AI::Military, void, GameCore::PlayerTypes>(GameCore::AI::Military*, void (GameCore::AI::Military::*)(GameCore::PlayerTypes))::{lambda(GameCore::PlayerTypes)#1}+0xa0>
    0x2389276: xor    eax,eax
    0x2389278: ucomiss xmm1,xmm0
    0x238927b: jae    2389282
    0x238927d: mov    eax,0x1
    0x2389282: pop    rbx
    0x2389283: pop    r14
    0x2389285: pop    rbp
    0x2389286: ret
    */
    throw "TODO: reconstruct 0x23891b0";
}
// XP2 pending 0x2389290
void GameEffects::Requirements::PlayerStandingArmyLead::OnUnitChanged() {
    /* XP2 assembly
    0x2389290: jmp    1e7f7a0 <GameEffects::Requirements::SimpleRequirement::Invalidate()@plt>
    */
    throw "TODO: reconstruct 0x2389290";
}
#endif // XP2 scaffold
