
#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerHasCompStompVictory
// XP2 pending 0x2380800
GameEffects::Requirements::PlayerHasCompStompVictory::~PlayerHasCompStompVictory() {
    /* XP2 assembly
    0x2380800: push   r15
    0x2380802: push   r14
    0x2380804: push   rbx
    0x2380805: mov    r15,rdi
    0x2380808: mov    rax,QWORD PTR [rip+0x1788cf1]        # 3b09500 <vtable for GameEffects::Requirements::PlayerHasCompStompVictory+0xdce90>
    0x238080f: add    rax,0x10
    0x2380813: mov    QWORD PTR [r15],rax
    0x2380816: lea    r14,[r15+0x88]
    0x238081d: mov    rdi,r14
    0x2380820: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2380825: lea    rbx,[r15+0x98]
    0x238082c: mov    rdi,rbx
    0x238082f: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2380834: mov    rdi,rbx
    0x2380837: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238083c: mov    rdi,r14
    0x238083f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2380844: mov    rdi,r15
    0x2380847: pop    rbx
    0x2380848: pop    r14
    0x238084a: pop    r15
    0x238084c: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2380851: mov    rbx,rax
    0x2380854: lea    rdi,[r15+0x98]
    0x238085b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2380860: mov    rdi,r14
    0x2380863: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2380868: mov    rdi,r15
    0x238086b: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2380870: mov    rdi,rbx
    0x2380873: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2380800";
}
// XP2 pending 0x2380880
GameEffects::Requirements::PlayerHasCompStompVictory::~PlayerHasCompStompVictory() {
    /* XP2 assembly
    0x2380880: push   rbx
    0x2380881: mov    rbx,rdi
    0x2380884: call   1f9b400 <GameEffects::Requirements::PlayerHasCompStompVictory::~PlayerHasCompStompVictory()@plt>
    0x2380889: mov    rdi,rbx
    0x238088c: pop    rbx
    0x238088d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2380880";
}
// XP2 pending 0x2380460
void GameEffects::Requirements::PlayerHasCompStompVictory::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2380460: ret
    */
    throw "TODO: reconstruct 0x2380460";
}
// XP2 pending 0x2380470
void GameEffects::Requirements::PlayerHasCompStompVictory::PushTextArguments(GameEffects::LocalizedString & str) const {
    /* XP2 assembly
    0x2380470: push   rbp
    0x2380471: push   r15
    0x2380473: push   r14
    0x2380475: push   r12
    0x2380477: push   rbx
    0x2380478: sub    rsp,0x30
    0x238047c: mov    r14,rsi
    0x238047f: mov    r12,rdi
    0x2380482: call   1e0c690 <GameEffects::Requirements::SimpleRequirement::GetContext() const@plt>
    0x2380487: mov    rdi,QWORD PTR [rax]
    0x238048a: call   1f51c80 <GameEffects::IGameInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IGameInterface>()@plt>
    0x238048f: mov    rbp,rax
    0x2380492: test   rbp,rbp
    0x2380495: je     23805aa
    0x238049b: mov    rdi,r12
    0x238049e: call   1f74420 <GameEffects::Requirements::SimpleRequirement::GetSubject() const@plt>
    0x23804a3: mov    r15,rax
    0x23804a6: mov    rdi,QWORD PTR [r15]
    0x23804a9: call   1eafba0 <GameEffects::IPlayerInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IPlayerInterface>()@plt>
    0x23804ae: mov    rbx,rax
    0x23804b1: test   rbx,rbx
    0x23804b4: jne    23804ca
    0x23804b6: mov    rdi,QWORD PTR [r15]
    0x23804b9: call   1eafba0 <GameEffects::IPlayerInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IPlayerInterface>()@plt>
    0x23804be: mov    rbx,rax
    0x23804c1: test   rbx,rbx
    0x23804c4: je     23805aa
    0x23804ca: mov    rax,QWORD PTR [rbx]
    0x23804cd: mov    rdi,rbx
    0x23804d0: call   QWORD PTR [rax+0x10]
    0x23804d3: mov    r15d,eax
    0x23804d6: mov    rax,QWORD PTR [rbp+0x0]
    0x23804da: mov    rdi,rbp
    0x23804dd: call   QWORD PTR [rax+0x8]
    0x23804e0: mov    rbp,rax
    0x23804e3: test   rbp,rbp
    0x23804e6: je     23805aa
    0x23804ec: mov    rax,QWORD PTR [rbx]
    0x23804ef: mov    rdi,rbx
    0x23804f2: call   QWORD PTR [rax]
    0x23804f4: test   rax,rax
    0x23804f7: je     2380524
    0x23804f9: mov    rdi,rax
    0x23804fc: call   1fb9758 <GameEffects::Requirements::PlayerHasCompStompVictory::GetAICitiesCaptured(GameCore::Player::Instance const*)@plt>
    0x2380501: mov    rdi,r14
    0x2380504: mov    esi,eax
    0x2380506: call   1f7d3d0 <Localization::String::PushArgument(int)@plt>
    0x238050b: mov    rdi,r14
    0x238050e: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x2380513: lea    rdx,[rip+0xb1c166]        # 2e9c680 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x6f50>
    0x238051a: mov    rdi,r14
    0x238051d: mov    esi,eax
    0x238051f: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x2380524: mov    edi,0x1
    0x2380529: call   1ed5e90 <GameCore::City::Manager::GetNumOriginalAICities(bool)@plt>
    0x238052e: mov    rdi,r14
    0x2380531: mov    esi,eax
    0x2380533: call   1f7d3d0 <Localization::String::PushArgument(int)@plt>
    0x2380538: mov    rdi,r14
    0x238053b: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x2380540: lea    rdx,[rip+0xb1c14a]        # 2e9c691 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x6f61>
    0x2380547: mov    rdi,r14
    0x238054a: mov    esi,eax
    0x238054c: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x2380551: mov    rdi,rbp
    0x2380554: call   1e18990 <GameCore::Game::Instance::GetPlayerManager() const@plt>
    0x2380559: mov    rdi,rax
    0x238055c: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x2380561: mov    rbx,rax
    0x2380564: xorps  xmm0,xmm0
    0x2380567: movaps XMMWORD PTR [rsp],xmm0
    0x238056b: mov    QWORD PTR [rsp+0x10],0x0
    0x2380574: mov    rsi,QWORD PTR [rip+0x17a0ad5]        # 3b21050 <GameEffects::Requirements::PlayerHasCompStompVictory::GetAICitiesCaptured(GameCore::Player::Instance const*)+0x17a0a80>
    0x238057b: lea    rdi,[rsp+0x18]
    0x2380580: call   1f101c0 <fastdelegate::FastDelegate1<GameCore::Player::Instance const*, int>::FastDelegate1(int (*)(GameCore::Player::Instance const*))@plt>
    0x2380585: lea    rsi,[rip+0xb1c113]        # 2e9c69f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x6f6f>
    0x238058c: lea    r9,[rsp+0x18]
    0x2380591: mov    rdi,r12
    0x2380594: mov    edx,r15d
    0x2380597: mov    rcx,r14
    0x238059a: mov    r8,rbx
    0x238059d: call   1e14530 <GameEffects::Requirements::PlayerHasCompStompVictory::AddStatusIcon(char const*, GameCore::PlayerTypes, Localization::String&, eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const&, fastdelegate::FastDelegate1<GameCore::Player::Instance const*, int>) const@plt>
    0x23805a2: mov    rdi,rsp
    0x23805a5: call   1f7aaf0 <std::__1::__vector_base<std::__1::tuple<GameCore::Player::Instance*, int>, std::__1::allocator<std::__1::tuple<GameCore::Player::Instance*, int> > >::~__vector_base()@plt>
    0x23805aa: add    rsp,0x30
    0x23805ae: pop    rbx
    0x23805af: pop    r12
    0x23805b1: pop    r14
    0x23805b3: pop    r15
    0x23805b5: pop    rbp
    0x23805b6: ret
    0x23805b7: mov    rbx,rax
    0x23805ba: mov    rdi,rsp
    0x23805bd: call   1f7aaf0 <std::__1::__vector_base<std::__1::tuple<GameCore::Player::Instance*, int>, std::__1::allocator<std::__1::tuple<GameCore::Player::Instance*, int> > >::~__vector_base()@plt>
    0x23805c2: mov    rdi,rbx
    0x23805c5: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2380470";
}
// XP2 pending 0x23806c0
bool GameEffects::Requirements::PlayerHasCompStompVictory::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    /* XP2 assembly
    0x23806c0: push   r15
    0x23806c2: push   r14
    0x23806c4: push   rbx
    0x23806c5: sub    rsp,0x70
    0x23806c9: mov    rbx,rdi
    0x23806cc: call   1e3b090 <GameEffects::Instance::GetSignals()@plt>
    0x23806d1: lea    r14,[rax+0x708]
    0x23806d8: lea    r15,[rsp+0x40]
    0x23806dd: mov    rdi,r15
    0x23806e0: mov    rsi,rbx
    0x23806e3: call   23807c0 <std::__1::function<void (unsigned int)>::function<GameEffects::Requirements::PlayerHasCompStompVictory::OnInitialize(GameEffects::RequirementParameters const&)::$_153, void>(GameEffects::Requirements::PlayerHasCompStompVictory::OnInitialize(GameEffects::RequirementParameters const&)::$_153)>
    0x23806e8: mov    rdi,rsp
    0x23806eb: mov    rsi,r14
    0x23806ee: mov    rdx,r15
    0x23806f1: call   1f23f40 <GameCore::Message::SignalBase::ProtoSignal<void (unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (unsigned int)>)@plt>
    0x23806f6: lea    rdi,[rbx+0x88]
    0x23806fd: mov    rsi,rsp
    0x2380700: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2380705: mov    rdi,rsp
    0x2380708: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238070d: lea    rdi,[rsp+0x40]
    0x2380712: call   1e8c9a0 <std::__1::function<void (unsigned int)>::~function()@plt>
    0x2380717: call   1e3b090 <GameEffects::Instance::GetSignals()@plt>
    0x238071c: lea    r14,[rax+0x2d0]
    0x2380723: lea    r15,[rsp+0x10]
    0x2380728: mov    rdi,r15
    0x238072b: mov    rsi,rbx
    0x238072e: call   23807e0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance const*)>::function<GameEffects::Requirements::PlayerHasCompStompVictory::OnInitialize(GameEffects::RequirementParameters const&)::$_154, void>(GameEffects::Requirements::PlayerHasCompStompVictory::OnInitialize(GameEffects::RequirementParameters const&)::$_154)>
    0x2380733: mov    rdi,rsp
    0x2380736: mov    rsi,r14
    0x2380739: mov    rdx,r15
    0x238073c: call   1f79220 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance const*)>)@plt>
    0x2380741: add    rbx,0x98
    0x2380748: mov    rsi,rsp
    0x238074b: mov    rdi,rbx
    0x238074e: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2380753: mov    rdi,rsp
    0x2380756: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238075b: lea    rdi,[rsp+0x10]
    0x2380760: call   1f964a0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance const*)>::~function()@plt>
    0x2380765: mov    al,0x1
    0x2380767: add    rsp,0x70
    0x238076b: pop    rbx
    0x238076c: pop    r14
    0x238076e: pop    r15
    0x2380770: ret
    0x2380771: mov    rbx,rax
    0x2380774: mov    rdi,rsp
    0x2380777: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238077c: jmp    2380781
    0x238077e: mov    rbx,rax
    0x2380781: lea    rdi,[rsp+0x10]
    0x2380786: call   1f964a0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance const*)>::~function()@plt>
    0x238078b: mov    rdi,rbx
    0x238078e: call   1f76d40 <_Unwind_Resume@plt>
    0x2380793: mov    rbx,rax
    0x2380796: mov    rdi,rsp
    0x2380799: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238079e: jmp    23807a3
    0x23807a0: mov    rbx,rax
    0x23807a3: lea    rdi,[rsp+0x40]
    0x23807a8: call   1e8c9a0 <std::__1::function<void (unsigned int)>::~function()@plt>
    0x23807ad: mov    rdi,rbx
    0x23807b0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x23806c0";
}
// XP2 pending 0x23808a0
GameEffects::RequirementState GameEffects::Requirements::PlayerHasCompStompVictory::Test() {
    /* XP2 assembly
    0x23808a0: push   rbp
    0x23808a1: push   r15
    0x23808a3: push   r14
    0x23808a5: push   r13
    0x23808a7: push   r12
    0x23808a9: push   rbx
    0x23808aa: sub    rsp,0x48
    0x23808ae: mov    r15,rdi
    0x23808b1: call   1e0c690 <GameEffects::Requirements::SimpleRequirement::GetContext() const@plt>
    0x23808b6: mov    rdi,QWORD PTR [rax]
    0x23808b9: call   1f51c80 <GameEffects::IGameInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IGameInterface>()@plt>
    0x23808be: mov    rbp,rax
    0x23808c1: mov    r14d,0x1
    0x23808c7: test   rbp,rbp
    0x23808ca: je     2380a4c
    0x23808d0: mov    rdi,r15
    0x23808d3: call   1f74420 <GameEffects::Requirements::SimpleRequirement::GetSubject() const@plt>
    0x23808d8: mov    rbx,rax
    0x23808db: mov    rdi,QWORD PTR [rbx]
    0x23808de: call   1eafba0 <GameEffects::IPlayerInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IPlayerInterface>()@plt>
    0x23808e3: test   rax,rax
    0x23808e6: jne    23808f9
    0x23808e8: mov    rdi,QWORD PTR [rbx]
    0x23808eb: call   1eafba0 <GameEffects::IPlayerInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IPlayerInterface>()@plt>
    0x23808f0: test   rax,rax
    0x23808f3: je     2380a4c
    0x23808f9: mov    rcx,QWORD PTR [rax]
    0x23808fc: mov    rdi,rax
    0x23808ff: call   QWORD PTR [rcx+0x10]
    0x2380902: mov    DWORD PTR [rsp+0xc],eax
    0x2380906: mov    rax,QWORD PTR [rbp+0x0]
    0x238090a: mov    rdi,rbp
    0x238090d: call   QWORD PTR [rax+0x8]
    0x2380910: test   rax,rax
    0x2380913: je     2380a4c
    0x2380919: mov    rdi,rax
    0x238091c: call   1e18990 <GameCore::Game::Instance::GetPlayerManager() const@plt>
    0x2380921: mov    rdi,rax
    0x2380924: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x2380929: mov    r12,rax
    0x238092c: mov    rdi,r12
    0x238092f: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x2380934: mov    rbx,rax
    0x2380937: mov    rdi,r12
    0x238093a: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x238093f: mov    rbp,rax
    0x2380942: cmp    rbx,rbp
    0x2380945: je     2380965
    0x2380947: nop    WORD PTR [rax+rax*1+0x0]
    0x2380950: mov    rdi,QWORD PTR [rbx]
    0x2380953: call   24018b0 <GameEffects::Requirements::PlayerHasCompStompVictory::Test()::$_155::operator()(GameCore::Player::Instance const*) const>
    0x2380958: test   al,al
    0x238095a: jne    23809bd
    0x238095c: add    rbx,0x8
    0x2380960: cmp    rbp,rbx
    0x2380963: jne    2380950
    0x2380965: mov    rdi,r12
    0x2380968: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x238096d: mov    rbx,rax
    0x2380970: mov    rdi,r12
    0x2380973: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x2380978: mov    rbp,rax
    0x238097b: lea    rax,[rsp+0xc]
    0x2380980: mov    QWORD PTR [rsp+0x10],rax
    0x2380985: cmp    rbx,rbp
    0x2380988: je     2380a4c
    0x238098e: lea    r13,[rsp+0x10]
    0x2380993: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x23809a0: mov    rsi,QWORD PTR [rbx]
    0x23809a3: mov    rdi,r13
    0x23809a6: call   24018c0 <GameEffects::Requirements::PlayerHasCompStompVictory::Test()::$_156::operator()(GameCore::Player::Instance const*) const>
    0x23809ab: test   al,al
    0x23809ad: jne    23809c8
    0x23809af: add    rbx,0x8
    0x23809b3: cmp    rbp,rbx
    0x23809b6: jne    23809a0
    0x23809b8: jmp    2380a4c
    0x23809bd: mov    r14d,0x1
    0x23809c3: jmp    2380a4c
    0x23809c8: xorps  xmm0,xmm0
    0x23809cb: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x23809d0: mov    QWORD PTR [rsp+0x20],0x0
    0x23809d9: mov    rsi,QWORD PTR [rip+0x17a0670]        # 3b21050 <GameEffects::Requirements::PlayerHasCompStompVictory::GetAICitiesCaptured(GameCore::Player::Instance const*)+0x17a0a80>
    0x23809e0: lea    rdi,[rsp+0x30]
    0x23809e5: call   1f101c0 <fastdelegate::FastDelegate1<GameCore::Player::Instance const*, int>::FastDelegate1(int (*)(GameCore::Player::Instance const*))@plt>
    0x23809ea: lea    rsi,[rsp+0x10]
    0x23809ef: lea    rcx,[rsp+0x30]
    0x23809f4: mov    rdi,r15
    0x23809f7: mov    rdx,r12
    0x23809fa: call   1e5a1b0 <GameEffects::Requirements::PlayerHasCompStompVictory::CalculatePoints(std::__1::vector<std::__1::tuple<GameCore::Player::Instance*, int>, std::__1::allocator<std::__1::tuple<GameCore::Player::Instance*, int> > >&, eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const&, fastdelegate::FastDelegate1<GameCore::Player::Instance const*, int>) const@plt>
    0x23809ff: lea    rsi,[rsp+0x10]
    0x2380a04: call   1f49210 <GameEffects::Requirements::PlayerHasCompStompVictory::FilterByHighestScore(std::__1::vector<std::__1::tuple<GameCore::Player::Instance*, int>, std::__1::allocator<std::__1::tuple<GameCore::Player::Instance*, int> > >&) const@plt>
    0x2380a09: mov    edx,DWORD PTR [rsp+0xc]
    0x2380a0d: lea    rsi,[rsp+0x10]
    0x2380a12: call   1f1e920 <GameEffects::Requirements::PlayerHasCompStompVictory::ContainsPlayer(std::__1::vector<std::__1::tuple<GameCore::Player::Instance*, int>, std::__1::allocator<std::__1::tuple<GameCore::Player::Instance*, int> > >&, GameCore::PlayerTypes) const@plt>
    0x2380a17: test   al,al
    0x2380a19: je     2380a2e
    0x2380a1b: mov    rax,QWORD PTR [rsp+0x18]
    0x2380a20: sub    rax,QWORD PTR [rsp+0x10]
    0x2380a25: xor    r14d,r14d
    0x2380a28: cmp    rax,0x10
    0x2380a2c: je     2380a42
    0x2380a2e: mov    edx,DWORD PTR [rsp+0xc]
    0x2380a32: lea    rsi,[rsp+0x10]
    0x2380a37: mov    rdi,r15
    0x2380a3a: call   1e696d0 <GameEffects::Requirements::PlayerHasCompStompVictory::ScoreTieBreaker(std::__1::vector<std::__1::tuple<GameCore::Player::Instance*, int>, std::__1::allocator<std::__1::tuple<GameCore::Player::Instance*, int> > >&, GameCore::PlayerTypes)@plt>
    0x2380a3f: mov    r14d,eax
    0x2380a42: lea    rdi,[rsp+0x10]
    0x2380a47: call   1f7aaf0 <std::__1::__vector_base<std::__1::tuple<GameCore::Player::Instance*, int>, std::__1::allocator<std::__1::tuple<GameCore::Player::Instance*, int> > >::~__vector_base()@plt>
    0x2380a4c: mov    eax,r14d
    0x2380a4f: add    rsp,0x48
    0x2380a53: pop    rbx
    0x2380a54: pop    r12
    0x2380a56: pop    r13
    0x2380a58: pop    r14
    0x2380a5a: pop    r15
    0x2380a5c: pop    rbp
    0x2380a5d: ret
    0x2380a5e: mov    rbx,rax
    0x2380a61: lea    rdi,[rsp+0x10]
    0x2380a66: call   1f7aaf0 <std::__1::__vector_base<std::__1::tuple<GameCore::Player::Instance*, int>, std::__1::allocator<std::__1::tuple<GameCore::Player::Instance*, int> > >::~__vector_base()@plt>
    0x2380a6b: mov    rdi,rbx
    0x2380a6e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x23808a0";
}
// XP2 pending 0x2380dc0
void GameEffects::Requirements::PlayerHasCompStompVictory::OnGameTurnStarted() {
    /* XP2 assembly
    0x2380dc0: jmp    1e7f7a0 <GameEffects::Requirements::SimpleRequirement::Invalidate()@plt>
    */
    throw "TODO: reconstruct 0x2380dc0";
}
// XP2 pending 0x2380dd0
void GameEffects::Requirements::PlayerHasCompStompVictory::OnCityConquered() {
    /* XP2 assembly
    0x2380dd0: jmp    1e7f7a0 <GameEffects::Requirements::SimpleRequirement::Invalidate()@plt>
    */
    throw "TODO: reconstruct 0x2380dd0";
}
// XP2 pending 0x2380b70
void GameEffects::Requirements::PlayerHasCompStompVictory::FilterByHighestScore(GameEffects::Requirements::PlayerScoreVec & player_scores) const {
    /* XP2 assembly
    0x2380b70: push   r15
    0x2380b72: push   r14
    0x2380b74: push   r13
    0x2380b76: push   r12
    0x2380b78: push   rbx
    0x2380b79: sub    rsp,0x10
    0x2380b7d: mov    r14,rsi
    0x2380b80: mov    rbx,QWORD PTR [r14]
    0x2380b83: mov    r12,QWORD PTR [r14+0x8]
    0x2380b87: mov    r15,rbx
    0x2380b8a: cmp    rbx,r12
    0x2380b8d: je     2380bfa
    0x2380b8f: add    rbx,0x10
    0x2380b93: cmp    rbx,r12
    0x2380b96: je     2380c04
    0x2380b98: mov    r13,r15
    0x2380b9b: nop    DWORD PTR [rax+rax*1+0x0]
    0x2380ba0: mov    rdi,r13
    0x2380ba3: mov    rsi,rbx
    0x2380ba6: call   23f8f70 <GameEffects::Requirements::PlayerHasCompStompVictory::FilterByHighestScore(std::__1::vector<std::__1::tuple<GameCore::Player::Instance*, int>, std::__1::allocator<std::__1::tuple<GameCore::Player::Instance*, int> > >&) const::$_157::operator()(std::__1::tuple<GameCore::Player::Instance*, int> const&, std::__1::tuple<GameCore::Player::Instance*, int> const&) const>
    0x2380bab: mov    rcx,rbx
    0x2380bae: test   al,al
    0x2380bb0: jne    2380bb5
    0x2380bb2: mov    rcx,r13
    0x2380bb5: add    rbx,0x10
    0x2380bb9: mov    r13,rcx
    0x2380bbc: cmp    r12,rbx
    0x2380bbf: jne    2380ba0
    0x2380bc1: cmp    r12,rcx
    0x2380bc4: je     2380bec
    0x2380bc6: mov    eax,DWORD PTR [rcx+0x8]
    0x2380bc9: mov    DWORD PTR [rsp+0xc],eax
    0x2380bcd: lea    rdx,[rsp+0xc]
    0x2380bd2: mov    rdi,r15
    0x2380bd5: mov    rsi,r12
    0x2380bd8: call   2380de0 <std::__1::__wrap_iter<std::__1::tuple<GameCore::Player::Instance*, int>*> std::__1::remove_if<std::__1::__wrap_iter<std::__1::tuple<GameCore::Player::Instance*, int>*>, GameEffects::Requirements::PlayerHasCompStompVictory::FilterByHighestScore(std::__1::vector<std::__1::tuple<GameCore::Player::Instance*, int>, std::__1::allocator<std::__1::tuple<GameCore::Player::Instance*, int> > >&) const::$_158>(std::__1::__wrap_iter<std::__1::tuple<GameCore::Player::Instance*, int>*>, std::__1::__wrap_iter<std::__1::tuple<GameCore::Player::Instance*, int>*>, GameEffects::Requirements::PlayerHasCompStompVictory::FilterByHighestScore(std::__1::vector<std::__1::tuple<GameCore::Player::Instance*, int>, std::__1::allocator<std::__1::tuple<GameCore::Player::Instance*, int> > >&) const::$_158)>
    0x2380bdd: mov    rdx,QWORD PTR [r14+0x8]
    0x2380be1: mov    rdi,r14
    0x2380be4: mov    rsi,rax
    0x2380be7: call   1f76f00 <std::__1::vector<std::__1::tuple<GameCore::Player::Instance*, int>, std::__1::allocator<std::__1::tuple<GameCore::Player::Instance*, int> > >::erase(std::__1::__wrap_iter<std::__1::tuple<GameCore::Player::Instance*, int> const*>, std::__1::__wrap_iter<std::__1::tuple<GameCore::Player::Instance*, int> const*>)@plt>
    0x2380bec: add    rsp,0x10
    0x2380bf0: pop    rbx
    0x2380bf1: pop    r12
    0x2380bf3: pop    r13
    0x2380bf5: pop    r14
    0x2380bf7: pop    r15
    0x2380bf9: ret
    0x2380bfa: mov    rcx,rbx
    0x2380bfd: cmp    r12,rcx
    0x2380c00: jne    2380bc6
    0x2380c02: jmp    2380bec
    0x2380c04: mov    rcx,r15
    0x2380c07: cmp    r12,rcx
    0x2380c0a: jne    2380bc6
    0x2380c0c: jmp    2380bec
    */
    throw "TODO: reconstruct 0x2380b70";
}
// XP2 pending 0x2380c10
bool GameEffects::Requirements::PlayerHasCompStompVictory::ContainsPlayer(GameEffects::Requirements::PlayerScoreVec & player_scores, GameCore::PlayerTypes player) const {
    /* XP2 assembly
    0x2380c10: push   r15
    0x2380c12: push   r14
    0x2380c14: push   rbx
    0x2380c15: sub    rsp,0x10
    0x2380c19: mov    rbx,QWORD PTR [rsi]
    0x2380c1c: mov    r15,QWORD PTR [rsi+0x8]
    0x2380c20: mov    DWORD PTR [rsp+0x8],edx
    0x2380c24: cmp    rbx,r15
    0x2380c27: je     2380c48
    0x2380c29: lea    r14,[rsp+0x8]
    0x2380c2e: xchg   ax,ax
    0x2380c30: mov    rdi,r14
    0x2380c33: mov    rsi,rbx
    0x2380c36: call   24018f0 <GameEffects::Requirements::PlayerHasCompStompVictory::ContainsPlayer(std::__1::vector<std::__1::tuple<GameCore::Player::Instance*, int>, std::__1::allocator<std::__1::tuple<GameCore::Player::Instance*, int> > >&, GameCore::PlayerTypes) const::$_159::operator()(std::__1::tuple<GameCore::Player::Instance*, int> const&) const>
    0x2380c3b: test   al,al
    0x2380c3d: jne    2380c4c
    0x2380c3f: add    rbx,0x10
    0x2380c43: cmp    r15,rbx
    0x2380c46: jne    2380c30
    0x2380c48: xor    eax,eax
    0x2380c4a: jmp    2380c4e
    0x2380c4c: mov    al,0x1
    0x2380c4e: add    rsp,0x10
    0x2380c52: pop    rbx
    0x2380c53: pop    r14
    0x2380c55: pop    r15
    0x2380c57: ret
    */
    throw "TODO: reconstruct 0x2380c10";
}
// XP2 pending 0x23805f0
void GameEffects::Requirements::PlayerHasCompStompVictory::AddStatusIcon(const char * statusName, GameCore::PlayerTypes localPlayerID, GameEffects::LocalizedString & str, const GameCore::Player::List & aliveMajorPlayers, GameEffects::Requirements::GetCompStompScoreFunction scoringFunction) const {
    /* XP2 assembly
    0x23805f0: push   rbp
    0x23805f1: push   r15
    0x23805f3: push   r14
    0x23805f5: push   r12
    0x23805f7: push   rbx
    0x23805f8: sub    rsp,0x30
    0x23805fc: mov    rbp,r8
    0x23805ff: mov    r12,rcx
    0x2380602: mov    r15d,edx
    0x2380605: mov    r14,rsi
    0x2380608: mov    rbx,rdi
    0x238060b: xorps  xmm0,xmm0
    0x238060e: movaps XMMWORD PTR [rsp],xmm0
    0x2380612: mov    QWORD PTR [rsp+0x10],0x0
    0x238061b: lea    rdi,[rsp+0x18]
    0x2380620: mov    rsi,r9
    0x2380623: call   1f187c0 <fastdelegate::FastDelegate1<GameCore::Player::Instance const*, int>::FastDelegate1(fastdelegate::FastDelegate1<GameCore::Player::Instance const*, int> const&)@plt>
    0x2380628: mov    rsi,rsp
    0x238062b: lea    rcx,[rsp+0x18]
    0x2380630: mov    rdi,rbx
    0x2380633: mov    rdx,rbp
    0x2380636: call   1e5a1b0 <GameEffects::Requirements::PlayerHasCompStompVictory::CalculatePoints(std::__1::vector<std::__1::tuple<GameCore::Player::Instance*, int>, std::__1::allocator<std::__1::tuple<GameCore::Player::Instance*, int> > >&, eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const&, fastdelegate::FastDelegate1<GameCore::Player::Instance const*, int>) const@plt>
    0x238063b: mov    rsi,rsp
    0x238063e: call   1f49210 <GameEffects::Requirements::PlayerHasCompStompVictory::FilterByHighestScore(std::__1::vector<std::__1::tuple<GameCore::Player::Instance*, int>, std::__1::allocator<std::__1::tuple<GameCore::Player::Instance*, int> > >&) const@plt>
    0x2380643: mov    rsi,rsp
    0x2380646: mov    edx,r15d
    0x2380649: call   1f1e920 <GameEffects::Requirements::PlayerHasCompStompVictory::ContainsPlayer(std::__1::vector<std::__1::tuple<GameCore::Player::Instance*, int>, std::__1::allocator<std::__1::tuple<GameCore::Player::Instance*, int> > >&, GameCore::PlayerTypes) const@plt>
    0x238064e: xor    edi,edi
    0x2380650: test   al,al
    0x2380652: je     238066a
    0x2380654: mov    rax,QWORD PTR [rsp+0x8]
    0x2380659: sub    rax,QWORD PTR [rsp]
    0x238065d: xor    edi,edi
    0x238065f: cmp    rax,0x10
    0x2380663: sete   dil
    0x2380667: add    edi,0x1
    0x238066a: call   1f95c20 <GameEffects::SubRequirementStateIcon(GameEffects::SubRequirementState)@plt>
    0x238066f: mov    rdi,r12
    0x2380672: mov    rsi,rax
    0x2380675: call   1f91940 <Localization::String::PushArgument(char const*)@plt>
    0x238067a: mov    rdi,r12
    0x238067d: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x2380682: mov    rdi,r12
    0x2380685: mov    esi,eax
    0x2380687: mov    rdx,r14
    0x238068a: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x238068f: mov    rdi,rsp
    0x2380692: call   1f7aaf0 <std::__1::__vector_base<std::__1::tuple<GameCore::Player::Instance*, int>, std::__1::allocator<std::__1::tuple<GameCore::Player::Instance*, int> > >::~__vector_base()@plt>
    0x2380697: add    rsp,0x30
    0x238069b: pop    rbx
    0x238069c: pop    r12
    0x238069e: pop    r14
    0x23806a0: pop    r15
    0x23806a2: pop    rbp
    0x23806a3: ret
    0x23806a4: jmp    23806a6
    0x23806a6: mov    rbx,rax
    0x23806a9: mov    rdi,rsp
    0x23806ac: call   1f7aaf0 <std::__1::__vector_base<std::__1::tuple<GameCore::Player::Instance*, int>, std::__1::allocator<std::__1::tuple<GameCore::Player::Instance*, int> > >::~__vector_base()@plt>
    0x23806b1: mov    rdi,rbx
    0x23806b4: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x23805f0";
}
// XP2 pending 0x2380a80
void GameEffects::Requirements::PlayerHasCompStompVictory::CalculatePoints(GameEffects::Requirements::PlayerScoreVec & player_points, const GameCore::Player::List & playerList, GameEffects::Requirements::GetCompStompScoreFunction scoringFunction) const {
    /* XP2 assembly
    0x2380a80: push   rbp
    0x2380a81: push   r15
    0x2380a83: push   r14
    0x2380a85: push   r13
    0x2380a87: push   r12
    0x2380a89: push   rbx
    0x2380a8a: sub    rsp,0x38
    0x2380a8e: mov    r12,rcx
    0x2380a91: mov    rbp,rdx
    0x2380a94: mov    r14,rsi
    0x2380a97: xorps  xmm0,xmm0
    0x2380a9a: movaps XMMWORD PTR [rsp],xmm0
    0x2380a9e: mov    QWORD PTR [rsp+0x10],0x0
    0x2380aa7: mov    rdi,rbp
    0x2380aaa: call   1ec37e0 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::size() const@plt>
    0x2380aaf: mov    esi,eax
    0x2380ab1: mov    rdi,rsp
    0x2380ab4: call   1e6e210 <std::__1::vector<std::__1::tuple<GameCore::Player::Instance*, int>, std::__1::allocator<std::__1::tuple<GameCore::Player::Instance*, int> > >::reserve(unsigned long)@plt>
    0x2380ab9: mov    rdi,rbp
    0x2380abc: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x2380ac1: mov    rbx,rax
    0x2380ac4: mov    rdi,rbp
    0x2380ac7: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x2380acc: mov    r15,rax
    0x2380acf: mov    QWORD PTR [rsp+0x30],r12
    0x2380ad4: cmp    rbx,r15
    0x2380ad7: je     2380b34
    0x2380ad9: lea    r12,[rsp+0x30]
    0x2380ade: mov    r13,rsp
    0x2380ae1: lea    rbp,[rsp+0x20]
    0x2380ae6: cs nop WORD PTR [rax+rax*1+0x0]
    0x2380af0: mov    rsi,QWORD PTR [rbx]
    0x2380af3: mov    rdi,r12
    0x2380af6: call   2401910 <GameEffects::Requirements::PlayerHasCompStompVictory::CalculatePoints(std::__1::vector<std::__1::tuple<GameCore::Player::Instance*, int>, std::__1::allocator<std::__1::tuple<GameCore::Player::Instance*, int> > >&, eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const&, fastdelegate::FastDelegate1<GameCore::Player::Instance const*, int>) const::$_160::operator()(GameCore::Player::Instance*) const>
    0x2380afb: mov    QWORD PTR [rsp+0x20],rax
    0x2380b00: mov    DWORD PTR [rsp+0x28],edx
    0x2380b04: mov    rax,QWORD PTR [rsp+0x8]
    0x2380b09: cmp    rax,QWORD PTR [rsp+0x10]
    0x2380b0e: jae    2380b20
    0x2380b10: movups xmm0,XMMWORD PTR [rsp+0x20]
    0x2380b15: movups XMMWORD PTR [rax],xmm0
    0x2380b18: add    QWORD PTR [rsp+0x8],0x10
    0x2380b1e: jmp    2380b2b
    0x2380b20: mov    rdi,r13
    0x2380b23: mov    rsi,rbp
    0x2380b26: call   1ea8b60 <void std::__1::vector<std::__1::tuple<GameCore::Player::Instance*, int>, std::__1::allocator<std::__1::tuple<GameCore::Player::Instance*, int> > >::__push_back_slow_path<std::__1::tuple<GameCore::Player::Instance*, int> >(std::__1::tuple<GameCore::Player::Instance*, int>&&)@plt>
    0x2380b2b: add    rbx,0x8
    0x2380b2f: cmp    r15,rbx
    0x2380b32: jne    2380af0
    0x2380b34: mov    rdx,rsp
    0x2380b37: mov    rsi,r14
    0x2380b3a: call   1e03910 <GameEffects::Requirements::PlayerHasCompStompVictory::AwardPoints(std::__1::vector<std::__1::tuple<GameCore::Player::Instance*, int>, std::__1::allocator<std::__1::tuple<GameCore::Player::Instance*, int> > >&, std::__1::vector<std::__1::tuple<GameCore::Player::Instance*, int>, std::__1::allocator<std::__1::tuple<GameCore::Player::Instance*, int> > >&) const@plt>
    0x2380b3f: mov    rdi,rsp
    0x2380b42: call   1f7aaf0 <std::__1::__vector_base<std::__1::tuple<GameCore::Player::Instance*, int>, std::__1::allocator<std::__1::tuple<GameCore::Player::Instance*, int> > >::~__vector_base()@plt>
    0x2380b47: add    rsp,0x38
    0x2380b4b: pop    rbx
    0x2380b4c: pop    r12
    0x2380b4e: pop    r13
    0x2380b50: pop    r14
    0x2380b52: pop    r15
    0x2380b54: pop    rbp
    0x2380b55: ret
    0x2380b56: jmp    2380b58
    0x2380b58: mov    rbx,rax
    0x2380b5b: mov    rdi,rsp
    0x2380b5e: call   1f7aaf0 <std::__1::__vector_base<std::__1::tuple<GameCore::Player::Instance*, int>, std::__1::allocator<std::__1::tuple<GameCore::Player::Instance*, int> > >::~__vector_base()@plt>
    0x2380b63: mov    rdi,rbx
    0x2380b66: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2380a80";
}
// XP2 pending 0x2380e70
void GameEffects::Requirements::PlayerHasCompStompVictory::AwardPoints(GameEffects::Requirements::PlayerScoreVec & player_points, GameEffects::Requirements::PlayerScoreVec & player_curScores) const {
    /* XP2 assembly
    0x2380e70: push   r15
    0x2380e72: push   r14
    0x2380e74: push   rbx
    0x2380e75: sub    rsp,0x10
    0x2380e79: mov    rbx,QWORD PTR [rdx]
    0x2380e7c: mov    r15,QWORD PTR [rdx+0x8]
    0x2380e80: mov    QWORD PTR [rsp+0x8],rsi
    0x2380e85: cmp    rbx,r15
    0x2380e88: je     2380ea4
    0x2380e8a: lea    r14,[rsp+0x8]
    0x2380e8f: nop
    0x2380e90: mov    rdi,r14
    0x2380e93: mov    rsi,rbx
    0x2380e96: call   2401930 <GameEffects::Requirements::PlayerHasCompStompVictory::AwardPoints(std::__1::vector<std::__1::tuple<GameCore::Player::Instance*, int>, std::__1::allocator<std::__1::tuple<GameCore::Player::Instance*, int> > >&, std::__1::vector<std::__1::tuple<GameCore::Player::Instance*, int>, std::__1::allocator<std::__1::tuple<GameCore::Player::Instance*, int> > >&) const::$_161::operator()(std::__1::tuple<GameCore::Player::Instance*, int>&) const>
    0x2380e9b: add    rbx,0x10
    0x2380e9f: cmp    r15,rbx
    0x2380ea2: jne    2380e90
    0x2380ea4: add    rsp,0x10
    0x2380ea8: pop    rbx
    0x2380ea9: pop    r14
    0x2380eab: pop    r15
    0x2380ead: ret
    */
    throw "TODO: reconstruct 0x2380e70";
}
// XP2 pending 0x2380c60
GameEffects::RequirementState GameEffects::Requirements::PlayerHasCompStompVictory::ScoreTieBreaker(GameEffects::Requirements::PlayerScoreVec & tiedPlayers, GameCore::PlayerTypes ownerPlayerID) {
    /* XP2 assembly
    0x2380c60: push   rbp
    0x2380c61: push   r15
    0x2380c63: push   r14
    0x2380c65: push   r12
    0x2380c67: push   rbx
    0x2380c68: sub    rsp,0x260
    0x2380c6f: mov    r14d,edx
    0x2380c72: mov    rbx,rsi
    0x2380c75: mov    r15,rdi
    0x2380c78: xorps  xmm0,xmm0
    0x2380c7b: movaps XMMWORD PTR [rsp],xmm0
    0x2380c7f: mov    QWORD PTR [rsp+0x10],0x0
    0x2380c88: lea    r12,[rsp+0x38]
    0x2380c8d: mov    rdi,r12
    0x2380c90: call   1e70d20 <eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator>::fixed_vector()@plt>
    0x2380c95: mov    rbp,QWORD PTR [rbx]
    0x2380c98: mov    rbx,QWORD PTR [rbx+0x8]
    0x2380c9c: mov    QWORD PTR [rsp+0x18],r12
    0x2380ca1: cmp    rbp,rbx
    0x2380ca4: je     2380cc4
    0x2380ca6: lea    r12,[rsp+0x18]
    0x2380cab: nop    DWORD PTR [rax+rax*1+0x0]
    0x2380cb0: mov    rdi,r12
    0x2380cb3: mov    rsi,rbp
    0x2380cb6: call   24019e0 <GameEffects::Requirements::PlayerHasCompStompVictory::ScoreTieBreaker(std::__1::vector<std::__1::tuple<GameCore::Player::Instance*, int>, std::__1::allocator<std::__1::tuple<GameCore::Player::Instance*, int> > >&, GameCore::PlayerTypes)::$_163::operator()(std::__1::tuple<GameCore::Player::Instance*, int>&) const>
    0x2380cbb: add    rbp,0x10
    0x2380cbf: cmp    rbx,rbp
    0x2380cc2: jne    2380cb0
    0x2380cc4: mov    rsi,QWORD PTR [rip+0x179d1dd]        # 3b1dea8 <GameEffects::Requirements::PlayerHasCompStompVictory::GetCivScore(GameCore::Player::Instance const*)+0x179cff8>
    0x2380ccb: lea    rdi,[rsp+0x20]
    0x2380cd0: call   1f101c0 <fastdelegate::FastDelegate1<GameCore::Player::Instance const*, int>::FastDelegate1(int (*)(GameCore::Player::Instance const*))@plt>
    0x2380cd5: mov    rsi,rsp
    0x2380cd8: lea    rdx,[rsp+0x38]
    0x2380cdd: lea    rcx,[rsp+0x20]
    0x2380ce2: mov    rdi,r15
    0x2380ce5: call   1e5a1b0 <GameEffects::Requirements::PlayerHasCompStompVictory::CalculatePoints(std::__1::vector<std::__1::tuple<GameCore::Player::Instance*, int>, std::__1::allocator<std::__1::tuple<GameCore::Player::Instance*, int> > >&, eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const&, fastdelegate::FastDelegate1<GameCore::Player::Instance const*, int>) const@plt>
    0x2380cea: mov    rsi,rsp
    0x2380ced: mov    edx,r14d
    0x2380cf0: call   1f1e920 <GameEffects::Requirements::PlayerHasCompStompVictory::ContainsPlayer(std::__1::vector<std::__1::tuple<GameCore::Player::Instance*, int>, std::__1::allocator<std::__1::tuple<GameCore::Player::Instance*, int> > >&, GameCore::PlayerTypes) const@plt>
    0x2380cf5: mov    ebx,0x1
    0x2380cfa: test   al,al
    0x2380cfc: je     2380d6d
    0x2380cfe: mov    rax,QWORD PTR [rsp+0x8]
    0x2380d03: sub    rax,QWORD PTR [rsp]
    0x2380d07: xor    ebx,ebx
    0x2380d09: cmp    rax,0x10
    0x2380d0d: je     2380d6d
    0x2380d0f: mov    rcx,QWORD PTR [rsp]
    0x2380d13: mov    r15,QWORD PTR [rsp+0x8]
    0x2380d18: cmp    rcx,r15
    0x2380d1b: je     2380d51
    0x2380d1d: mov    rbx,rcx
    0x2380d20: add    rbx,0x10
    0x2380d24: cmp    rbx,r15
    0x2380d27: je     2380d51
    0x2380d29: mov    rbp,rcx
    0x2380d2c: nop    DWORD PTR [rax+0x0]
    0x2380d30: mov    rdi,rbx
    0x2380d33: mov    rsi,rbp
    0x2380d36: call   23f8f80 <GameEffects::Requirements::PlayerHasCompStompVictory::ScoreTieBreaker(std::__1::vector<std::__1::tuple<GameCore::Player::Instance*, int>, std::__1::allocator<std::__1::tuple<GameCore::Player::Instance*, int> > >&, GameCore::PlayerTypes)::$_162::operator()(std::__1::tuple<GameCore::Player::Instance*, int> const&, std::__1::tuple<GameCore::Player::Instance*, int> const&) const>
    0x2380d3b: mov    rcx,rbx
    0x2380d3e: test   al,al
    0x2380d40: jne    2380d45
    0x2380d42: mov    rcx,rbp
    0x2380d45: add    rbx,0x10
    0x2380d49: mov    rbp,rcx
    0x2380d4c: cmp    r15,rbx
    0x2380d4f: jne    2380d30
    0x2380d51: cmp    QWORD PTR [rsp+0x8],rcx
    0x2380d56: mov    ebx,0x1
    0x2380d5b: je     2380d6d
    0x2380d5d: mov    rdi,QWORD PTR [rcx]
    0x2380d60: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2380d65: xor    ebx,ebx
    0x2380d67: cmp    eax,r14d
    0x2380d6a: setne  bl
    0x2380d6d: lea    rdi,[rsp+0x38]
    0x2380d72: call   1f5e950 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::~vector()@plt>
    0x2380d77: mov    rdi,rsp
    0x2380d7a: call   1f7aaf0 <std::__1::__vector_base<std::__1::tuple<GameCore::Player::Instance*, int>, std::__1::allocator<std::__1::tuple<GameCore::Player::Instance*, int> > >::~__vector_base()@plt>
    0x2380d7f: mov    eax,ebx
    0x2380d81: add    rsp,0x260
    0x2380d88: pop    rbx
    0x2380d89: pop    r12
    0x2380d8b: pop    r14
    0x2380d8d: pop    r15
    0x2380d8f: pop    rbp
    0x2380d90: ret
    0x2380d91: jmp    2380d9c
    0x2380d93: mov    rbx,rax
    0x2380d96: jmp    2380da9
    0x2380d98: jmp    2380d9c
    0x2380d9a: jmp    2380d9c
    0x2380d9c: mov    rbx,rax
    0x2380d9f: lea    rdi,[rsp+0x38]
    0x2380da4: call   1f5e950 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::~vector()@plt>
    0x2380da9: mov    rdi,rsp
    0x2380dac: call   1f7aaf0 <std::__1::__vector_base<std::__1::tuple<GameCore::Player::Instance*, int>, std::__1::allocator<std::__1::tuple<GameCore::Player::Instance*, int> > >::~__vector_base()@plt>
    0x2380db1: mov    rdi,rbx
    0x2380db4: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2380c60";
}
// XP2 pending 0x23805d0
int GameEffects::Requirements::PlayerHasCompStompVictory::GetAICitiesCaptured(const GameCore::Player::Instance * p) {
    /* XP2 assembly
    0x23805d0: push   rax
    0x23805d1: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x23805d6: mov    esi,0x1
    0x23805db: mov    rdi,rax
    0x23805de: pop    rax
    0x23805df: jmp    1f1c5b0 <GameCore::Player::Cities::GetAICitiesCaptured(bool) const@plt>
    */
    throw "TODO: reconstruct 0x23805d0";
}
// XP2 pending 0x2380eb0
int GameEffects::Requirements::PlayerHasCompStompVictory::GetCivScore(const GameCore::Player::Instance * p) {
    /* XP2 assembly
    0x2380eb0: jmp    1e3d8c0 <GameCore::Player::Instance::GetScore() const@plt>
    */
    throw "TODO: reconstruct 0x2380eb0";
}
#endif // XP2 scaffold
