
#if 0 // XP2 scaffold
// GameEffects::Requirements::SpecificLeaderEliminated
// XP2 pending 0x23918e0
GameEffects::Requirements::SpecificLeaderEliminated::~SpecificLeaderEliminated() {
    /* XP2 assembly
    0x23918e0: push   r15
    0x23918e2: push   r14
    0x23918e4: push   rbx
    0x23918e5: mov    rbx,rdi
    0x23918e8: mov    rax,QWORD PTR [rip+0x177f3c9]        # 3b10cb8 <vtable for GameEffects::Requirements::SpecificLeaderEliminated+0xe14f8>
    0x23918ef: add    rax,0x10
    0x23918f3: mov    QWORD PTR [rbx],rax
    0x23918f6: lea    r14,[rbx+0x88]
    0x23918fd: mov    rdi,r14
    0x2391900: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2391905: mov    rdi,r14
    0x2391908: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239190d: mov    rdi,rbx
    0x2391910: pop    rbx
    0x2391911: pop    r14
    0x2391913: pop    r15
    0x2391915: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x239191a: mov    r15,rax
    0x239191d: mov    rdi,r14
    0x2391920: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2391925: mov    rdi,rbx
    0x2391928: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x239192d: mov    rdi,r15
    0x2391930: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x23918e0";
}
// XP2 pending 0x2391940
GameEffects::Requirements::SpecificLeaderEliminated::~SpecificLeaderEliminated() {
    /* XP2 assembly
    0x2391940: push   rbx
    0x2391941: mov    rbx,rdi
    0x2391944: call   1e009a0 <GameEffects::Requirements::SpecificLeaderEliminated::~SpecificLeaderEliminated()@plt>
    0x2391949: mov    rdi,rbx
    0x239194c: pop    rbx
    0x239194d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2391940";
}
// XP2 pending 0x23917c0
void GameEffects::Requirements::SpecificLeaderEliminated::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23917c0: ret
    */
    throw "TODO: reconstruct 0x23917c0";
}
// XP2 pending 0x23917d0
bool GameEffects::Requirements::SpecificLeaderEliminated::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    /* XP2 assembly
    0x23917d0: push   r15
    0x23917d2: push   r14
    0x23917d4: push   rbx
    0x23917d5: sub    rsp,0x70
    0x23917d9: mov    r14,rdi
    0x23917dc: lea    rdi,[rsp+0x20]
    0x23917e1: call   1e2fde0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::RequirementParameters const&)@plt>
    0x23917e6: lea    rsi,[rip+0xb0b2e4]        # 2e9cad1 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x73a1>
    0x23917ed: lea    rdi,[rsp+0x10]
    0x23917f2: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23917f7: call   1f50f90 <GameCore::Definitions::GetLeaderDefinitions()@plt>
    0x23917fc: mov    rsi,QWORD PTR [rsp+0x10]
    0x2391801: mov    rdx,QWORD PTR [rsp+0x18]
    0x2391806: lea    rdi,[rsp+0x20]
    0x239180b: mov    r8d,0xffffffff
    0x2391811: mov    rcx,rax
    0x2391814: call   1e2fec0 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader> const&, unsigned int) const@plt>
    0x2391819: mov    DWORD PTR [r14+0x98],eax
    0x2391820: call   1e3b090 <GameEffects::Instance::GetSignals()@plt>
    0x2391825: mov    rbx,rax
    0x2391828: lea    r15,[rsp+0x40]
    0x239182d: mov    rdi,r15
    0x2391830: mov    rsi,r14
    0x2391833: call   23918c0 <std::__1::function<void (GameCore::Player::Instance*)>::function<GameEffects::Requirements::SpecificLeaderEliminated::OnInitialize(GameEffects::RequirementParameters const&)::$_275, void>(GameEffects::Requirements::SpecificLeaderEliminated::OnInitialize(GameEffects::RequirementParameters const&)::$_275)>
    0x2391838: lea    rsi,[rbx+0x990]
    0x239183f: mov    rdi,rsp
    0x2391842: mov    rdx,r15
    0x2391845: call   1f5dc00 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Player::Instance*)>)@plt>
    0x239184a: add    r14,0x88
    0x2391851: mov    rsi,rsp
    0x2391854: mov    rdi,r14
    0x2391857: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x239185c: mov    rdi,rsp
    0x239185f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2391864: lea    rdi,[rsp+0x40]
    0x2391869: call   1e855e0 <std::__1::function<void (GameCore::Player::Instance*)>::~function()@plt>
    0x239186e: lea    rdi,[rsp+0x20]
    0x2391873: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x2391878: mov    al,0x1
    0x239187a: add    rsp,0x70
    0x239187e: pop    rbx
    0x239187f: pop    r14
    0x2391881: pop    r15
    0x2391883: ret
    0x2391884: mov    rbx,rax
    0x2391887: mov    rdi,rsp
    0x239188a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239188f: jmp    2391894
    0x2391891: mov    rbx,rax
    0x2391894: lea    rdi,[rsp+0x40]
    0x2391899: call   1e855e0 <std::__1::function<void (GameCore::Player::Instance*)>::~function()@plt>
    0x239189e: jmp    23918a3
    0x23918a0: mov    rbx,rax
    0x23918a3: lea    rdi,[rsp+0x20]
    0x23918a8: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x23918ad: mov    rdi,rbx
    0x23918b0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x23917d0";
}
// XP2 pending 0x2391960
GameEffects::RequirementState GameEffects::Requirements::SpecificLeaderEliminated::Test() {
    /* XP2 assembly
    0x2391960: push   rbp
    0x2391961: push   r15
    0x2391963: push   r14
    0x2391965: push   r13
    0x2391967: push   r12
    0x2391969: push   rbx
    0x239196a: push   rax
    0x239196b: mov    r15,rdi
    0x239196e: call   1e0c690 <GameEffects::Requirements::SimpleRequirement::GetContext() const@plt>
    0x2391973: mov    rdi,QWORD PTR [rax]
    0x2391976: call   1f51c80 <GameEffects::IGameInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IGameInterface>()@plt>
    0x239197b: mov    r14d,0x1
    0x2391981: test   rax,rax
    0x2391984: je     2391a35
    0x239198a: mov    rcx,QWORD PTR [rax]
    0x239198d: mov    rdi,rax
    0x2391990: call   QWORD PTR [rcx+0x8]
    0x2391993: mov    rbx,rax
    0x2391996: test   rbx,rbx
    0x2391999: je     2391a35
    0x239199f: mov    rdi,rbx
    0x23919a2: call   1e80250 <GameCore::Game::Instance::IsInitialized() const@plt>
    0x23919a7: test   al,al
    0x23919a9: je     2391a35
    0x23919af: mov    rdi,rbx
    0x23919b2: call   1e18990 <GameCore::Game::Instance::GetPlayerManager() const@plt>
    0x23919b7: mov    rdi,rax
    0x23919ba: call   1ead430 <GameCore::Player::Manager::GetWasEverAlive() const@plt>
    0x23919bf: mov    rbx,rax
    0x23919c2: mov    rdi,rbx
    0x23919c5: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x23919ca: mov    rbp,rax
    0x23919cd: mov    rdi,rbx
    0x23919d0: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x23919d5: mov    r12,rax
    0x23919d8: cmp    rbp,r12
    0x23919db: je     2391a35
    0x23919dd: nop    DWORD PTR [rax]
    0x23919e0: mov    r13,QWORD PTR [rbp+0x0]
    0x23919e4: mov    rdi,r13
    0x23919e7: call   1e816b0 <GameCore::Player::Instance::GetConfiguration() const@plt>
    0x23919ec: mov    rdi,rax
    0x23919ef: call   1fb8a60 <GameCore::Configuration::Player::Instance::GetLeaderTypeID() const@plt>
    0x23919f4: mov    ebx,eax
    0x23919f6: call   1f50f90 <GameCore::Definitions::GetLeaderDefinitions()@plt>
    0x23919fb: mov    rdi,rax
    0x23919fe: mov    esi,ebx
    0x2391a00: call   1e3bdf0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>::Find(unsigned int) const@plt>
    0x2391a05: mov    ebx,DWORD PTR [r15+0x98]
    0x2391a0c: mov    rdi,rax
    0x2391a0f: call   1e947a0 <GameCore::Definition::Leader::GetCollectionIndex() const@plt>
    0x2391a14: cmp    ebx,eax
    0x2391a16: jne    2391a24
    0x2391a18: mov    rdi,r13
    0x2391a1b: call   1fb6350 <GameCore::Player::Instance::IsAlive() const@plt>
    0x2391a20: test   al,al
    0x2391a22: je     2391a2f
    0x2391a24: add    rbp,0x8
    0x2391a28: cmp    r12,rbp
    0x2391a2b: jne    23919e0
    0x2391a2d: jmp    2391a35
    0x2391a2f: mov    r14d,0x2
    0x2391a35: mov    eax,r14d
    0x2391a38: add    rsp,0x8
    0x2391a3c: pop    rbx
    0x2391a3d: pop    r12
    0x2391a3f: pop    r13
    0x2391a41: pop    r14
    0x2391a43: pop    r15
    0x2391a45: pop    rbp
    0x2391a46: ret
    */
    throw "TODO: reconstruct 0x2391960";
}
// XP2 pending 0x2391a50
void GameEffects::Requirements::SpecificLeaderEliminated::OnPlayerTurnStart(const GameEffects::PlayerReference & player) {
    /* XP2 assembly
    0x2391a50: jmp    1e7f7a0 <GameEffects::Requirements::SimpleRequirement::Invalidate()@plt>
    */
    throw "TODO: reconstruct 0x2391a50";
}
#endif // XP2 scaffold
