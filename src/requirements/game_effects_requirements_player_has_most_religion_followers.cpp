
#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerHasMostReligionFollowers
// XP2 pending 0x23843d0
GameEffects::Requirements::PlayerHasMostReligionFollowers::~PlayerHasMostReligionFollowers() {
    /* XP2 assembly
    0x23843d0: push   r15
    0x23843d2: push   r14
    0x23843d4: push   rbx
    0x23843d5: mov    rbx,rdi
    0x23843d8: mov    rax,QWORD PTR [rip+0x1781851]        # 3b05c30 <vtable for GameEffects::Requirements::PlayerHasMostReligionFollowers+0xd8e70>
    0x23843df: add    rax,0x10
    0x23843e3: mov    QWORD PTR [rbx],rax
    0x23843e6: lea    r14,[rbx+0xa0]
    0x23843ed: mov    rdi,r14
    0x23843f0: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23843f5: mov    rdi,r14
    0x23843f8: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23843fd: lea    rdi,[rbx+0x88]
    0x2384404: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2384409: mov    rdi,rbx
    0x238440c: pop    rbx
    0x238440d: pop    r14
    0x238440f: pop    r15
    0x2384411: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2384416: mov    r15,rax
    0x2384419: mov    rdi,r14
    0x238441c: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2384421: lea    rdi,[rbx+0x88]
    0x2384428: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x238442d: mov    rdi,rbx
    0x2384430: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2384435: mov    rdi,r15
    0x2384438: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x23843d0";
}
// XP2 pending 0x2384440
GameEffects::Requirements::PlayerHasMostReligionFollowers::~PlayerHasMostReligionFollowers() {
    /* XP2 assembly
    0x2384440: push   rbx
    0x2384441: mov    rbx,rdi
    0x2384444: call   1e1ca80 <GameEffects::Requirements::PlayerHasMostReligionFollowers::~PlayerHasMostReligionFollowers()@plt>
    0x2384449: mov    rdi,rbx
    0x238444c: pop    rbx
    0x238444d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2384440";
}
// XP2 pending 0x2384100
void GameEffects::Requirements::PlayerHasMostReligionFollowers::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2384100: ret
    */
    throw "TODO: reconstruct 0x2384100";
}
// XP2 pending 0x2384110
void GameEffects::Requirements::PlayerHasMostReligionFollowers::PushTextArguments(GameEffects::LocalizedString & str) const {
    /* XP2 assembly
    0x2384110: push   r15
    0x2384112: push   r14
    0x2384114: push   rbx
    0x2384115: sub    rsp,0x30
    0x2384119: mov    r15,rsi
    0x238411c: mov    rbx,rdi
    0x238411f: lea    r14,[rsp+0x10]
    0x2384124: mov    rdi,r14
    0x2384127: call   1fa45d0 <eastl::vector<GameCore::Player::Instance const*, eastl::allocator>::vector()@plt>
    0x238412c: lea    rsi,[rsp+0xc]
    0x2384131: mov    rdi,rbx
    0x2384134: mov    rdx,r14
    0x2384137: call   1facfb0 <GameEffects::Requirements::PlayerHasMostReligionFollowers::CheckFollowerCount(int&, eastl::vector<GameCore::Player::Instance const*, eastl::allocator>&) const@plt>
    0x238413c: xor    edi,edi
    0x238413e: test   al,al
    0x2384140: je     2384157
    0x2384142: lea    rdi,[rsp+0x10]
    0x2384147: call   1f55e10 <eastl::vector<GameCore::Player::Instance const*, eastl::allocator>::size() const@plt>
    0x238414c: cmp    eax,0x1
    0x238414f: mov    edi,0x1
    0x2384154: adc    edi,0x0
    0x2384157: call   1f95c20 <GameEffects::SubRequirementStateIcon(GameEffects::SubRequirementState)@plt>
    0x238415c: mov    r14,rax
    0x238415f: mov    esi,DWORD PTR [rsp+0xc]
    0x2384163: mov    rdi,r15
    0x2384166: call   1f7d3d0 <Localization::String::PushArgument(int)@plt>
    0x238416b: mov    rdi,r15
    0x238416e: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x2384173: lea    rdx,[rip+0xbf752f]        # 2f7b6a9 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICityManager, GameCore::City::Manager>+0x49>
    0x238417a: mov    rdi,r15
    0x238417d: mov    esi,eax
    0x238417f: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x2384184: mov    rdi,r15
    0x2384187: mov    rsi,r14
    0x238418a: call   1f91940 <Localization::String::PushArgument(char const*)@plt>
    0x238418f: mov    rdi,r15
    0x2384192: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x2384197: lea    rdx,[rip+0xb192d1]        # 2e9d46f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x7d3f>
    0x238419e: mov    rdi,r15
    0x23841a1: mov    esi,eax
    0x23841a3: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x23841a8: lea    rdi,[rsp+0x10]
    0x23841ad: call   1e79db0 <eastl::vector<GameCore::Player::Instance const*, eastl::allocator>::~vector()@plt>
    0x23841b2: add    rsp,0x30
    0x23841b6: pop    rbx
    0x23841b7: pop    r14
    0x23841b9: pop    r15
    0x23841bb: ret
    0x23841bc: jmp    23841be
    0x23841be: mov    rbx,rax
    0x23841c1: lea    rdi,[rsp+0x10]
    0x23841c6: call   1e79db0 <eastl::vector<GameCore::Player::Instance const*, eastl::allocator>::~vector()@plt>
    0x23841cb: mov    rdi,rbx
    0x23841ce: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2384110";
}
// XP2 pending 0x2384320
bool GameEffects::Requirements::PlayerHasMostReligionFollowers::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    /* XP2 assembly
    0x2384320: push   r15
    0x2384322: push   r14
    0x2384324: push   rbx
    0x2384325: sub    rsp,0x40
    0x2384329: mov    rbx,rdi
    0x238432c: call   1e3b090 <GameEffects::Instance::GetSignals()@plt>
    0x2384331: lea    r14,[rax+0x708]
    0x2384338: lea    r15,[rsp+0x10]
    0x238433d: mov    rdi,r15
    0x2384340: mov    rsi,rbx
    0x2384343: call   23843b0 <std::__1::function<void (unsigned int)>::function<GameEffects::Requirements::PlayerHasMostReligionFollowers::OnInitialize(GameEffects::RequirementParameters const&)::$_199, void>(GameEffects::Requirements::PlayerHasMostReligionFollowers::OnInitialize(GameEffects::RequirementParameters const&)::$_199)>
    0x2384348: mov    rdi,rsp
    0x238434b: mov    rsi,r14
    0x238434e: mov    rdx,r15
    0x2384351: call   1f23f40 <GameCore::Message::SignalBase::ProtoSignal<void (unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (unsigned int)>)@plt>
    0x2384356: add    rbx,0xa0
    0x238435d: mov    rsi,rsp
    0x2384360: mov    rdi,rbx
    0x2384363: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2384368: mov    rdi,rsp
    0x238436b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2384370: lea    rdi,[rsp+0x10]
    0x2384375: call   1e8c9a0 <std::__1::function<void (unsigned int)>::~function()@plt>
    0x238437a: mov    al,0x1
    0x238437c: add    rsp,0x40
    0x2384380: pop    rbx
    0x2384381: pop    r14
    0x2384383: pop    r15
    0x2384385: ret
    0x2384386: mov    rbx,rax
    0x2384389: mov    rdi,rsp
    0x238438c: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2384391: jmp    2384396
    0x2384393: mov    rbx,rax
    0x2384396: lea    rdi,[rsp+0x10]
    0x238439b: call   1e8c9a0 <std::__1::function<void (unsigned int)>::~function()@plt>
    0x23843a0: mov    rdi,rbx
    0x23843a3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2384320";
}
// XP2 pending 0x2384460
GameEffects::RequirementState GameEffects::Requirements::PlayerHasMostReligionFollowers::Test() {
    /* XP2 assembly
    0x2384460: push   r14
    0x2384462: push   rbx
    0x2384463: sub    rsp,0x28
    0x2384467: mov    rbx,rdi
    0x238446a: lea    r14,[rsp+0x8]
    0x238446f: mov    rdi,r14
    0x2384472: call   1fa45d0 <eastl::vector<GameCore::Player::Instance const*, eastl::allocator>::vector()@plt>
    0x2384477: lea    rsi,[rsp+0x4]
    0x238447c: mov    rdi,rbx
    0x238447f: mov    rdx,r14
    0x2384482: call   1facfb0 <GameEffects::Requirements::PlayerHasMostReligionFollowers::CheckFollowerCount(int&, eastl::vector<GameCore::Player::Instance const*, eastl::allocator>&) const@plt>
    0x2384487: test   al,al
    0x2384489: je     2384499
    0x238448b: lea    rdi,[rsp+0x8]
    0x2384490: call   1f55e10 <eastl::vector<GameCore::Player::Instance const*, eastl::allocator>::size() const@plt>
    0x2384495: test   eax,eax
    0x2384497: je     23844b2
    0x2384499: mov    ebx,0x1
    0x238449e: lea    rdi,[rsp+0x8]
    0x23844a3: call   1e79db0 <eastl::vector<GameCore::Player::Instance const*, eastl::allocator>::~vector()@plt>
    0x23844a8: mov    eax,ebx
    0x23844aa: add    rsp,0x28
    0x23844ae: pop    rbx
    0x23844af: pop    r14
    0x23844b1: ret
    0x23844b2: xor    ebx,ebx
    0x23844b4: jmp    238449e
    0x23844b6: mov    rbx,rax
    0x23844b9: lea    rdi,[rsp+0x8]
    0x23844be: call   1e79db0 <eastl::vector<GameCore::Player::Instance const*, eastl::allocator>::~vector()@plt>
    0x23844c3: mov    rdi,rbx
    0x23844c6: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2384460";
}
// XP2 pending 0x23844d0
void GameEffects::Requirements::PlayerHasMostReligionFollowers::OnGameTurnStarted() {
    /* XP2 assembly
    0x23844d0: jmp    1e7f7a0 <GameEffects::Requirements::SimpleRequirement::Invalidate()@plt>
    */
    throw "TODO: reconstruct 0x23844d0";
}
// XP2 pending 0x23841e0
bool GameEffects::Requirements::PlayerHasMostReligionFollowers::CheckFollowerCount(int & subjectCount, GameEffects::Requirements::PlayerInstancePtrVec & tiedPlayers) const {
    /* XP2 assembly
    0x23841e0: push   rbp
    0x23841e1: push   r15
    0x23841e3: push   r14
    0x23841e5: push   r13
    0x23841e7: push   r12
    0x23841e9: push   rbx
    0x23841ea: push   rax
    0x23841eb: mov    r14,rdx
    0x23841ee: mov    r15,rsi
    0x23841f1: mov    rbp,rdi
    0x23841f4: call   1e0c690 <GameEffects::Requirements::SimpleRequirement::GetContext() const@plt>
    0x23841f9: mov    rdi,QWORD PTR [rax]
    0x23841fc: call   1f51c80 <GameEffects::IGameInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IGameInterface>()@plt>
    0x2384201: mov    rbx,rax
    0x2384204: test   rbx,rbx
    0x2384207: je     2384308
    0x238420d: mov    rdi,rbp
    0x2384210: call   1f74420 <GameEffects::Requirements::SimpleRequirement::GetSubject() const@plt>
    0x2384215: mov    r12,rax
    0x2384218: mov    rdi,QWORD PTR [r12]
    0x238421c: call   1eafba0 <GameEffects::IPlayerInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IPlayerInterface>()@plt>
    0x2384221: mov    rbp,rax
    0x2384224: test   rbp,rbp
    0x2384227: jne    238423e
    0x2384229: mov    rdi,QWORD PTR [r12]
    0x238422d: call   1eafba0 <GameEffects::IPlayerInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IPlayerInterface>()@plt>
    0x2384232: mov    rbp,rax
    0x2384235: test   rbp,rbp
    0x2384238: je     2384308
    0x238423e: mov    rax,QWORD PTR [rbx]
    0x2384241: mov    rdi,rbx
    0x2384244: call   QWORD PTR [rax+0x8]
    0x2384247: mov    rbx,rax
    0x238424a: test   rbx,rbx
    0x238424d: je     2384308
    0x2384253: mov    rax,QWORD PTR [rbp+0x0]
    0x2384257: mov    rdi,rbp
    0x238425a: call   QWORD PTR [rax+0x8]
    0x238425d: mov    rbp,rax
    0x2384260: mov    rdi,rbp
    0x2384263: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2384268: mov    r13d,eax
    0x238426b: mov    rdi,rbp
    0x238426e: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x2384273: mov    esi,0x1
    0x2384278: xor    edx,edx
    0x238427a: mov    rdi,rax
    0x238427d: call   1f6ccd0 <GameCore::Player::Stats::GetNumFollowers(bool, bool) const@plt>
    0x2384282: mov    DWORD PTR [r15],eax
    0x2384285: mov    rdi,rbx
    0x2384288: call   1e18990 <GameCore::Game::Instance::GetPlayerManager() const@plt>
    0x238428d: mov    rdi,rax
    0x2384290: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x2384295: mov    rbp,rax
    0x2384298: mov    rdi,rbp
    0x238429b: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x23842a0: mov    rbx,rax
    0x23842a3: mov    rdi,rbp
    0x23842a6: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x23842ab: mov    rbp,rax
    0x23842ae: mov    r12b,0x1
    0x23842b1: cmp    rbx,rbp
    0x23842b4: je     238430b
    0x23842b6: cs nop WORD PTR [rax+rax*1+0x0]
    0x23842c0: mov    rdi,QWORD PTR [rbx]
    0x23842c3: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x23842c8: cmp    eax,r13d
    0x23842cb: je     23842fd
    0x23842cd: mov    rdi,QWORD PTR [rbx]
    0x23842d0: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x23842d5: mov    esi,0x1
    0x23842da: xor    edx,edx
    0x23842dc: mov    rdi,rax
    0x23842df: call   1f6ccd0 <GameCore::Player::Stats::GetNumFollowers(bool, bool) const@plt>
    0x23842e4: cmp    eax,DWORD PTR [r15]
    0x23842e7: jg     2384308
    0x23842e9: jne    23842fd
    0x23842eb: mov    rax,QWORD PTR [rbx]
    0x23842ee: mov    QWORD PTR [rsp],rax
    0x23842f2: mov    rdi,r14
    0x23842f5: mov    rsi,rsp
    0x23842f8: call   1f78090 <eastl::vector<GameCore::Player::Instance const*, eastl::allocator>::push_back(GameCore::Player::Instance const*&&)@plt>
    0x23842fd: add    rbx,0x8
    0x2384301: cmp    rbp,rbx
    0x2384304: jne    23842c0
    0x2384306: jmp    238430b
    0x2384308: xor    r12d,r12d
    0x238430b: mov    eax,r12d
    0x238430e: add    rsp,0x8
    0x2384312: pop    rbx
    0x2384313: pop    r12
    0x2384315: pop    r13
    0x2384317: pop    r14
    0x2384319: pop    r15
    0x238431b: pop    rbp
    0x238431c: ret
    */
    throw "TODO: reconstruct 0x23841e0";
}
#endif // XP2 scaffold
