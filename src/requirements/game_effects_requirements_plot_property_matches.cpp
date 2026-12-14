
#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotPropertyMatches
// XP2 pending 0x238ef40
GameEffects::Requirements::PlotPropertyMatches::~PlotPropertyMatches() {
    /* XP2 assembly
    0x238ef40: push   r15
    0x238ef42: push   r14
    0x238ef44: push   rbx
    0x238ef45: mov    r15,rdi
    0x238ef48: mov    rax,QWORD PTR [rip+0x17891f9]        # 3b18148 <vtable for GameEffects::Requirements::PlotPropertyMatches+0xe9208>
    0x238ef4f: add    rax,0x10
    0x238ef53: mov    QWORD PTR [r15],rax
    0x238ef56: lea    r14,[r15+0xa0]
    0x238ef5d: mov    rdi,r14
    0x238ef60: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x238ef65: lea    rbx,[r15+0x90]
    0x238ef6c: mov    rdi,rbx
    0x238ef6f: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x238ef74: mov    rdi,r14
    0x238ef77: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238ef7c: mov    rdi,rbx
    0x238ef7f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238ef84: mov    rdi,r15
    0x238ef87: pop    rbx
    0x238ef88: pop    r14
    0x238ef8a: pop    r15
    0x238ef8c: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x238ef91: mov    rbx,rax
    0x238ef94: mov    rdi,r14
    0x238ef97: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238ef9c: lea    rdi,[r15+0x90]
    0x238efa3: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238efa8: mov    rdi,r15
    0x238efab: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x238efb0: mov    rdi,rbx
    0x238efb3: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x238ef40";
}
// XP2 pending 0x238efc0
GameEffects::Requirements::PlotPropertyMatches::~PlotPropertyMatches() {
    /* XP2 assembly
    0x238efc0: push   rbx
    0x238efc1: mov    rbx,rdi
    0x238efc4: call   1eac8d0 <GameEffects::Requirements::PlotPropertyMatches::~PlotPropertyMatches()@plt>
    0x238efc9: mov    rdi,rbx
    0x238efcc: pop    rbx
    0x238efcd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x238efc0";
}
// XP2 pending 0x238ecb0
void GameEffects::Requirements::PlotPropertyMatches::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x238ecb0: ret
    */
    throw "TODO: reconstruct 0x238ecb0";
}
// XP2 pending 0x238ecc0
bool GameEffects::Requirements::PlotPropertyMatches::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    /* XP2 assembly
    0x238ecc0: push   r15
    0x238ecc2: push   r14
    0x238ecc4: push   r13
    0x238ecc6: push   r12
    0x238ecc8: push   rbx
    0x238ecc9: sub    rsp,0xd0
    0x238ecd0: mov    r14,rsi
    0x238ecd3: mov    r12,rdi
    0x238ecd6: call   1f74420 <GameEffects::Requirements::SimpleRequirement::GetSubject() const@plt>
    0x238ecdb: mov    rbx,rax
    0x238ecde: mov    rdi,QWORD PTR [rbx]
    0x238ece1: call   1eb3660 <GameEffects::IPlotInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IPlotInterface>()@plt>
    0x238ece6: test   rax,rax
    0x238ece9: je     238ed42
    0x238eceb: mov    rdi,QWORD PTR [rbx]
    0x238ecee: call   1f4ac70 <GameEffects::IUnitInterface* GameEffects::IModifierObject::TryQueryInterface<GameEffects::IUnitInterface>()@plt>
    0x238ecf3: mov    r15,rax
    0x238ecf6: lea    rdi,[rsp+0x50]
    0x238ecfb: mov    rsi,r14
    0x238ecfe: call   1e2fde0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::RequirementParameters const&)@plt>
    0x238ed03: lea    rsi,[rip+0xb0e4d0]        # 2e9d1da <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x7aaa>
    0x238ed0a: lea    rdi,[rsp+0x40]
    0x238ed0f: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x238ed14: mov    rdx,QWORD PTR [rsp+0x40]
    0x238ed19: mov    rcx,QWORD PTR [rsp+0x48]
    0x238ed1e: lea    r8,[rip+0xa6e02d]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x238ed25: lea    rdi,[rsp+0x8]
    0x238ed2a: lea    rsi,[rsp+0x50]
    0x238ed2f: call   1e1f8d0 <GameEffects::ArgumentProcessor::GetStringValue(eastl::basic_string_view<char>, char const*) const@plt>
    0x238ed34: test   BYTE PTR [rsp+0x8],0x1
    0x238ed39: je     238ed49
    0x238ed3b: mov    rdi,QWORD PTR [rsp+0x18]
    0x238ed40: jmp    238ed4e
    0x238ed42: xor    eax,eax
    0x238ed44: jmp    238ee84
    0x238ed49: lea    rdi,[rsp+0x9]
    0x238ed4e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x238ed53: mov    DWORD PTR [r12+0xb0],eax
    0x238ed5b: lea    rdi,[rsp+0x8]
    0x238ed60: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x238ed65: lea    rsi,[rip+0xb0e47b]        # 2e9d1e7 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x7ab7>
    0x238ed6c: lea    rdi,[rsp+0x30]
    0x238ed71: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x238ed76: lea    rdi,[rsp+0x20]
    0x238ed7b: xor    esi,esi
    0x238ed7d: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x238ed82: mov    rdx,QWORD PTR [rsp+0x30]
    0x238ed87: mov    rcx,QWORD PTR [rsp+0x38]
    0x238ed8c: lea    rdi,[rsp+0x8]
    0x238ed91: lea    rsi,[rsp+0x50]
    0x238ed96: lea    r8,[rsp+0x20]
    0x238ed9b: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x238eda0: lea    rdi,[rsp+0x8]
    0x238eda5: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x238edaa: mov    DWORD PTR [r12+0xb4],eax
    0x238edb2: call   1e3b090 <GameEffects::Instance::GetSignals()@plt>
    0x238edb7: mov    rbx,rax
    0x238edba: lea    r13,[rsp+0xa0]
    0x238edc2: mov    rdi,r13
    0x238edc5: mov    rsi,r12
    0x238edc8: call   238ef00 <std::__1::function<void (GameCore::PlotCoord, unsigned int, int)>::function<GameEffects::Requirements::PlotPropertyMatches::OnInitialize(GameEffects::RequirementParameters const&)::$_262, void>(GameEffects::Requirements::PlotPropertyMatches::OnInitialize(GameEffects::RequirementParameters const&)::$_262)>
    0x238edcd: lea    rsi,[rbx+0x1140]
    0x238edd4: lea    rdi,[rsp+0x8]
    0x238edd9: mov    rdx,r13
    0x238eddc: call   1f93ba0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlotCoord, unsigned int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::PlotCoord, unsigned int, int)>)@plt>
    0x238ede1: lea    rdi,[r12+0xa0]
    0x238ede9: lea    rsi,[rsp+0x8]
    0x238edee: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x238edf3: lea    rdi,[rsp+0x8]
    0x238edf8: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238edfd: lea    rdi,[rsp+0xa0]
    0x238ee05: call   1e76460 <std::__1::function<void (GameCore::PlotCoord, unsigned int, int)>::~function()@plt>
    0x238ee0a: test   r15,r15
    0x238ee0d: je     238ee78
    0x238ee0f: mov    r14,QWORD PTR [r14]
    0x238ee12: mov    rax,QWORD PTR [r15]
    0x238ee15: lea    rdi,[rsp+0x28]
    0x238ee1a: mov    rsi,r15
    0x238ee1d: call   QWORD PTR [rax+0x10]
    0x238ee20: mov    rdi,r14
    0x238ee23: call   1e936f0 <GameEffects::Instance::GetGameEventHandler()@plt>
    0x238ee28: mov    rbx,rax
    0x238ee2b: lea    r14,[rsp+0x70]
    0x238ee30: mov    rdi,r14
    0x238ee33: mov    rsi,r12
    0x238ee36: call   238ef20 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::PlotCoord const&, GameCore::PlotCoord const&)>::function<GameEffects::Requirements::PlotPropertyMatches::OnInitialize(GameEffects::RequirementParameters const&)::$_263, void>(GameEffects::Requirements::PlotPropertyMatches::OnInitialize(GameEffects::RequirementParameters const&)::$_263)>
    0x238ee3b: lea    rdi,[rsp+0x8]
    0x238ee40: lea    rdx,[rsp+0x28]
    0x238ee45: mov    rsi,rbx
    0x238ee48: mov    rcx,r14
    0x238ee4b: call   1efc220 <GameEffects::GameEventHandler::WhenUnitMoves(GameCore::Player::ComponentID, std::__1::function<void (GameCore::Unit::Instance*, GameCore::PlotCoord const&, GameCore::PlotCoord const&)>)@plt>
    0x238ee50: add    r12,0x90
    0x238ee57: lea    rsi,[rsp+0x8]
    0x238ee5c: mov    rdi,r12
    0x238ee5f: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x238ee64: lea    rdi,[rsp+0x8]
    0x238ee69: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238ee6e: lea    rdi,[rsp+0x70]
    0x238ee73: call   1eb4890 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::PlotCoord const&, GameCore::PlotCoord const&)>::~function()@plt>
    0x238ee78: lea    rdi,[rsp+0x50]
    0x238ee7d: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x238ee82: mov    al,0x1
    0x238ee84: add    rsp,0xd0
    0x238ee8b: pop    rbx
    0x238ee8c: pop    r12
    0x238ee8e: pop    r13
    0x238ee90: pop    r14
    0x238ee92: pop    r15
    0x238ee94: ret
    0x238ee95: mov    rbx,rax
    0x238ee98: lea    rdi,[rsp+0x8]
    0x238ee9d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238eea2: jmp    238eea7
    0x238eea4: mov    rbx,rax
    0x238eea7: lea    rdi,[rsp+0x70]
    0x238eeac: call   1eb4890 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::PlotCoord const&, GameCore::PlotCoord const&)>::~function()@plt>
    0x238eeb1: jmp    238eeec
    0x238eeb3: jmp    238eee9
    0x238eeb5: mov    rbx,rax
    0x238eeb8: lea    rdi,[rsp+0x8]
    0x238eebd: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238eec2: jmp    238eec7
    0x238eec4: mov    rbx,rax
    0x238eec7: lea    rdi,[rsp+0xa0]
    0x238eecf: call   1e76460 <std::__1::function<void (GameCore::PlotCoord, unsigned int, int)>::~function()@plt>
    0x238eed4: jmp    238eeec
    0x238eed6: jmp    238eee9
    0x238eed8: mov    rbx,rax
    0x238eedb: lea    rdi,[rsp+0x8]
    0x238eee0: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x238eee5: jmp    238eeec
    0x238eee7: jmp    238eee9
    0x238eee9: mov    rbx,rax
    0x238eeec: lea    rdi,[rsp+0x50]
    0x238eef1: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x238eef6: mov    rdi,rbx
    0x238eef9: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x238ecc0";
}
// XP2 pending 0x238efe0
GameEffects::RequirementState GameEffects::Requirements::PlotPropertyMatches::Test() {
    /* XP2 assembly
    0x238efe0: push   rbp
    0x238efe1: push   rbx
    0x238efe2: push   rax
    0x238efe3: mov    rbx,rdi
    0x238efe6: call   1f74420 <GameEffects::Requirements::SimpleRequirement::GetSubject() const@plt>
    0x238efeb: mov    rdi,QWORD PTR [rax]
    0x238efee: call   1eb3660 <GameEffects::IPlotInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IPlotInterface>()@plt>
    0x238eff3: test   rax,rax
    0x238eff6: je     238f03d
    0x238eff8: mov    rcx,QWORD PTR [rax]
    0x238effb: mov    rdi,rax
    0x238effe: call   QWORD PTR [rcx]
    0x238f000: mov    ebp,0x1
    0x238f005: test   rax,rax
    0x238f008: je     238f042
    0x238f00a: mov    rcx,QWORD PTR [rax]
    0x238f00d: mov    rdi,rax
    0x238f010: call   QWORD PTR [rcx+0x50]
    0x238f013: mov    rcx,QWORD PTR [rax]
    0x238f016: mov    esi,DWORD PTR [rbx+0xb0]
    0x238f01c: mov    rdi,rax
    0x238f01f: call   QWORD PTR [rcx+0x60]
    0x238f022: test   rax,rax
    0x238f025: je     238f042
    0x238f027: mov    rdi,rax
    0x238f02a: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x238f02f: xor    ebp,ebp
    0x238f031: cmp    eax,DWORD PTR [rbx+0xb4]
    0x238f037: setl   bpl
    0x238f03b: jmp    238f042
    0x238f03d: mov    ebp,0x3
    0x238f042: mov    eax,ebp
    0x238f044: add    rsp,0x8
    0x238f048: pop    rbx
    0x238f049: pop    rbp
    0x238f04a: ret
    */
    throw "TODO: reconstruct 0x238efe0";
}
// XP2 pending 0x238f050
void GameEffects::Requirements::PlotPropertyMatches::OnPlotPropertyChanged(GameCore::PlotCoord location, uint uiKey, int eChangeType) {
    /* XP2 assembly
    0x238f050: push   rbp
    0x238f051: push   r14
    0x238f053: push   rbx
    0x238f054: mov    r14,rsi
    0x238f057: mov    rbx,rdi
    0x238f05a: call   1f74420 <GameEffects::Requirements::SimpleRequirement::GetSubject() const@plt>
    0x238f05f: mov    rdi,QWORD PTR [rax]
    0x238f062: call   1eb3660 <GameEffects::IPlotInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IPlotInterface>()@plt>
    0x238f067: test   rax,rax
    0x238f06a: je     238f0a5
    0x238f06c: mov    rcx,QWORD PTR [rax]
    0x238f06f: mov    rdi,rax
    0x238f072: call   QWORD PTR [rcx+0x8]
    0x238f075: mov    ebp,eax
    0x238f077: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x238f07c: mov    rcx,QWORD PTR [rax]
    0x238f07f: mov    rdi,rax
    0x238f082: mov    rsi,r14
    0x238f085: call   QWORD PTR [rcx+0x78]
    0x238f088: test   rax,rax
    0x238f08b: je     238f0a5
    0x238f08d: mov    rdi,rax
    0x238f090: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x238f095: cmp    ebp,eax
    0x238f097: jne    238f0a5
    0x238f099: mov    rdi,rbx
    0x238f09c: pop    rbx
    0x238f09d: pop    r14
    0x238f09f: pop    rbp
    0x238f0a0: jmp    1e7f7a0 <GameEffects::Requirements::SimpleRequirement::Invalidate()@plt>
    0x238f0a5: pop    rbx
    0x238f0a6: pop    r14
    0x238f0a8: pop    rbp
    0x238f0a9: ret
    */
    throw "TODO: reconstruct 0x238f050";
}
#endif // XP2 scaffold
