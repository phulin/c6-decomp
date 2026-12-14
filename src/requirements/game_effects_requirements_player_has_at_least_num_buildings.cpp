
#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerHasAtLeastNumBuildings
// XP2 pending 0x237f7e0
GameEffects::Requirements::PlayerHasAtLeastNumBuildings::~PlayerHasAtLeastNumBuildings() {
    /* XP2 assembly
    0x237f7e0: push   r15
    0x237f7e2: push   r14
    0x237f7e4: push   r12
    0x237f7e6: push   rbx
    0x237f7e7: push   rax
    0x237f7e8: mov    r12,rdi
    0x237f7eb: mov    rax,QWORD PTR [rip+0x179ed06]        # 3b1e4f8 <vtable for GameEffects::Requirements::PlayerHasAtLeastNumBuildings+0xf20f8>
    0x237f7f2: add    rax,0x10
    0x237f7f6: mov    QWORD PTR [r12],rax
    0x237f7fa: lea    r14,[r12+0x90]
    0x237f802: mov    rdi,r14
    0x237f805: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x237f80a: lea    r15,[r12+0xa0]
    0x237f812: mov    rdi,r15
    0x237f815: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x237f81a: lea    rbx,[r12+0xb0]
    0x237f822: mov    rdi,rbx
    0x237f825: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x237f82a: mov    rdi,rbx
    0x237f82d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x237f832: mov    rdi,r15
    0x237f835: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x237f83a: mov    rdi,r14
    0x237f83d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x237f842: mov    rdi,r12
    0x237f845: add    rsp,0x8
    0x237f849: pop    rbx
    0x237f84a: pop    r12
    0x237f84c: pop    r14
    0x237f84e: pop    r15
    0x237f850: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x237f855: mov    rbx,rax
    0x237f858: lea    rdi,[r12+0xb0]
    0x237f860: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x237f865: lea    rdi,[r12+0xa0]
    0x237f86d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x237f872: mov    rdi,r14
    0x237f875: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x237f87a: mov    rdi,r12
    0x237f87d: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x237f882: mov    rdi,rbx
    0x237f885: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x237f7e0";
}
// XP2 pending 0x237f890
GameEffects::Requirements::PlayerHasAtLeastNumBuildings::~PlayerHasAtLeastNumBuildings() {
    /* XP2 assembly
    0x237f890: push   rbx
    0x237f891: mov    rbx,rdi
    0x237f894: call   1e73e00 <GameEffects::Requirements::PlayerHasAtLeastNumBuildings::~PlayerHasAtLeastNumBuildings()@plt>
    0x237f899: mov    rdi,rbx
    0x237f89c: pop    rbx
    0x237f89d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x237f890";
}
// XP2 pending 0x237f540
void GameEffects::Requirements::PlayerHasAtLeastNumBuildings::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x237f540: ret
    */
    throw "TODO: reconstruct 0x237f540";
}
// XP2 pending 0x237f550
bool GameEffects::Requirements::PlayerHasAtLeastNumBuildings::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    /* XP2 assembly
    0x237f550: push   r15
    0x237f552: push   r14
    0x237f554: push   rbx
    0x237f555: sub    rsp,0xf0
    0x237f55c: mov    rbx,rsi
    0x237f55f: mov    r14,rdi
    0x237f562: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x237f567: mov    r15,rax
    0x237f56a: lea    rdi,[rsp+0x40]
    0x237f56f: mov    rsi,rbx
    0x237f572: call   1e2fde0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::RequirementParameters const&)@plt>
    0x237f577: lea    rsi,[rip+0xb19638]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x237f57e: lea    rdi,[rsp+0x30]
    0x237f583: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x237f588: lea    rdi,[rsp+0x18]
    0x237f58d: xor    esi,esi
    0x237f58f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x237f594: mov    rdx,QWORD PTR [rsp+0x30]
    0x237f599: mov    rcx,QWORD PTR [rsp+0x38]
    0x237f59e: lea    rdi,[rsp+0x8]
    0x237f5a3: lea    rsi,[rsp+0x40]
    0x237f5a8: lea    r8,[rsp+0x18]
    0x237f5ad: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x237f5b2: lea    rdi,[rsp+0x8]
    0x237f5b7: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x237f5bc: mov    DWORD PTR [r14+0x88],eax
    0x237f5c3: lea    rsi,[rip+0xb8f25e]        # 2f0e828 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameGreatPeople, GameCore::Cache::Game::GreatPeople>+0x118>
    0x237f5ca: lea    rdi,[rsp+0x20]
    0x237f5cf: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x237f5d4: mov    rsi,QWORD PTR [rsp+0x20]
    0x237f5d9: mov    rdx,QWORD PTR [rsp+0x28]
    0x237f5de: lea    rdi,[rsp+0x40]
    0x237f5e3: mov    r8d,0xffffffff
    0x237f5e9: mov    rcx,r15
    0x237f5ec: call   1e3c300 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> const&, unsigned int) const@plt>
    0x237f5f1: mov    DWORD PTR [r14+0x8c],eax
    0x237f5f8: call   1e3b090 <GameEffects::Instance::GetSignals()@plt>
    0x237f5fd: mov    rbx,rax
    0x237f600: lea    r15,[rsp+0xc0]
    0x237f608: mov    rdi,r15
    0x237f60b: mov    rsi,r14
    0x237f60e: call   237f780 <std::__1::function<void (GameCore::City::Instance*, GameCore::BuildingTypes, int, bool)>::function<GameEffects::Requirements::PlayerHasAtLeastNumBuildings::OnInitialize(GameEffects::RequirementParameters const&)::$_145, void>(GameEffects::Requirements::PlayerHasAtLeastNumBuildings::OnInitialize(GameEffects::RequirementParameters const&)::$_145)>
    0x237f613: lea    rsi,[rbx+0x1f8]
    0x237f61a: lea    rdi,[rsp+0x8]
    0x237f61f: mov    rdx,r15
    0x237f622: call   1ebb460 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance*, GameCore::BuildingTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::City::Instance*, GameCore::BuildingTypes, int, bool)>)@plt>
    0x237f627: lea    rdi,[r14+0x90]
    0x237f62e: lea    rsi,[rsp+0x8]
    0x237f633: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x237f638: lea    rdi,[rsp+0x8]
    0x237f63d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x237f642: lea    rdi,[rsp+0xc0]
    0x237f64a: call   1e237b0 <std::__1::function<void (GameCore::City::Instance*, GameCore::BuildingTypes, int, bool)>::~function()@plt>
    0x237f64f: lea    r15,[rsp+0x90]
    0x237f657: mov    rdi,r15
    0x237f65a: mov    rsi,r14
    0x237f65d: call   237f7a0 <std::__1::function<void (GameCore::City::Instance*, GameCore::BuildingTypes, int, bool)>::function<GameEffects::Requirements::PlayerHasAtLeastNumBuildings::OnInitialize(GameEffects::RequirementParameters const&)::$_146, void>(GameEffects::Requirements::PlayerHasAtLeastNumBuildings::OnInitialize(GameEffects::RequirementParameters const&)::$_146)>
    0x237f662: lea    rsi,[rbx+0x210]
    0x237f669: lea    rdi,[rsp+0x8]
    0x237f66e: mov    rdx,r15
    0x237f671: call   1ebb460 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance*, GameCore::BuildingTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::City::Instance*, GameCore::BuildingTypes, int, bool)>)@plt>
    0x237f676: lea    rdi,[r14+0xa0]
    0x237f67d: lea    rsi,[rsp+0x8]
    0x237f682: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x237f687: lea    rdi,[rsp+0x8]
    0x237f68c: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x237f691: lea    rdi,[rsp+0x90]
    0x237f699: call   1e237b0 <std::__1::function<void (GameCore::City::Instance*, GameCore::BuildingTypes, int, bool)>::~function()@plt>
    0x237f69e: lea    r15,[rsp+0x60]
    0x237f6a3: mov    rdi,r15
    0x237f6a6: mov    rsi,r14
    0x237f6a9: call   237f7c0 <std::__1::function<void (GameCore::City::Instance const*, GameCore::BuildingTypes, bool)>::function<GameEffects::Requirements::PlayerHasAtLeastNumBuildings::OnInitialize(GameEffects::RequirementParameters const&)::$_147, void>(GameEffects::Requirements::PlayerHasAtLeastNumBuildings::OnInitialize(GameEffects::RequirementParameters const&)::$_147)>
    0x237f6ae: add    rbx,0x228
    0x237f6b5: lea    rdi,[rsp+0x8]
    0x237f6ba: mov    rsi,rbx
    0x237f6bd: mov    rdx,r15
    0x237f6c0: call   1f97610 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance const*, GameCore::BuildingTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::City::Instance const*, GameCore::BuildingTypes, bool)>)@plt>
    0x237f6c5: add    r14,0xb0
    0x237f6cc: lea    rsi,[rsp+0x8]
    0x237f6d1: mov    rdi,r14
    0x237f6d4: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x237f6d9: lea    rdi,[rsp+0x8]
    0x237f6de: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x237f6e3: lea    rdi,[rsp+0x60]
    0x237f6e8: call   1ef11c0 <std::__1::function<void (GameCore::City::Instance const*, GameCore::BuildingTypes, bool)>::~function()@plt>
    0x237f6ed: lea    rdi,[rsp+0x40]
    0x237f6f2: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x237f6f7: mov    al,0x1
    0x237f6f9: add    rsp,0xf0
    0x237f700: pop    rbx
    0x237f701: pop    r14
    0x237f703: pop    r15
    0x237f705: ret
    0x237f706: mov    rbx,rax
    0x237f709: lea    rdi,[rsp+0x8]
    0x237f70e: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x237f713: jmp    237f718
    0x237f715: mov    rbx,rax
    0x237f718: lea    rdi,[rsp+0x60]
    0x237f71d: call   1ef11c0 <std::__1::function<void (GameCore::City::Instance const*, GameCore::BuildingTypes, bool)>::~function()@plt>
    0x237f722: jmp    237f76d
    0x237f724: mov    rbx,rax
    0x237f727: lea    rdi,[rsp+0x8]
    0x237f72c: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x237f731: jmp    237f736
    0x237f733: mov    rbx,rax
    0x237f736: lea    rdi,[rsp+0x90]
    0x237f73e: call   1e237b0 <std::__1::function<void (GameCore::City::Instance*, GameCore::BuildingTypes, int, bool)>::~function()@plt>
    0x237f743: jmp    237f76d
    0x237f745: mov    rbx,rax
    0x237f748: lea    rdi,[rsp+0x8]
    0x237f74d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x237f752: jmp    237f757
    0x237f754: mov    rbx,rax
    0x237f757: lea    rdi,[rsp+0xc0]
    0x237f75f: call   1e237b0 <std::__1::function<void (GameCore::City::Instance*, GameCore::BuildingTypes, int, bool)>::~function()@plt>
    0x237f764: jmp    237f76d
    0x237f766: jmp    237f76a
    0x237f768: jmp    237f76a
    0x237f76a: mov    rbx,rax
    0x237f76d: lea    rdi,[rsp+0x40]
    0x237f772: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x237f777: mov    rdi,rbx
    0x237f77a: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x237f550";
}
// XP2 pending 0x237f8b0
GameEffects::RequirementState GameEffects::Requirements::PlayerHasAtLeastNumBuildings::Test() {
    /* XP2 assembly
    0x237f8b0: push   rbx
    0x237f8b1: mov    rbx,rdi
    0x237f8b4: call   1e0c690 <GameEffects::Requirements::SimpleRequirement::GetContext() const@plt>
    0x237f8b9: mov    rdi,QWORD PTR [rax]
    0x237f8bc: call   1eafba0 <GameEffects::IPlayerInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IPlayerInterface>()@plt>
    0x237f8c1: mov    rcx,QWORD PTR [rax]
    0x237f8c4: mov    rdi,rax
    0x237f8c7: call   QWORD PTR [rcx+0x8]
    0x237f8ca: test   rax,rax
    0x237f8cd: je     237f8f1
    0x237f8cf: mov    rdi,rax
    0x237f8d2: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x237f8d7: mov    esi,DWORD PTR [rbx+0x8c]
    0x237f8dd: mov    rdi,rax
    0x237f8e0: call   1f36690 <GameCore::Player::Stats::GetNumBuildingsOfType(GameCore::BuildingTypes) const@plt>
    0x237f8e5: mov    ecx,eax
    0x237f8e7: xor    eax,eax
    0x237f8e9: cmp    ecx,DWORD PTR [rbx+0x88]
    0x237f8ef: jge    237f8f6
    0x237f8f1: mov    eax,0x1
    0x237f8f6: pop    rbx
    0x237f8f7: ret
    */
    throw "TODO: reconstruct 0x237f8b0";
}
// XP2 pending 0x237f900
void GameEffects::Requirements::PlayerHasAtLeastNumBuildings::OnBuildingChanged(const GameCore::City::Instance * city, GameCore::BuildingTypes eBuilding) {
    /* XP2 assembly
    0x237f900: push   rbp
    0x237f901: push   r14
    0x237f903: push   rbx
    0x237f904: mov    rbx,rsi
    0x237f907: mov    r14,rdi
    0x237f90a: test   rbx,rbx
    0x237f90d: je     237f94f
    0x237f90f: mov    rdi,r14
    0x237f912: call   1e0c690 <GameEffects::Requirements::SimpleRequirement::GetContext() const@plt>
    0x237f917: mov    rdi,QWORD PTR [rax]
    0x237f91a: call   1eafba0 <GameEffects::IPlayerInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IPlayerInterface>()@plt>
    0x237f91f: mov    rcx,QWORD PTR [rax]
    0x237f922: mov    rdi,rax
    0x237f925: call   QWORD PTR [rcx+0x8]
    0x237f928: test   rax,rax
    0x237f92b: je     237f94f
    0x237f92d: mov    rdi,rax
    0x237f930: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x237f935: mov    ebp,eax
    0x237f937: mov    rdi,rbx
    0x237f93a: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x237f93f: cmp    ebp,eax
    0x237f941: jne    237f94f
    0x237f943: mov    rdi,r14
    0x237f946: pop    rbx
    0x237f947: pop    r14
    0x237f949: pop    rbp
    0x237f94a: jmp    1e7f7a0 <GameEffects::Requirements::SimpleRequirement::Invalidate()@plt>
    0x237f94f: pop    rbx
    0x237f950: pop    r14
    0x237f952: pop    rbp
    0x237f953: ret
    */
    throw "TODO: reconstruct 0x237f900";
}
#endif // XP2 scaffold
