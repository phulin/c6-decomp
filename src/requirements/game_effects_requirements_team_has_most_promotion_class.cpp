
#if 0 // XP2 scaffold
// GameEffects::Requirements::TeamHasMostPromotionClass
// XP2 pending 0x23941c0
GameEffects::Requirements::TeamHasMostPromotionClass::~TeamHasMostPromotionClass() {
    /* XP2 assembly
    0x23941c0: push   r15
    0x23941c2: push   r14
    0x23941c4: push   r12
    0x23941c6: push   rbx
    0x23941c7: push   rax
    0x23941c8: mov    r12,rdi
    0x23941cb: mov    rax,QWORD PTR [rip+0x177b1c6]        # 3b0f398 <vtable for GameEffects::Requirements::TeamHasMostPromotionClass+0xdf898>
    0x23941d2: add    rax,0x10
    0x23941d6: mov    QWORD PTR [r12],rax
    0x23941da: lea    r14,[r12+0xa0]
    0x23941e2: mov    rdi,r14
    0x23941e5: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23941ea: lea    r15,[r12+0xb0]
    0x23941f2: mov    rdi,r15
    0x23941f5: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23941fa: lea    rbx,[r12+0xc0]
    0x2394202: mov    rdi,rbx
    0x2394205: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x239420a: mov    rdi,rbx
    0x239420d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2394212: mov    rdi,r15
    0x2394215: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239421a: mov    rdi,r14
    0x239421d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2394222: lea    rdi,[r12+0x88]
    0x239422a: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x239422f: mov    rdi,r12
    0x2394232: add    rsp,0x8
    0x2394236: pop    rbx
    0x2394237: pop    r12
    0x2394239: pop    r14
    0x239423b: pop    r15
    0x239423d: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2394242: mov    rbx,rax
    0x2394245: lea    rdi,[r12+0xc0]
    0x239424d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2394252: lea    rdi,[r12+0xb0]
    0x239425a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239425f: mov    rdi,r14
    0x2394262: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2394267: lea    rdi,[r12+0x88]
    0x239426f: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2394274: mov    rdi,r12
    0x2394277: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x239427c: mov    rdi,rbx
    0x239427f: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x23941c0";
}
// XP2 pending 0x2394290
GameEffects::Requirements::TeamHasMostPromotionClass::~TeamHasMostPromotionClass() {
    /* XP2 assembly
    0x2394290: push   rbx
    0x2394291: mov    rbx,rdi
    0x2394294: call   1ed4200 <GameEffects::Requirements::TeamHasMostPromotionClass::~TeamHasMostPromotionClass()@plt>
    0x2394299: mov    rdi,rbx
    0x239429c: pop    rbx
    0x239429d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2394290";
}
// XP2 pending 0x2393b80
void GameEffects::Requirements::TeamHasMostPromotionClass::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2393b80: ret
    */
    throw "TODO: reconstruct 0x2393b80";
}
// XP2 pending 0x2393b90
void GameEffects::Requirements::TeamHasMostPromotionClass::PushTextArguments(GameEffects::LocalizedString & str) const {
    /* XP2 assembly
    0x2393b90: push   rbp
    0x2393b91: push   r15
    0x2393b93: push   r14
    0x2393b95: push   r12
    0x2393b97: push   rbx
    0x2393b98: sub    rsp,0x30
    0x2393b9c: mov    r15,rsi
    0x2393b9f: mov    r12,rdi
    0x2393ba2: call   1f74420 <GameEffects::Requirements::SimpleRequirement::GetSubject() const@plt>
    0x2393ba7: mov    rbx,rax
    0x2393baa: mov    rdi,QWORD PTR [rbx]
    0x2393bad: call   1f51c80 <GameEffects::IGameInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IGameInterface>()@plt>
    0x2393bb2: mov    r14,rax
    0x2393bb5: test   r14,r14
    0x2393bb8: je     2393d1c
    0x2393bbe: mov    rdi,QWORD PTR [rbx]
    0x2393bc1: call   1eeba10 <GameEffects::ITeamInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::ITeamInterface>()@plt>
    0x2393bc6: test   rax,rax
    0x2393bc9: jne    2393bdc
    0x2393bcb: mov    rdi,QWORD PTR [rbx]
    0x2393bce: call   1eeba10 <GameEffects::ITeamInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::ITeamInterface>()@plt>
    0x2393bd3: test   rax,rax
    0x2393bd6: je     2393d1c
    0x2393bdc: mov    rax,QWORD PTR [r14]
    0x2393bdf: mov    rdi,r14
    0x2393be2: call   QWORD PTR [rax+0x8]
    0x2393be5: mov    r14,rax
    0x2393be8: test   r14,r14
    0x2393beb: je     2393d1c
    0x2393bf1: lea    rbx,[rsp+0x10]
    0x2393bf6: mov    rdi,rbx
    0x2393bf9: call   1e1f2c0 <eastl::vector<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, eastl::allocator>::vector()@plt>
    0x2393bfe: lea    rsi,[rsp+0xc]
    0x2393c03: mov    rdi,r12
    0x2393c06: mov    rdx,rbx
    0x2393c09: call   1f25100 <GameEffects::Requirements::TeamHasMostPromotionClass::CheckUnitCount(int&, eastl::vector<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, eastl::allocator>&) const@plt>
    0x2393c0e: xor    edi,edi
    0x2393c10: test   al,al
    0x2393c12: je     2393c29
    0x2393c14: lea    rdi,[rsp+0x10]
    0x2393c19: call   1f6e390 <eastl::vector<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, eastl::allocator>::size() const@plt>
    0x2393c1e: cmp    eax,0x1
    0x2393c21: mov    edi,0x1
    0x2393c26: adc    edi,0x0
    0x2393c29: call   1f95c20 <GameEffects::SubRequirementStateIcon(GameEffects::SubRequirementState)@plt>
    0x2393c2e: mov    rdi,r15
    0x2393c31: mov    rsi,rax
    0x2393c34: call   1f91940 <Localization::String::PushArgument(char const*)@plt>
    0x2393c39: mov    rdi,r15
    0x2393c3c: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x2393c41: lea    rdx,[rip+0xb08c04]        # 2e9c84c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x711c>
    0x2393c48: mov    rdi,r15
    0x2393c4b: mov    esi,eax
    0x2393c4d: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x2393c52: mov    esi,DWORD PTR [rsp+0xc]
    0x2393c56: mov    rdi,r15
    0x2393c59: call   1f7d3d0 <Localization::String::PushArgument(int)@plt>
    0x2393c5e: mov    rdi,r15
    0x2393c61: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x2393c66: lea    rdx,[rip+0xb08bf3]        # 2e9c860 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x7130>
    0x2393c6d: mov    rdi,r15
    0x2393c70: mov    esi,eax
    0x2393c72: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x2393c77: mov    rdi,r14
    0x2393c7a: call   1e18990 <GameCore::Game::Instance::GetPlayerManager() const@plt>
    0x2393c7f: mov    rdi,rax
    0x2393c82: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x2393c87: mov    r14,rax
    0x2393c8a: mov    rdi,r14
    0x2393c8d: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x2393c92: mov    rbx,rax
    0x2393c95: mov    rdi,r14
    0x2393c98: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x2393c9d: mov    r14,rax
    0x2393ca0: cmp    rbx,r14
    0x2393ca3: je     2393ce4
    0x2393ca5: add    rbx,0x8
    0x2393ca9: xor    ebp,ebp
    0x2393cab: nop    DWORD PTR [rax+rax*1+0x0]
    0x2393cb0: mov    rdi,QWORD PTR [rbx-0x8]
    0x2393cb4: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x2393cb9: mov    rdi,rax
    0x2393cbc: call   1efea20 <GameCore::Player::Stats::GetWMDCityHits() const@plt>
    0x2393cc1: lea    rdx,[rbx+0x8]
    0x2393cc5: mov    cl,0x1
    0x2393cc7: test   eax,eax
    0x2393cc9: jg     2393ccd
    0x2393ccb: mov    ecx,ebp
    0x2393ccd: jg     2393cd9
    0x2393ccf: cmp    r14,rbx
    0x2393cd2: mov    rbx,rdx
    0x2393cd5: mov    ebp,ecx
    0x2393cd7: jne    2393cb0
    0x2393cd9: and    cl,0x1
    0x2393cdc: or     cl,0x2
    0x2393cdf: movzx  edi,cl
    0x2393ce2: jmp    2393ce9
    0x2393ce4: mov    edi,0x2
    0x2393ce9: call   1f95c20 <GameEffects::SubRequirementStateIcon(GameEffects::SubRequirementState)@plt>
    0x2393cee: mov    rdi,r15
    0x2393cf1: mov    rsi,rax
    0x2393cf4: call   1f91940 <Localization::String::PushArgument(char const*)@plt>
    0x2393cf9: mov    rdi,r15
    0x2393cfc: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x2393d01: lea    rdx,[rip+0xb08b6a]        # 2e9c872 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x7142>
    0x2393d08: mov    rdi,r15
    0x2393d0b: mov    esi,eax
    0x2393d0d: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x2393d12: lea    rdi,[rsp+0x10]
    0x2393d17: call   1f33600 <eastl::vector<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, eastl::allocator>::~vector()@plt>
    0x2393d1c: add    rsp,0x30
    0x2393d20: pop    rbx
    0x2393d21: pop    r12
    0x2393d23: pop    r14
    0x2393d25: pop    r15
    0x2393d27: pop    rbp
    0x2393d28: ret
    0x2393d29: jmp    2393d2d
    0x2393d2b: jmp    2393d2d
    0x2393d2d: mov    rbx,rax
    0x2393d30: lea    rdi,[rsp+0x10]
    0x2393d35: call   1f33600 <eastl::vector<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, eastl::allocator>::~vector()@plt>
    0x2393d3a: mov    rdi,rbx
    0x2393d3d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2393b90";
}
// XP2 pending 0x2393ec0
bool GameEffects::Requirements::TeamHasMostPromotionClass::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    /* XP2 assembly
    0x2393ec0: push   r15
    0x2393ec2: push   r14
    0x2393ec4: push   rbx
    0x2393ec5: sub    rsp,0xf0
    0x2393ecc: mov    r14,rdi
    0x2393ecf: lea    rdi,[rsp+0x40]
    0x2393ed4: call   1e2fde0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::RequirementParameters const&)@plt>
    0x2393ed9: mov    DWORD PTR [r14+0xd0],0xffffffff
    0x2393ee4: lea    rsi,[rip+0xb100de]        # 2ea3fc9 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe899>
    0x2393eeb: lea    rdi,[rsp+0x30]
    0x2393ef0: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x2393ef5: mov    rdx,QWORD PTR [rsp+0x30]
    0x2393efa: mov    rcx,QWORD PTR [rsp+0x38]
    0x2393eff: lea    r8,[rip+0xa68e4c]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2393f06: lea    rdi,[rsp+0x10]
    0x2393f0b: lea    rsi,[rsp+0x40]
    0x2393f10: call   1e1f8d0 <GameEffects::ArgumentProcessor::GetStringValue(eastl::basic_string_view<char>, char const*) const@plt>
    0x2393f15: lea    rbx,[r14+0x88]
    0x2393f1c: test   BYTE PTR [r14+0x88],0x1
    0x2393f24: jne    2393f3e
    0x2393f26: lea    rdi,[rbx+0x1]
    0x2393f2a: mov    BYTE PTR [rsp+0xf],0x0
    0x2393f2f: lea    rsi,[rsp+0xf]
    0x2393f34: call   1ea91c0 <std::__1::char_traits<char>::assign(char&, char const&)@plt>
    0x2393f39: mov    BYTE PTR [rbx],0x0
    0x2393f3c: jmp    2393f5f
    0x2393f3e: mov    rdi,QWORD PTR [r14+0x98]
    0x2393f45: mov    BYTE PTR [rsp+0xf],0x0
    0x2393f4a: lea    rsi,[rsp+0xf]
    0x2393f4f: call   1ea91c0 <std::__1::char_traits<char>::assign(char&, char const&)@plt>
    0x2393f54: mov    QWORD PTR [r14+0x90],0x0
    0x2393f5f: xor    esi,esi
    0x2393f61: mov    rdi,rbx
    0x2393f64: call   1f8f050 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::reserve(unsigned long)@plt>
    0x2393f69: mov    rax,QWORD PTR [rsp+0x20]
    0x2393f6e: mov    QWORD PTR [rbx+0x10],rax
    0x2393f72: movaps xmm0,XMMWORD PTR [rsp+0x10]
    0x2393f77: movups XMMWORD PTR [rbx],xmm0
    0x2393f7a: xorps  xmm0,xmm0
    0x2393f7d: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2393f82: mov    QWORD PTR [rsp+0x20],0x0
    0x2393f8b: lea    rdi,[rsp+0x10]
    0x2393f90: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2393f95: mov    rdi,r14
    0x2393f98: call   1f74420 <GameEffects::Requirements::SimpleRequirement::GetSubject() const@plt>
    0x2393f9d: mov    rdi,QWORD PTR [rax]
    0x2393fa0: test   rdi,rdi
    0x2393fa3: je     2393fbe
    0x2393fa5: call   1eeba10 <GameEffects::ITeamInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::ITeamInterface>()@plt>
    0x2393faa: test   rax,rax
    0x2393fad: je     2393fbe
    0x2393faf: mov    rcx,QWORD PTR [rax]
    0x2393fb2: mov    rdi,rax
    0x2393fb5: call   QWORD PTR [rcx]
    0x2393fb7: mov    DWORD PTR [r14+0xd0],eax
    0x2393fbe: call   1e3b090 <GameEffects::Instance::GetSignals()@plt>
    0x2393fc3: mov    rbx,rax
    0x2393fc6: lea    r15,[rsp+0xc0]
    0x2393fce: mov    rdi,r15
    0x2393fd1: mov    rsi,r14
    0x2393fd4: call   2394160 <std::__1::function<void (unsigned int)>::function<GameEffects::Requirements::TeamHasMostPromotionClass::OnInitialize(GameEffects::RequirementParameters const&)::$_292, void>(GameEffects::Requirements::TeamHasMostPromotionClass::OnInitialize(GameEffects::RequirementParameters const&)::$_292)>
    0x2393fd9: lea    rsi,[rbx+0x708]
    0x2393fe0: lea    rdi,[rsp+0x10]
    0x2393fe5: mov    rdx,r15
    0x2393fe8: call   1f23f40 <GameCore::Message::SignalBase::ProtoSignal<void (unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (unsigned int)>)@plt>
    0x2393fed: lea    rdi,[r14+0xa0]
    0x2393ff4: lea    rsi,[rsp+0x10]
    0x2393ff9: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2393ffe: lea    rdi,[rsp+0x10]
    0x2394003: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2394008: lea    rdi,[rsp+0xc0]
    0x2394010: call   1e8c9a0 <std::__1::function<void (unsigned int)>::~function()@plt>
    0x2394015: call   1e3b090 <GameEffects::Instance::GetSignals()@plt>
    0x239401a: mov    rbx,rax
    0x239401d: lea    r15,[rsp+0x90]
    0x2394025: mov    rdi,r15
    0x2394028: mov    rsi,r14
    0x239402b: call   2394180 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::City::Instance const*)>::function<GameEffects::Requirements::TeamHasMostPromotionClass::OnInitialize(GameEffects::RequirementParameters const&)::$_293, void>(GameEffects::Requirements::TeamHasMostPromotionClass::OnInitialize(GameEffects::RequirementParameters const&)::$_293)>
    0x2394030: lea    rsi,[rbx+0x1428]
    0x2394037: lea    rdi,[rsp+0x10]
    0x239403c: mov    rdx,r15
    0x239403f: call   1f05340 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::City::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Unit::Instance*, GameCore::City::Instance const*)>)@plt>
    0x2394044: lea    rdi,[r14+0xb0]
    0x239404b: lea    rsi,[rsp+0x10]
    0x2394050: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2394055: lea    rdi,[rsp+0x10]
    0x239405a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239405f: lea    rdi,[rsp+0x90]
    0x2394067: call   1f96ee0 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::City::Instance const*)>::~function()@plt>
    0x239406c: call   1e3b090 <GameEffects::Instance::GetSignals()@plt>
    0x2394071: mov    rbx,rax
    0x2394074: lea    r15,[rsp+0x60]
    0x2394079: mov    rdi,r15
    0x239407c: mov    rsi,r14
    0x239407f: call   23941a0 <std::__1::function<void (GameCore::Unit::Instance*)>::function<GameEffects::Requirements::TeamHasMostPromotionClass::OnInitialize(GameEffects::RequirementParameters const&)::$_294, void>(GameEffects::Requirements::TeamHasMostPromotionClass::OnInitialize(GameEffects::RequirementParameters const&)::$_294)>
    0x2394084: lea    rsi,[rbx+0x1470]
    0x239408b: lea    rdi,[rsp+0x10]
    0x2394090: mov    rdx,r15
    0x2394093: call   1ea2e20 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Unit::Instance*)>)@plt>
    0x2394098: add    r14,0xc0
    0x239409f: lea    rsi,[rsp+0x10]
    0x23940a4: mov    rdi,r14
    0x23940a7: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x23940ac: lea    rdi,[rsp+0x10]
    0x23940b1: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23940b6: lea    rdi,[rsp+0x60]
    0x23940bb: call   1f2de20 <std::__1::function<void (GameCore::Unit::Instance*)>::~function()@plt>
    0x23940c0: lea    rdi,[rsp+0x40]
    0x23940c5: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x23940ca: mov    al,0x1
    0x23940cc: add    rsp,0xf0
    0x23940d3: pop    rbx
    0x23940d4: pop    r14
    0x23940d6: pop    r15
    0x23940d8: ret
    0x23940d9: mov    rbx,rax
    0x23940dc: lea    rdi,[rsp+0x10]
    0x23940e1: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23940e6: jmp    23940eb
    0x23940e8: mov    rbx,rax
    0x23940eb: lea    rdi,[rsp+0x60]
    0x23940f0: call   1f2de20 <std::__1::function<void (GameCore::Unit::Instance*)>::~function()@plt>
    0x23940f5: jmp    2394146
    0x23940f7: mov    rbx,rax
    0x23940fa: lea    rdi,[rsp+0x10]
    0x23940ff: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2394104: jmp    2394109
    0x2394106: mov    rbx,rax
    0x2394109: lea    rdi,[rsp+0x90]
    0x2394111: call   1f96ee0 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::City::Instance const*)>::~function()@plt>
    0x2394116: jmp    2394146
    0x2394118: mov    rbx,rax
    0x239411b: lea    rdi,[rsp+0x10]
    0x2394120: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2394125: jmp    239412a
    0x2394127: mov    rbx,rax
    0x239412a: lea    rdi,[rsp+0xc0]
    0x2394132: call   1e8c9a0 <std::__1::function<void (unsigned int)>::~function()@plt>
    0x2394137: jmp    2394146
    0x2394139: jmp    2394143
    0x239413b: mov    rdi,rax
    0x239413e: call   1fcd1f0 <__clang_call_terminate>
    0x2394143: mov    rbx,rax
    0x2394146: lea    rdi,[rsp+0x40]
    0x239414b: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x2394150: mov    rdi,rbx
    0x2394153: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2393ec0";
}
// XP2 pending 0x23942b0
GameEffects::RequirementState GameEffects::Requirements::TeamHasMostPromotionClass::Test() {
    /* XP2 assembly
    0x23942b0: push   rbp
    0x23942b1: push   r15
    0x23942b3: push   r14
    0x23942b5: push   r12
    0x23942b7: push   rbx
    0x23942b8: sub    rsp,0x30
    0x23942bc: mov    r12,rdi
    0x23942bf: call   1e0c690 <GameEffects::Requirements::SimpleRequirement::GetContext() const@plt>
    0x23942c4: mov    rdi,QWORD PTR [rax]
    0x23942c7: call   1f51c80 <GameEffects::IGameInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IGameInterface>()@plt>
    0x23942cc: mov    rbx,rax
    0x23942cf: mov    r15d,0x1
    0x23942d5: test   rbx,rbx
    0x23942d8: je     239444b
    0x23942de: mov    rdi,r12
    0x23942e1: call   1f74420 <GameEffects::Requirements::SimpleRequirement::GetSubject() const@plt>
    0x23942e6: mov    rbp,rax
    0x23942e9: mov    rdi,QWORD PTR [rbp+0x0]
    0x23942ed: call   1eeba10 <GameEffects::ITeamInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::ITeamInterface>()@plt>
    0x23942f2: mov    r14,rax
    0x23942f5: test   r14,r14
    0x23942f8: jne    239430f
    0x23942fa: mov    rdi,QWORD PTR [rbp+0x0]
    0x23942fe: call   1eeba10 <GameEffects::ITeamInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::ITeamInterface>()@plt>
    0x2394303: mov    r14,rax
    0x2394306: test   r14,r14
    0x2394309: je     239444b
    0x239430f: mov    rax,QWORD PTR [rbx]
    0x2394312: mov    rdi,rbx
    0x2394315: call   QWORD PTR [rax+0x8]
    0x2394318: test   rax,rax
    0x239431b: je     239444b
    0x2394321: lea    rbx,[rsp+0x8]
    0x2394326: mov    rdi,rbx
    0x2394329: call   1e1f2c0 <eastl::vector<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, eastl::allocator>::vector()@plt>
    0x239432e: lea    rsi,[rsp+0x2c]
    0x2394333: mov    rdi,r12
    0x2394336: mov    rdx,rbx
    0x2394339: call   1f25100 <GameEffects::Requirements::TeamHasMostPromotionClass::CheckUnitCount(int&, eastl::vector<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, eastl::allocator>&) const@plt>
    0x239433e: mov    r15d,0x1
    0x2394344: test   al,al
    0x2394346: je     2394441
    0x239434c: lea    rdi,[rsp+0x8]
    0x2394351: call   1f6e390 <eastl::vector<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, eastl::allocator>::size() const@plt>
    0x2394356: test   eax,eax
    0x2394358: je     239443e
    0x239435e: mov    rax,QWORD PTR [r14]
    0x2394361: mov    rdi,r14
    0x2394364: call   QWORD PTR [rax+0x8]
    0x2394367: mov    r14,rax
    0x239436a: mov    rsi,r14
    0x239436d: call   1e87da0 <GameEffects::Requirements::TeamHasMostPromotionClass::CountTeamScore(eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*) const@plt>
    0x2394372: mov    ebp,eax
    0x2394374: lea    r12,[rsp+0x8]
    0x2394379: mov    rdi,r12
    0x239437c: call   1fae2b0 <eastl::vector<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, eastl::allocator>::begin()@plt>
    0x2394381: mov    rbx,rax
    0x2394384: mov    rdi,r12
    0x2394387: call   1f632f0 <eastl::vector<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, eastl::allocator>::end()@plt>
    0x239438c: cmp    rbx,rax
    0x239438f: je     23943e1
    0x2394391: lea    r12,[rsp+0x8]
    0x2394396: cs nop WORD PTR [rax+rax*1+0x0]
    0x23943a0: mov    rsi,QWORD PTR [rbx]
    0x23943a3: call   1e87da0 <GameEffects::Requirements::TeamHasMostPromotionClass::CountTeamScore(eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*) const@plt>
    0x23943a8: cmp    eax,ebp
    0x23943aa: jg     2394441
    0x23943b0: jge    23943d0
    0x23943b2: mov    rdi,r12
    0x23943b5: mov    rsi,rbx
    0x23943b8: call   1f24c90 <eastl::vector<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, eastl::allocator>::erase(eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const**)@plt>
    0x23943bd: mov    rbx,rax
    0x23943c0: jmp    23943d4
    0x23943c2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x23943d0: add    rbx,0x8
    0x23943d4: mov    rdi,r12
    0x23943d7: call   1f632f0 <eastl::vector<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, eastl::allocator>::end()@plt>
    0x23943dc: cmp    rbx,rax
    0x23943df: jne    23943a0
    0x23943e1: lea    rdi,[rsp+0x8]
    0x23943e6: call   1f6e390 <eastl::vector<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, eastl::allocator>::size() const@plt>
    0x23943eb: test   eax,eax
    0x23943ed: je     239443e
    0x23943ef: mov    rsi,r14
    0x23943f2: call   1e8cfe0 <GameEffects::Requirements::TeamHasMostPromotionClass::FindLowestPlayerID(eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*) const@plt>
    0x23943f7: mov    ebx,eax
    0x23943f9: lea    r14,[rsp+0x8]
    0x23943fe: mov    rdi,r14
    0x2394401: call   1fae2b0 <eastl::vector<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, eastl::allocator>::begin()@plt>
    0x2394406: mov    rbp,rax
    0x2394409: mov    rdi,r14
    0x239440c: call   1f632f0 <eastl::vector<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, eastl::allocator>::end()@plt>
    0x2394411: cmp    rbp,rax
    0x2394414: je     239443e
    0x2394416: lea    r14,[rsp+0x8]
    0x239441b: nop    DWORD PTR [rax+rax*1+0x0]
    0x2394420: mov    rsi,QWORD PTR [rbp+0x0]
    0x2394424: call   1e8cfe0 <GameEffects::Requirements::TeamHasMostPromotionClass::FindLowestPlayerID(eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*) const@plt>
    0x2394429: cmp    eax,ebx
    0x239442b: jl     2394441
    0x239442d: add    rbp,0x8
    0x2394431: mov    rdi,r14
    0x2394434: call   1f632f0 <eastl::vector<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, eastl::allocator>::end()@plt>
    0x2394439: cmp    rbp,rax
    0x239443c: jne    2394420
    0x239443e: xor    r15d,r15d
    0x2394441: lea    rdi,[rsp+0x8]
    0x2394446: call   1f33600 <eastl::vector<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, eastl::allocator>::~vector()@plt>
    0x239444b: mov    eax,r15d
    0x239444e: add    rsp,0x30
    0x2394452: pop    rbx
    0x2394453: pop    r12
    0x2394455: pop    r14
    0x2394457: pop    r15
    0x2394459: pop    rbp
    0x239445a: ret
    0x239445b: jmp    2394465
    0x239445d: jmp    2394465
    0x239445f: jmp    2394465
    0x2394461: jmp    2394465
    0x2394463: jmp    2394465
    0x2394465: mov    rbx,rax
    0x2394468: lea    rdi,[rsp+0x8]
    0x239446d: call   1f33600 <eastl::vector<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, eastl::allocator>::~vector()@plt>
    0x2394472: mov    rdi,rbx
    0x2394475: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x23942b0";
}
// XP2 pending 0x2394600
void GameEffects::Requirements::TeamHasMostPromotionClass::OnGameTurnStarted() {
    /* XP2 assembly
    0x2394600: jmp    1e7f7a0 <GameEffects::Requirements::SimpleRequirement::Invalidate()@plt>
    */
    throw "TODO: reconstruct 0x2394600";
}
// XP2 pending 0x2394610
void GameEffects::Requirements::TeamHasMostPromotionClass::OnUnitCreatedOrDestroyed(GameCore::Unit::Instance * unit) {
    /* XP2 assembly
    0x2394610: push   rbx
    0x2394611: mov    rbx,rdi
    0x2394614: mov    rdi,rsi
    0x2394617: call   1f29750 <GameCore::Unit::IInstance::GetDefinition() const@plt>
    0x239461c: mov    rdi,rax
    0x239461f: call   1f61e90 <GameCore::Definition::Unit::GetPromotionClass() const@plt>
    0x2394624: test   rax,rax
    0x2394627: je     2394652
    0x2394629: test   BYTE PTR [rbx+0x88],0x1
    0x2394630: jne    239463f
    0x2394632: lea    rsi,[rbx+0x88]
    0x2394639: add    rsi,0x1
    0x239463d: jmp    2394646
    0x239463f: mov    rsi,QWORD PTR [rbx+0x98]
    0x2394646: mov    rdi,rax
    0x2394649: call   1e838c0 <Platform::strcmp(char const*, char const*)@plt>
    0x239464e: test   eax,eax
    0x2394650: je     2394654
    0x2394652: pop    rbx
    0x2394653: ret
    0x2394654: mov    rdi,rbx
    0x2394657: pop    rbx
    0x2394658: jmp    1e7f7a0 <GameEffects::Requirements::SimpleRequirement::Invalidate()@plt>
    */
    throw "TODO: reconstruct 0x2394610";
}
// XP2 pending 0x2393d50
bool GameEffects::Requirements::TeamHasMostPromotionClass::CheckUnitCount(int & subjectCount, GameEffects::Requirements::Victory::TeamListPtrVec & tiedTeams) const {
    /* XP2 assembly
    0x2393d50: push   rbp
    0x2393d51: push   r15
    0x2393d53: push   r14
    0x2393d55: push   r13
    0x2393d57: push   r12
    0x2393d59: push   rbx
    0x2393d5a: sub    rsp,0x28
    0x2393d5e: mov    r14,rdx
    0x2393d61: mov    r15,rsi
    0x2393d64: mov    r13,rdi
    0x2393d67: call   1e0c690 <GameEffects::Requirements::SimpleRequirement::GetContext() const@plt>
    0x2393d6c: mov    rdi,QWORD PTR [rax]
    0x2393d6f: call   1f51c80 <GameEffects::IGameInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IGameInterface>()@plt>
    0x2393d74: mov    rbx,rax
    0x2393d77: test   rbx,rbx
    0x2393d7a: je     2393ea4
    0x2393d80: mov    rdi,r13
    0x2393d83: call   1f74420 <GameEffects::Requirements::SimpleRequirement::GetSubject() const@plt>
    0x2393d88: mov    r12,rax
    0x2393d8b: mov    rdi,QWORD PTR [r12]
    0x2393d8f: call   1eeba10 <GameEffects::ITeamInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::ITeamInterface>()@plt>
    0x2393d94: mov    rbp,rax
    0x2393d97: test   rbp,rbp
    0x2393d9a: jne    2393db1
    0x2393d9c: mov    rdi,QWORD PTR [r12]
    0x2393da0: call   1eeba10 <GameEffects::ITeamInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::ITeamInterface>()@plt>
    0x2393da5: mov    rbp,rax
    0x2393da8: test   rbp,rbp
    0x2393dab: je     2393ea4
    0x2393db1: mov    rax,QWORD PTR [rbx]
    0x2393db4: mov    rdi,rbx
    0x2393db7: call   QWORD PTR [rax+0x8]
    0x2393dba: mov    rbx,rax
    0x2393dbd: test   rbx,rbx
    0x2393dc0: je     2393ea4
    0x2393dc6: mov    rax,QWORD PTR [rbp+0x0]
    0x2393dca: mov    rdi,rbp
    0x2393dcd: call   QWORD PTR [rax+0x8]
    0x2393dd0: test   rax,rax
    0x2393dd3: je     2393ea4
    0x2393dd9: mov    rdi,r13
    0x2393ddc: mov    rsi,rax
    0x2393ddf: call   1f96d60 <GameEffects::Requirements::TeamHasMostPromotionClass::CountPromotionClass(eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*) const@plt>
    0x2393de4: mov    DWORD PTR [r15],eax
    0x2393de7: mov    rdi,rbx
    0x2393dea: call   1e18990 <GameCore::Game::Instance::GetPlayerManager() const@plt>
    0x2393def: mov    rdi,rax
    0x2393df2: call   1ea7980 <GameCore::Player::Manager::GetTeamPlayersMap() const@plt>
    0x2393df7: mov    r12,rax
    0x2393dfa: mov    rdi,r12
    0x2393dfd: call   1eeead0 <eastl::hashtable<GameCore::TeamTypes, eastl::pair<GameCore::TeamTypes const, eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> >, eastl::allocator, eastl::use_first<eastl::pair<GameCore::TeamTypes const, eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> > >, eastl::equal_to<GameCore::TeamTypes>, eastl::hash<GameCore::TeamTypes>, eastl::mod_range_hashing, eastl::default_ranged_hash, eastl::prime_rehash_policy, false, true, true>::begin() const@plt>
    0x2393e02: mov    QWORD PTR [rsp+0x18],rax
    0x2393e07: mov    QWORD PTR [rsp+0x20],rdx
    0x2393e0c: mov    rdi,r12
    0x2393e0f: call   1f0acb0 <eastl::hashtable<GameCore::TeamTypes, eastl::pair<GameCore::TeamTypes const, eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> >, eastl::allocator, eastl::use_first<eastl::pair<GameCore::TeamTypes const, eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> > >, eastl::equal_to<GameCore::TeamTypes>, eastl::hash<GameCore::TeamTypes>, eastl::mod_range_hashing, eastl::default_ranged_hash, eastl::prime_rehash_policy, false, true, true>::end() const@plt>
    0x2393e14: mov    QWORD PTR [rsp+0x8],rax
    0x2393e19: mov    QWORD PTR [rsp+0x10],rdx
    0x2393e1e: lea    rdi,[rsp+0x18]
    0x2393e23: lea    rsi,[rsp+0x8]
    0x2393e28: call   1e936b0 <bool eastl::operator!=<eastl::pair<GameCore::TeamTypes const, eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> >, false>(eastl::hashtable_iterator_base<eastl::pair<GameCore::TeamTypes const, eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> >, false> const&, eastl::hashtable_iterator_base<eastl::pair<GameCore::TeamTypes const, eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> >, false> const&)@plt>
    0x2393e2d: test   al,al
    0x2393e2f: je     2393ea0
    0x2393e31: lea    rbx,[rsp+0x18]
    0x2393e36: lea    rbp,[rsp+0x8]
    0x2393e3b: nop    DWORD PTR [rax+rax*1+0x0]
    0x2393e40: mov    rdi,rbx
    0x2393e43: call   1e44370 <eastl::hashtable_iterator<eastl::pair<GameCore::TeamTypes const, eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> >, true, false>::operator->() const@plt>
    0x2393e48: lea    rsi,[rax+0x8]
    0x2393e4c: mov    rdi,r13
    0x2393e4f: call   1f96d60 <GameEffects::Requirements::TeamHasMostPromotionClass::CountPromotionClass(eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*) const@plt>
    0x2393e54: cmp    eax,DWORD PTR [r15]
    0x2393e57: jg     2393ea4
    0x2393e59: jne    2393e77
    0x2393e5b: mov    rdi,rbx
    0x2393e5e: call   1e44370 <eastl::hashtable_iterator<eastl::pair<GameCore::TeamTypes const, eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> >, true, false>::operator->() const@plt>
    0x2393e63: add    rax,0x8
    0x2393e67: mov    QWORD PTR [rsp+0x8],rax
    0x2393e6c: mov    rdi,r14
    0x2393e6f: mov    rsi,rbp
    0x2393e72: call   1f0bcd0 <eastl::vector<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, eastl::allocator>::push_back(eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*&&)@plt>
    0x2393e77: mov    rdi,rbx
    0x2393e7a: call   1e33a10 <eastl::hashtable_iterator<eastl::pair<GameCore::TeamTypes const, eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> >, true, false>::operator++()@plt>
    0x2393e7f: mov    rdi,r12
    0x2393e82: call   1f0acb0 <eastl::hashtable<GameCore::TeamTypes, eastl::pair<GameCore::TeamTypes const, eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> >, eastl::allocator, eastl::use_first<eastl::pair<GameCore::TeamTypes const, eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> > >, eastl::equal_to<GameCore::TeamTypes>, eastl::hash<GameCore::TeamTypes>, eastl::mod_range_hashing, eastl::default_ranged_hash, eastl::prime_rehash_policy, false, true, true>::end() const@plt>
    0x2393e87: mov    QWORD PTR [rsp+0x8],rax
    0x2393e8c: mov    QWORD PTR [rsp+0x10],rdx
    0x2393e91: mov    rdi,rbx
    0x2393e94: mov    rsi,rbp
    0x2393e97: call   1e936b0 <bool eastl::operator!=<eastl::pair<GameCore::TeamTypes const, eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> >, false>(eastl::hashtable_iterator_base<eastl::pair<GameCore::TeamTypes const, eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> >, false> const&, eastl::hashtable_iterator_base<eastl::pair<GameCore::TeamTypes const, eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> >, false> const&)@plt>
    0x2393e9c: test   al,al
    0x2393e9e: jne    2393e40
    0x2393ea0: mov    al,0x1
    0x2393ea2: jmp    2393ea6
    0x2393ea4: xor    eax,eax
    0x2393ea6: add    rsp,0x28
    0x2393eaa: pop    rbx
    0x2393eab: pop    r12
    0x2393ead: pop    r13
    0x2393eaf: pop    r14
    0x2393eb1: pop    r15
    0x2393eb3: pop    rbp
    0x2393eb4: ret
    */
    throw "TODO: reconstruct 0x2393d50";
}
// XP2 pending 0x2394580
uint GameEffects::Requirements::TeamHasMostPromotionClass::CountPromotionClass(const GameCore::Player::List * teamMembers) const {
    /* XP2 assembly
    0x2394580: push   r15
    0x2394582: push   r14
    0x2394584: push   rbx
    0x2394585: sub    rsp,0x20
    0x2394589: mov    r14,rsi
    0x239458c: mov    r15,rdi
    0x239458f: mov    DWORD PTR [rsp+0xc],0x0
    0x2394597: test   r14,r14
    0x239459a: je     23945e4
    0x239459c: mov    rdi,r14
    0x239459f: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x23945a4: mov    rbx,rax
    0x23945a7: mov    rdi,r14
    0x23945aa: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x23945af: lea    rcx,[rsp+0xc]
    0x23945b4: mov    QWORD PTR [rsp+0x10],rcx
    0x23945b9: mov    r14,rax
    0x23945bc: mov    QWORD PTR [rsp+0x18],r15
    0x23945c1: cmp    rbx,r14
    0x23945c4: je     23945e4
    0x23945c6: lea    r15,[rsp+0x10]
    0x23945cb: nop    DWORD PTR [rax+rax*1+0x0]
    0x23945d0: mov    rsi,QWORD PTR [rbx]
    0x23945d3: mov    rdi,r15
    0x23945d6: call   2409020 <GameEffects::Requirements::TeamHasMostPromotionClass::CountPromotionClass(eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*) const::$_295::operator()(GameCore::Player::Instance const*) const>
    0x23945db: add    rbx,0x8
    0x23945df: cmp    r14,rbx
    0x23945e2: jne    23945d0
    0x23945e4: mov    eax,DWORD PTR [rsp+0xc]
    0x23945e8: add    rsp,0x20
    0x23945ec: pop    rbx
    0x23945ed: pop    r14
    0x23945ef: pop    r15
    0x23945f1: ret
    */
    throw "TODO: reconstruct 0x2394580";
}
// XP2 pending 0x2394480
uint GameEffects::Requirements::TeamHasMostPromotionClass::CountTeamScore(const GameCore::Player::List * teamMembers) const {
    /* XP2 assembly
    0x2394480: push   r15
    0x2394482: push   r14
    0x2394484: push   rbx
    0x2394485: sub    rsp,0x10
    0x2394489: mov    r14,rsi
    0x239448c: mov    DWORD PTR [rsp+0x4],0x0
    0x2394494: test   r14,r14
    0x2394497: je     23944e4
    0x2394499: mov    rdi,r14
    0x239449c: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x23944a1: mov    rbx,rax
    0x23944a4: mov    rdi,r14
    0x23944a7: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x23944ac: mov    r14,rax
    0x23944af: lea    rax,[rsp+0x4]
    0x23944b4: mov    QWORD PTR [rsp+0x8],rax
    0x23944b9: cmp    rbx,r14
    0x23944bc: je     23944e4
    0x23944be: lea    r15,[rsp+0x8]
    0x23944c3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x23944d0: mov    rsi,QWORD PTR [rbx]
    0x23944d3: mov    rdi,r15
    0x23944d6: call   2409070 <GameEffects::Requirements::TeamHasMostPromotionClass::CountTeamScore(eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*) const::$_296::operator()(GameCore::Player::Instance const*) const>
    0x23944db: add    rbx,0x8
    0x23944df: cmp    r14,rbx
    0x23944e2: jne    23944d0
    0x23944e4: mov    eax,DWORD PTR [rsp+0x4]
    0x23944e8: add    rsp,0x10
    0x23944ec: pop    rbx
    0x23944ed: pop    r14
    0x23944ef: pop    r15
    0x23944f1: ret
    */
    throw "TODO: reconstruct 0x2394480";
}
// XP2 pending 0x2394500
GameCore::PlayerTypes GameEffects::Requirements::TeamHasMostPromotionClass::FindLowestPlayerID(const GameCore::Player::List * teamMembers) const {
    /* XP2 assembly
    0x2394500: push   r15
    0x2394502: push   r14
    0x2394504: push   rbx
    0x2394505: sub    rsp,0x10
    0x2394509: mov    r14,rsi
    0x239450c: mov    DWORD PTR [rsp+0x4],0xffffffff
    0x2394514: test   r14,r14
    0x2394517: je     2394564
    0x2394519: mov    rdi,r14
    0x239451c: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x2394521: mov    rbx,rax
    0x2394524: mov    rdi,r14
    0x2394527: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x239452c: mov    r14,rax
    0x239452f: lea    rax,[rsp+0x4]
    0x2394534: mov    QWORD PTR [rsp+0x8],rax
    0x2394539: cmp    rbx,r14
    0x239453c: je     2394564
    0x239453e: lea    r15,[rsp+0x8]
    0x2394543: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2394550: mov    rsi,QWORD PTR [rbx]
    0x2394553: mov    rdi,r15
    0x2394556: call   2409090 <GameEffects::Requirements::TeamHasMostPromotionClass::FindLowestPlayerID(eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*) const::$_297::operator()(GameCore::Player::Instance const*) const>
    0x239455b: add    rbx,0x8
    0x239455f: cmp    r14,rbx
    0x2394562: jne    2394550
    0x2394564: mov    eax,DWORD PTR [rsp+0x4]
    0x2394568: add    rsp,0x10
    0x239456c: pop    rbx
    0x239456d: pop    r14
    0x239456f: pop    r15
    0x2394571: ret
    */
    throw "TODO: reconstruct 0x2394500";
}
#endif // XP2 scaffold
