
#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerHasGreatPerson
// XP2 pending 0x23bda60
GameEffects::Requirements::PlayerHasGreatPerson::~PlayerHasGreatPerson() {
    /* XP2 assembly
    0x23bda60: push   r15
    0x23bda62: push   r14
    0x23bda64: push   r13
    0x23bda66: push   r12
    0x23bda68: push   rbx
    0x23bda69: mov    r13,rdi
    0x23bda6c: mov    rax,QWORD PTR [rip+0x1763665]        # 3b210d8 <vtable for GameEffects::Requirements::PlayerHasGreatPerson+0xed298>
    0x23bda73: add    rax,0x10
    0x23bda77: mov    QWORD PTR [r13+0x0],rax
    0x23bda7b: lea    r14,[r13+0x88]
    0x23bda82: mov    rdi,r14
    0x23bda85: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23bda8a: lea    r15,[r13+0x98]
    0x23bda91: mov    rdi,r15
    0x23bda94: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23bda99: lea    r12,[r13+0xa8]
    0x23bdaa0: mov    rdi,r12
    0x23bdaa3: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23bdaa8: lea    rbx,[r13+0xb8]
    0x23bdaaf: mov    rdi,rbx
    0x23bdab2: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23bdab7: mov    rdi,rbx
    0x23bdaba: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bdabf: mov    rdi,r12
    0x23bdac2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bdac7: mov    rdi,r15
    0x23bdaca: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bdacf: mov    rdi,r14
    0x23bdad2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bdad7: mov    rdi,r13
    0x23bdada: pop    rbx
    0x23bdadb: pop    r12
    0x23bdadd: pop    r13
    0x23bdadf: pop    r14
    0x23bdae1: pop    r15
    0x23bdae3: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23bdae8: mov    rbx,rax
    0x23bdaeb: lea    rdi,[r13+0xb8]
    0x23bdaf2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bdaf7: lea    rdi,[r13+0xa8]
    0x23bdafe: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bdb03: lea    rdi,[r13+0x98]
    0x23bdb0a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bdb0f: mov    rdi,r14
    0x23bdb12: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bdb17: mov    rdi,r13
    0x23bdb1a: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23bdb1f: mov    rdi,rbx
    0x23bdb22: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x23bda60";
}
// XP2 pending 0x23bdb30
GameEffects::Requirements::PlayerHasGreatPerson::~PlayerHasGreatPerson() {
    /* XP2 assembly
    0x23bdb30: push   rbx
    0x23bdb31: mov    rbx,rdi
    0x23bdb34: call   1ec6f60 <GameEffects::Requirements::PlayerHasGreatPerson::~PlayerHasGreatPerson()@plt>
    0x23bdb39: mov    rdi,rbx
    0x23bdb3c: pop    rbx
    0x23bdb3d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23bdb30";
}
// XP2 pending 0x23bd7b0
void GameEffects::Requirements::PlayerHasGreatPerson::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23bd7b0: ret
    */
    throw "TODO: reconstruct 0x23bd7b0";
}
// XP2 pending 0x23bd7c0
bool GameEffects::Requirements::PlayerHasGreatPerson::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    /* XP2 assembly
    0x23bd7c0: push   r15
    0x23bd7c2: push   r14
    0x23bd7c4: push   rbx
    0x23bd7c5: sub    rsp,0x100
    0x23bd7cc: mov    rbx,rdi
    0x23bd7cf: lea    rdi,[rsp+0x20]
    0x23bd7d4: call   1e2fde0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::RequirementParameters const&)@plt>
    0x23bd7d9: lea    rsi,[rip+0xae2ad8]        # 2ea02b8 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xab88>
    0x23bd7e0: lea    rdi,[rsp+0x10]
    0x23bd7e5: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23bd7ea: call   1f2fa30 <GameCore::Definitions::GetGreatPersonIndividualDefinitions()@plt>
    0x23bd7ef: mov    rsi,QWORD PTR [rsp+0x10]
    0x23bd7f4: mov    rdx,QWORD PTR [rsp+0x18]
    0x23bd7f9: lea    rdi,[rsp+0x20]
    0x23bd7fe: mov    r8d,0xffffffff
    0x23bd804: mov    rcx,rax
    0x23bd807: call   1e50820 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual> const&, unsigned int) const@plt>
    0x23bd80c: mov    DWORD PTR [rbx+0xc8],eax
    0x23bd812: call   1e3b090 <GameEffects::Instance::GetSignals()@plt>
    0x23bd817: mov    r14,rax
    0x23bd81a: lea    r15,[rsp+0xd0]
    0x23bd822: mov    rdi,r15
    0x23bd825: mov    rsi,rbx
    0x23bd828: call   23bd9e0 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int)>::function<GameEffects::Requirements::PlayerHasGreatPerson::OnInitialize(GameEffects::RequirementParameters const&)::$_480, void>(GameEffects::Requirements::PlayerHasGreatPerson::OnInitialize(GameEffects::RequirementParameters const&)::$_480)>
    0x23bd82d: lea    rsi,[r14+0x7b0]
    0x23bd834: mov    rdi,rsp
    0x23bd837: mov    rdx,r15
    0x23bd83a: call   1f144a0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int)>)@plt>
    0x23bd83f: lea    rdi,[rbx+0x88]
    0x23bd846: mov    rsi,rsp
    0x23bd849: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x23bd84e: mov    rdi,rsp
    0x23bd851: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bd856: lea    rdi,[rsp+0xd0]
    0x23bd85e: call   1e00140 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int)>::~function()@plt>
    0x23bd863: lea    r15,[rsp+0xa0]
    0x23bd86b: mov    rdi,r15
    0x23bd86e: mov    rsi,rbx
    0x23bd871: call   23bda00 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes)>::function<GameEffects::Requirements::PlayerHasGreatPerson::OnInitialize(GameEffects::RequirementParameters const&)::$_481, void>(GameEffects::Requirements::PlayerHasGreatPerson::OnInitialize(GameEffects::RequirementParameters const&)::$_481)>
    0x23bd876: lea    rsi,[r14+0x7c8]
    0x23bd87d: mov    rdi,rsp
    0x23bd880: mov    rdx,r15
    0x23bd883: call   1e5f030 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes)>)@plt>
    0x23bd888: lea    rdi,[rbx+0x98]
    0x23bd88f: mov    rsi,rsp
    0x23bd892: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x23bd897: mov    rdi,rsp
    0x23bd89a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bd89f: lea    rdi,[rsp+0xa0]
    0x23bd8a7: call   1e776b0 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes)>::~function()@plt>
    0x23bd8ac: lea    r15,[rsp+0x70]
    0x23bd8b1: mov    rdi,r15
    0x23bd8b4: mov    rsi,rbx
    0x23bd8b7: call   23bda20 <std::__1::function<void (GameCore::Unit::Instance*)>::function<GameEffects::Requirements::PlayerHasGreatPerson::OnInitialize(GameEffects::RequirementParameters const&)::$_482, void>(GameEffects::Requirements::PlayerHasGreatPerson::OnInitialize(GameEffects::RequirementParameters const&)::$_482)>
    0x23bd8bc: lea    rsi,[r14+0x14b8]
    0x23bd8c3: mov    rdi,rsp
    0x23bd8c6: mov    rdx,r15
    0x23bd8c9: call   1ea2e20 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Unit::Instance*)>)@plt>
    0x23bd8ce: lea    rdi,[rbx+0xa8]
    0x23bd8d5: mov    rsi,rsp
    0x23bd8d8: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x23bd8dd: mov    rdi,rsp
    0x23bd8e0: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bd8e5: lea    rdi,[rsp+0x70]
    0x23bd8ea: call   1f2de20 <std::__1::function<void (GameCore::Unit::Instance*)>::~function()@plt>
    0x23bd8ef: lea    r15,[rsp+0x40]
    0x23bd8f4: mov    rdi,r15
    0x23bd8f7: mov    rsi,rbx
    0x23bd8fa: call   23bda40 <std::__1::function<void (GameCore::Unit::Instance*)>::function<GameEffects::Requirements::PlayerHasGreatPerson::OnInitialize(GameEffects::RequirementParameters const&)::$_483, void>(GameEffects::Requirements::PlayerHasGreatPerson::OnInitialize(GameEffects::RequirementParameters const&)::$_483)>
    0x23bd8ff: add    r14,0x1470
    0x23bd906: mov    rdi,rsp
    0x23bd909: mov    rsi,r14
    0x23bd90c: mov    rdx,r15
    0x23bd90f: call   1ea2e20 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Unit::Instance*)>)@plt>
    0x23bd914: add    rbx,0xb8
    0x23bd91b: mov    rsi,rsp
    0x23bd91e: mov    rdi,rbx
    0x23bd921: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x23bd926: mov    rdi,rsp
    0x23bd929: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bd92e: lea    rdi,[rsp+0x40]
    0x23bd933: call   1f2de20 <std::__1::function<void (GameCore::Unit::Instance*)>::~function()@plt>
    0x23bd938: lea    rdi,[rsp+0x20]
    0x23bd93d: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x23bd942: mov    al,0x1
    0x23bd944: add    rsp,0x100
    0x23bd94b: pop    rbx
    0x23bd94c: pop    r14
    0x23bd94e: pop    r15
    0x23bd950: ret
    0x23bd951: mov    rbx,rax
    0x23bd954: mov    rdi,rsp
    0x23bd957: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bd95c: jmp    23bd961
    0x23bd95e: mov    rbx,rax
    0x23bd961: lea    rdi,[rsp+0x40]
    0x23bd966: jmp    23bd97d
    0x23bd968: mov    rbx,rax
    0x23bd96b: mov    rdi,rsp
    0x23bd96e: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bd973: jmp    23bd978
    0x23bd975: mov    rbx,rax
    0x23bd978: lea    rdi,[rsp+0x70]
    0x23bd97d: call   1f2de20 <std::__1::function<void (GameCore::Unit::Instance*)>::~function()@plt>
    0x23bd982: jmp    23bd9c5
    0x23bd984: mov    rbx,rax
    0x23bd987: mov    rdi,rsp
    0x23bd98a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bd98f: jmp    23bd994
    0x23bd991: mov    rbx,rax
    0x23bd994: lea    rdi,[rsp+0xa0]
    0x23bd99c: call   1e776b0 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes)>::~function()@plt>
    0x23bd9a1: jmp    23bd9c5
    0x23bd9a3: mov    rbx,rax
    0x23bd9a6: mov    rdi,rsp
    0x23bd9a9: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bd9ae: jmp    23bd9b3
    0x23bd9b0: mov    rbx,rax
    0x23bd9b3: lea    rdi,[rsp+0xd0]
    0x23bd9bb: call   1e00140 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int)>::~function()@plt>
    0x23bd9c0: jmp    23bd9c5
    0x23bd9c2: mov    rbx,rax
    0x23bd9c5: lea    rdi,[rsp+0x20]
    0x23bd9ca: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x23bd9cf: mov    rdi,rbx
    0x23bd9d2: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x23bd7c0";
}
// XP2 pending 0x23bdb50
GameEffects::RequirementState GameEffects::Requirements::PlayerHasGreatPerson::Test() {
    /* XP2 assembly
    0x23bdb50: push   rbp
    0x23bdb51: push   r15
    0x23bdb53: push   r14
    0x23bdb55: push   r13
    0x23bdb57: push   r12
    0x23bdb59: push   rbx
    0x23bdb5a: sub    rsp,0x28
    0x23bdb5e: mov    r15,rdi
    0x23bdb61: call   1e0c690 <GameEffects::Requirements::SimpleRequirement::GetContext() const@plt>
    0x23bdb66: mov    rdi,QWORD PTR [rax]
    0x23bdb69: call   1eafba0 <GameEffects::IPlayerInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IPlayerInterface>()@plt>
    0x23bdb6e: mov    ebx,0x1
    0x23bdb73: test   rax,rax
    0x23bdb76: je     23bdc91
    0x23bdb7c: mov    rcx,QWORD PTR [rax]
    0x23bdb7f: mov    rdi,rax
    0x23bdb82: call   QWORD PTR [rcx+0x8]
    0x23bdb85: mov    r13,rax
    0x23bdb88: test   r13,r13
    0x23bdb8b: je     23bdc91
    0x23bdb91: mov    rdi,r13
    0x23bdb94: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x23bdb99: mov    rdi,rax
    0x23bdb9c: call   1e0ea10 <GameCore::Player::Units::Begin() const@plt>
    0x23bdba1: mov    QWORD PTR [rsp+0x8],rax
    0x23bdba6: mov    rdi,r13
    0x23bdba9: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x23bdbae: mov    rdi,rax
    0x23bdbb1: call   1f92020 <GameCore::Player::Units::End() const@plt>
    0x23bdbb6: mov    QWORD PTR [rsp+0x10],rax
    0x23bdbbb: lea    rdi,[rsp+0x8]
    0x23bdbc0: lea    rsi,[rsp+0x10]
    0x23bdbc5: call   1f5b630 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x23bdbca: test   al,al
    0x23bdbcc: je     23bdc8c
    0x23bdbd2: lea    rbx,[rsp+0x8]
    0x23bdbd7: lea    r12,[rsp+0x10]
    0x23bdbdc: nop    DWORD PTR [rax+0x0]
    0x23bdbe0: mov    rdi,rbx
    0x23bdbe3: call   1fa62c0 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator->() const@plt>
    0x23bdbe8: mov    rdi,rax
    0x23bdbeb: call   1f06700 <GameCore::Unit::Instance::IsGreatPerson() const@plt>
    0x23bdbf0: test   al,al
    0x23bdbf2: je     23bdc5c
    0x23bdbf4: mov    rdi,rbx
    0x23bdbf7: call   1fa62c0 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator->() const@plt>
    0x23bdbfc: mov    rdi,rax
    0x23bdbff: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x23bdc04: test   al,al
    0x23bdc06: jne    23bdc5c
    0x23bdc08: mov    rdi,rbx
    0x23bdc0b: call   1fa62c0 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator->() const@plt>
    0x23bdc10: mov    rdi,rax
    0x23bdc13: call   1ef9b20 <GameCore::Unit::Instance::GetGreatPerson() const@plt>
    0x23bdc18: mov    rdi,r12
    0x23bdc1b: mov    rsi,rax
    0x23bdc1e: call   1e330e0 <GameCore::Unit::GreatPerson::GreatPerson(GameCore::Unit::GreatPerson const&)@plt>
    0x23bdc23: call   1f8abd0 <GameCore::Definitions::GetGreatPersonClassDefinitions()@plt>
    0x23bdc28: mov    esi,DWORD PTR [r15+0xc8]
    0x23bdc2f: mov    rdi,rax
    0x23bdc32: call   1f60e30 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>::Find(unsigned int) const@plt>
    0x23bdc37: mov    rbp,rax
    0x23bdc3a: mov    rdi,r12
    0x23bdc3d: call   1fb93b0 <GameCore::Unit::GreatPerson::GetIndividual() const@plt>
    0x23bdc42: mov    r14d,eax
    0x23bdc45: mov    rdi,rbp
    0x23bdc48: call   1e0b030 <GameCore::Definition::GreatPersonClass::GetCollectionIndex() const@plt>
    0x23bdc4d: mov    ebp,eax
    0x23bdc4f: mov    rdi,r12
    0x23bdc52: call   1f08f30 <GameCore::Unit::GreatPerson::~GreatPerson()@plt>
    0x23bdc57: cmp    r14d,ebp
    0x23bdc5a: je     23bdca2
    0x23bdc5c: mov    rdi,rbx
    0x23bdc5f: call   1f4f740 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x23bdc64: mov    rdi,r13
    0x23bdc67: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x23bdc6c: mov    rdi,rax
    0x23bdc6f: call   1f92020 <GameCore::Player::Units::End() const@plt>
    0x23bdc74: mov    QWORD PTR [rsp+0x10],rax
    0x23bdc79: mov    rdi,rbx
    0x23bdc7c: mov    rsi,r12
    0x23bdc7f: call   1f5b630 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x23bdc84: test   al,al
    0x23bdc86: jne    23bdbe0
    0x23bdc8c: mov    ebx,0x1
    0x23bdc91: mov    eax,ebx
    0x23bdc93: add    rsp,0x28
    0x23bdc97: pop    rbx
    0x23bdc98: pop    r12
    0x23bdc9a: pop    r13
    0x23bdc9c: pop    r14
    0x23bdc9e: pop    r15
    0x23bdca0: pop    rbp
    0x23bdca1: ret
    0x23bdca2: xor    ebx,ebx
    0x23bdca4: jmp    23bdc91
    0x23bdca6: mov    rbx,rax
    0x23bdca9: lea    rdi,[rsp+0x10]
    0x23bdcae: call   1f08f30 <GameCore::Unit::GreatPerson::~GreatPerson()@plt>
    0x23bdcb3: mov    rdi,rbx
    0x23bdcb6: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x23bdb50";
}
// XP2 pending 0x23bdcc0
void GameEffects::Requirements::PlayerHasGreatPerson::OnUnitChanged(GameCore::Unit::Instance * pkUnit) {
    /* XP2 assembly
    0x23bdcc0: push   rbp
    0x23bdcc1: push   r15
    0x23bdcc3: push   r14
    0x23bdcc5: push   rbx
    0x23bdcc6: push   rax
    0x23bdcc7: mov    r14,rsi
    0x23bdcca: mov    r15,rdi
    0x23bdccd: call   1e0c690 <GameEffects::Requirements::SimpleRequirement::GetContext() const@plt>
    0x23bdcd2: mov    rdi,QWORD PTR [rax]
    0x23bdcd5: call   1eafba0 <GameEffects::IPlayerInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IPlayerInterface>()@plt>
    0x23bdcda: test   rax,rax
    0x23bdcdd: je     23bdd18
    0x23bdcdf: mov    rcx,QWORD PTR [rax]
    0x23bdce2: mov    rdi,rax
    0x23bdce5: call   QWORD PTR [rcx+0x8]
    0x23bdce8: mov    rbx,rax
    0x23bdceb: test   rbx,rbx
    0x23bdcee: je     23bdd18
    0x23bdcf0: mov    rdi,r14
    0x23bdcf3: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x23bdcf8: mov    ebp,eax
    0x23bdcfa: mov    rdi,rbx
    0x23bdcfd: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x23bdd02: cmp    ebp,eax
    0x23bdd04: jne    23bdd18
    0x23bdd06: mov    rdi,r15
    0x23bdd09: add    rsp,0x8
    0x23bdd0d: pop    rbx
    0x23bdd0e: pop    r14
    0x23bdd10: pop    r15
    0x23bdd12: pop    rbp
    0x23bdd13: jmp    1e7f7a0 <GameEffects::Requirements::SimpleRequirement::Invalidate()@plt>
    0x23bdd18: add    rsp,0x8
    0x23bdd1c: pop    rbx
    0x23bdd1d: pop    r14
    0x23bdd1f: pop    r15
    0x23bdd21: pop    rbp
    0x23bdd22: ret
    */
    throw "TODO: reconstruct 0x23bdcc0";
}
#endif // XP2 scaffold
