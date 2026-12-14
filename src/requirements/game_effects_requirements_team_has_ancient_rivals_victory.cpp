
#if 0 // XP2 scaffold
// GameEffects::Requirements::TeamHasAncientRivalsVictory
// XP2 pending 0x2392d40
GameEffects::Requirements::TeamHasAncientRivalsVictory::~TeamHasAncientRivalsVictory() {
    /* XP2 assembly
    0x2392d40: push   r15
    0x2392d42: push   r14
    0x2392d44: push   rbx
    0x2392d45: mov    rbx,rdi
    0x2392d48: mov    rax,QWORD PTR [rip+0x177b731]        # 3b0e480 <vtable for GameEffects::Requirements::TeamHasAncientRivalsVictory+0xdeb20>
    0x2392d4f: add    rax,0x10
    0x2392d53: mov    QWORD PTR [rbx],rax
    0x2392d56: lea    r14,[rbx+0x88]
    0x2392d5d: mov    rdi,r14
    0x2392d60: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2392d65: mov    rdi,r14
    0x2392d68: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2392d6d: mov    rdi,rbx
    0x2392d70: pop    rbx
    0x2392d71: pop    r14
    0x2392d73: pop    r15
    0x2392d75: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2392d7a: mov    r15,rax
    0x2392d7d: mov    rdi,r14
    0x2392d80: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2392d85: mov    rdi,rbx
    0x2392d88: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2392d8d: mov    rdi,r15
    0x2392d90: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2392d40";
}
// XP2 pending 0x2392da0
GameEffects::Requirements::TeamHasAncientRivalsVictory::~TeamHasAncientRivalsVictory() {
    /* XP2 assembly
    0x2392da0: push   rbx
    0x2392da1: mov    rbx,rdi
    0x2392da4: call   1e76b30 <GameEffects::Requirements::TeamHasAncientRivalsVictory::~TeamHasAncientRivalsVictory()@plt>
    0x2392da9: mov    rdi,rbx
    0x2392dac: pop    rbx
    0x2392dad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2392da0";
}
// XP2 pending 0x23922b0
void GameEffects::Requirements::TeamHasAncientRivalsVictory::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23922b0: ret
    */
    throw "TODO: reconstruct 0x23922b0";
}
// XP2 pending 0x23922c0
void GameEffects::Requirements::TeamHasAncientRivalsVictory::PushTextArguments(GameEffects::LocalizedString & str) const {
    /* XP2 assembly
    0x23922c0: push   rbp
    0x23922c1: push   r15
    0x23922c3: push   r14
    0x23922c5: push   r13
    0x23922c7: push   r12
    0x23922c9: push   rbx
    0x23922ca: sub    rsp,0x268
    0x23922d1: mov    r13,rsi
    0x23922d4: mov    rbp,rdi
    0x23922d7: call   1e0c690 <GameEffects::Requirements::SimpleRequirement::GetContext() const@plt>
    0x23922dc: mov    rdi,QWORD PTR [rax]
    0x23922df: call   1f51c80 <GameEffects::IGameInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IGameInterface>()@plt>
    0x23922e4: mov    rbx,rax
    0x23922e7: test   rbx,rbx
    0x23922ea: je     23926ee
    0x23922f0: mov    rdi,rbp
    0x23922f3: call   1f74420 <GameEffects::Requirements::SimpleRequirement::GetSubject() const@plt>
    0x23922f8: mov    rdi,QWORD PTR [rax]
    0x23922fb: call   1eeba10 <GameEffects::ITeamInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::ITeamInterface>()@plt>
    0x2392300: mov    rbp,rax
    0x2392303: test   rbp,rbp
    0x2392306: je     23926ee
    0x239230c: mov    rax,QWORD PTR [rbx]
    0x239230f: mov    rdi,rbx
    0x2392312: call   QWORD PTR [rax+0x8]
    0x2392315: mov    r15,rax
    0x2392318: test   r15,r15
    0x239231b: je     23926ee
    0x2392321: mov    rax,QWORD PTR [rbp+0x0]
    0x2392325: mov    rdi,rbp
    0x2392328: call   QWORD PTR [rax+0x8]
    0x239232b: mov    r12,rax
    0x239232e: mov    rax,QWORD PTR [rbp+0x0]
    0x2392332: mov    rdi,rbp
    0x2392335: call   QWORD PTR [rax]
    0x2392337: mov    r14d,eax
    0x239233a: mov    rsi,QWORD PTR [rip+0x1779dd7]        # 3b0c118 <GameEffects::Requirements::TeamHasAncientRivalsVictory::GetNumRevealedHexes(GameCore::Player::Instance*)+0x1779868>
    0x2392341: lea    rbx,[rsp+0x230]
    0x2392349: mov    rdi,rbx
    0x239234c: call   1f8a060 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::function<int (*)(GameCore::Player::Instance*), void>(int (*)(GameCore::Player::Instance*))@plt>
    0x2392351: mov    rdi,r12
    0x2392354: mov    rsi,rbx
    0x2392357: call   1f35690 <GameEffects::Requirements::Victory::CalcTeamPointsSum(eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, std::__1::function<unsigned int (GameCore::Player::Instance*)>)@plt>
    0x239235c: mov    ebx,eax
    0x239235e: lea    rdi,[rsp+0x230]
    0x2392366: call   1e35560 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::~function()@plt>
    0x239236b: mov    rdi,r13
    0x239236e: mov    esi,ebx
    0x2392370: call   1f7d3d0 <Localization::String::PushArgument(int)@plt>
    0x2392375: mov    rdi,r13
    0x2392378: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x239237d: lea    rdx,[rip+0xb0b0b1]        # 2e9d435 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x7d05>
    0x2392384: mov    rdi,r13
    0x2392387: mov    esi,eax
    0x2392389: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x239238e: mov    rsi,QWORD PTR [rip+0x1784deb]        # 3b17180 <GameEffects::Requirements::TeamHasAncientRivalsVictory::GetNumTilesPillaged(GameCore::Player::Instance const*)+0x17848c0>
    0x2392395: lea    rbx,[rsp+0x200]
    0x239239d: mov    rdi,rbx
    0x23923a0: call   1e852e0 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::function<int (*)(GameCore::Player::Instance const*), void>(int (*)(GameCore::Player::Instance const*))@plt>
    0x23923a5: mov    rdi,r12
    0x23923a8: mov    rsi,rbx
    0x23923ab: call   1f35690 <GameEffects::Requirements::Victory::CalcTeamPointsSum(eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, std::__1::function<unsigned int (GameCore::Player::Instance*)>)@plt>
    0x23923b0: mov    ebx,eax
    0x23923b2: lea    rdi,[rsp+0x200]
    0x23923ba: call   1e35560 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::~function()@plt>
    0x23923bf: mov    rdi,r13
    0x23923c2: mov    esi,ebx
    0x23923c4: call   1f7d3d0 <Localization::String::PushArgument(int)@plt>
    0x23923c9: mov    rdi,r13
    0x23923cc: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x23923d1: lea    rdx,[rip+0xbd55f4]        # 2f679cc <Serialization::CurrentVersion+0x100>
    0x23923d8: mov    rdi,r13
    0x23923db: mov    esi,eax
    0x23923dd: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x23923e2: mov    rsi,QWORD PTR [rip+0x1780d97]        # 3b13180 <GameEffects::Requirements::TeamHasAncientRivalsVictory::GetNumCivicsCompleted(GameCore::Player::Instance const*)+0x17808b0>
    0x23923e9: lea    rbx,[rsp+0x1d0]
    0x23923f1: mov    rdi,rbx
    0x23923f4: call   1e852e0 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::function<int (*)(GameCore::Player::Instance const*), void>(int (*)(GameCore::Player::Instance const*))@plt>
    0x23923f9: mov    rdi,r12
    0x23923fc: mov    rsi,rbx
    0x23923ff: call   1f35690 <GameEffects::Requirements::Victory::CalcTeamPointsSum(eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, std::__1::function<unsigned int (GameCore::Player::Instance*)>)@plt>
    0x2392404: mov    ebx,eax
    0x2392406: lea    rdi,[rsp+0x1d0]
    0x239240e: call   1e35560 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::~function()@plt>
    0x2392413: mov    rdi,r13
    0x2392416: mov    esi,ebx
    0x2392418: call   1f7d3d0 <Localization::String::PushArgument(int)@plt>
    0x239241d: mov    rdi,r13
    0x2392420: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x2392425: lea    rdx,[rip+0xb7fd82]        # 2f121ae <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerResources, GameCore::Cache::Player::Resources>+0xce>
    0x239242c: mov    rdi,r13
    0x239242f: mov    esi,eax
    0x2392431: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x2392436: mov    rsi,QWORD PTR [rip+0x178495b]        # 3b16d98 <GameEffects::Requirements::TeamHasAncientRivalsVictory::GetNumWonders(GameCore::Player::Instance const*)+0x17844a8>
    0x239243d: lea    rbx,[rsp+0x1a0]
    0x2392445: mov    rdi,rbx
    0x2392448: call   1e852e0 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::function<int (*)(GameCore::Player::Instance const*), void>(int (*)(GameCore::Player::Instance const*))@plt>
    0x239244d: mov    rdi,r12
    0x2392450: mov    rsi,rbx
    0x2392453: call   1f35690 <GameEffects::Requirements::Victory::CalcTeamPointsSum(eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, std::__1::function<unsigned int (GameCore::Player::Instance*)>)@plt>
    0x2392458: mov    ebx,eax
    0x239245a: lea    rdi,[rsp+0x1a0]
    0x2392462: call   1e35560 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::~function()@plt>
    0x2392467: mov    rdi,r13
    0x239246a: mov    esi,ebx
    0x239246c: call   1f7d3d0 <Localization::String::PushArgument(int)@plt>
    0x2392471: mov    rdi,r13
    0x2392474: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x2392479: lea    rdx,[rip+0xb0afc3]        # 2e9d443 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x7d13>
    0x2392480: mov    rdi,r13
    0x2392483: mov    esi,eax
    0x2392485: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x239248a: mov    rdi,r15
    0x239248d: call   1e18990 <GameCore::Game::Instance::GetPlayerManager() const@plt>
    0x2392492: mov    rdi,rax
    0x2392495: call   1ea7980 <GameCore::Player::Manager::GetTeamPlayersMap() const@plt>
    0x239249a: mov    rbp,rax
    0x239249d: mov    rsi,QWORD PTR [rip+0x1779c74]        # 3b0c118 <GameEffects::Requirements::TeamHasAncientRivalsVictory::GetNumRevealedHexes(GameCore::Player::Instance*)+0x1779868>
    0x23924a4: lea    rbx,[rsp+0x170]
    0x23924ac: mov    rdi,rbx
    0x23924af: call   1f8a060 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::function<int (*)(GameCore::Player::Instance*), void>(int (*)(GameCore::Player::Instance*))@plt>
    0x23924b4: lea    rdi,[rip+0xb0af99]        # 2e9d454 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x7d24>
    0x23924bb: mov    esi,r14d
    0x23924be: mov    rdx,r13
    0x23924c1: mov    rcx,rbp
    0x23924c4: mov    r8,rbx
    0x23924c7: call   1f6c220 <GameEffects::Requirements::Victory::AddStatusIcon(char const*, GameCore::TeamTypes, Localization::String&, eastl::hash_map<GameCore::TeamTypes, eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator>, eastl::hash<GameCore::TeamTypes>, eastl::equal_to<GameCore::TeamTypes>, eastl::allocator, false> const&, std::__1::function<unsigned int (GameCore::Player::Instance*)>)@plt>
    0x23924cc: lea    rdi,[rsp+0x170]
    0x23924d4: call   1e35560 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::~function()@plt>
    0x23924d9: mov    rsi,QWORD PTR [rip+0x1784ca0]        # 3b17180 <GameEffects::Requirements::TeamHasAncientRivalsVictory::GetNumTilesPillaged(GameCore::Player::Instance const*)+0x17848c0>
    0x23924e0: lea    rbx,[rsp+0x140]
    0x23924e8: mov    rdi,rbx
    0x23924eb: call   1e852e0 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::function<int (*)(GameCore::Player::Instance const*), void>(int (*)(GameCore::Player::Instance const*))@plt>
    0x23924f0: lea    rdi,[rip+0xb0af70]        # 2e9d467 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x7d37>
    0x23924f7: mov    esi,r14d
    0x23924fa: mov    rdx,r13
    0x23924fd: mov    rcx,rbp
    0x2392500: mov    r8,rbx
    0x2392503: call   1f6c220 <GameEffects::Requirements::Victory::AddStatusIcon(char const*, GameCore::TeamTypes, Localization::String&, eastl::hash_map<GameCore::TeamTypes, eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator>, eastl::hash<GameCore::TeamTypes>, eastl::equal_to<GameCore::TeamTypes>, eastl::allocator, false> const&, std::__1::function<unsigned int (GameCore::Player::Instance*)>)@plt>
    0x2392508: lea    rdi,[rsp+0x140]
    0x2392510: call   1e35560 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::~function()@plt>
    0x2392515: mov    rsi,QWORD PTR [rip+0x1780c64]        # 3b13180 <GameEffects::Requirements::TeamHasAncientRivalsVictory::GetNumCivicsCompleted(GameCore::Player::Instance const*)+0x17808b0>
    0x239251c: lea    rbx,[rsp+0x110]
    0x2392524: mov    rdi,rbx
    0x2392527: call   1e852e0 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::function<int (*)(GameCore::Player::Instance const*), void>(int (*)(GameCore::Player::Instance const*))@plt>
    0x239252c: lea    rdi,[rip+0xb0af47]        # 2e9d47a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x7d4a>
    0x2392533: mov    esi,r14d
    0x2392536: mov    rdx,r13
    0x2392539: mov    rcx,rbp
    0x239253c: mov    r8,rbx
    0x239253f: call   1f6c220 <GameEffects::Requirements::Victory::AddStatusIcon(char const*, GameCore::TeamTypes, Localization::String&, eastl::hash_map<GameCore::TeamTypes, eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator>, eastl::hash<GameCore::TeamTypes>, eastl::equal_to<GameCore::TeamTypes>, eastl::allocator, false> const&, std::__1::function<unsigned int (GameCore::Player::Instance*)>)@plt>
    0x2392544: lea    rdi,[rsp+0x110]
    0x239254c: call   1e35560 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::~function()@plt>
    0x2392551: mov    rsi,QWORD PTR [rip+0x1784840]        # 3b16d98 <GameEffects::Requirements::TeamHasAncientRivalsVictory::GetNumWonders(GameCore::Player::Instance const*)+0x17844a8>
    0x2392558: lea    rbx,[rsp+0xe0]
    0x2392560: mov    rdi,rbx
    0x2392563: call   1e852e0 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::function<int (*)(GameCore::Player::Instance const*), void>(int (*)(GameCore::Player::Instance const*))@plt>
    0x2392568: lea    rdi,[rip+0xb0af1c]        # 2e9d48b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x7d5b>
    0x239256f: mov    esi,r14d
    0x2392572: mov    rdx,r13
    0x2392575: mov    rcx,rbp
    0x2392578: mov    r8,rbx
    0x239257b: call   1f6c220 <GameEffects::Requirements::Victory::AddStatusIcon(char const*, GameCore::TeamTypes, Localization::String&, eastl::hash_map<GameCore::TeamTypes, eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator>, eastl::hash<GameCore::TeamTypes>, eastl::equal_to<GameCore::TeamTypes>, eastl::allocator, false> const&, std::__1::function<unsigned int (GameCore::Player::Instance*)>)@plt>
    0x2392580: lea    rdi,[rsp+0xe0]
    0x2392588: call   1e35560 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::~function()@plt>
    0x239258d: xorps  xmm0,xmm0
    0x2392590: movaps XMMWORD PTR [rsp],xmm0
    0x2392594: mov    QWORD PTR [rsp+0x10],0x0
    0x239259d: mov    rsi,QWORD PTR [rip+0x1779b74]        # 3b0c118 <GameEffects::Requirements::TeamHasAncientRivalsVictory::GetNumRevealedHexes(GameCore::Player::Instance*)+0x1779868>
    0x23925a4: lea    rdi,[rsp+0xb0]
    0x23925ac: call   1f8a060 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::function<int (*)(GameCore::Player::Instance*), void>(int (*)(GameCore::Player::Instance*))@plt>
    0x23925b1: mov    rdi,rsp
    0x23925b4: lea    rdx,[rsp+0xb0]
    0x23925bc: mov    rsi,rbp
    0x23925bf: call   1e0ad30 <GameEffects::Requirements::Victory::CalculatePoints(std::__1::vector<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int>, std::__1::allocator<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int> > >&, eastl::hash_map<GameCore::TeamTypes, eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator>, eastl::hash<GameCore::TeamTypes>, eastl::equal_to<GameCore::TeamTypes>, eastl::allocator, false> const&, std::__1::function<unsigned int (GameCore::Player::Instance*)>)@plt>
    0x23925c4: lea    rdi,[rsp+0xb0]
    0x23925cc: call   1e35560 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::~function()@plt>
    0x23925d1: mov    rsi,QWORD PTR [rip+0x1784ba8]        # 3b17180 <GameEffects::Requirements::TeamHasAncientRivalsVictory::GetNumTilesPillaged(GameCore::Player::Instance const*)+0x17848c0>
    0x23925d8: lea    rdi,[rsp+0x80]
    0x23925e0: call   1e852e0 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::function<int (*)(GameCore::Player::Instance const*), void>(int (*)(GameCore::Player::Instance const*))@plt>
    0x23925e5: mov    rdi,rsp
    0x23925e8: lea    rdx,[rsp+0x80]
    0x23925f0: mov    rsi,rbp
    0x23925f3: call   1e0ad30 <GameEffects::Requirements::Victory::CalculatePoints(std::__1::vector<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int>, std::__1::allocator<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int> > >&, eastl::hash_map<GameCore::TeamTypes, eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator>, eastl::hash<GameCore::TeamTypes>, eastl::equal_to<GameCore::TeamTypes>, eastl::allocator, false> const&, std::__1::function<unsigned int (GameCore::Player::Instance*)>)@plt>
    0x23925f8: lea    rdi,[rsp+0x80]
    0x2392600: call   1e35560 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::~function()@plt>
    0x2392605: mov    rsi,QWORD PTR [rip+0x1780b74]        # 3b13180 <GameEffects::Requirements::TeamHasAncientRivalsVictory::GetNumCivicsCompleted(GameCore::Player::Instance const*)+0x17808b0>
    0x239260c: lea    rdi,[rsp+0x50]
    0x2392611: call   1e852e0 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::function<int (*)(GameCore::Player::Instance const*), void>(int (*)(GameCore::Player::Instance const*))@plt>
    0x2392616: mov    rdi,rsp
    0x2392619: lea    rdx,[rsp+0x50]
    0x239261e: mov    rsi,rbp
    0x2392621: call   1e0ad30 <GameEffects::Requirements::Victory::CalculatePoints(std::__1::vector<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int>, std::__1::allocator<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int> > >&, eastl::hash_map<GameCore::TeamTypes, eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator>, eastl::hash<GameCore::TeamTypes>, eastl::equal_to<GameCore::TeamTypes>, eastl::allocator, false> const&, std::__1::function<unsigned int (GameCore::Player::Instance*)>)@plt>
    0x2392626: lea    rdi,[rsp+0x50]
    0x239262b: call   1e35560 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::~function()@plt>
    0x2392630: mov    rsi,QWORD PTR [rip+0x1784761]        # 3b16d98 <GameEffects::Requirements::TeamHasAncientRivalsVictory::GetNumWonders(GameCore::Player::Instance const*)+0x17844a8>
    0x2392637: lea    rdi,[rsp+0x20]
    0x239263c: call   1e852e0 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::function<int (*)(GameCore::Player::Instance const*), void>(int (*)(GameCore::Player::Instance const*))@plt>
    0x2392641: mov    rdi,rsp
    0x2392644: lea    rdx,[rsp+0x20]
    0x2392649: mov    rsi,rbp
    0x239264c: call   1e0ad30 <GameEffects::Requirements::Victory::CalculatePoints(std::__1::vector<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int>, std::__1::allocator<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int> > >&, eastl::hash_map<GameCore::TeamTypes, eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator>, eastl::hash<GameCore::TeamTypes>, eastl::equal_to<GameCore::TeamTypes>, eastl::allocator, false> const&, std::__1::function<unsigned int (GameCore::Player::Instance*)>)@plt>
    0x2392651: lea    rdi,[rsp+0x20]
    0x2392656: call   1e35560 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::~function()@plt>
    0x239265b: mov    rdi,rsp
    0x239265e: mov    esi,r14d
    0x2392661: call   1f0d110 <GameEffects::Requirements::Victory::GetScoreForTeam(std::__1::vector<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int>, std::__1::allocator<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int> > >&, GameCore::TeamTypes)@plt>
    0x2392666: xor    esi,esi
    0x2392668: test   eax,eax
    0x239266a: cmovns esi,eax
    0x239266d: mov    rdi,r13
    0x2392670: call   1f7d3d0 <Localization::String::PushArgument(int)@plt>
    0x2392675: mov    rdi,r13
    0x2392678: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x239267d: lea    rdx,[rip+0xbd5449]        # 2f67acd <Serialization::CurrentVersion+0x201>
    0x2392684: mov    rdi,r13
    0x2392687: mov    esi,eax
    0x2392689: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x239268e: mov    rdi,rsp
    0x2392691: call   1f20890 <GameEffects::Requirements::Victory::FilterByHighestScore(std::__1::vector<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int>, std::__1::allocator<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int> > >&)@plt>
    0x2392696: mov    rdi,rsp
    0x2392699: mov    esi,r14d
    0x239269c: call   1e47300 <GameEffects::Requirements::Victory::ContainsTeam(std::__1::vector<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int>, std::__1::allocator<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int> > >&, GameCore::TeamTypes)@plt>
    0x23926a1: xor    edi,edi
    0x23926a3: test   al,al
    0x23926a5: je     23926bd
    0x23926a7: mov    rax,QWORD PTR [rsp+0x8]
    0x23926ac: sub    rax,QWORD PTR [rsp]
    0x23926b0: xor    edi,edi
    0x23926b2: cmp    rax,0x10
    0x23926b6: sete   dil
    0x23926ba: add    edi,0x1
    0x23926bd: call   1f95c20 <GameEffects::SubRequirementStateIcon(GameEffects::SubRequirementState)@plt>
    0x23926c2: mov    rdi,r13
    0x23926c5: mov    rsi,rax
    0x23926c8: call   1f91940 <Localization::String::PushArgument(char const*)@plt>
    0x23926cd: mov    rdi,r13
    0x23926d0: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x23926d5: lea    rdx,[rip+0xb0a0cf]        # 2e9c7ab <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x707b>
    0x23926dc: mov    rdi,r13
    0x23926df: mov    esi,eax
    0x23926e1: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x23926e6: mov    rdi,rsp
    0x23926e9: call   1e5e6a0 <std::__1::__vector_base<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int>, std::__1::allocator<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int> > >::~__vector_base()@plt>
    0x23926ee: add    rsp,0x268
    0x23926f5: pop    rbx
    0x23926f6: pop    r12
    0x23926f8: pop    r13
    0x23926fa: pop    r14
    0x23926fc: pop    r15
    0x23926fe: pop    rbp
    0x23926ff: ret
    0x2392700: jmp    2392817
    0x2392705: mov    rbx,rax
    0x2392708: lea    rdi,[rsp+0x20]
    0x239270d: call   1e35560 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::~function()@plt>
    0x2392712: jmp    239281a
    0x2392717: mov    rbx,rax
    0x239271a: lea    rdi,[rsp+0x50]
    0x239271f: call   1e35560 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::~function()@plt>
    0x2392724: jmp    239281a
    0x2392729: mov    rbx,rax
    0x239272c: lea    rdi,[rsp+0x80]
    0x2392734: call   1e35560 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::~function()@plt>
    0x2392739: jmp    239281a
    0x239273e: mov    rbx,rax
    0x2392741: lea    rdi,[rsp+0xb0]
    0x2392749: call   1e35560 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::~function()@plt>
    0x239274e: jmp    239281a
    0x2392753: mov    rbx,rax
    0x2392756: lea    rdi,[rsp+0xe0]
    0x239275e: call   1e35560 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::~function()@plt>
    0x2392763: mov    rdi,rbx
    0x2392766: call   1f76d40 <_Unwind_Resume@plt>
    0x239276b: mov    rbx,rax
    0x239276e: lea    rdi,[rsp+0x110]
    0x2392776: call   1e35560 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::~function()@plt>
    0x239277b: mov    rdi,rbx
    0x239277e: call   1f76d40 <_Unwind_Resume@plt>
    0x2392783: mov    rbx,rax
    0x2392786: lea    rdi,[rsp+0x140]
    0x239278e: call   1e35560 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::~function()@plt>
    0x2392793: mov    rdi,rbx
    0x2392796: call   1f76d40 <_Unwind_Resume@plt>
    0x239279b: mov    rbx,rax
    0x239279e: lea    rdi,[rsp+0x170]
    0x23927a6: call   1e35560 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::~function()@plt>
    0x23927ab: mov    rdi,rbx
    0x23927ae: call   1f76d40 <_Unwind_Resume@plt>
    0x23927b3: mov    rbx,rax
    0x23927b6: lea    rdi,[rsp+0x1a0]
    0x23927be: call   1e35560 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::~function()@plt>
    0x23927c3: mov    rdi,rbx
    0x23927c6: call   1f76d40 <_Unwind_Resume@plt>
    0x23927cb: mov    rbx,rax
    0x23927ce: lea    rdi,[rsp+0x1d0]
    0x23927d6: call   1e35560 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::~function()@plt>
    0x23927db: mov    rdi,rbx
    0x23927de: call   1f76d40 <_Unwind_Resume@plt>
    0x23927e3: mov    rbx,rax
    0x23927e6: lea    rdi,[rsp+0x200]
    0x23927ee: call   1e35560 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::~function()@plt>
    0x23927f3: mov    rdi,rbx
    0x23927f6: call   1f76d40 <_Unwind_Resume@plt>
    0x23927fb: mov    rbx,rax
    0x23927fe: lea    rdi,[rsp+0x230]
    0x2392806: call   1e35560 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::~function()@plt>
    0x239280b: mov    rdi,rbx
    0x239280e: call   1f76d40 <_Unwind_Resume@plt>
    0x2392813: jmp    2392817
    0x2392815: jmp    2392817
    0x2392817: mov    rbx,rax
    0x239281a: mov    rdi,rsp
    0x239281d: call   1e5e6a0 <std::__1::__vector_base<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int>, std::__1::allocator<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int> > >::~__vector_base()@plt>
    0x2392822: mov    rdi,rbx
    0x2392825: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x23922c0";
}
// XP2 pending 0x2392c90
bool GameEffects::Requirements::TeamHasAncientRivalsVictory::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    /* XP2 assembly
    0x2392c90: push   r15
    0x2392c92: push   r14
    0x2392c94: push   rbx
    0x2392c95: sub    rsp,0x40
    0x2392c99: mov    rbx,rdi
    0x2392c9c: call   1e3b090 <GameEffects::Instance::GetSignals()@plt>
    0x2392ca1: lea    r14,[rax+0x708]
    0x2392ca8: lea    r15,[rsp+0x10]
    0x2392cad: mov    rdi,r15
    0x2392cb0: mov    rsi,rbx
    0x2392cb3: call   2392d20 <std::__1::function<void (unsigned int)>::function<GameEffects::Requirements::TeamHasAncientRivalsVictory::OnInitialize(GameEffects::RequirementParameters const&)::$_281, void>(GameEffects::Requirements::TeamHasAncientRivalsVictory::OnInitialize(GameEffects::RequirementParameters const&)::$_281)>
    0x2392cb8: mov    rdi,rsp
    0x2392cbb: mov    rsi,r14
    0x2392cbe: mov    rdx,r15
    0x2392cc1: call   1f23f40 <GameCore::Message::SignalBase::ProtoSignal<void (unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (unsigned int)>)@plt>
    0x2392cc6: add    rbx,0x88
    0x2392ccd: mov    rsi,rsp
    0x2392cd0: mov    rdi,rbx
    0x2392cd3: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2392cd8: mov    rdi,rsp
    0x2392cdb: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2392ce0: lea    rdi,[rsp+0x10]
    0x2392ce5: call   1e8c9a0 <std::__1::function<void (unsigned int)>::~function()@plt>
    0x2392cea: mov    al,0x1
    0x2392cec: add    rsp,0x40
    0x2392cf0: pop    rbx
    0x2392cf1: pop    r14
    0x2392cf3: pop    r15
    0x2392cf5: ret
    0x2392cf6: mov    rbx,rax
    0x2392cf9: mov    rdi,rsp
    0x2392cfc: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2392d01: jmp    2392d06
    0x2392d03: mov    rbx,rax
    0x2392d06: lea    rdi,[rsp+0x10]
    0x2392d0b: call   1e8c9a0 <std::__1::function<void (unsigned int)>::~function()@plt>
    0x2392d10: mov    rdi,rbx
    0x2392d13: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2392c90";
}
// XP2 pending 0x2392dc0
GameEffects::RequirementState GameEffects::Requirements::TeamHasAncientRivalsVictory::Test() {
    /* XP2 assembly
    0x2392dc0: push   rbp
    0x2392dc1: push   r15
    0x2392dc3: push   r14
    0x2392dc5: push   r13
    0x2392dc7: push   r12
    0x2392dc9: push   rbx
    0x2392dca: sub    rsp,0x148
    0x2392dd1: mov    rbp,rdi
    0x2392dd4: call   1e0c690 <GameEffects::Requirements::SimpleRequirement::GetContext() const@plt>
    0x2392dd9: mov    rdi,QWORD PTR [rax]
    0x2392ddc: call   1f51c80 <GameEffects::IGameInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IGameInterface>()@plt>
    0x2392de1: mov    rbx,rax
    0x2392de4: mov    r12d,0x1
    0x2392dea: test   rbx,rbx
    0x2392ded: je     2393050
    0x2392df3: mov    rdi,rbp
    0x2392df6: call   1f74420 <GameEffects::Requirements::SimpleRequirement::GetSubject() const@plt>
    0x2392dfb: mov    rdi,QWORD PTR [rax]
    0x2392dfe: call   1eeba10 <GameEffects::ITeamInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::ITeamInterface>()@plt>
    0x2392e03: test   rax,rax
    0x2392e06: je     2393050
    0x2392e0c: mov    rcx,QWORD PTR [rax]
    0x2392e0f: mov    rdi,rax
    0x2392e12: call   QWORD PTR [rcx]
    0x2392e14: mov    r14d,eax
    0x2392e17: mov    rax,QWORD PTR [rbx]
    0x2392e1a: mov    rdi,rbx
    0x2392e1d: call   QWORD PTR [rax+0x8]
    0x2392e20: test   rax,rax
    0x2392e23: je     2393050
    0x2392e29: mov    rdi,rax
    0x2392e2c: call   1e18990 <GameCore::Game::Instance::GetPlayerManager() const@plt>
    0x2392e31: mov    rdi,rax
    0x2392e34: call   1ea7980 <GameCore::Player::Manager::GetTeamPlayersMap() const@plt>
    0x2392e39: mov    rbp,rax
    0x2392e3c: xorps  xmm0,xmm0
    0x2392e3f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2392e44: mov    QWORD PTR [rsp+0x20],0x0
    0x2392e4d: mov    rsi,QWORD PTR [rip+0x17792c4]        # 3b0c118 <GameEffects::Requirements::TeamHasAncientRivalsVictory::GetNumRevealedHexes(GameCore::Player::Instance*)+0x1779868>
    0x2392e54: lea    rdi,[rsp+0x110]
    0x2392e5c: call   1f8a060 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::function<int (*)(GameCore::Player::Instance*), void>(int (*)(GameCore::Player::Instance*))@plt>
    0x2392e61: lea    rdi,[rsp+0x10]
    0x2392e66: lea    rdx,[rsp+0x110]
    0x2392e6e: mov    rsi,rbp
    0x2392e71: call   1e0ad30 <GameEffects::Requirements::Victory::CalculatePoints(std::__1::vector<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int>, std::__1::allocator<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int> > >&, eastl::hash_map<GameCore::TeamTypes, eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator>, eastl::hash<GameCore::TeamTypes>, eastl::equal_to<GameCore::TeamTypes>, eastl::allocator, false> const&, std::__1::function<unsigned int (GameCore::Player::Instance*)>)@plt>
    0x2392e76: lea    rdi,[rsp+0x110]
    0x2392e7e: call   1e35560 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::~function()@plt>
    0x2392e83: mov    rsi,QWORD PTR [rip+0x17842f6]        # 3b17180 <GameEffects::Requirements::TeamHasAncientRivalsVictory::GetNumTilesPillaged(GameCore::Player::Instance const*)+0x17848c0>
    0x2392e8a: lea    rdi,[rsp+0xe0]
    0x2392e92: call   1e852e0 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::function<int (*)(GameCore::Player::Instance const*), void>(int (*)(GameCore::Player::Instance const*))@plt>
    0x2392e97: lea    rdi,[rsp+0x10]
    0x2392e9c: lea    rdx,[rsp+0xe0]
    0x2392ea4: mov    rsi,rbp
    0x2392ea7: call   1e0ad30 <GameEffects::Requirements::Victory::CalculatePoints(std::__1::vector<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int>, std::__1::allocator<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int> > >&, eastl::hash_map<GameCore::TeamTypes, eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator>, eastl::hash<GameCore::TeamTypes>, eastl::equal_to<GameCore::TeamTypes>, eastl::allocator, false> const&, std::__1::function<unsigned int (GameCore::Player::Instance*)>)@plt>
    0x2392eac: lea    rdi,[rsp+0xe0]
    0x2392eb4: call   1e35560 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::~function()@plt>
    0x2392eb9: mov    rsi,QWORD PTR [rip+0x17802c0]        # 3b13180 <GameEffects::Requirements::TeamHasAncientRivalsVictory::GetNumCivicsCompleted(GameCore::Player::Instance const*)+0x17808b0>
    0x2392ec0: lea    rdi,[rsp+0xb0]
    0x2392ec8: call   1e852e0 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::function<int (*)(GameCore::Player::Instance const*), void>(int (*)(GameCore::Player::Instance const*))@plt>
    0x2392ecd: lea    rdi,[rsp+0x10]
    0x2392ed2: lea    rdx,[rsp+0xb0]
    0x2392eda: mov    rsi,rbp
    0x2392edd: call   1e0ad30 <GameEffects::Requirements::Victory::CalculatePoints(std::__1::vector<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int>, std::__1::allocator<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int> > >&, eastl::hash_map<GameCore::TeamTypes, eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator>, eastl::hash<GameCore::TeamTypes>, eastl::equal_to<GameCore::TeamTypes>, eastl::allocator, false> const&, std::__1::function<unsigned int (GameCore::Player::Instance*)>)@plt>
    0x2392ee2: lea    rdi,[rsp+0xb0]
    0x2392eea: call   1e35560 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::~function()@plt>
    0x2392eef: mov    rsi,QWORD PTR [rip+0x1783ea2]        # 3b16d98 <GameEffects::Requirements::TeamHasAncientRivalsVictory::GetNumWonders(GameCore::Player::Instance const*)+0x17844a8>
    0x2392ef6: lea    rdi,[rsp+0x80]
    0x2392efe: call   1e852e0 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::function<int (*)(GameCore::Player::Instance const*), void>(int (*)(GameCore::Player::Instance const*))@plt>
    0x2392f03: lea    rdi,[rsp+0x10]
    0x2392f08: lea    rdx,[rsp+0x80]
    0x2392f10: mov    rsi,rbp
    0x2392f13: call   1e0ad30 <GameEffects::Requirements::Victory::CalculatePoints(std::__1::vector<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int>, std::__1::allocator<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int> > >&, eastl::hash_map<GameCore::TeamTypes, eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator>, eastl::hash<GameCore::TeamTypes>, eastl::equal_to<GameCore::TeamTypes>, eastl::allocator, false> const&, std::__1::function<unsigned int (GameCore::Player::Instance*)>)@plt>
    0x2392f18: lea    rdi,[rsp+0x80]
    0x2392f20: call   1e35560 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::~function()@plt>
    0x2392f25: lea    rdi,[rsp+0x10]
    0x2392f2a: call   1f20890 <GameEffects::Requirements::Victory::FilterByHighestScore(std::__1::vector<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int>, std::__1::allocator<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int> > >&)@plt>
    0x2392f2f: lea    rdi,[rsp+0x10]
    0x2392f34: mov    esi,r14d
    0x2392f37: call   1e47300 <GameEffects::Requirements::Victory::ContainsTeam(std::__1::vector<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int>, std::__1::allocator<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int> > >&, GameCore::TeamTypes)@plt>
    0x2392f3c: test   al,al
    0x2392f3e: je     2393046
    0x2392f44: mov    rax,QWORD PTR [rsp+0x18]
    0x2392f49: sub    rax,QWORD PTR [rsp+0x10]
    0x2392f4e: cmp    rax,0x10
    0x2392f52: je     239302d
    0x2392f58: xorps  xmm0,xmm0
    0x2392f5b: movaps XMMWORD PTR [rsp+0x30],xmm0
    0x2392f60: mov    QWORD PTR [rsp+0x40],0x0
    0x2392f69: mov    rsi,QWORD PTR [rip+0x1783b40]        # 3b16ab0 <GameEffects::Requirements::TeamHasAncientRivalsVictory::GetScore(GameCore::Player::Instance const*)+0x17838b0>
    0x2392f70: lea    rdi,[rsp+0x50]
    0x2392f75: call   1e852e0 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::function<int (*)(GameCore::Player::Instance const*), void>(int (*)(GameCore::Player::Instance const*))@plt>
    0x2392f7a: lea    rdi,[rsp+0x30]
    0x2392f7f: lea    rsi,[rsp+0x10]
    0x2392f84: lea    rdx,[rsp+0x50]
    0x2392f89: call   1ebd420 <GameEffects::Requirements::Victory::CalculatePoints(std::__1::vector<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int>, std::__1::allocator<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int> > >&, std::__1::vector<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int>, std::__1::allocator<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int> > > const&, std::__1::function<unsigned int (GameCore::Player::Instance*)>)@plt>
    0x2392f8e: lea    rdi,[rsp+0x50]
    0x2392f93: call   1e35560 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::~function()@plt>
    0x2392f98: lea    rdi,[rsp+0x30]
    0x2392f9d: mov    esi,r14d
    0x2392fa0: call   1e47300 <GameEffects::Requirements::Victory::ContainsTeam(std::__1::vector<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int>, std::__1::allocator<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int> > >&, GameCore::TeamTypes)@plt>
    0x2392fa5: test   al,al
    0x2392fa7: je     239303c
    0x2392fad: mov    rax,QWORD PTR [rsp+0x18]
    0x2392fb2: sub    rax,QWORD PTR [rsp+0x10]
    0x2392fb7: cmp    rax,0x10
    0x2392fbb: je     2393023
    0x2392fbd: mov    rbp,QWORD PTR [rsp+0x30]
    0x2392fc2: cmp    rbp,QWORD PTR [rsp+0x38]
    0x2392fc7: je     2393018
    0x2392fc9: mov    DWORD PTR [rsp+0xc],0xffffffff
    0x2392fd1: mov    r15d,0xffffffff
    0x2392fd7: mov    rbx,QWORD PTR [rbp+0x0]
    0x2392fdb: mov    rdi,rbx
    0x2392fde: call   1ecd280 <GameEffects::Requirements::Victory::FindLowestPlayerID(eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*)@plt>
    0x2392fe3: mov    r13d,eax
    0x2392fe6: cmp    r15d,0xffffffff
    0x2392fea: je     2392ff3
    0x2392fec: cmp    r13d,DWORD PTR [rsp+0xc]
    0x2392ff1: jge    239300b
    0x2392ff3: call   1f1a120 <GameCore::Context::Globals::GetPlayerManager()@plt>
    0x2392ff8: mov    rdi,rax
    0x2392ffb: mov    rsi,rbx
    0x2392ffe: call   1e98d00 <GameCore::Player::Manager::GetListTeamID(eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*) const@plt>
    0x2393003: mov    r15d,eax
    0x2393006: mov    DWORD PTR [rsp+0xc],r13d
    0x239300b: add    rbp,0x10
    0x239300f: cmp    rbp,QWORD PTR [rsp+0x38]
    0x2393014: jne    2392fd7
    0x2393016: jmp    239301e
    0x2393018: mov    r15d,0xffffffff
    0x239301e: cmp    r15d,r14d
    0x2393021: jne    239303c
    0x2393023: lea    rdi,[rsp+0x30]
    0x2393028: call   1e5e6a0 <std::__1::__vector_base<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int>, std::__1::allocator<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int> > >::~__vector_base()@plt>
    0x239302d: lea    rdi,[rsp+0x10]
    0x2393032: call   1e5e6a0 <std::__1::__vector_base<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int>, std::__1::allocator<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int> > >::~__vector_base()@plt>
    0x2393037: xor    r12d,r12d
    0x239303a: jmp    2393050
    0x239303c: lea    rdi,[rsp+0x30]
    0x2393041: call   1e5e6a0 <std::__1::__vector_base<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int>, std::__1::allocator<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int> > >::~__vector_base()@plt>
    0x2393046: lea    rdi,[rsp+0x10]
    0x239304b: call   1e5e6a0 <std::__1::__vector_base<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int>, std::__1::allocator<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int> > >::~__vector_base()@plt>
    0x2393050: mov    eax,r12d
    0x2393053: add    rsp,0x148
    0x239305a: pop    rbx
    0x239305b: pop    r12
    0x239305d: pop    r13
    0x239305f: pop    r14
    0x2393061: pop    r15
    0x2393063: pop    rbp
    0x2393064: ret
    0x2393065: mov    rbx,rax
    0x2393068: lea    rdi,[rsp+0x50]
    0x239306d: call   1e35560 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::~function()@plt>
    0x2393072: jmp    23930c6
    0x2393074: jmp    23930c3
    0x2393076: mov    rbx,rax
    0x2393079: lea    rdi,[rsp+0x80]
    0x2393081: call   1e35560 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::~function()@plt>
    0x2393086: jmp    23930d0
    0x2393088: mov    rbx,rax
    0x239308b: lea    rdi,[rsp+0xb0]
    0x2393093: call   1e35560 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::~function()@plt>
    0x2393098: jmp    23930d0
    0x239309a: mov    rbx,rax
    0x239309d: lea    rdi,[rsp+0xe0]
    0x23930a5: call   1e35560 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::~function()@plt>
    0x23930aa: jmp    23930d0
    0x23930ac: mov    rbx,rax
    0x23930af: lea    rdi,[rsp+0x110]
    0x23930b7: call   1e35560 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::~function()@plt>
    0x23930bc: jmp    23930d0
    0x23930be: mov    rbx,rax
    0x23930c1: jmp    23930d0
    0x23930c3: mov    rbx,rax
    0x23930c6: lea    rdi,[rsp+0x30]
    0x23930cb: call   1e5e6a0 <std::__1::__vector_base<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int>, std::__1::allocator<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int> > >::~__vector_base()@plt>
    0x23930d0: lea    rdi,[rsp+0x10]
    0x23930d5: call   1e5e6a0 <std::__1::__vector_base<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int>, std::__1::allocator<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int> > >::~__vector_base()@plt>
    0x23930da: mov    rdi,rbx
    0x23930dd: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2392dc0";
}
// XP2 pending 0x23932a0
void GameEffects::Requirements::TeamHasAncientRivalsVictory::OnGameTurnStarted() {
    /* XP2 assembly
    0x23932a0: jmp    1e7f7a0 <GameEffects::Requirements::SimpleRequirement::Invalidate()@plt>
    */
    throw "TODO: reconstruct 0x23932a0";
}
// XP2 pending 0x23928b0
int GameEffects::Requirements::TeamHasAncientRivalsVictory::GetNumRevealedHexes(GameCore::Player::Instance * p) {
    /* XP2 assembly
    0x23928b0: push   rax
    0x23928b1: call   1ea60d0 <GameCore::Player::Instance::EditVisibility()@plt>
    0x23928b6: mov    rdi,rax
    0x23928b9: pop    rax
    0x23928ba: jmp    1eb94d0 <GameCore::Map::Player::Visibility::Instance::GetNumRevealedHexes()@plt>
    */
    throw "TODO: reconstruct 0x23928b0";
}
// XP2 pending 0x23928c0
int GameEffects::Requirements::TeamHasAncientRivalsVictory::GetNumTilesPillaged(const GameCore::Player::Instance * p) {
    /* XP2 assembly
    0x23928c0: push   rax
    0x23928c1: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x23928c6: mov    rdi,rax
    0x23928c9: pop    rax
    0x23928ca: jmp    1eeb980 <GameCore::Player::Stats::GetNumtTilesPillaged() const@plt>
    */
    throw "TODO: reconstruct 0x23928c0";
}
// XP2 pending 0x23928d0
int GameEffects::Requirements::TeamHasAncientRivalsVictory::GetNumCivicsCompleted(const GameCore::Player::Instance * p) {
    /* XP2 assembly
    0x23928d0: push   rax
    0x23928d1: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x23928d6: xor    esi,esi
    0x23928d8: mov    rdi,rax
    0x23928db: pop    rax
    0x23928dc: jmp    1f81e00 <GameCore::Player::Culture::GetNumCivicsCompleted(bool) const@plt>
    */
    throw "TODO: reconstruct 0x23928d0";
}
// XP2 pending 0x23928f0
int GameEffects::Requirements::TeamHasAncientRivalsVictory::GetNumWonders(const GameCore::Player::Instance * p) {
    /* XP2 assembly
    0x23928f0: push   rax
    0x23928f1: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x23928f6: mov    rdi,rax
    0x23928f9: pop    rax
    0x23928fa: jmp    1e3db60 <GameCore::Player::Stats::GetNumWonders() const@plt>
    */
    throw "TODO: reconstruct 0x23928f0";
}
// XP2 pending 0x2393200
int GameEffects::Requirements::TeamHasAncientRivalsVictory::GetScore(const GameCore::Player::Instance * p) {
    /* XP2 assembly
    0x2393200: jmp    1e3d8c0 <GameCore::Player::Instance::GetScore() const@plt>
    */
    throw "TODO: reconstruct 0x2393200";
}
// XP2 pending 0x2393290
int GameEffects::Requirements::TeamHasAncientRivalsVictory::GetPlayerID(const GameCore::Player::Instance * p) {
    /* XP2 assembly
    0x2393290: jmp    1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    */
    throw "TODO: reconstruct 0x2393290";
}
#endif // XP2 scaffold
