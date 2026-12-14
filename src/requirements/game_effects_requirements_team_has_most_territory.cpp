
#if 0 // XP2 scaffold
// GameEffects::Requirements::TeamHasMostTerritory
// XP2 pending 0x2394e00
GameEffects::Requirements::TeamHasMostTerritory::~TeamHasMostTerritory() {
    /* XP2 assembly
    0x2394e00: push   r15
    0x2394e02: push   r14
    0x2394e04: push   rbx
    0x2394e05: mov    rbx,rdi
    0x2394e08: mov    rax,QWORD PTR [rip+0x1772949]        # 3b07758 <vtable for GameEffects::Requirements::TeamHasMostTerritory+0xd7ab8>
    0x2394e0f: add    rax,0x10
    0x2394e13: mov    QWORD PTR [rbx],rax
    0x2394e16: lea    r14,[rbx+0x88]
    0x2394e1d: mov    rdi,r14
    0x2394e20: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2394e25: mov    rdi,r14
    0x2394e28: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2394e2d: mov    rdi,rbx
    0x2394e30: pop    rbx
    0x2394e31: pop    r14
    0x2394e33: pop    r15
    0x2394e35: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2394e3a: mov    r15,rax
    0x2394e3d: mov    rdi,r14
    0x2394e40: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2394e45: mov    rdi,rbx
    0x2394e48: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2394e4d: mov    rdi,r15
    0x2394e50: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2394e00";
}
// XP2 pending 0x2394e60
GameEffects::Requirements::TeamHasMostTerritory::~TeamHasMostTerritory() {
    /* XP2 assembly
    0x2394e60: push   rbx
    0x2394e61: mov    rbx,rdi
    0x2394e64: call   1ea2950 <GameEffects::Requirements::TeamHasMostTerritory::~TeamHasMostTerritory()@plt>
    0x2394e69: mov    rdi,rbx
    0x2394e6c: pop    rbx
    0x2394e6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2394e60";
}
// XP2 pending 0x2394bb0
void GameEffects::Requirements::TeamHasMostTerritory::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2394bb0: ret
    */
    throw "TODO: reconstruct 0x2394bb0";
}
// XP2 pending 0x2394bc0
void GameEffects::Requirements::TeamHasMostTerritory::PushTextArguments(GameEffects::LocalizedString & str) const {
    /* XP2 assembly
    0x2394bc0: push   rbp
    0x2394bc1: push   r15
    0x2394bc3: push   r14
    0x2394bc5: push   r12
    0x2394bc7: push   rbx
    0x2394bc8: sub    rsp,0x80
    0x2394bcf: mov    r15,rsi
    0x2394bd2: mov    rbx,rdi
    0x2394bd5: call   1e0c690 <GameEffects::Requirements::SimpleRequirement::GetContext() const@plt>
    0x2394bda: mov    rdi,QWORD PTR [rax]
    0x2394bdd: call   1f51c80 <GameEffects::IGameInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IGameInterface>()@plt>
    0x2394be2: mov    rbp,rax
    0x2394be5: mov    rdi,rbx
    0x2394be8: call   1f74420 <GameEffects::Requirements::SimpleRequirement::GetSubject() const@plt>
    0x2394bed: mov    rdi,QWORD PTR [rax]
    0x2394bf0: call   1eeba10 <GameEffects::ITeamInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::ITeamInterface>()@plt>
    0x2394bf5: mov    rbx,rax
    0x2394bf8: test   rbp,rbp
    0x2394bfb: je     2394cf5
    0x2394c01: test   rbx,rbx
    0x2394c04: je     2394cf5
    0x2394c0a: mov    rax,QWORD PTR [rbx]
    0x2394c0d: mov    rdi,rbx
    0x2394c10: call   QWORD PTR [rax]
    0x2394c12: mov    r14d,eax
    0x2394c15: mov    rax,QWORD PTR [rbp+0x0]
    0x2394c19: mov    rdi,rbp
    0x2394c1c: call   QWORD PTR [rax+0x8]
    0x2394c1f: mov    rbp,rax
    0x2394c22: test   rbp,rbp
    0x2394c25: je     2394cf5
    0x2394c2b: mov    rax,QWORD PTR [rbx]
    0x2394c2e: mov    rdi,rbx
    0x2394c31: call   QWORD PTR [rax+0x8]
    0x2394c34: mov    rbx,rax
    0x2394c37: mov    rsi,QWORD PTR [rip+0x17868a2]        # 3b1b4e0 <GameEffects::Requirements::TeamHasMostTerritory::GetTerritorySize(GameCore::Player::Instance const*)+0x17867a0>
    0x2394c3e: lea    r12,[rsp+0x50]
    0x2394c43: mov    rdi,r12
    0x2394c46: call   1e852e0 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::function<int (*)(GameCore::Player::Instance const*), void>(int (*)(GameCore::Player::Instance const*))@plt>
    0x2394c4b: mov    rdi,rbx
    0x2394c4e: mov    rsi,r12
    0x2394c51: call   1f35690 <GameEffects::Requirements::Victory::CalcTeamPointsSum(eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, std::__1::function<unsigned int (GameCore::Player::Instance*)>)@plt>
    0x2394c56: mov    ebx,eax
    0x2394c58: lea    rdi,[rsp+0x50]
    0x2394c5d: call   1e35560 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::~function()@plt>
    0x2394c62: mov    rdi,r15
    0x2394c65: mov    esi,ebx
    0x2394c67: call   1f7d3d0 <Localization::String::PushArgument(int)@plt>
    0x2394c6c: mov    rdi,r15
    0x2394c6f: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x2394c74: lea    rdx,[rip+0xb088c0]        # 2e9d53b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x7e0b>
    0x2394c7b: mov    rdi,r15
    0x2394c7e: mov    esi,eax
    0x2394c80: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x2394c85: mov    rdi,rbp
    0x2394c88: call   1e18990 <GameCore::Game::Instance::GetPlayerManager() const@plt>
    0x2394c8d: mov    rdi,rax
    0x2394c90: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x2394c95: xorps  xmm0,xmm0
    0x2394c98: movaps XMMWORD PTR [rsp],xmm0
    0x2394c9c: mov    QWORD PTR [rsp+0x10],0x0
    0x2394ca5: mov    rdi,rbp
    0x2394ca8: call   1e18990 <GameCore::Game::Instance::GetPlayerManager() const@plt>
    0x2394cad: mov    rdi,rax
    0x2394cb0: call   1ea7980 <GameCore::Player::Manager::GetTeamPlayersMap() const@plt>
    0x2394cb5: mov    rbx,rax
    0x2394cb8: mov    rsi,QWORD PTR [rip+0x1786821]        # 3b1b4e0 <GameEffects::Requirements::TeamHasMostTerritory::GetTerritorySize(GameCore::Player::Instance const*)+0x17867a0>
    0x2394cbf: lea    rdi,[rsp+0x20]
    0x2394cc4: call   1e852e0 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::function<int (*)(GameCore::Player::Instance const*), void>(int (*)(GameCore::Player::Instance const*))@plt>
    0x2394cc9: lea    rdi,[rip+0xb08879]        # 2e9d549 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x7e19>
    0x2394cd0: lea    r8,[rsp+0x20]
    0x2394cd5: mov    esi,r14d
    0x2394cd8: mov    rdx,r15
    0x2394cdb: mov    rcx,rbx
    0x2394cde: call   1f6c220 <GameEffects::Requirements::Victory::AddStatusIcon(char const*, GameCore::TeamTypes, Localization::String&, eastl::hash_map<GameCore::TeamTypes, eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator>, eastl::hash<GameCore::TeamTypes>, eastl::equal_to<GameCore::TeamTypes>, eastl::allocator, false> const&, std::__1::function<unsigned int (GameCore::Player::Instance*)>)@plt>
    0x2394ce3: lea    rdi,[rsp+0x20]
    0x2394ce8: call   1e35560 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::~function()@plt>
    0x2394ced: mov    rdi,rsp
    0x2394cf0: call   1e5e6a0 <std::__1::__vector_base<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int>, std::__1::allocator<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int> > >::~__vector_base()@plt>
    0x2394cf5: add    rsp,0x80
    0x2394cfc: pop    rbx
    0x2394cfd: pop    r12
    0x2394cff: pop    r14
    0x2394d01: pop    r15
    0x2394d03: pop    rbp
    0x2394d04: ret
    0x2394d05: mov    rbx,rax
    0x2394d08: lea    rdi,[rsp+0x20]
    0x2394d0d: call   1e35560 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::~function()@plt>
    0x2394d12: jmp    2394d17
    0x2394d14: mov    rbx,rax
    0x2394d17: mov    rdi,rsp
    0x2394d1a: call   1e5e6a0 <std::__1::__vector_base<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int>, std::__1::allocator<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int> > >::~__vector_base()@plt>
    0x2394d1f: mov    rdi,rbx
    0x2394d22: call   1f76d40 <_Unwind_Resume@plt>
    0x2394d27: mov    rbx,rax
    0x2394d2a: lea    rdi,[rsp+0x50]
    0x2394d2f: call   1e35560 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::~function()@plt>
    0x2394d34: mov    rdi,rbx
    0x2394d37: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2394bc0";
}
// XP2 pending 0x2394d50
bool GameEffects::Requirements::TeamHasMostTerritory::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    /* XP2 assembly
    0x2394d50: push   r15
    0x2394d52: push   r14
    0x2394d54: push   rbx
    0x2394d55: sub    rsp,0x40
    0x2394d59: mov    rbx,rdi
    0x2394d5c: call   1e3b090 <GameEffects::Instance::GetSignals()@plt>
    0x2394d61: lea    r14,[rax+0x708]
    0x2394d68: lea    r15,[rsp+0x10]
    0x2394d6d: mov    rdi,r15
    0x2394d70: mov    rsi,rbx
    0x2394d73: call   2394de0 <std::__1::function<void (unsigned int)>::function<GameEffects::Requirements::TeamHasMostTerritory::OnInitialize(GameEffects::RequirementParameters const&)::$_300, void>(GameEffects::Requirements::TeamHasMostTerritory::OnInitialize(GameEffects::RequirementParameters const&)::$_300)>
    0x2394d78: mov    rdi,rsp
    0x2394d7b: mov    rsi,r14
    0x2394d7e: mov    rdx,r15
    0x2394d81: call   1f23f40 <GameCore::Message::SignalBase::ProtoSignal<void (unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (unsigned int)>)@plt>
    0x2394d86: add    rbx,0x88
    0x2394d8d: mov    rsi,rsp
    0x2394d90: mov    rdi,rbx
    0x2394d93: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2394d98: mov    rdi,rsp
    0x2394d9b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2394da0: lea    rdi,[rsp+0x10]
    0x2394da5: call   1e8c9a0 <std::__1::function<void (unsigned int)>::~function()@plt>
    0x2394daa: mov    al,0x1
    0x2394dac: add    rsp,0x40
    0x2394db0: pop    rbx
    0x2394db1: pop    r14
    0x2394db3: pop    r15
    0x2394db5: ret
    0x2394db6: mov    rbx,rax
    0x2394db9: mov    rdi,rsp
    0x2394dbc: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2394dc1: jmp    2394dc6
    0x2394dc3: mov    rbx,rax
    0x2394dc6: lea    rdi,[rsp+0x10]
    0x2394dcb: call   1e8c9a0 <std::__1::function<void (unsigned int)>::~function()@plt>
    0x2394dd0: mov    rdi,rbx
    0x2394dd3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2394d50";
}
// XP2 pending 0x2394e80
GameEffects::RequirementState GameEffects::Requirements::TeamHasMostTerritory::Test() {
    /* XP2 assembly
    0x2394e80: push   rbp
    0x2394e81: push   r14
    0x2394e83: push   rbx
    0x2394e84: sub    rsp,0x50
    0x2394e88: mov    rbx,rdi
    0x2394e8b: call   1e0c690 <GameEffects::Requirements::SimpleRequirement::GetContext() const@plt>
    0x2394e90: mov    rdi,QWORD PTR [rax]
    0x2394e93: call   1f51c80 <GameEffects::IGameInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IGameInterface>()@plt>
    0x2394e98: mov    rbp,rax
    0x2394e9b: mov    rdi,rbx
    0x2394e9e: call   1f74420 <GameEffects::Requirements::SimpleRequirement::GetSubject() const@plt>
    0x2394ea3: mov    rdi,QWORD PTR [rax]
    0x2394ea6: call   1eeba10 <GameEffects::ITeamInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::ITeamInterface>()@plt>
    0x2394eab: mov    ebx,0x1
    0x2394eb0: test   rbp,rbp
    0x2394eb3: je     2394f6f
    0x2394eb9: test   rax,rax
    0x2394ebc: je     2394f6f
    0x2394ec2: mov    rcx,QWORD PTR [rax]
    0x2394ec5: mov    rdi,rax
    0x2394ec8: call   QWORD PTR [rcx]
    0x2394eca: mov    r14d,eax
    0x2394ecd: mov    rax,QWORD PTR [rbp+0x0]
    0x2394ed1: mov    rdi,rbp
    0x2394ed4: call   QWORD PTR [rax+0x8]
    0x2394ed7: test   rax,rax
    0x2394eda: je     2394f6f
    0x2394ee0: xorps  xmm0,xmm0
    0x2394ee3: movaps XMMWORD PTR [rsp],xmm0
    0x2394ee7: mov    QWORD PTR [rsp+0x10],0x0
    0x2394ef0: mov    rdi,rax
    0x2394ef3: call   1e18990 <GameCore::Game::Instance::GetPlayerManager() const@plt>
    0x2394ef8: mov    rdi,rax
    0x2394efb: call   1ea7980 <GameCore::Player::Manager::GetTeamPlayersMap() const@plt>
    0x2394f00: mov    rbp,rax
    0x2394f03: mov    rsi,QWORD PTR [rip+0x17865d6]        # 3b1b4e0 <GameEffects::Requirements::TeamHasMostTerritory::GetTerritorySize(GameCore::Player::Instance const*)+0x17867a0>
    0x2394f0a: lea    rdi,[rsp+0x20]
    0x2394f0f: call   1e852e0 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::function<int (*)(GameCore::Player::Instance const*), void>(int (*)(GameCore::Player::Instance const*))@plt>
    0x2394f14: mov    rdi,rsp
    0x2394f17: lea    rdx,[rsp+0x20]
    0x2394f1c: mov    rsi,rbp
    0x2394f1f: call   1e0ad30 <GameEffects::Requirements::Victory::CalculatePoints(std::__1::vector<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int>, std::__1::allocator<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int> > >&, eastl::hash_map<GameCore::TeamTypes, eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator>, eastl::hash<GameCore::TeamTypes>, eastl::equal_to<GameCore::TeamTypes>, eastl::allocator, false> const&, std::__1::function<unsigned int (GameCore::Player::Instance*)>)@plt>
    0x2394f24: lea    rdi,[rsp+0x20]
    0x2394f29: call   1e35560 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::~function()@plt>
    0x2394f2e: mov    rdi,rsp
    0x2394f31: mov    esi,r14d
    0x2394f34: call   1e47300 <GameEffects::Requirements::Victory::ContainsTeam(std::__1::vector<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int>, std::__1::allocator<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int> > >&, GameCore::TeamTypes)@plt>
    0x2394f39: test   al,al
    0x2394f3b: je     2394f67
    0x2394f3d: mov    rax,QWORD PTR [rsp+0x8]
    0x2394f42: sub    rax,QWORD PTR [rsp]
    0x2394f46: cmp    rax,0x10
    0x2394f4a: je     2394f5b
    0x2394f4c: mov    rdi,rsp
    0x2394f4f: mov    esi,r14d
    0x2394f52: call   1f88940 <GameEffects::Requirements::Victory::ScoreTieBreaker(std::__1::vector<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int>, std::__1::allocator<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int> > >&, GameCore::TeamTypes)@plt>
    0x2394f57: test   al,al
    0x2394f59: je     2394f67
    0x2394f5b: mov    rdi,rsp
    0x2394f5e: call   1e5e6a0 <std::__1::__vector_base<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int>, std::__1::allocator<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int> > >::~__vector_base()@plt>
    0x2394f63: xor    ebx,ebx
    0x2394f65: jmp    2394f6f
    0x2394f67: mov    rdi,rsp
    0x2394f6a: call   1e5e6a0 <std::__1::__vector_base<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int>, std::__1::allocator<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int> > >::~__vector_base()@plt>
    0x2394f6f: mov    eax,ebx
    0x2394f71: add    rsp,0x50
    0x2394f75: pop    rbx
    0x2394f76: pop    r14
    0x2394f78: pop    rbp
    0x2394f79: ret
    0x2394f7a: mov    rbx,rax
    0x2394f7d: lea    rdi,[rsp+0x20]
    0x2394f82: call   1e35560 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::~function()@plt>
    0x2394f87: jmp    2394f8c
    0x2394f89: mov    rbx,rax
    0x2394f8c: mov    rdi,rsp
    0x2394f8f: call   1e5e6a0 <std::__1::__vector_base<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int>, std::__1::allocator<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int> > >::~__vector_base()@plt>
    0x2394f94: mov    rdi,rbx
    0x2394f97: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2394e80";
}
// XP2 pending 0x2395240
void GameEffects::Requirements::TeamHasMostTerritory::OnGameTurnStarted() {
    /* XP2 assembly
    0x2395240: jmp    1e7f7a0 <GameEffects::Requirements::SimpleRequirement::Invalidate()@plt>
    */
    throw "TODO: reconstruct 0x2395240";
}
// XP2 pending 0x2394d40
int GameEffects::Requirements::TeamHasMostTerritory::GetTerritorySize(const GameCore::Player::Instance * p) {
    /* XP2 assembly
    0x2394d40: push   rax
    0x2394d41: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x2394d46: mov    rdi,rax
    0x2394d49: pop    rax
    0x2394d4a: jmp    1e70b70 <GameCore::Player::Stats::GetNumOwnedTiles() const@plt>
    */
    throw "TODO: reconstruct 0x2394d40";
}
#endif // XP2 scaffold
