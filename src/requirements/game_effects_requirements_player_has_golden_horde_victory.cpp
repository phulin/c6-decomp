
#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerHasGoldenHordeVictory
// XP2 pending 0x2382680
GameEffects::Requirements::PlayerHasGoldenHordeVictory::~PlayerHasGoldenHordeVictory() {
    /* XP2 assembly
    0x2382680: push   r15
    0x2382682: push   r14
    0x2382684: push   rbx
    0x2382685: mov    rbx,rdi
    0x2382688: mov    rax,QWORD PTR [rip+0x1791559]        # 3b13be8 <vtable for GameEffects::Requirements::PlayerHasGoldenHordeVictory+0xe7238>
    0x238268f: add    rax,0x10
    0x2382693: mov    QWORD PTR [rbx],rax
    0x2382696: lea    r14,[rbx+0x88]
    0x238269d: mov    rdi,r14
    0x23826a0: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23826a5: mov    rdi,r14
    0x23826a8: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23826ad: mov    rdi,rbx
    0x23826b0: pop    rbx
    0x23826b1: pop    r14
    0x23826b3: pop    r15
    0x23826b5: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23826ba: mov    r15,rax
    0x23826bd: mov    rdi,r14
    0x23826c0: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23826c5: mov    rdi,rbx
    0x23826c8: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23826cd: mov    rdi,r15
    0x23826d0: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2382680";
}
// XP2 pending 0x23826e0
GameEffects::Requirements::PlayerHasGoldenHordeVictory::~PlayerHasGoldenHordeVictory() {
    /* XP2 assembly
    0x23826e0: push   rbx
    0x23826e1: mov    rbx,rdi
    0x23826e4: call   1e85d80 <GameEffects::Requirements::PlayerHasGoldenHordeVictory::~PlayerHasGoldenHordeVictory()@plt>
    0x23826e9: mov    rdi,rbx
    0x23826ec: pop    rbx
    0x23826ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23826e0";
}
// XP2 pending 0x2381f90
void GameEffects::Requirements::PlayerHasGoldenHordeVictory::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2381f90: ret
    */
    throw "TODO: reconstruct 0x2381f90";
}
// XP2 pending 0x2381fa0
void GameEffects::Requirements::PlayerHasGoldenHordeVictory::PushTextArguments(GameEffects::LocalizedString & str) const {
    /* XP2 assembly
    0x2381fa0: push   rbp
    0x2381fa1: push   r15
    0x2381fa3: push   r14
    0x2381fa5: push   r13
    0x2381fa7: push   r12
    0x2381fa9: push   rbx
    0x2381faa: sub    rsp,0xa8
    0x2381fb1: mov    r15,rsi
    0x2381fb4: mov    r13,rdi
    0x2381fb7: call   1e0c690 <GameEffects::Requirements::SimpleRequirement::GetContext() const@plt>
    0x2381fbc: mov    rdi,QWORD PTR [rax]
    0x2381fbf: call   1f51c80 <GameEffects::IGameInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IGameInterface>()@plt>
    0x2381fc4: mov    rbx,rax
    0x2381fc7: test   rbx,rbx
    0x2381fca: je     238228f
    0x2381fd0: mov    rdi,r13
    0x2381fd3: call   1f74420 <GameEffects::Requirements::SimpleRequirement::GetSubject() const@plt>
    0x2381fd8: mov    r14,rax
    0x2381fdb: mov    rdi,QWORD PTR [r14]
    0x2381fde: call   1eafba0 <GameEffects::IPlayerInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IPlayerInterface>()@plt>
    0x2381fe3: mov    rbp,rax
    0x2381fe6: test   rbp,rbp
    0x2381fe9: jne    2381fff
    0x2381feb: mov    rdi,QWORD PTR [r14]
    0x2381fee: call   1eafba0 <GameEffects::IPlayerInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IPlayerInterface>()@plt>
    0x2381ff3: mov    rbp,rax
    0x2381ff6: test   rbp,rbp
    0x2381ff9: je     238228f
    0x2381fff: mov    rax,QWORD PTR [rbp+0x0]
    0x2382003: mov    rdi,rbp
    0x2382006: call   QWORD PTR [rax+0x10]
    0x2382009: mov    r14d,eax
    0x238200c: mov    rax,QWORD PTR [rbx]
    0x238200f: mov    rdi,rbx
    0x2382012: call   QWORD PTR [rax+0x8]
    0x2382015: mov    r12,rax
    0x2382018: test   r12,r12
    0x238201b: je     238228f
    0x2382021: mov    rax,QWORD PTR [rbp+0x0]
    0x2382025: mov    rdi,rbp
    0x2382028: call   QWORD PTR [rax]
    0x238202a: mov    rbx,rax
    0x238202d: test   rbx,rbx
    0x2382030: je     23820b7
    0x2382036: mov    rdi,rbx
    0x2382039: call   1f07490 <GameEffects::Requirements::PlayerHasGoldenHordeVictory::GetBarbariansKilledNum(GameCore::Player::Instance const*)@plt>
    0x238203e: mov    rdi,r15
    0x2382041: mov    esi,eax
    0x2382043: call   1f7d3d0 <Localization::String::PushArgument(int)@plt>
    0x2382048: mov    rdi,r15
    0x238204b: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x2382050: lea    rdx,[rip+0xb1a703]        # 2e9c75a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x702a>
    0x2382057: mov    rdi,r15
    0x238205a: mov    esi,eax
    0x238205c: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x2382061: mov    rdi,rbx
    0x2382064: call   1ed2360 <GameEffects::Requirements::PlayerHasGoldenHordeVictory::GetBarbariansCampsClearedNum(GameCore::Player::Instance const*)@plt>
    0x2382069: mov    rdi,r15
    0x238206c: mov    esi,eax
    0x238206e: call   1f7d3d0 <Localization::String::PushArgument(int)@plt>
    0x2382073: mov    rdi,r15
    0x2382076: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x238207b: lea    rdx,[rip+0xb1a6e4]        # 2e9c766 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x7036>
    0x2382082: mov    rdi,r15
    0x2382085: mov    esi,eax
    0x2382087: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x238208c: mov    rdi,rbx
    0x238208f: call   1eb9a50 <GameEffects::Requirements::PlayerHasGoldenHordeVictory::GetUnpillagedImprovementNum(GameCore::Player::Instance const*)@plt>
    0x2382094: mov    rdi,r15
    0x2382097: mov    esi,eax
    0x2382099: call   1f7d3d0 <Localization::String::PushArgument(int)@plt>
    0x238209e: mov    rdi,r15
    0x23820a1: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x23820a6: lea    rdx,[rip+0xb1a6c3]        # 2e9c770 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x7040>
    0x23820ad: mov    rdi,r15
    0x23820b0: mov    esi,eax
    0x23820b2: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x23820b7: mov    rdi,r12
    0x23820ba: call   1e18990 <GameCore::Game::Instance::GetPlayerManager() const@plt>
    0x23820bf: mov    rdi,rax
    0x23820c2: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x23820c7: mov    rbx,rax
    0x23820ca: xorps  xmm0,xmm0
    0x23820cd: movaps XMMWORD PTR [rsp],xmm0
    0x23820d1: mov    QWORD PTR [rsp+0x10],0x0
    0x23820da: mov    rsi,QWORD PTR [rip+0x1788147]        # 3b0a228 <GameEffects::Requirements::PlayerHasGoldenHordeVictory::GetBarbariansKilledScore(GameCore::Player::Instance const*)+0x1787e68>
    0x23820e1: lea    rdi,[rsp+0x90]
    0x23820e9: call   1f101c0 <fastdelegate::FastDelegate1<GameCore::Player::Instance const*, int>::FastDelegate1(int (*)(GameCore::Player::Instance const*))@plt>
    0x23820ee: lea    rsi,[rip+0xb1a689]        # 2e9c77e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x704e>
    0x23820f5: lea    r9,[rsp+0x90]
    0x23820fd: mov    rdi,r13
    0x2382100: mov    edx,r14d
    0x2382103: mov    rcx,r15
    0x2382106: mov    r8,rbx
    0x2382109: call   1effe40 <GameEffects::Requirements::PlayerHasGoldenHordeVictory::AddStatusIcon(char const*, GameCore::PlayerTypes, Localization::String&, eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const&, fastdelegate::FastDelegate1<GameCore::Player::Instance const*, int>) const@plt>
    0x238210e: mov    rsi,QWORD PTR [rip+0x1785cc3]        # 3b07dd8 <GameEffects::Requirements::PlayerHasGoldenHordeVictory::GetBarbariansCampsClearedScore(GameCore::Player::Instance const*)+0x1785a08>
    0x2382115: lea    rdi,[rsp+0x78]
    0x238211a: call   1f101c0 <fastdelegate::FastDelegate1<GameCore::Player::Instance const*, int>::FastDelegate1(int (*)(GameCore::Player::Instance const*))@plt>
    0x238211f: lea    rsi,[rip+0xb1a668]        # 2e9c78e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x705e>
    0x2382126: lea    r9,[rsp+0x78]
    0x238212b: mov    rdi,r13
    0x238212e: mov    edx,r14d
    0x2382131: mov    rcx,r15
    0x2382134: mov    r8,rbx
    0x2382137: call   1effe40 <GameEffects::Requirements::PlayerHasGoldenHordeVictory::AddStatusIcon(char const*, GameCore::PlayerTypes, Localization::String&, eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const&, fastdelegate::FastDelegate1<GameCore::Player::Instance const*, int>) const@plt>
    0x238213c: mov    rsi,QWORD PTR [rip+0x1787c55]        # 3b09d98 <GameEffects::Requirements::PlayerHasGoldenHordeVictory::GetUnpillagedImprovementScore(GameCore::Player::Instance const*)+0x17879b8>
    0x2382143: lea    rdi,[rsp+0x60]
    0x2382148: call   1f101c0 <fastdelegate::FastDelegate1<GameCore::Player::Instance const*, int>::FastDelegate1(int (*)(GameCore::Player::Instance const*))@plt>
    0x238214d: lea    rsi,[rip+0xb1a648]        # 2e9c79c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x706c>
    0x2382154: lea    r9,[rsp+0x60]
    0x2382159: mov    rdi,r13
    0x238215c: mov    edx,r14d
    0x238215f: mov    rcx,r15
    0x2382162: mov    r8,rbx
    0x2382165: call   1effe40 <GameEffects::Requirements::PlayerHasGoldenHordeVictory::AddStatusIcon(char const*, GameCore::PlayerTypes, Localization::String&, eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const&, fastdelegate::FastDelegate1<GameCore::Player::Instance const*, int>) const@plt>
    0x238216a: mov    rsi,QWORD PTR [rip+0x17880b7]        # 3b0a228 <GameEffects::Requirements::PlayerHasGoldenHordeVictory::GetBarbariansKilledScore(GameCore::Player::Instance const*)+0x1787e68>
    0x2382171: lea    rdi,[rsp+0x48]
    0x2382176: call   1f101c0 <fastdelegate::FastDelegate1<GameCore::Player::Instance const*, int>::FastDelegate1(int (*)(GameCore::Player::Instance const*))@plt>
    0x238217b: mov    rsi,rsp
    0x238217e: lea    rcx,[rsp+0x48]
    0x2382183: mov    rdi,r13
    0x2382186: mov    rdx,rbx
    0x2382189: call   1e44070 <GameEffects::Requirements::PlayerHasGoldenHordeVictory::CalculatePoints(std::__1::vector<std::__1::tuple<GameCore::Player::Instance*, int>, std::__1::allocator<std::__1::tuple<GameCore::Player::Instance*, int> > >&, eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const&, fastdelegate::FastDelegate1<GameCore::Player::Instance const*, int>) const@plt>
    0x238218e: mov    rsi,QWORD PTR [rip+0x1785c43]        # 3b07dd8 <GameEffects::Requirements::PlayerHasGoldenHordeVictory::GetBarbariansCampsClearedScore(GameCore::Player::Instance const*)+0x1785a08>
    0x2382195: lea    rdi,[rsp+0x30]
    0x238219a: call   1f101c0 <fastdelegate::FastDelegate1<GameCore::Player::Instance const*, int>::FastDelegate1(int (*)(GameCore::Player::Instance const*))@plt>
    0x238219f: mov    rsi,rsp
    0x23821a2: lea    rcx,[rsp+0x30]
    0x23821a7: mov    rdi,r13
    0x23821aa: mov    rdx,rbx
    0x23821ad: call   1e44070 <GameEffects::Requirements::PlayerHasGoldenHordeVictory::CalculatePoints(std::__1::vector<std::__1::tuple<GameCore::Player::Instance*, int>, std::__1::allocator<std::__1::tuple<GameCore::Player::Instance*, int> > >&, eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const&, fastdelegate::FastDelegate1<GameCore::Player::Instance const*, int>) const@plt>
    0x23821b2: mov    rsi,QWORD PTR [rip+0x1787bdf]        # 3b09d98 <GameEffects::Requirements::PlayerHasGoldenHordeVictory::GetUnpillagedImprovementScore(GameCore::Player::Instance const*)+0x17879b8>
    0x23821b9: lea    rdi,[rsp+0x18]
    0x23821be: call   1f101c0 <fastdelegate::FastDelegate1<GameCore::Player::Instance const*, int>::FastDelegate1(int (*)(GameCore::Player::Instance const*))@plt>
    0x23821c3: mov    rsi,rsp
    0x23821c6: lea    rcx,[rsp+0x18]
    0x23821cb: mov    rdi,r13
    0x23821ce: mov    rdx,rbx
    0x23821d1: call   1e44070 <GameEffects::Requirements::PlayerHasGoldenHordeVictory::CalculatePoints(std::__1::vector<std::__1::tuple<GameCore::Player::Instance*, int>, std::__1::allocator<std::__1::tuple<GameCore::Player::Instance*, int> > >&, eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const&, fastdelegate::FastDelegate1<GameCore::Player::Instance const*, int>) const@plt>
    0x23821d6: mov    rbp,QWORD PTR [rsp]
    0x23821da: xor    ebx,ebx
    0x23821dc: cmp    rbp,QWORD PTR [rsp+0x8]
    0x23821e1: jne    23821fb
    0x23821e3: jmp    238220c
    0x23821e5: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x23821f0: add    rbp,0x10
    0x23821f4: cmp    rbp,QWORD PTR [rsp+0x8]
    0x23821f9: je     238220c
    0x23821fb: mov    rdi,QWORD PTR [rbp+0x0]
    0x23821ff: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2382204: cmp    eax,r14d
    0x2382207: jne    23821f0
    0x2382209: mov    ebx,DWORD PTR [rbp+0x8]
    0x238220c: mov    rdi,r15
    0x238220f: mov    esi,ebx
    0x2382211: call   1f7d3d0 <Localization::String::PushArgument(int)@plt>
    0x2382216: mov    rdi,r15
    0x2382219: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x238221e: lea    rdx,[rip+0xbe58a8]        # 2f67acd <Serialization::CurrentVersion+0x201>
    0x2382225: mov    rdi,r15
    0x2382228: mov    esi,eax
    0x238222a: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x238222f: mov    rsi,rsp
    0x2382232: call   1ebee60 <GameEffects::Requirements::PlayerHasGoldenHordeVictory::FilterByHighestScore(std::__1::vector<std::__1::tuple<GameCore::Player::Instance*, int>, std::__1::allocator<std::__1::tuple<GameCore::Player::Instance*, int> > >&) const@plt>
    0x2382237: mov    rsi,rsp
    0x238223a: mov    edx,r14d
    0x238223d: call   1ea78e0 <GameEffects::Requirements::PlayerHasGoldenHordeVictory::ContainsPlayer(std::__1::vector<std::__1::tuple<GameCore::Player::Instance*, int>, std::__1::allocator<std::__1::tuple<GameCore::Player::Instance*, int> > >&, GameCore::PlayerTypes) const@plt>
    0x2382242: xor    edi,edi
    0x2382244: test   al,al
    0x2382246: je     238225e
    0x2382248: mov    rax,QWORD PTR [rsp+0x8]
    0x238224d: sub    rax,QWORD PTR [rsp]
    0x2382251: xor    edi,edi
    0x2382253: cmp    rax,0x10
    0x2382257: sete   dil
    0x238225b: add    edi,0x1
    0x238225e: call   1f95c20 <GameEffects::SubRequirementStateIcon(GameEffects::SubRequirementState)@plt>
    0x2382263: mov    rdi,r15
    0x2382266: mov    rsi,rax
    0x2382269: call   1f91940 <Localization::String::PushArgument(char const*)@plt>
    0x238226e: mov    rdi,r15
    0x2382271: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x2382276: lea    rdx,[rip+0xb1a52e]        # 2e9c7ab <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x707b>
    0x238227d: mov    rdi,r15
    0x2382280: mov    esi,eax
    0x2382282: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x2382287: mov    rdi,rsp
    0x238228a: call   1f7aaf0 <std::__1::__vector_base<std::__1::tuple<GameCore::Player::Instance*, int>, std::__1::allocator<std::__1::tuple<GameCore::Player::Instance*, int> > >::~__vector_base()@plt>
    0x238228f: add    rsp,0xa8
    0x2382296: pop    rbx
    0x2382297: pop    r12
    0x2382299: pop    r13
    0x238229b: pop    r14
    0x238229d: pop    r15
    0x238229f: pop    rbp
    0x23822a0: ret
    0x23822a1: jmp    23822a9
    0x23822a3: jmp    23822a9
    0x23822a5: jmp    23822a9
    0x23822a7: jmp    23822a9
    0x23822a9: mov    rbx,rax
    0x23822ac: mov    rdi,rsp
    0x23822af: call   1f7aaf0 <std::__1::__vector_base<std::__1::tuple<GameCore::Player::Instance*, int>, std::__1::allocator<std::__1::tuple<GameCore::Player::Instance*, int> > >::~__vector_base()@plt>
    0x23822b4: mov    rdi,rbx
    0x23822b7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2381fa0";
}
// XP2 pending 0x23825d0
bool GameEffects::Requirements::PlayerHasGoldenHordeVictory::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    /* XP2 assembly
    0x23825d0: push   r15
    0x23825d2: push   r14
    0x23825d4: push   rbx
    0x23825d5: sub    rsp,0x40
    0x23825d9: mov    rbx,rdi
    0x23825dc: call   1e3b090 <GameEffects::Instance::GetSignals()@plt>
    0x23825e1: lea    r14,[rax+0x708]
    0x23825e8: lea    r15,[rsp+0x10]
    0x23825ed: mov    rdi,r15
    0x23825f0: mov    rsi,rbx
    0x23825f3: call   2382660 <std::__1::function<void (unsigned int)>::function<GameEffects::Requirements::PlayerHasGoldenHordeVictory::OnInitialize(GameEffects::RequirementParameters const&)::$_174, void>(GameEffects::Requirements::PlayerHasGoldenHordeVictory::OnInitialize(GameEffects::RequirementParameters const&)::$_174)>
    0x23825f8: mov    rdi,rsp
    0x23825fb: mov    rsi,r14
    0x23825fe: mov    rdx,r15
    0x2382601: call   1f23f40 <GameCore::Message::SignalBase::ProtoSignal<void (unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (unsigned int)>)@plt>
    0x2382606: add    rbx,0x88
    0x238260d: mov    rsi,rsp
    0x2382610: mov    rdi,rbx
    0x2382613: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2382618: mov    rdi,rsp
    0x238261b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2382620: lea    rdi,[rsp+0x10]
    0x2382625: call   1e8c9a0 <std::__1::function<void (unsigned int)>::~function()@plt>
    0x238262a: mov    al,0x1
    0x238262c: add    rsp,0x40
    0x2382630: pop    rbx
    0x2382631: pop    r14
    0x2382633: pop    r15
    0x2382635: ret
    0x2382636: mov    rbx,rax
    0x2382639: mov    rdi,rsp
    0x238263c: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2382641: jmp    2382646
    0x2382643: mov    rbx,rax
    0x2382646: lea    rdi,[rsp+0x10]
    0x238264b: call   1e8c9a0 <std::__1::function<void (unsigned int)>::~function()@plt>
    0x2382650: mov    rdi,rbx
    0x2382653: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x23825d0";
}
// XP2 pending 0x2382700
GameEffects::RequirementState GameEffects::Requirements::PlayerHasGoldenHordeVictory::Test() {
    /* XP2 assembly
    0x2382700: push   rbp
    0x2382701: push   r15
    0x2382703: push   r14
    0x2382705: push   r13
    0x2382707: push   r12
    0x2382709: push   rbx
    0x238270a: sub    rsp,0x2d8
    0x2382711: mov    r15,rdi
    0x2382714: call   1e0c690 <GameEffects::Requirements::SimpleRequirement::GetContext() const@plt>
    0x2382719: mov    rdi,QWORD PTR [rax]
    0x238271c: call   1f51c80 <GameEffects::IGameInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IGameInterface>()@plt>
    0x2382721: mov    rbp,rax
    0x2382724: mov    r14d,0x1
    0x238272a: test   rbp,rbp
    0x238272d: je     23829f6
    0x2382733: mov    rdi,r15
    0x2382736: call   1f74420 <GameEffects::Requirements::SimpleRequirement::GetSubject() const@plt>
    0x238273b: mov    rbx,rax
    0x238273e: mov    rdi,QWORD PTR [rbx]
    0x2382741: call   1eafba0 <GameEffects::IPlayerInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IPlayerInterface>()@plt>
    0x2382746: test   rax,rax
    0x2382749: jne    238275c
    0x238274b: mov    rdi,QWORD PTR [rbx]
    0x238274e: call   1eafba0 <GameEffects::IPlayerInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IPlayerInterface>()@plt>
    0x2382753: test   rax,rax
    0x2382756: je     23829f6
    0x238275c: mov    rcx,QWORD PTR [rax]
    0x238275f: mov    rdi,rax
    0x2382762: call   QWORD PTR [rcx+0x10]
    0x2382765: mov    DWORD PTR [rsp+0xc],eax
    0x2382769: mov    rax,QWORD PTR [rbp+0x0]
    0x238276d: mov    rdi,rbp
    0x2382770: call   QWORD PTR [rax+0x8]
    0x2382773: test   rax,rax
    0x2382776: je     23829f6
    0x238277c: mov    rdi,rax
    0x238277f: call   1e18990 <GameCore::Game::Instance::GetPlayerManager() const@plt>
    0x2382784: mov    rdi,rax
    0x2382787: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x238278c: mov    r12,rax
    0x238278f: mov    rdi,r12
    0x2382792: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x2382797: mov    rbx,rax
    0x238279a: mov    rdi,r12
    0x238279d: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x23827a2: mov    rbp,rax
    0x23827a5: lea    rax,[rsp+0xc]
    0x23827aa: mov    QWORD PTR [rsp+0xb0],rax
    0x23827b2: cmp    rbx,rbp
    0x23827b5: je     23829f6
    0x23827bb: lea    r13,[rsp+0xb0]
    0x23827c3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x23827d0: mov    rsi,QWORD PTR [rbx]
    0x23827d3: mov    rdi,r13
    0x23827d6: call   2402410 <GameEffects::Requirements::PlayerHasGoldenHordeVictory::Test()::$_176::operator()(GameCore::Player::Instance const*) const>
    0x23827db: test   al,al
    0x23827dd: jne    23827ed
    0x23827df: add    rbx,0x8
    0x23827e3: cmp    rbp,rbx
    0x23827e6: jne    23827d0
    0x23827e8: jmp    23829f6
    0x23827ed: xorps  xmm0,xmm0
    0x23827f0: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x23827f5: mov    QWORD PTR [rsp+0x20],0x0
    0x23827fe: mov    rsi,QWORD PTR [rip+0x1787a23]        # 3b0a228 <GameEffects::Requirements::PlayerHasGoldenHordeVictory::GetBarbariansKilledScore(GameCore::Player::Instance const*)+0x1787e68>
    0x2382805: lea    rdi,[rsp+0x98]
    0x238280d: call   1f101c0 <fastdelegate::FastDelegate1<GameCore::Player::Instance const*, int>::FastDelegate1(int (*)(GameCore::Player::Instance const*))@plt>
    0x2382812: lea    rsi,[rsp+0x10]
    0x2382817: lea    rcx,[rsp+0x98]
    0x238281f: mov    rdi,r15
    0x2382822: mov    rdx,r12
    0x2382825: call   1e44070 <GameEffects::Requirements::PlayerHasGoldenHordeVictory::CalculatePoints(std::__1::vector<std::__1::tuple<GameCore::Player::Instance*, int>, std::__1::allocator<std::__1::tuple<GameCore::Player::Instance*, int> > >&, eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const&, fastdelegate::FastDelegate1<GameCore::Player::Instance const*, int>) const@plt>
    0x238282a: mov    rsi,QWORD PTR [rip+0x17855a7]        # 3b07dd8 <GameEffects::Requirements::PlayerHasGoldenHordeVictory::GetBarbariansCampsClearedScore(GameCore::Player::Instance const*)+0x1785a08>
    0x2382831: lea    rdi,[rsp+0x80]
    0x2382839: call   1f101c0 <fastdelegate::FastDelegate1<GameCore::Player::Instance const*, int>::FastDelegate1(int (*)(GameCore::Player::Instance const*))@plt>
    0x238283e: lea    rsi,[rsp+0x10]
    0x2382843: lea    rcx,[rsp+0x80]
    0x238284b: mov    rdi,r15
    0x238284e: mov    rdx,r12
    0x2382851: call   1e44070 <GameEffects::Requirements::PlayerHasGoldenHordeVictory::CalculatePoints(std::__1::vector<std::__1::tuple<GameCore::Player::Instance*, int>, std::__1::allocator<std::__1::tuple<GameCore::Player::Instance*, int> > >&, eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const&, fastdelegate::FastDelegate1<GameCore::Player::Instance const*, int>) const@plt>
    0x2382856: mov    rsi,QWORD PTR [rip+0x178753b]        # 3b09d98 <GameEffects::Requirements::PlayerHasGoldenHordeVictory::GetUnpillagedImprovementScore(GameCore::Player::Instance const*)+0x17879b8>
    0x238285d: lea    rdi,[rsp+0x68]
    0x2382862: call   1f101c0 <fastdelegate::FastDelegate1<GameCore::Player::Instance const*, int>::FastDelegate1(int (*)(GameCore::Player::Instance const*))@plt>
    0x2382867: lea    rsi,[rsp+0x10]
    0x238286c: lea    rcx,[rsp+0x68]
    0x2382871: mov    rdi,r15
    0x2382874: mov    rdx,r12
    0x2382877: call   1e44070 <GameEffects::Requirements::PlayerHasGoldenHordeVictory::CalculatePoints(std::__1::vector<std::__1::tuple<GameCore::Player::Instance*, int>, std::__1::allocator<std::__1::tuple<GameCore::Player::Instance*, int> > >&, eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const&, fastdelegate::FastDelegate1<GameCore::Player::Instance const*, int>) const@plt>
    0x238287c: lea    rsi,[rsp+0x10]
    0x2382881: call   1ebee60 <GameEffects::Requirements::PlayerHasGoldenHordeVictory::FilterByHighestScore(std::__1::vector<std::__1::tuple<GameCore::Player::Instance*, int>, std::__1::allocator<std::__1::tuple<GameCore::Player::Instance*, int> > >&) const@plt>
    0x2382886: mov    edx,DWORD PTR [rsp+0xc]
    0x238288a: lea    rsi,[rsp+0x10]
    0x238288f: call   1ea78e0 <GameEffects::Requirements::PlayerHasGoldenHordeVictory::ContainsPlayer(std::__1::vector<std::__1::tuple<GameCore::Player::Instance*, int>, std::__1::allocator<std::__1::tuple<GameCore::Player::Instance*, int> > >&, GameCore::PlayerTypes) const@plt>
    0x2382894: test   al,al
    0x2382896: je     23829ec
    0x238289c: mov    rax,QWORD PTR [rsp+0x18]
    0x23828a1: sub    rax,QWORD PTR [rsp+0x10]
    0x23828a6: cmp    rax,0x10
    0x23828aa: jne    23828be
    0x23828ac: lea    rdi,[rsp+0x10]
    0x23828b1: call   1f7aaf0 <std::__1::__vector_base<std::__1::tuple<GameCore::Player::Instance*, int>, std::__1::allocator<std::__1::tuple<GameCore::Player::Instance*, int> > >::~__vector_base()@plt>
    0x23828b6: xor    r14d,r14d
    0x23828b9: jmp    23829f6
    0x23828be: xorps  xmm0,xmm0
    0x23828c1: movaps XMMWORD PTR [rsp+0x30],xmm0
    0x23828c6: mov    QWORD PTR [rsp+0x40],0x0
    0x23828cf: lea    r12,[rsp+0xb0]
    0x23828d7: mov    rdi,r12
    0x23828da: call   1e70d20 <eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator>::fixed_vector()@plt>
    0x23828df: mov    rbx,QWORD PTR [rsp+0x10]
    0x23828e4: mov    rbp,QWORD PTR [rsp+0x18]
    0x23828e9: mov    QWORD PTR [rsp+0x48],r12
    0x23828ee: cmp    rbx,rbp
    0x23828f1: je     2382914
    0x23828f3: lea    r12,[rsp+0x48]
    0x23828f8: nop    DWORD PTR [rax+rax*1+0x0]
    0x2382900: mov    rdi,r12
    0x2382903: mov    rsi,rbx
    0x2382906: call   2402430 <GameEffects::Requirements::PlayerHasGoldenHordeVictory::Test()::$_177::operator()(std::__1::tuple<GameCore::Player::Instance*, int>&) const>
    0x238290b: add    rbx,0x10
    0x238290f: cmp    rbp,rbx
    0x2382912: jne    2382900
    0x2382914: mov    rsi,QWORD PTR [rip+0x179d03d]        # 3b1f958 <GameEffects::Requirements::PlayerHasGoldenHordeVictory::GetPlayerScore(GameCore::Player::Instance const*)+0x179cf08>
    0x238291b: lea    rdi,[rsp+0x50]
    0x2382920: call   1f101c0 <fastdelegate::FastDelegate1<GameCore::Player::Instance const*, int>::FastDelegate1(int (*)(GameCore::Player::Instance const*))@plt>
    0x2382925: lea    rsi,[rsp+0x30]
    0x238292a: lea    rdx,[rsp+0xb0]
    0x2382932: lea    rcx,[rsp+0x50]
    0x2382937: mov    rdi,r15
    0x238293a: call   1e44070 <GameEffects::Requirements::PlayerHasGoldenHordeVictory::CalculatePoints(std::__1::vector<std::__1::tuple<GameCore::Player::Instance*, int>, std::__1::allocator<std::__1::tuple<GameCore::Player::Instance*, int> > >&, eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const&, fastdelegate::FastDelegate1<GameCore::Player::Instance const*, int>) const@plt>
    0x238293f: mov    edx,DWORD PTR [rsp+0xc]
    0x2382943: lea    rsi,[rsp+0x30]
    0x2382948: call   1ea78e0 <GameEffects::Requirements::PlayerHasGoldenHordeVictory::ContainsPlayer(std::__1::vector<std::__1::tuple<GameCore::Player::Instance*, int>, std::__1::allocator<std::__1::tuple<GameCore::Player::Instance*, int> > >&, GameCore::PlayerTypes) const@plt>
    0x238294d: test   al,al
    0x238294f: je     23829d5
    0x2382955: mov    rax,QWORD PTR [rsp+0x18]
    0x238295a: sub    rax,QWORD PTR [rsp+0x10]
    0x238295f: cmp    rax,0x10
    0x2382963: je     23829b9
    0x2382965: mov    rcx,QWORD PTR [rsp+0x30]
    0x238296a: mov    r15,QWORD PTR [rsp+0x38]
    0x238296f: cmp    rcx,r15
    0x2382972: je     23829a4
    0x2382974: mov    rbx,rcx
    0x2382977: add    rbx,0x10
    0x238297b: cmp    rbx,r15
    0x238297e: je     23829a4
    0x2382980: mov    rbp,rcx
    0x2382983: mov    rdi,rbx
    0x2382986: mov    rsi,rbp
    0x2382989: call   23f8fb0 <GameEffects::Requirements::PlayerHasGoldenHordeVictory::Test()::$_175::operator()(std::__1::tuple<GameCore::Player::Instance*, int> const&, std::__1::tuple<GameCore::Player::Instance*, int> const&) const>
    0x238298e: mov    rcx,rbx
    0x2382991: test   al,al
    0x2382993: jne    2382998
    0x2382995: mov    rcx,rbp
    0x2382998: add    rbx,0x10
    0x238299c: mov    rbp,rcx
    0x238299f: cmp    r15,rbx
    0x23829a2: jne    2382983
    0x23829a4: cmp    QWORD PTR [rsp+0x38],rcx
    0x23829a9: je     23829d5
    0x23829ab: mov    rdi,QWORD PTR [rcx]
    0x23829ae: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x23829b3: cmp    eax,DWORD PTR [rsp+0xc]
    0x23829b7: jne    23829d5
    0x23829b9: lea    rdi,[rsp+0xb0]
    0x23829c1: call   1f5e950 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::~vector()@plt>
    0x23829c6: lea    rdi,[rsp+0x30]
    0x23829cb: call   1f7aaf0 <std::__1::__vector_base<std::__1::tuple<GameCore::Player::Instance*, int>, std::__1::allocator<std::__1::tuple<GameCore::Player::Instance*, int> > >::~__vector_base()@plt>
    0x23829d0: jmp    23828ac
    0x23829d5: lea    rdi,[rsp+0xb0]
    0x23829dd: call   1f5e950 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::~vector()@plt>
    0x23829e2: lea    rdi,[rsp+0x30]
    0x23829e7: call   1f7aaf0 <std::__1::__vector_base<std::__1::tuple<GameCore::Player::Instance*, int>, std::__1::allocator<std::__1::tuple<GameCore::Player::Instance*, int> > >::~__vector_base()@plt>
    0x23829ec: lea    rdi,[rsp+0x10]
    0x23829f1: call   1f7aaf0 <std::__1::__vector_base<std::__1::tuple<GameCore::Player::Instance*, int>, std::__1::allocator<std::__1::tuple<GameCore::Player::Instance*, int> > >::~__vector_base()@plt>
    0x23829f6: mov    eax,r14d
    0x23829f9: add    rsp,0x2d8
    0x2382a00: pop    rbx
    0x2382a01: pop    r12
    0x2382a03: pop    r13
    0x2382a05: pop    r14
    0x2382a07: pop    r15
    0x2382a09: pop    rbp
    0x2382a0a: ret
    0x2382a0b: jmp    2382a1b
    0x2382a0d: mov    rbx,rax
    0x2382a10: jmp    2382a2b
    0x2382a12: jmp    2382a1b
    0x2382a14: mov    rbx,rax
    0x2382a17: jmp    2382a35
    0x2382a19: jmp    2382a1b
    0x2382a1b: mov    rbx,rax
    0x2382a1e: lea    rdi,[rsp+0xb0]
    0x2382a26: call   1f5e950 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::~vector()@plt>
    0x2382a2b: lea    rdi,[rsp+0x30]
    0x2382a30: call   1f7aaf0 <std::__1::__vector_base<std::__1::tuple<GameCore::Player::Instance*, int>, std::__1::allocator<std::__1::tuple<GameCore::Player::Instance*, int> > >::~__vector_base()@plt>
    0x2382a35: lea    rdi,[rsp+0x10]
    0x2382a3a: call   1f7aaf0 <std::__1::__vector_base<std::__1::tuple<GameCore::Player::Instance*, int>, std::__1::allocator<std::__1::tuple<GameCore::Player::Instance*, int> > >::~__vector_base()@plt>
    0x2382a3f: mov    rdi,rbx
    0x2382a42: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2382700";
}
// XP2 pending 0x2382a60
void GameEffects::Requirements::PlayerHasGoldenHordeVictory::OnGameTurnStarted() {
    /* XP2 assembly
    0x2382a60: jmp    1e7f7a0 <GameEffects::Requirements::SimpleRequirement::Invalidate()@plt>
    */
    throw "TODO: reconstruct 0x2382a60";
}
// XP2 pending 0x23824e0
void GameEffects::Requirements::PlayerHasGoldenHordeVictory::FilterByHighestScore(GameEffects::Requirements::PlayerScoreVec & player_scores) const {
    /* XP2 assembly
    0x23824e0: push   r15
    0x23824e2: push   r14
    0x23824e4: push   r13
    0x23824e6: push   r12
    0x23824e8: push   rbx
    0x23824e9: sub    rsp,0x10
    0x23824ed: mov    r14,rsi
    0x23824f0: mov    rbx,QWORD PTR [r14]
    0x23824f3: mov    r12,QWORD PTR [r14+0x8]
    0x23824f7: mov    r15,rbx
    0x23824fa: cmp    rbx,r12
    0x23824fd: je     238256a
    0x23824ff: add    rbx,0x10
    0x2382503: cmp    rbx,r12
    0x2382506: je     2382574
    0x2382508: mov    r13,r15
    0x238250b: nop    DWORD PTR [rax+rax*1+0x0]
    0x2382510: mov    rdi,r13
    0x2382513: mov    rsi,rbx
    0x2382516: call   23f8fe0 <GameEffects::Requirements::PlayerHasGoldenHordeVictory::FilterByHighestScore(std::__1::vector<std::__1::tuple<GameCore::Player::Instance*, int>, std::__1::allocator<std::__1::tuple<GameCore::Player::Instance*, int> > >&) const::$_178::operator()(std::__1::tuple<GameCore::Player::Instance*, int> const&, std::__1::tuple<GameCore::Player::Instance*, int> const&) const>
    0x238251b: mov    rcx,rbx
    0x238251e: test   al,al
    0x2382520: jne    2382525
    0x2382522: mov    rcx,r13
    0x2382525: add    rbx,0x10
    0x2382529: mov    r13,rcx
    0x238252c: cmp    r12,rbx
    0x238252f: jne    2382510
    0x2382531: cmp    r12,rcx
    0x2382534: je     238255c
    0x2382536: mov    eax,DWORD PTR [rcx+0x8]
    0x2382539: mov    DWORD PTR [rsp+0xc],eax
    0x238253d: lea    rdx,[rsp+0xc]
    0x2382542: mov    rdi,r15
    0x2382545: mov    rsi,r12
    0x2382548: call   2382a70 <std::__1::__wrap_iter<std::__1::tuple<GameCore::Player::Instance*, int>*> std::__1::remove_if<std::__1::__wrap_iter<std::__1::tuple<GameCore::Player::Instance*, int>*>, GameEffects::Requirements::PlayerHasGoldenHordeVictory::FilterByHighestScore(std::__1::vector<std::__1::tuple<GameCore::Player::Instance*, int>, std::__1::allocator<std::__1::tuple<GameCore::Player::Instance*, int> > >&) const::$_179>(std::__1::__wrap_iter<std::__1::tuple<GameCore::Player::Instance*, int>*>, std::__1::__wrap_iter<std::__1::tuple<GameCore::Player::Instance*, int>*>, GameEffects::Requirements::PlayerHasGoldenHordeVictory::FilterByHighestScore(std::__1::vector<std::__1::tuple<GameCore::Player::Instance*, int>, std::__1::allocator<std::__1::tuple<GameCore::Player::Instance*, int> > >&) const::$_179)>
    0x238254d: mov    rdx,QWORD PTR [r14+0x8]
    0x2382551: mov    rdi,r14
    0x2382554: mov    rsi,rax
    0x2382557: call   1f76f00 <std::__1::vector<std::__1::tuple<GameCore::Player::Instance*, int>, std::__1::allocator<std::__1::tuple<GameCore::Player::Instance*, int> > >::erase(std::__1::__wrap_iter<std::__1::tuple<GameCore::Player::Instance*, int> const*>, std::__1::__wrap_iter<std::__1::tuple<GameCore::Player::Instance*, int> const*>)@plt>
    0x238255c: add    rsp,0x10
    0x2382560: pop    rbx
    0x2382561: pop    r12
    0x2382563: pop    r13
    0x2382565: pop    r14
    0x2382567: pop    r15
    0x2382569: ret
    0x238256a: mov    rcx,rbx
    0x238256d: cmp    r12,rcx
    0x2382570: jne    2382536
    0x2382572: jmp    238255c
    0x2382574: mov    rcx,r15
    0x2382577: cmp    r12,rcx
    0x238257a: jne    2382536
    0x238257c: jmp    238255c
    */
    throw "TODO: reconstruct 0x23824e0";
}
// XP2 pending 0x2382580
bool GameEffects::Requirements::PlayerHasGoldenHordeVictory::ContainsPlayer(GameEffects::Requirements::PlayerScoreVec & player_scores, GameCore::PlayerTypes player) const {
    /* XP2 assembly
    0x2382580: push   r15
    0x2382582: push   r14
    0x2382584: push   rbx
    0x2382585: sub    rsp,0x10
    0x2382589: mov    rbx,QWORD PTR [rsi]
    0x238258c: mov    r15,QWORD PTR [rsi+0x8]
    0x2382590: mov    DWORD PTR [rsp+0x8],edx
    0x2382594: cmp    rbx,r15
    0x2382597: je     23825b8
    0x2382599: lea    r14,[rsp+0x8]
    0x238259e: xchg   ax,ax
    0x23825a0: mov    rdi,r14
    0x23825a3: mov    rsi,rbx
    0x23825a6: call   2402450 <GameEffects::Requirements::PlayerHasGoldenHordeVictory::ContainsPlayer(std::__1::vector<std::__1::tuple<GameCore::Player::Instance*, int>, std::__1::allocator<std::__1::tuple<GameCore::Player::Instance*, int> > >&, GameCore::PlayerTypes) const::$_180::operator()(std::__1::tuple<GameCore::Player::Instance*, int> const&) const>
    0x23825ab: test   al,al
    0x23825ad: jne    23825bc
    0x23825af: add    rbx,0x10
    0x23825b3: cmp    r15,rbx
    0x23825b6: jne    23825a0
    0x23825b8: xor    eax,eax
    0x23825ba: jmp    23825be
    0x23825bc: mov    al,0x1
    0x23825be: add    rsp,0x10
    0x23825c2: pop    rbx
    0x23825c3: pop    r14
    0x23825c5: pop    r15
    0x23825c7: ret
    */
    throw "TODO: reconstruct 0x2382580";
}
// XP2 pending 0x23822f0
void GameEffects::Requirements::PlayerHasGoldenHordeVictory::AddStatusIcon(const char * statusName, GameCore::PlayerTypes localPlayerID, GameEffects::LocalizedString & str, const GameCore::Player::List & aliveMajorPlayers, GameEffects::Requirements::GetHordeScoreFunction scoringFunction) const {
    /* XP2 assembly
    0x23822f0: push   rbp
    0x23822f1: push   r15
    0x23822f3: push   r14
    0x23822f5: push   r12
    0x23822f7: push   rbx
    0x23822f8: sub    rsp,0x30
    0x23822fc: mov    rbp,r8
    0x23822ff: mov    r12,rcx
    0x2382302: mov    r15d,edx
    0x2382305: mov    r14,rsi
    0x2382308: mov    rbx,rdi
    0x238230b: xorps  xmm0,xmm0
    0x238230e: movaps XMMWORD PTR [rsp],xmm0
    0x2382312: mov    QWORD PTR [rsp+0x10],0x0
    0x238231b: lea    rdi,[rsp+0x18]
    0x2382320: mov    rsi,r9
    0x2382323: call   1f187c0 <fastdelegate::FastDelegate1<GameCore::Player::Instance const*, int>::FastDelegate1(fastdelegate::FastDelegate1<GameCore::Player::Instance const*, int> const&)@plt>
    0x2382328: mov    rsi,rsp
    0x238232b: lea    rcx,[rsp+0x18]
    0x2382330: mov    rdi,rbx
    0x2382333: mov    rdx,rbp
    0x2382336: call   1e44070 <GameEffects::Requirements::PlayerHasGoldenHordeVictory::CalculatePoints(std::__1::vector<std::__1::tuple<GameCore::Player::Instance*, int>, std::__1::allocator<std::__1::tuple<GameCore::Player::Instance*, int> > >&, eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const&, fastdelegate::FastDelegate1<GameCore::Player::Instance const*, int>) const@plt>
    0x238233b: mov    rsi,rsp
    0x238233e: call   1ebee60 <GameEffects::Requirements::PlayerHasGoldenHordeVictory::FilterByHighestScore(std::__1::vector<std::__1::tuple<GameCore::Player::Instance*, int>, std::__1::allocator<std::__1::tuple<GameCore::Player::Instance*, int> > >&) const@plt>
    0x2382343: mov    rsi,rsp
    0x2382346: mov    edx,r15d
    0x2382349: call   1ea78e0 <GameEffects::Requirements::PlayerHasGoldenHordeVictory::ContainsPlayer(std::__1::vector<std::__1::tuple<GameCore::Player::Instance*, int>, std::__1::allocator<std::__1::tuple<GameCore::Player::Instance*, int> > >&, GameCore::PlayerTypes) const@plt>
    0x238234e: xor    edi,edi
    0x2382350: test   al,al
    0x2382352: je     238236a
    0x2382354: mov    rax,QWORD PTR [rsp+0x8]
    0x2382359: sub    rax,QWORD PTR [rsp]
    0x238235d: xor    edi,edi
    0x238235f: cmp    rax,0x10
    0x2382363: sete   dil
    0x2382367: add    edi,0x1
    0x238236a: call   1f95c20 <GameEffects::SubRequirementStateIcon(GameEffects::SubRequirementState)@plt>
    0x238236f: mov    rdi,r12
    0x2382372: mov    rsi,rax
    0x2382375: call   1f91940 <Localization::String::PushArgument(char const*)@plt>
    0x238237a: mov    rdi,r12
    0x238237d: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x2382382: mov    rdi,r12
    0x2382385: mov    esi,eax
    0x2382387: mov    rdx,r14
    0x238238a: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x238238f: mov    rdi,rsp
    0x2382392: call   1f7aaf0 <std::__1::__vector_base<std::__1::tuple<GameCore::Player::Instance*, int>, std::__1::allocator<std::__1::tuple<GameCore::Player::Instance*, int> > >::~__vector_base()@plt>
    0x2382397: add    rsp,0x30
    0x238239b: pop    rbx
    0x238239c: pop    r12
    0x238239e: pop    r14
    0x23823a0: pop    r15
    0x23823a2: pop    rbp
    0x23823a3: ret
    0x23823a4: jmp    23823a6
    0x23823a6: mov    rbx,rax
    0x23823a9: mov    rdi,rsp
    0x23823ac: call   1f7aaf0 <std::__1::__vector_base<std::__1::tuple<GameCore::Player::Instance*, int>, std::__1::allocator<std::__1::tuple<GameCore::Player::Instance*, int> > >::~__vector_base()@plt>
    0x23823b1: mov    rdi,rbx
    0x23823b4: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x23822f0";
}
// XP2 pending 0x23823f0
void GameEffects::Requirements::PlayerHasGoldenHordeVictory::CalculatePoints(GameEffects::Requirements::PlayerScoreVec & player_points, const GameCore::Player::List & playerList, GameEffects::Requirements::GetHordeScoreFunction scoringFunction) const {
    /* XP2 assembly
    0x23823f0: push   rbp
    0x23823f1: push   r15
    0x23823f3: push   r14
    0x23823f5: push   r13
    0x23823f7: push   r12
    0x23823f9: push   rbx
    0x23823fa: sub    rsp,0x38
    0x23823fe: mov    r12,rcx
    0x2382401: mov    rbp,rdx
    0x2382404: mov    r14,rsi
    0x2382407: xorps  xmm0,xmm0
    0x238240a: movaps XMMWORD PTR [rsp],xmm0
    0x238240e: mov    QWORD PTR [rsp+0x10],0x0
    0x2382417: mov    rdi,rbp
    0x238241a: call   1ec37e0 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::size() const@plt>
    0x238241f: mov    esi,eax
    0x2382421: mov    rdi,rsp
    0x2382424: call   1e6e210 <std::__1::vector<std::__1::tuple<GameCore::Player::Instance*, int>, std::__1::allocator<std::__1::tuple<GameCore::Player::Instance*, int> > >::reserve(unsigned long)@plt>
    0x2382429: mov    rdi,rbp
    0x238242c: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x2382431: mov    rbx,rax
    0x2382434: mov    rdi,rbp
    0x2382437: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x238243c: mov    r15,rax
    0x238243f: mov    QWORD PTR [rsp+0x30],r12
    0x2382444: cmp    rbx,r15
    0x2382447: je     23824a4
    0x2382449: lea    r12,[rsp+0x30]
    0x238244e: mov    r13,rsp
    0x2382451: lea    rbp,[rsp+0x20]
    0x2382456: cs nop WORD PTR [rax+rax*1+0x0]
    0x2382460: mov    rsi,QWORD PTR [rbx]
    0x2382463: mov    rdi,r12
    0x2382466: call   2402470 <GameEffects::Requirements::PlayerHasGoldenHordeVictory::CalculatePoints(std::__1::vector<std::__1::tuple<GameCore::Player::Instance*, int>, std::__1::allocator<std::__1::tuple<GameCore::Player::Instance*, int> > >&, eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const&, fastdelegate::FastDelegate1<GameCore::Player::Instance const*, int>) const::$_181::operator()(GameCore::Player::Instance*) const>
    0x238246b: mov    QWORD PTR [rsp+0x20],rax
    0x2382470: mov    DWORD PTR [rsp+0x28],edx
    0x2382474: mov    rax,QWORD PTR [rsp+0x8]
    0x2382479: cmp    rax,QWORD PTR [rsp+0x10]
    0x238247e: jae    2382490
    0x2382480: movups xmm0,XMMWORD PTR [rsp+0x20]
    0x2382485: movups XMMWORD PTR [rax],xmm0
    0x2382488: add    QWORD PTR [rsp+0x8],0x10
    0x238248e: jmp    238249b
    0x2382490: mov    rdi,r13
    0x2382493: mov    rsi,rbp
    0x2382496: call   1ea8b60 <void std::__1::vector<std::__1::tuple<GameCore::Player::Instance*, int>, std::__1::allocator<std::__1::tuple<GameCore::Player::Instance*, int> > >::__push_back_slow_path<std::__1::tuple<GameCore::Player::Instance*, int> >(std::__1::tuple<GameCore::Player::Instance*, int>&&)@plt>
    0x238249b: add    rbx,0x8
    0x238249f: cmp    r15,rbx
    0x23824a2: jne    2382460
    0x23824a4: mov    rdx,rsp
    0x23824a7: mov    rsi,r14
    0x23824aa: call   1f967a0 <GameEffects::Requirements::PlayerHasGoldenHordeVictory::AwardPoints(std::__1::vector<std::__1::tuple<GameCore::Player::Instance*, int>, std::__1::allocator<std::__1::tuple<GameCore::Player::Instance*, int> > >&, std::__1::vector<std::__1::tuple<GameCore::Player::Instance*, int>, std::__1::allocator<std::__1::tuple<GameCore::Player::Instance*, int> > >&) const@plt>
    0x23824af: mov    rdi,rsp
    0x23824b2: call   1f7aaf0 <std::__1::__vector_base<std::__1::tuple<GameCore::Player::Instance*, int>, std::__1::allocator<std::__1::tuple<GameCore::Player::Instance*, int> > >::~__vector_base()@plt>
    0x23824b7: add    rsp,0x38
    0x23824bb: pop    rbx
    0x23824bc: pop    r12
    0x23824be: pop    r13
    0x23824c0: pop    r14
    0x23824c2: pop    r15
    0x23824c4: pop    rbp
    0x23824c5: ret
    0x23824c6: jmp    23824c8
    0x23824c8: mov    rbx,rax
    0x23824cb: mov    rdi,rsp
    0x23824ce: call   1f7aaf0 <std::__1::__vector_base<std::__1::tuple<GameCore::Player::Instance*, int>, std::__1::allocator<std::__1::tuple<GameCore::Player::Instance*, int> > >::~__vector_base()@plt>
    0x23824d3: mov    rdi,rbx
    0x23824d6: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x23823f0";
}
// XP2 pending 0x2382b00
void GameEffects::Requirements::PlayerHasGoldenHordeVictory::AwardPoints(GameEffects::Requirements::PlayerScoreVec & player_points, GameEffects::Requirements::PlayerScoreVec & player_curScores) const {
    /* XP2 assembly
    0x2382b00: push   r15
    0x2382b02: push   r14
    0x2382b04: push   rbx
    0x2382b05: sub    rsp,0x10
    0x2382b09: mov    rbx,QWORD PTR [rdx]
    0x2382b0c: mov    r15,QWORD PTR [rdx+0x8]
    0x2382b10: mov    QWORD PTR [rsp+0x8],rsi
    0x2382b15: cmp    rbx,r15
    0x2382b18: je     2382b34
    0x2382b1a: lea    r14,[rsp+0x8]
    0x2382b1f: nop
    0x2382b20: mov    rdi,r14
    0x2382b23: mov    rsi,rbx
    0x2382b26: call   2402490 <GameEffects::Requirements::PlayerHasGoldenHordeVictory::AwardPoints(std::__1::vector<std::__1::tuple<GameCore::Player::Instance*, int>, std::__1::allocator<std::__1::tuple<GameCore::Player::Instance*, int> > >&, std::__1::vector<std::__1::tuple<GameCore::Player::Instance*, int>, std::__1::allocator<std::__1::tuple<GameCore::Player::Instance*, int> > >&) const::$_182::operator()(std::__1::tuple<GameCore::Player::Instance*, int>&) const>
    0x2382b2b: add    rbx,0x10
    0x2382b2f: cmp    r15,rbx
    0x2382b32: jne    2382b20
    0x2382b34: add    rsp,0x10
    0x2382b38: pop    rbx
    0x2382b39: pop    r14
    0x2382b3b: pop    r15
    0x2382b3d: ret
    */
    throw "TODO: reconstruct 0x2382b00";
}
// XP2 pending 0x23822c0
int GameEffects::Requirements::PlayerHasGoldenHordeVictory::GetBarbariansKilledNum(const GameCore::Player::Instance * p) {
    /* XP2 assembly
    0x23822c0: push   rax
    0x23822c1: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x23822c6: mov    rdi,rax
    0x23822c9: pop    rax
    0x23822ca: jmp    1e72710 <GameCore::Player::Stats::GetBarbariansKilled() const@plt>
    */
    throw "TODO: reconstruct 0x23822c0";
}
// XP2 pending 0x23822d0
int GameEffects::Requirements::PlayerHasGoldenHordeVictory::GetBarbariansCampsClearedNum(const GameCore::Player::Instance * p) {
    /* XP2 assembly
    0x23822d0: push   rax
    0x23822d1: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x23822d6: mov    rdi,rax
    0x23822d9: pop    rax
    0x23822da: jmp    1f16530 <GameCore::Player::Stats::GetBarbarianCampsCleared() const@plt>
    */
    throw "TODO: reconstruct 0x23822d0";
}
// XP2 pending 0x23822e0
int GameEffects::Requirements::PlayerHasGoldenHordeVictory::GetUnpillagedImprovementNum(const GameCore::Player::Instance * p) {
    /* XP2 assembly
    0x23822e0: push   rax
    0x23822e1: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x23822e6: mov    rdi,rax
    0x23822e9: pop    rax
    0x23822ea: jmp    1f38d30 <GameCore::Player::Stats::GetNumUnpillagedImprovements() const@plt>
    */
    throw "TODO: reconstruct 0x23822e0";
}
// XP2 pending 0x23823c0
int GameEffects::Requirements::PlayerHasGoldenHordeVictory::GetBarbariansKilledScore(const GameCore::Player::Instance * p) {
    /* XP2 assembly
    0x23823c0: jmp    1f07490 <GameEffects::Requirements::PlayerHasGoldenHordeVictory::GetBarbariansKilledNum(GameCore::Player::Instance const*)@plt>
    */
    throw "TODO: reconstruct 0x23823c0";
}
// XP2 pending 0x23823d0
int GameEffects::Requirements::PlayerHasGoldenHordeVictory::GetBarbariansCampsClearedScore(const GameCore::Player::Instance * p) {
    /* XP2 assembly
    0x23823d0: push   rax
    0x23823d1: call   1ed2360 <GameEffects::Requirements::PlayerHasGoldenHordeVictory::GetBarbariansCampsClearedNum(GameCore::Player::Instance const*)@plt>
    0x23823d6: lea    eax,[rax+rax*2]
    0x23823d9: pop    rcx
    0x23823da: ret
    */
    throw "TODO: reconstruct 0x23823d0";
}
// XP2 pending 0x23823e0
int GameEffects::Requirements::PlayerHasGoldenHordeVictory::GetUnpillagedImprovementScore(const GameCore::Player::Instance * p) {
    /* XP2 assembly
    0x23823e0: push   rax
    0x23823e1: call   1eb9a50 <GameEffects::Requirements::PlayerHasGoldenHordeVictory::GetUnpillagedImprovementNum(GameCore::Player::Instance const*)@plt>
    0x23823e6: lea    eax,[rax+rax*4]
    0x23823e9: pop    rcx
    0x23823ea: ret
    */
    throw "TODO: reconstruct 0x23823e0";
}
// XP2 pending 0x2382a50
int GameEffects::Requirements::PlayerHasGoldenHordeVictory::GetPlayerScore(const GameCore::Player::Instance * p) {
    /* XP2 assembly
    0x2382a50: jmp    1e3d8c0 <GameCore::Player::Instance::GetScore() const@plt>
    */
    throw "TODO: reconstruct 0x2382a50";
}
#endif // XP2 scaffold
