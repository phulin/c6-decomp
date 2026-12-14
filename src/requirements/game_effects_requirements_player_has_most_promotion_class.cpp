
#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerHasMostPromotionClass
// XP2 pending 0x2383df0
GameEffects::Requirements::PlayerHasMostPromotionClass::~PlayerHasMostPromotionClass() {
    /* XP2 assembly
    0x2383df0: push   r15
    0x2383df2: push   r14
    0x2383df4: push   r12
    0x2383df6: push   rbx
    0x2383df7: push   rax
    0x2383df8: mov    r12,rdi
    0x2383dfb: mov    rax,QWORD PTR [rip+0x179c07e]        # 3b1fe80 <vtable for GameEffects::Requirements::PlayerHasMostPromotionClass+0xf3190>
    0x2383e02: add    rax,0x10
    0x2383e06: mov    QWORD PTR [r12],rax
    0x2383e0a: lea    r14,[r12+0xa0]
    0x2383e12: mov    rdi,r14
    0x2383e15: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2383e1a: lea    r15,[r12+0xb0]
    0x2383e22: mov    rdi,r15
    0x2383e25: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2383e2a: lea    rbx,[r12+0xc0]
    0x2383e32: mov    rdi,rbx
    0x2383e35: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2383e3a: mov    rdi,rbx
    0x2383e3d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2383e42: mov    rdi,r15
    0x2383e45: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2383e4a: mov    rdi,r14
    0x2383e4d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2383e52: lea    rdi,[r12+0x88]
    0x2383e5a: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2383e5f: mov    rdi,r12
    0x2383e62: add    rsp,0x8
    0x2383e66: pop    rbx
    0x2383e67: pop    r12
    0x2383e69: pop    r14
    0x2383e6b: pop    r15
    0x2383e6d: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2383e72: mov    rbx,rax
    0x2383e75: lea    rdi,[r12+0xc0]
    0x2383e7d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2383e82: lea    rdi,[r12+0xb0]
    0x2383e8a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2383e8f: mov    rdi,r14
    0x2383e92: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2383e97: lea    rdi,[r12+0x88]
    0x2383e9f: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2383ea4: mov    rdi,r12
    0x2383ea7: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2383eac: mov    rdi,rbx
    0x2383eaf: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2383df0";
}
// XP2 pending 0x2383ec0
GameEffects::Requirements::PlayerHasMostPromotionClass::~PlayerHasMostPromotionClass() {
    /* XP2 assembly
    0x2383ec0: push   rbx
    0x2383ec1: mov    rbx,rdi
    0x2383ec4: call   1f02480 <GameEffects::Requirements::PlayerHasMostPromotionClass::~PlayerHasMostPromotionClass()@plt>
    0x2383ec9: mov    rdi,rbx
    0x2383ecc: pop    rbx
    0x2383ecd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2383ec0";
}
// XP2 pending 0x23837e0
void GameEffects::Requirements::PlayerHasMostPromotionClass::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23837e0: ret
    */
    throw "TODO: reconstruct 0x23837e0";
}
// XP2 pending 0x23837f0
void GameEffects::Requirements::PlayerHasMostPromotionClass::PushTextArguments(GameEffects::LocalizedString & str) const {
    /* XP2 assembly
    0x23837f0: push   rbp
    0x23837f1: push   r15
    0x23837f3: push   r14
    0x23837f5: push   r12
    0x23837f7: push   rbx
    0x23837f8: sub    rsp,0x30
    0x23837fc: mov    r15,rsi
    0x23837ff: mov    r12,rdi
    0x2383802: call   1f74420 <GameEffects::Requirements::SimpleRequirement::GetSubject() const@plt>
    0x2383807: mov    rbx,rax
    0x238380a: mov    rdi,QWORD PTR [rbx]
    0x238380d: call   1f51c80 <GameEffects::IGameInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IGameInterface>()@plt>
    0x2383812: mov    r14,rax
    0x2383815: test   r14,r14
    0x2383818: je     238397c
    0x238381e: mov    rdi,QWORD PTR [rbx]
    0x2383821: call   1eafba0 <GameEffects::IPlayerInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IPlayerInterface>()@plt>
    0x2383826: test   rax,rax
    0x2383829: jne    238383c
    0x238382b: mov    rdi,QWORD PTR [rbx]
    0x238382e: call   1eafba0 <GameEffects::IPlayerInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IPlayerInterface>()@plt>
    0x2383833: test   rax,rax
    0x2383836: je     238397c
    0x238383c: mov    rax,QWORD PTR [r14]
    0x238383f: mov    rdi,r14
    0x2383842: call   QWORD PTR [rax+0x8]
    0x2383845: mov    r14,rax
    0x2383848: test   r14,r14
    0x238384b: je     238397c
    0x2383851: lea    rbx,[rsp+0x10]
    0x2383856: mov    rdi,rbx
    0x2383859: call   1fa45d0 <eastl::vector<GameCore::Player::Instance const*, eastl::allocator>::vector()@plt>
    0x238385e: lea    rsi,[rsp+0xc]
    0x2383863: mov    rdi,r12
    0x2383866: mov    rdx,rbx
    0x2383869: call   1e6af30 <GameEffects::Requirements::PlayerHasMostPromotionClass::CheckUnitCount(int&, eastl::vector<GameCore::Player::Instance const*, eastl::allocator>&) const@plt>
    0x238386e: xor    edi,edi
    0x2383870: test   al,al
    0x2383872: je     2383889
    0x2383874: lea    rdi,[rsp+0x10]
    0x2383879: call   1f55e10 <eastl::vector<GameCore::Player::Instance const*, eastl::allocator>::size() const@plt>
    0x238387e: cmp    eax,0x1
    0x2383881: mov    edi,0x1
    0x2383886: adc    edi,0x0
    0x2383889: call   1f95c20 <GameEffects::SubRequirementStateIcon(GameEffects::SubRequirementState)@plt>
    0x238388e: mov    rdi,r15
    0x2383891: mov    rsi,rax
    0x2383894: call   1f91940 <Localization::String::PushArgument(char const*)@plt>
    0x2383899: mov    rdi,r15
    0x238389c: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x23838a1: lea    rdx,[rip+0xb18fa4]        # 2e9c84c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x711c>
    0x23838a8: mov    rdi,r15
    0x23838ab: mov    esi,eax
    0x23838ad: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x23838b2: mov    esi,DWORD PTR [rsp+0xc]
    0x23838b6: mov    rdi,r15
    0x23838b9: call   1f7d3d0 <Localization::String::PushArgument(int)@plt>
    0x23838be: mov    rdi,r15
    0x23838c1: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x23838c6: lea    rdx,[rip+0xb18f93]        # 2e9c860 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x7130>
    0x23838cd: mov    rdi,r15
    0x23838d0: mov    esi,eax
    0x23838d2: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x23838d7: mov    rdi,r14
    0x23838da: call   1e18990 <GameCore::Game::Instance::GetPlayerManager() const@plt>
    0x23838df: mov    rdi,rax
    0x23838e2: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x23838e7: mov    r14,rax
    0x23838ea: mov    rdi,r14
    0x23838ed: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x23838f2: mov    rbx,rax
    0x23838f5: mov    rdi,r14
    0x23838f8: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x23838fd: mov    r14,rax
    0x2383900: cmp    rbx,r14
    0x2383903: je     2383944
    0x2383905: add    rbx,0x8
    0x2383909: xor    ebp,ebp
    0x238390b: nop    DWORD PTR [rax+rax*1+0x0]
    0x2383910: mov    rdi,QWORD PTR [rbx-0x8]
    0x2383914: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x2383919: mov    rdi,rax
    0x238391c: call   1efea20 <GameCore::Player::Stats::GetWMDCityHits() const@plt>
    0x2383921: lea    rdx,[rbx+0x8]
    0x2383925: mov    cl,0x1
    0x2383927: test   eax,eax
    0x2383929: jg     238392d
    0x238392b: mov    ecx,ebp
    0x238392d: jg     2383939
    0x238392f: cmp    r14,rbx
    0x2383932: mov    rbx,rdx
    0x2383935: mov    ebp,ecx
    0x2383937: jne    2383910
    0x2383939: and    cl,0x1
    0x238393c: or     cl,0x2
    0x238393f: movzx  edi,cl
    0x2383942: jmp    2383949
    0x2383944: mov    edi,0x2
    0x2383949: call   1f95c20 <GameEffects::SubRequirementStateIcon(GameEffects::SubRequirementState)@plt>
    0x238394e: mov    rdi,r15
    0x2383951: mov    rsi,rax
    0x2383954: call   1f91940 <Localization::String::PushArgument(char const*)@plt>
    0x2383959: mov    rdi,r15
    0x238395c: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x2383961: lea    rdx,[rip+0xb18f0a]        # 2e9c872 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x7142>
    0x2383968: mov    rdi,r15
    0x238396b: mov    esi,eax
    0x238396d: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x2383972: lea    rdi,[rsp+0x10]
    0x2383977: call   1e79db0 <eastl::vector<GameCore::Player::Instance const*, eastl::allocator>::~vector()@plt>
    0x238397c: add    rsp,0x30
    0x2383980: pop    rbx
    0x2383981: pop    r12
    0x2383983: pop    r14
    0x2383985: pop    r15
    0x2383987: pop    rbp
    0x2383988: ret
    0x2383989: jmp    238398d
    0x238398b: jmp    238398d
    0x238398d: mov    rbx,rax
    0x2383990: lea    rdi,[rsp+0x10]
    0x2383995: call   1e79db0 <eastl::vector<GameCore::Player::Instance const*, eastl::allocator>::~vector()@plt>
    0x238399a: mov    rdi,rbx
    0x238399d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x23837f0";
}
// XP2 pending 0x2383b20
bool GameEffects::Requirements::PlayerHasMostPromotionClass::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    /* XP2 assembly
    0x2383b20: push   r15
    0x2383b22: push   r14
    0x2383b24: push   rbx
    0x2383b25: sub    rsp,0xf0
    0x2383b2c: mov    r14,rdi
    0x2383b2f: lea    rdi,[rsp+0x40]
    0x2383b34: call   1e2fde0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::RequirementParameters const&)@plt>
    0x2383b39: lea    rsi,[rip+0xb20489]        # 2ea3fc9 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe899>
    0x2383b40: lea    rdi,[rsp+0x30]
    0x2383b45: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x2383b4a: mov    rdx,QWORD PTR [rsp+0x30]
    0x2383b4f: mov    rcx,QWORD PTR [rsp+0x38]
    0x2383b54: lea    r8,[rip+0xa791f7]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2383b5b: lea    rdi,[rsp+0x10]
    0x2383b60: lea    rsi,[rsp+0x40]
    0x2383b65: call   1e1f8d0 <GameEffects::ArgumentProcessor::GetStringValue(eastl::basic_string_view<char>, char const*) const@plt>
    0x2383b6a: lea    rbx,[r14+0x88]
    0x2383b71: test   BYTE PTR [r14+0x88],0x1
    0x2383b79: jne    2383b93
    0x2383b7b: lea    rdi,[rbx+0x1]
    0x2383b7f: mov    BYTE PTR [rsp+0xf],0x0
    0x2383b84: lea    rsi,[rsp+0xf]
    0x2383b89: call   1ea91c0 <std::__1::char_traits<char>::assign(char&, char const&)@plt>
    0x2383b8e: mov    BYTE PTR [rbx],0x0
    0x2383b91: jmp    2383bb4
    0x2383b93: mov    rdi,QWORD PTR [r14+0x98]
    0x2383b9a: mov    BYTE PTR [rsp+0xf],0x0
    0x2383b9f: lea    rsi,[rsp+0xf]
    0x2383ba4: call   1ea91c0 <std::__1::char_traits<char>::assign(char&, char const&)@plt>
    0x2383ba9: mov    QWORD PTR [r14+0x90],0x0
    0x2383bb4: xor    esi,esi
    0x2383bb6: mov    rdi,rbx
    0x2383bb9: call   1f8f050 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::reserve(unsigned long)@plt>
    0x2383bbe: mov    rax,QWORD PTR [rsp+0x20]
    0x2383bc3: mov    QWORD PTR [rbx+0x10],rax
    0x2383bc7: movaps xmm0,XMMWORD PTR [rsp+0x10]
    0x2383bcc: movups XMMWORD PTR [rbx],xmm0
    0x2383bcf: xorps  xmm0,xmm0
    0x2383bd2: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2383bd7: mov    QWORD PTR [rsp+0x20],0x0
    0x2383be0: lea    rdi,[rsp+0x10]
    0x2383be5: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2383bea: call   1e3b090 <GameEffects::Instance::GetSignals()@plt>
    0x2383bef: mov    rbx,rax
    0x2383bf2: lea    r15,[rsp+0xc0]
    0x2383bfa: mov    rdi,r15
    0x2383bfd: mov    rsi,r14
    0x2383c00: call   2383d90 <std::__1::function<void (unsigned int)>::function<GameEffects::Requirements::PlayerHasMostPromotionClass::OnInitialize(GameEffects::RequirementParameters const&)::$_196, void>(GameEffects::Requirements::PlayerHasMostPromotionClass::OnInitialize(GameEffects::RequirementParameters const&)::$_196)>
    0x2383c05: lea    rsi,[rbx+0x708]
    0x2383c0c: lea    rdi,[rsp+0x10]
    0x2383c11: mov    rdx,r15
    0x2383c14: call   1f23f40 <GameCore::Message::SignalBase::ProtoSignal<void (unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (unsigned int)>)@plt>
    0x2383c19: lea    rdi,[r14+0xa0]
    0x2383c20: lea    rsi,[rsp+0x10]
    0x2383c25: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2383c2a: lea    rdi,[rsp+0x10]
    0x2383c2f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2383c34: lea    rdi,[rsp+0xc0]
    0x2383c3c: call   1e8c9a0 <std::__1::function<void (unsigned int)>::~function()@plt>
    0x2383c41: call   1e3b090 <GameEffects::Instance::GetSignals()@plt>
    0x2383c46: mov    rbx,rax
    0x2383c49: lea    r15,[rsp+0x90]
    0x2383c51: mov    rdi,r15
    0x2383c54: mov    rsi,r14
    0x2383c57: call   2383db0 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::City::Instance const*)>::function<GameEffects::Requirements::PlayerHasMostPromotionClass::OnInitialize(GameEffects::RequirementParameters const&)::$_197, void>(GameEffects::Requirements::PlayerHasMostPromotionClass::OnInitialize(GameEffects::RequirementParameters const&)::$_197)>
    0x2383c5c: lea    rsi,[rbx+0x1428]
    0x2383c63: lea    rdi,[rsp+0x10]
    0x2383c68: mov    rdx,r15
    0x2383c6b: call   1f05340 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::City::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Unit::Instance*, GameCore::City::Instance const*)>)@plt>
    0x2383c70: lea    rdi,[r14+0xb0]
    0x2383c77: lea    rsi,[rsp+0x10]
    0x2383c7c: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2383c81: lea    rdi,[rsp+0x10]
    0x2383c86: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2383c8b: lea    rdi,[rsp+0x90]
    0x2383c93: call   1f96ee0 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::City::Instance const*)>::~function()@plt>
    0x2383c98: call   1e3b090 <GameEffects::Instance::GetSignals()@plt>
    0x2383c9d: mov    rbx,rax
    0x2383ca0: lea    r15,[rsp+0x60]
    0x2383ca5: mov    rdi,r15
    0x2383ca8: mov    rsi,r14
    0x2383cab: call   2383dd0 <std::__1::function<void (GameCore::Unit::Instance*)>::function<GameEffects::Requirements::PlayerHasMostPromotionClass::OnInitialize(GameEffects::RequirementParameters const&)::$_198, void>(GameEffects::Requirements::PlayerHasMostPromotionClass::OnInitialize(GameEffects::RequirementParameters const&)::$_198)>
    0x2383cb0: lea    rsi,[rbx+0x1470]
    0x2383cb7: lea    rdi,[rsp+0x10]
    0x2383cbc: mov    rdx,r15
    0x2383cbf: call   1ea2e20 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Unit::Instance*)>)@plt>
    0x2383cc4: add    r14,0xc0
    0x2383ccb: lea    rsi,[rsp+0x10]
    0x2383cd0: mov    rdi,r14
    0x2383cd3: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2383cd8: lea    rdi,[rsp+0x10]
    0x2383cdd: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2383ce2: lea    rdi,[rsp+0x60]
    0x2383ce7: call   1f2de20 <std::__1::function<void (GameCore::Unit::Instance*)>::~function()@plt>
    0x2383cec: lea    rdi,[rsp+0x40]
    0x2383cf1: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x2383cf6: mov    al,0x1
    0x2383cf8: add    rsp,0xf0
    0x2383cff: pop    rbx
    0x2383d00: pop    r14
    0x2383d02: pop    r15
    0x2383d04: ret
    0x2383d05: mov    rbx,rax
    0x2383d08: lea    rdi,[rsp+0x10]
    0x2383d0d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2383d12: jmp    2383d17
    0x2383d14: mov    rbx,rax
    0x2383d17: lea    rdi,[rsp+0x60]
    0x2383d1c: call   1f2de20 <std::__1::function<void (GameCore::Unit::Instance*)>::~function()@plt>
    0x2383d21: jmp    2383d70
    0x2383d23: mov    rbx,rax
    0x2383d26: lea    rdi,[rsp+0x10]
    0x2383d2b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2383d30: jmp    2383d35
    0x2383d32: mov    rbx,rax
    0x2383d35: lea    rdi,[rsp+0x90]
    0x2383d3d: call   1f96ee0 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::City::Instance const*)>::~function()@plt>
    0x2383d42: jmp    2383d70
    0x2383d44: mov    rbx,rax
    0x2383d47: lea    rdi,[rsp+0x10]
    0x2383d4c: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2383d51: jmp    2383d56
    0x2383d53: mov    rbx,rax
    0x2383d56: lea    rdi,[rsp+0xc0]
    0x2383d5e: call   1e8c9a0 <std::__1::function<void (unsigned int)>::~function()@plt>
    0x2383d63: jmp    2383d70
    0x2383d65: mov    rdi,rax
    0x2383d68: call   1fcd1f0 <__clang_call_terminate>
    0x2383d6d: mov    rbx,rax
    0x2383d70: lea    rdi,[rsp+0x40]
    0x2383d75: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x2383d7a: mov    rdi,rbx
    0x2383d7d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2383b20";
}
// XP2 pending 0x2383ee0
GameEffects::RequirementState GameEffects::Requirements::PlayerHasMostPromotionClass::Test() {
    /* XP2 assembly
    0x2383ee0: push   rbp
    0x2383ee1: push   r15
    0x2383ee3: push   r14
    0x2383ee5: push   r13
    0x2383ee7: push   r12
    0x2383ee9: push   rbx
    0x2383eea: sub    rsp,0x28
    0x2383eee: mov    r15,rdi
    0x2383ef1: call   1e0c690 <GameEffects::Requirements::SimpleRequirement::GetContext() const@plt>
    0x2383ef6: mov    rdi,QWORD PTR [rax]
    0x2383ef9: call   1f51c80 <GameEffects::IGameInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IGameInterface>()@plt>
    0x2383efe: mov    rbx,rax
    0x2383f01: mov    r13d,0x1
    0x2383f07: test   rbx,rbx
    0x2383f0a: je     2384059
    0x2383f10: mov    rdi,r15
    0x2383f13: call   1f74420 <GameEffects::Requirements::SimpleRequirement::GetSubject() const@plt>
    0x2383f18: mov    r14,rax
    0x2383f1b: mov    rdi,QWORD PTR [r14]
    0x2383f1e: call   1eafba0 <GameEffects::IPlayerInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IPlayerInterface>()@plt>
    0x2383f23: mov    rbp,rax
    0x2383f26: test   rbp,rbp
    0x2383f29: jne    2383f3f
    0x2383f2b: mov    rdi,QWORD PTR [r14]
    0x2383f2e: call   1eafba0 <GameEffects::IPlayerInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IPlayerInterface>()@plt>
    0x2383f33: mov    rbp,rax
    0x2383f36: test   rbp,rbp
    0x2383f39: je     2384059
    0x2383f3f: mov    rax,QWORD PTR [rbx]
    0x2383f42: mov    rdi,rbx
    0x2383f45: call   QWORD PTR [rax+0x8]
    0x2383f48: test   rax,rax
    0x2383f4b: je     2384059
    0x2383f51: mov    rax,QWORD PTR [rbp+0x0]
    0x2383f55: mov    rdi,rbp
    0x2383f58: call   QWORD PTR [rax+0x8]
    0x2383f5b: mov    rbx,rax
    0x2383f5e: mov    rdi,rbx
    0x2383f61: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2383f66: mov    r14d,eax
    0x2383f69: mov    rbp,rsp
    0x2383f6c: mov    rdi,rbp
    0x2383f6f: call   1fa45d0 <eastl::vector<GameCore::Player::Instance const*, eastl::allocator>::vector()@plt>
    0x2383f74: lea    rsi,[rsp+0x24]
    0x2383f79: mov    rdi,r15
    0x2383f7c: mov    rdx,rbp
    0x2383f7f: call   1e6af30 <GameEffects::Requirements::PlayerHasMostPromotionClass::CheckUnitCount(int&, eastl::vector<GameCore::Player::Instance const*, eastl::allocator>&) const@plt>
    0x2383f84: mov    r13d,0x1
    0x2383f8a: test   al,al
    0x2383f8c: je     2384051
    0x2383f92: mov    rdi,rsp
    0x2383f95: call   1f55e10 <eastl::vector<GameCore::Player::Instance const*, eastl::allocator>::size() const@plt>
    0x2383f9a: test   eax,eax
    0x2383f9c: je     238404e
    0x2383fa2: mov    rdi,rbx
    0x2383fa5: call   1e3d8c0 <GameCore::Player::Instance::GetScore() const@plt>
    0x2383faa: mov    r15d,eax
    0x2383fad: mov    rbx,rsp
    0x2383fb0: mov    rdi,rbx
    0x2383fb3: call   1ec2460 <eastl::vector<GameCore::Player::Instance const*, eastl::allocator>::begin()@plt>
    0x2383fb8: mov    rbp,rax
    0x2383fbb: mov    rdi,rbx
    0x2383fbe: call   1e3a2d0 <eastl::vector<GameCore::Player::Instance const*, eastl::allocator>::end()@plt>
    0x2383fc3: cmp    rbp,rax
    0x2383fc6: je     2384001
    0x2383fc8: mov    r12,rsp
    0x2383fcb: nop    DWORD PTR [rax+rax*1+0x0]
    0x2383fd0: mov    rdi,QWORD PTR [rbp+0x0]
    0x2383fd4: call   1e3d8c0 <GameCore::Player::Instance::GetScore() const@plt>
    0x2383fd9: cmp    eax,r15d
    0x2383fdc: jg     2384051
    0x2383fde: jge    2383ff0
    0x2383fe0: mov    rdi,r12
    0x2383fe3: mov    rsi,rbp
    0x2383fe6: call   1e91d50 <eastl::vector<GameCore::Player::Instance const*, eastl::allocator>::erase(GameCore::Player::Instance const**)@plt>
    0x2383feb: mov    rbp,rax
    0x2383fee: jmp    2383ff4
    0x2383ff0: add    rbp,0x8
    0x2383ff4: mov    rdi,r12
    0x2383ff7: call   1e3a2d0 <eastl::vector<GameCore::Player::Instance const*, eastl::allocator>::end()@plt>
    0x2383ffc: cmp    rbp,rax
    0x2383fff: jne    2383fd0
    0x2384001: mov    rdi,rsp
    0x2384004: call   1f55e10 <eastl::vector<GameCore::Player::Instance const*, eastl::allocator>::size() const@plt>
    0x2384009: test   eax,eax
    0x238400b: je     238404e
    0x238400d: mov    rbp,rsp
    0x2384010: mov    rdi,rbp
    0x2384013: call   1ec2460 <eastl::vector<GameCore::Player::Instance const*, eastl::allocator>::begin()@plt>
    0x2384018: mov    rbx,rax
    0x238401b: mov    rdi,rbp
    0x238401e: call   1e3a2d0 <eastl::vector<GameCore::Player::Instance const*, eastl::allocator>::end()@plt>
    0x2384023: cmp    rbx,rax
    0x2384026: je     238404e
    0x2384028: mov    rbp,rsp
    0x238402b: nop    DWORD PTR [rax+rax*1+0x0]
    0x2384030: mov    rdi,QWORD PTR [rbx]
    0x2384033: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2384038: cmp    eax,r14d
    0x238403b: jl     2384051
    0x238403d: add    rbx,0x8
    0x2384041: mov    rdi,rbp
    0x2384044: call   1e3a2d0 <eastl::vector<GameCore::Player::Instance const*, eastl::allocator>::end()@plt>
    0x2384049: cmp    rbx,rax
    0x238404c: jne    2384030
    0x238404e: xor    r13d,r13d
    0x2384051: mov    rdi,rsp
    0x2384054: call   1e79db0 <eastl::vector<GameCore::Player::Instance const*, eastl::allocator>::~vector()@plt>
    0x2384059: mov    eax,r13d
    0x238405c: add    rsp,0x28
    0x2384060: pop    rbx
    0x2384061: pop    r12
    0x2384063: pop    r13
    0x2384065: pop    r14
    0x2384067: pop    r15
    0x2384069: pop    rbp
    0x238406a: ret
    0x238406b: jmp    2384071
    0x238406d: jmp    2384071
    0x238406f: jmp    2384071
    0x2384071: mov    rbx,rax
    0x2384074: mov    rdi,rsp
    0x2384077: call   1e79db0 <eastl::vector<GameCore::Player::Instance const*, eastl::allocator>::~vector()@plt>
    0x238407c: mov    rdi,rbx
    0x238407f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2383ee0";
}
// XP2 pending 0x2384090
void GameEffects::Requirements::PlayerHasMostPromotionClass::OnGameTurnStarted() {
    /* XP2 assembly
    0x2384090: jmp    1e7f7a0 <GameEffects::Requirements::SimpleRequirement::Invalidate()@plt>
    */
    throw "TODO: reconstruct 0x2384090";
}
// XP2 pending 0x23840a0
void GameEffects::Requirements::PlayerHasMostPromotionClass::OnUnitCreatedOrDestroyed(GameCore::Unit::Instance * unit) {
    /* XP2 assembly
    0x23840a0: push   rbx
    0x23840a1: mov    rbx,rdi
    0x23840a4: mov    rdi,rsi
    0x23840a7: call   1f29750 <GameCore::Unit::IInstance::GetDefinition() const@plt>
    0x23840ac: mov    rdi,rax
    0x23840af: call   1f61e90 <GameCore::Definition::Unit::GetPromotionClass() const@plt>
    0x23840b4: test   rax,rax
    0x23840b7: je     23840e2
    0x23840b9: test   BYTE PTR [rbx+0x88],0x1
    0x23840c0: jne    23840cf
    0x23840c2: lea    rsi,[rbx+0x88]
    0x23840c9: add    rsi,0x1
    0x23840cd: jmp    23840d6
    0x23840cf: mov    rsi,QWORD PTR [rbx+0x98]
    0x23840d6: mov    rdi,rax
    0x23840d9: call   1e838c0 <Platform::strcmp(char const*, char const*)@plt>
    0x23840de: test   eax,eax
    0x23840e0: je     23840e4
    0x23840e2: pop    rbx
    0x23840e3: ret
    0x23840e4: mov    rdi,rbx
    0x23840e7: pop    rbx
    0x23840e8: jmp    1e7f7a0 <GameEffects::Requirements::SimpleRequirement::Invalidate()@plt>
    */
    throw "TODO: reconstruct 0x23840a0";
}
// XP2 pending 0x23839b0
bool GameEffects::Requirements::PlayerHasMostPromotionClass::CheckUnitCount(int & subjectCount, GameEffects::Requirements::PlayerInstancePtrVec & tiedPlayers) const {
    /* XP2 assembly
    0x23839b0: push   rbp
    0x23839b1: push   r15
    0x23839b3: push   r14
    0x23839b5: push   r13
    0x23839b7: push   r12
    0x23839b9: push   rbx
    0x23839ba: sub    rsp,0x18
    0x23839be: mov    QWORD PTR [rsp+0x8],rdx
    0x23839c3: mov    QWORD PTR [rsp],rsi
    0x23839c7: mov    r13,rdi
    0x23839ca: call   1e0c690 <GameEffects::Requirements::SimpleRequirement::GetContext() const@plt>
    0x23839cf: mov    rdi,QWORD PTR [rax]
    0x23839d2: call   1f51c80 <GameEffects::IGameInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IGameInterface>()@plt>
    0x23839d7: mov    rbx,rax
    0x23839da: test   rbx,rbx
    0x23839dd: je     2383b0a
    0x23839e3: mov    rdi,r13
    0x23839e6: call   1f74420 <GameEffects::Requirements::SimpleRequirement::GetSubject() const@plt>
    0x23839eb: mov    r14,rax
    0x23839ee: mov    rdi,QWORD PTR [r14]
    0x23839f1: call   1eafba0 <GameEffects::IPlayerInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IPlayerInterface>()@plt>
    0x23839f6: mov    rbp,rax
    0x23839f9: test   rbp,rbp
    0x23839fc: jne    2383a12
    0x23839fe: mov    rdi,QWORD PTR [r14]
    0x2383a01: call   1eafba0 <GameEffects::IPlayerInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IPlayerInterface>()@plt>
    0x2383a06: mov    rbp,rax
    0x2383a09: test   rbp,rbp
    0x2383a0c: je     2383b0a
    0x2383a12: mov    rax,QWORD PTR [rbx]
    0x2383a15: mov    rdi,rbx
    0x2383a18: call   QWORD PTR [rax+0x8]
    0x2383a1b: mov    r14,rax
    0x2383a1e: test   r14,r14
    0x2383a21: je     2383b0a
    0x2383a27: mov    rax,QWORD PTR [rbp+0x0]
    0x2383a2b: mov    rdi,rbp
    0x2383a2e: call   QWORD PTR [rax+0x8]
    0x2383a31: mov    rbx,rax
    0x2383a34: mov    rdi,rbx
    0x2383a37: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2383a3c: mov    ebp,eax
    0x2383a3e: mov    rdi,rbx
    0x2383a41: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x2383a46: lea    r15,[r13+0x88]
    0x2383a4d: test   BYTE PTR [r13+0x88],0x1
    0x2383a55: jne    2383a5d
    0x2383a57: lea    rsi,[r15+0x1]
    0x2383a5b: jmp    2383a64
    0x2383a5d: mov    rsi,QWORD PTR [r13+0x98]
    0x2383a64: mov    rdi,rax
    0x2383a67: call   1e703f0 <GameCore::Player::Units::GetNumUnitsOfPromotionClass(char const*) const@plt>
    0x2383a6c: mov    rcx,QWORD PTR [rsp]
    0x2383a70: mov    DWORD PTR [rcx],eax
    0x2383a72: mov    rdi,r14
    0x2383a75: call   1e18990 <GameCore::Game::Instance::GetPlayerManager() const@plt>
    0x2383a7a: mov    rdi,rax
    0x2383a7d: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x2383a82: mov    r14,rax
    0x2383a85: mov    rdi,r14
    0x2383a88: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x2383a8d: mov    rbx,rax
    0x2383a90: mov    rdi,r14
    0x2383a93: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x2383a98: mov    r14,rax
    0x2383a9b: mov    al,0x1
    0x2383a9d: cmp    rbx,r14
    0x2383aa0: je     2383b0c
    0x2383aa2: lea    r12,[r15+0x1]
    0x2383aa6: cs nop WORD PTR [rax+rax*1+0x0]
    0x2383ab0: mov    rdi,QWORD PTR [rbx]
    0x2383ab3: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2383ab8: cmp    eax,ebp
    0x2383aba: je     2383afd
    0x2383abc: mov    rdi,QWORD PTR [rbx]
    0x2383abf: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x2383ac4: test   BYTE PTR [r15],0x1
    0x2383ac8: mov    rsi,r12
    0x2383acb: je     2383ad4
    0x2383acd: mov    rsi,QWORD PTR [r13+0x98]
    0x2383ad4: mov    rdi,rax
    0x2383ad7: call   1e703f0 <GameCore::Player::Units::GetNumUnitsOfPromotionClass(char const*) const@plt>
    0x2383adc: mov    rcx,QWORD PTR [rsp]
    0x2383ae0: cmp    eax,DWORD PTR [rcx]
    0x2383ae2: jg     2383b0a
    0x2383ae4: jne    2383afd
    0x2383ae6: mov    rax,QWORD PTR [rbx]
    0x2383ae9: mov    QWORD PTR [rsp+0x10],rax
    0x2383aee: mov    rdi,QWORD PTR [rsp+0x8]
    0x2383af3: lea    rsi,[rsp+0x10]
    0x2383af8: call   1f78090 <eastl::vector<GameCore::Player::Instance const*, eastl::allocator>::push_back(GameCore::Player::Instance const*&&)@plt>
    0x2383afd: add    rbx,0x8
    0x2383b01: cmp    r14,rbx
    0x2383b04: jne    2383ab0
    0x2383b06: mov    al,0x1
    0x2383b08: jmp    2383b0c
    0x2383b0a: xor    eax,eax
    0x2383b0c: add    rsp,0x18
    0x2383b10: pop    rbx
    0x2383b11: pop    r12
    0x2383b13: pop    r13
    0x2383b15: pop    r14
    0x2383b17: pop    r15
    0x2383b19: pop    rbp
    0x2383b1a: ret
    */
    throw "TODO: reconstruct 0x23839b0";
}
#endif // XP2 scaffold
