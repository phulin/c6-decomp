
#if 0 // XP2 scaffold
// GameCore::AI::InfluenceMap
// XP2 pending 0x2140eb0
GameCore::AI::InfluenceMap::InfluenceMap() {
    /* XP2 assembly
    0x2140eb0: push   r15
    0x2140eb2: push   r14
    0x2140eb4: push   r12
    0x2140eb6: push   rbx
    0x2140eb7: sub    rsp,0x28
    0x2140ebb: mov    rbx,rdi
    0x2140ebe: lea    rsi,[rip+0xce9e6c]        # 2e2ad31 <typeinfo name for GameCore::Message::Slot<GameCore::AI::Homeland, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::Homeland*, void (GameCore::AI::Homeland::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0x81>
    0x2140ec5: lea    rdi,[rsp+0x8]
    0x2140eca: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2140ecf: call   1e06a60 <AutoVariable::GetSyncManager()@plt>
    0x2140ed4: lea    rdx,[rsp+0x8]
    0x2140ed9: mov    rdi,rbx
    0x2140edc: mov    rsi,rbx
    0x2140edf: mov    rcx,rax
    0x2140ee2: call   1f28990 <FAutoArchiveClassContainer<GameCore::AI::InfluenceMap>::FAutoArchiveClassContainer(GameCore::AI::InfluenceMap&, AutoVariableString const&, FGameSyncInterface*)@plt>
    0x2140ee7: lea    rdi,[rsp+0x8]
    0x2140eec: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2140ef1: mov    QWORD PTR [rbx+0x98],0x0
    0x2140efc: lea    r14,[rbx+0xa0]
    0x2140f03: mov    rdi,r14
    0x2140f06: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2140f0b: lea    rsi,[rip+0xce9e30]        # 2e2ad42 <typeinfo name for GameCore::Message::Slot<GameCore::AI::Homeland, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::Homeland*, void (GameCore::AI::Homeland::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0x92>
    0x2140f12: lea    rdi,[rsp+0x8]
    0x2140f17: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2140f1c: lea    r12,[rbx+0xb0]
    0x2140f23: lea    rsi,[rsp+0x8]
    0x2140f28: mov    rdi,r12
    0x2140f2b: mov    rdx,rbx
    0x2140f2e: call   1e8f220 <FAutoVariable<Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::InfluenceMap>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x2140f33: lea    rdi,[rsp+0x8]
    0x2140f38: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2140f3d: lea    rsi,[rip+0xce9e0a]        # 2e2ad4e <typeinfo name for GameCore::Message::Slot<GameCore::AI::Homeland, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::Homeland*, void (GameCore::AI::Homeland::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0x9e>
    0x2140f44: lea    rdi,[rsp+0x8]
    0x2140f49: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2140f4e: lea    rdi,[rbx+0xd8]
    0x2140f55: lea    rsi,[rsp+0x8]
    0x2140f5a: mov    rdx,rbx
    0x2140f5d: call   1e8f220 <FAutoVariable<Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::InfluenceMap>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x2140f62: lea    rdi,[rsp+0x8]
    0x2140f67: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2140f6c: add    rsp,0x28
    0x2140f70: pop    rbx
    0x2140f71: pop    r12
    0x2140f73: pop    r14
    0x2140f75: pop    r15
    0x2140f77: ret
    0x2140f78: mov    r15,rax
    0x2140f7b: lea    rdi,[rsp+0x8]
    0x2140f80: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2140f85: jmp    2140f8a
    0x2140f87: mov    r15,rax
    0x2140f8a: mov    rdi,r12
    0x2140f8d: call   1f70010 <FAutoVariable<Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::InfluenceMap>::~FAutoVariable()@plt>
    0x2140f92: jmp    2140fa6
    0x2140f94: mov    r15,rax
    0x2140f97: lea    rdi,[rsp+0x8]
    0x2140f9c: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2140fa1: jmp    2140fa6
    0x2140fa3: mov    r15,rax
    0x2140fa6: mov    rdi,r14
    0x2140fa9: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2140fae: jmp    2140fb3
    0x2140fb0: mov    r15,rax
    0x2140fb3: mov    rdi,rbx
    0x2140fb6: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x2140fbb: mov    rdi,r15
    0x2140fbe: call   1f76d40 <_Unwind_Resume@plt>
    0x2140fc3: mov    r15,rax
    0x2140fc6: lea    rdi,[rsp+0x8]
    0x2140fcb: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2140fd0: mov    rdi,r15
    0x2140fd3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2140eb0";
}
// XP2 pending 0x2140fe0
GameCore::AI::InfluenceMap::~InfluenceMap() {
    /* XP2 assembly
    0x2140fe0: push   r14
    0x2140fe2: push   rbx
    0x2140fe3: push   rax
    0x2140fe4: mov    rbx,rdi
    0x2140fe7: call   1f714a0 <GameCore::AI::InfluenceMap::Uninitialize()@plt>
    0x2140fec: lea    rdi,[rbx+0xd8]
    0x2140ff3: call   1f70010 <FAutoVariable<Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::InfluenceMap>::~FAutoVariable()@plt>
    0x2140ff8: lea    rdi,[rbx+0xb0]
    0x2140fff: call   1f70010 <FAutoVariable<Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::InfluenceMap>::~FAutoVariable()@plt>
    0x2141004: lea    rdi,[rbx+0xa0]
    0x214100b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2141010: mov    rdi,rbx
    0x2141013: add    rsp,0x8
    0x2141017: pop    rbx
    0x2141018: pop    r14
    0x214101a: jmp    1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x214101f: mov    r14,rax
    0x2141022: lea    rdi,[rbx+0xd8]
    0x2141029: call   1f70010 <FAutoVariable<Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::InfluenceMap>::~FAutoVariable()@plt>
    0x214102e: lea    rdi,[rbx+0xb0]
    0x2141035: call   1f70010 <FAutoVariable<Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::InfluenceMap>::~FAutoVariable()@plt>
    0x214103a: lea    rdi,[rbx+0xa0]
    0x2141041: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2141046: mov    rdi,rbx
    0x2141049: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x214104e: mov    rdi,r14
    0x2141051: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2140fe0";
}
// XP2 pending 0x21410c0
void GameCore::AI::InfluenceMap::Initialize(GameCore::Player::Instance * player) {
    /* XP2 assembly
    0x21410c0: push   r15
    0x21410c2: push   r14
    0x21410c4: push   rbx
    0x21410c5: sub    rsp,0x40
    0x21410c9: mov    r14,rsi
    0x21410cc: mov    rbx,rdi
    0x21410cf: call   1f714a0 <GameCore::AI::InfluenceMap::Uninitialize()@plt>
    0x21410d4: mov    rdi,r14
    0x21410d7: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21410dc: mov    r15,rsp
    0x21410df: xor    edx,edx
    0x21410e1: mov    ecx,0x41
    0x21410e6: mov    rdi,r15
    0x21410e9: mov    esi,eax
    0x21410eb: call   1ed06e0 <GameCore::Player::ComponentID::ComponentID(GameCore::PlayerTypes, unsigned int, GameCore::Player::ComponentID::Type)@plt>
    0x21410f0: mov    rdi,r15
    0x21410f3: call   1ef35d0 <GameCore::Player::ComponentID::GetBits() const@plt>
    0x21410f8: mov    rdi,rbx
    0x21410fb: mov    rsi,rax
    0x21410fe: call   1ece0b0 <FAutoArchive::SetID(unsigned long)@plt>
    0x2141103: mov    QWORD PTR [rbx+0x98],r14
    0x214110a: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x214110f: mov    rdi,rax
    0x2141112: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x2141117: lea    r14,[rax+0x1470]
    0x214111e: lea    r15,[rsp+0x10]
    0x2141123: mov    rdi,r15
    0x2141126: mov    rsi,rbx
    0x2141129: call   2141190 <std::__1::function<void (GameCore::Unit::Instance*)>::function<GameCore::AI::InfluenceMap::Initialize(GameCore::Player::Instance*)::$_0, void>(GameCore::AI::InfluenceMap::Initialize(GameCore::Player::Instance*)::$_0)>
    0x214112e: mov    rdi,rsp
    0x2141131: mov    rsi,r14
    0x2141134: mov    rdx,r15
    0x2141137: call   1ea2e20 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Unit::Instance*)>)@plt>
    0x214113c: add    rbx,0xa0
    0x2141143: mov    rsi,rsp
    0x2141146: mov    rdi,rbx
    0x2141149: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x214114e: mov    rdi,rsp
    0x2141151: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2141156: lea    rdi,[rsp+0x10]
    0x214115b: call   1f2de20 <std::__1::function<void (GameCore::Unit::Instance*)>::~function()@plt>
    0x2141160: add    rsp,0x40
    0x2141164: pop    rbx
    0x2141165: pop    r14
    0x2141167: pop    r15
    0x2141169: ret
    0x214116a: mov    rbx,rax
    0x214116d: mov    rdi,rsp
    0x2141170: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2141175: jmp    214117a
    0x2141177: mov    rbx,rax
    0x214117a: lea    rdi,[rsp+0x10]
    0x214117f: call   1f2de20 <std::__1::function<void (GameCore::Unit::Instance*)>::~function()@plt>
    0x2141184: mov    rdi,rbx
    0x2141187: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21410c0";
}
// XP2 pending 0x2141060
void GameCore::AI::InfluenceMap::Uninitialize() {
    /* XP2 assembly
    0x2141060: push   rbx
    0x2141061: mov    rbx,rdi
    0x2141064: mov    esi,0xffffffff
    0x2141069: call   1ece0b0 <FAutoArchive::SetID(unsigned long)@plt>
    0x214106e: lea    rdi,[rbx+0xb0]
    0x2141075: call   1f1a710 <FAutoVariable<Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::InfluenceMap>::edit()@plt>
    0x214107a: mov    rdi,rax
    0x214107d: call   1e71bd0 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2141082: cmp    QWORD PTR [rbx+0x98],0x0
    0x214108a: je     21410ac
    0x214108c: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2141091: mov    rdi,rax
    0x2141094: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x2141099: lea    rdi,[rax+0x1470]
    0x21410a0: lea    rsi,[rbx+0xa0]
    0x21410a7: call   1e459e0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x21410ac: mov    QWORD PTR [rbx+0x98],0x0
    0x21410b7: pop    rbx
    0x21410b8: ret
    */
    throw "TODO: reconstruct 0x2141060";
}
// XP2 pending 0x2141230
void GameCore::AI::InfluenceMap::UpdateInfluenceMap() {
    /* XP2 assembly
    0x2141230: push   rbp
    0x2141231: push   r15
    0x2141233: push   r14
    0x2141235: push   r13
    0x2141237: push   r12
    0x2141239: push   rbx
    0x214123a: sub    rsp,0x198
    0x2141241: mov    r12,rdi
    0x2141244: lea    rax,[r12+0xb0]
    0x214124c: mov    QWORD PTR [rsp+0x10],rax
    0x2141251: lea    rdi,[r12+0xc0]
    0x2141259: call   1fad870 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x214125e: test   eax,eax
    0x2141260: je     2141273
    0x2141262: lea    rdi,[r12+0xe8]
    0x214126a: call   1fad870 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x214126f: test   eax,eax
    0x2141271: jne    214127b
    0x2141273: mov    rdi,r12
    0x2141276: call   1e88df0 <GameCore::AI::InfluenceMap::Allocate()@plt>
    0x214127b: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2141280: mov    rdi,rax
    0x2141283: call   1e4f730 <GameCore::Game::Instance::GetMap()@plt>
    0x2141288: mov    r13,rax
    0x214128b: mov    rdi,r13
    0x214128e: call   1f5e000 <GameCore::Map::IInstance::GetPlotCount() const@plt>
    0x2141293: mov    DWORD PTR [rsp+0x60],eax
    0x2141297: mov    rbp,QWORD PTR [rsp+0x10]
    0x214129c: mov    rdi,rbp
    0x214129f: call   1f1a710 <FAutoVariable<Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::InfluenceMap>::edit()@plt>
    0x21412a4: mov    rdi,rax
    0x21412a7: call   1eef630 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x21412ac: mov    rbx,rax
    0x21412af: mov    rdi,rbp
    0x21412b2: call   1f1a710 <FAutoVariable<Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::InfluenceMap>::edit()@plt>
    0x21412b7: mov    rdi,rax
    0x21412ba: call   1f1fb40 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x21412bf: sub    rax,rbx
    0x21412c2: test   rax,rax
    0x21412c5: jle    21412d4
    0x21412c7: xor    esi,esi
    0x21412c9: mov    rdi,rbx
    0x21412cc: mov    rdx,rax
    0x21412cf: call   1f59c70 <memset@plt>
    0x21412d4: lea    rbp,[r12+0xd8]
    0x21412dc: mov    rdi,rbp
    0x21412df: call   1f1a710 <FAutoVariable<Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::InfluenceMap>::edit()@plt>
    0x21412e4: mov    rdi,rax
    0x21412e7: call   1eef630 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x21412ec: mov    rbx,rax
    0x21412ef: mov    QWORD PTR [rsp+0x68],rbp
    0x21412f4: mov    rdi,rbp
    0x21412f7: call   1f1a710 <FAutoVariable<Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::InfluenceMap>::edit()@plt>
    0x21412fc: mov    rdi,rax
    0x21412ff: call   1f1fb40 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2141304: sub    rax,rbx
    0x2141307: test   rax,rax
    0x214130a: jle    2141319
    0x214130c: xor    esi,esi
    0x214130e: mov    rdi,rbx
    0x2141311: mov    rdx,rax
    0x2141314: call   1f59c70 <memset@plt>
    0x2141319: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x214131e: mov    rdi,rax
    0x2141321: call   1e9b910 <GameCore::Player::Manager::GetAliveIDs() const@plt>
    0x2141326: mov    rbx,rax
    0x2141329: mov    rdi,rbx
    0x214132c: call   1e93750 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x2141331: mov    r15,rax
    0x2141334: mov    rdi,rbx
    0x2141337: call   1e53530 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x214133c: mov    rbp,rax
    0x214133f: cmp    r15,rbp
    0x2141342: mov    QWORD PTR [rsp+0x70],r13
    0x2141347: mov    QWORD PTR [rsp+0x50],r12
    0x214134c: je     2141917
    0x2141352: lea    rbx,[rsp+0x90]
    0x214135a: jmp    21418f0
    0x214135f: nop
    0x2141360: lea    rdi,[rsp+0x28]
    0x2141365: call   1f691f0 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x214136a: mov    QWORD PTR [rsp+0x18],r14
    0x214136f: mov    rdi,r14
    0x2141372: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x2141377: mov    rdi,rax
    0x214137a: call   1e0ea10 <GameCore::Player::Units::Begin() const@plt>
    0x214137f: mov    QWORD PTR [rsp+0x90],rax
    0x2141387: jmp    21413a0
    0x2141389: nop    DWORD PTR [rax+0x0]
    0x2141390: lea    rbx,[rsp+0x90]
    0x2141398: mov    rdi,rbx
    0x214139b: call   1f4f740 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x21413a0: mov    rdi,QWORD PTR [rsp+0x18]
    0x21413a5: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x21413aa: mov    rdi,rax
    0x21413ad: call   1f92020 <GameCore::Player::Units::End() const@plt>
    0x21413b2: mov    QWORD PTR [rsp+0x78],rax
    0x21413b7: mov    rdi,rbx
    0x21413ba: lea    rsi,[rsp+0x78]
    0x21413bf: call   1f5b630 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x21413c4: test   al,al
    0x21413c6: je     21413f8
    0x21413c8: mov    rdi,rbx
    0x21413cb: call   1ee3800 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x21413d0: mov    rbx,rax
    0x21413d3: mov    rdi,r12
    0x21413d6: mov    rsi,rbx
    0x21413d9: call   1e30440 <GameCore::AI::InfluenceMap::ShouldIgnoreUnit(GameCore::Unit::Instance const&) const@plt>
    0x21413de: test   al,al
    0x21413e0: jne    2141390
    0x21413e2: mov    QWORD PTR [rsp+0x78],rbx
    0x21413e7: lea    rdi,[rsp+0x28]
    0x21413ec: lea    rsi,[rsp+0x78]
    0x21413f1: call   1f25cc0 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::Unit::Instance const*&&)@plt>
    0x21413f6: jmp    2141390
    0x21413f8: lea    rdi,[rsp+0x28]
    0x21413fd: call   1e95680 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2141402: mov    ebx,eax
    0x2141404: test   ebx,ebx
    0x2141406: mov    QWORD PTR [rsp+0xe8],rbp
    0x214140e: je     2141671
    0x2141414: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x2141419: mov    rdi,rax
    0x214141c: call   1e986e0 <GameCore::Game::Instance::IncrementGameStateLock()@plt>
    0x2141421: call   1f19e30 <GameCore::Formation::Movement::GetInstance()@plt>
    0x2141426: mov    rdi,rax
    0x2141429: call   1ef3600 <GameCore::Formation::Movement::GetMaxPathFinders() const@plt>
    0x214142e: cmp    eax,ebx
    0x2141430: cmovb  ebx,eax
    0x2141433: cmp    ebx,0x1
    0x2141436: ja     21414e2
    0x214143c: lea    rdi,[rsp+0x90]
    0x2141444: call   1f6f130 <GameCore::AI::UnitInfluenceJob::UnitInfluenceJob()@plt>
    0x2141449: mov    rdi,QWORD PTR [r12+0x98]
    0x2141451: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2141456: mov    ebx,eax
    0x2141458: mov    rdi,QWORD PTR [rsp+0x10]
    0x214145d: call   1f1a710 <FAutoVariable<Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::InfluenceMap>::edit()@plt>
    0x2141462: mov    rbp,rax
    0x2141465: mov    rdi,QWORD PTR [rsp+0x68]
    0x214146a: call   1f1a710 <FAutoVariable<Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::InfluenceMap>::edit()@plt>
    0x214146f: mov    QWORD PTR [rsp],0x0
    0x2141477: xor    ecx,ecx
    0x2141479: lea    rdi,[rsp+0x90]
    0x2141481: mov    esi,ebx
    0x2141483: lea    rbx,[rsp+0x28]
    0x2141488: mov    rdx,rbx
    0x214148b: mov    r8,rbp
    0x214148e: mov    r9,rax
    0x2141491: call   1e144d0 <GameCore::AI::UnitInfluenceJob::Intialize(GameCore::PlayerTypes, Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >*, Types::Vector<long, Types::LinearAlloc::Default<1u, 0u> >*, Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >*, Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >*, Platform::CriticalSection*)@plt>
    0x2141496: mov    rdi,rbx
    0x2141499: call   1e95680 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x214149e: test   eax,eax
    0x21414a0: je     21414d0
    0x21414a2: xor    ebx,ebx
    0x21414a4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21414b0: lea    rdi,[rsp+0x90]
    0x21414b8: mov    esi,ebx
    0x21414ba: call   1ececd0 <GameCore::AI::UnitInfluenceJob::ExecuteIndex(unsigned int)@plt>
    0x21414bf: add    ebx,0x1
    0x21414c2: lea    rdi,[rsp+0x28]
    0x21414c7: call   1e95680 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x21414cc: cmp    ebx,eax
    0x21414ce: jb     21414b0
    0x21414d0: lea    rdi,[rsp+0x90]
    0x21414d8: call   1e147b0 <Platform::Job::~Job()@plt>
    0x21414dd: jmp    2141664
    0x21414e2: lea    r14,[rsp+0x78]
    0x21414e7: mov    rdi,r14
    0x21414ea: call   1f73de0 <Types::Vector<long, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x21414ef: lea    rdi,[rsp+0x28]
    0x21414f4: call   1e95680 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x21414f9: mov    QWORD PTR [rsp+0x90],0x0
    0x2141505: mov    rdi,r14
    0x2141508: mov    esi,eax
    0x214150a: lea    rdx,[rsp+0x90]
    0x2141512: call   1e31450 <Types::Vector<long, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned int, long const&)@plt>
    0x2141517: lea    r14,[rsp+0x100]
    0x214151f: mov    rdi,r14
    0x2141522: call   1ea0770 <Types::Vector<GameCore::AI::UnitInfluenceJob, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2141527: mov    esi,ebx
    0x2141529: mov    rdi,r14
    0x214152c: call   1e11f00 <Types::Vector<GameCore::AI::UnitInfluenceJob, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned long)@plt>
    0x2141531: lea    rdi,[rsp+0x90]
    0x2141539: call   1ea85b0 <Platform::CriticalSection::CriticalSection()@plt>
    0x214153e: mov    QWORD PTR [rsp+0x48],r15
    0x2141543: mov    rdi,r14
    0x2141546: call   1ec75c0 <Types::Vector<GameCore::AI::UnitInfluenceJob, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x214154b: mov    rbx,rax
    0x214154e: mov    rdi,r14
    0x2141551: call   1f03660 <Types::Vector<GameCore::AI::UnitInfluenceJob, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2141556: mov    r14,rax
    0x2141559: cmp    rbx,r14
    0x214155c: je     21415b7
    0x214155e: xchg   ax,ax
    0x2141560: mov    rdi,QWORD PTR [r12+0x98]
    0x2141568: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x214156d: mov    r15d,eax
    0x2141570: mov    rdi,QWORD PTR [rsp+0x10]
    0x2141575: call   1f1a710 <FAutoVariable<Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::InfluenceMap>::edit()@plt>
    0x214157a: mov    rbp,rax
    0x214157d: mov    rdi,QWORD PTR [rsp+0x68]
    0x2141582: call   1f1a710 <FAutoVariable<Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::InfluenceMap>::edit()@plt>
    0x2141587: lea    rcx,[rsp+0x90]
    0x214158f: mov    QWORD PTR [rsp],rcx
    0x2141593: mov    rdi,rbx
    0x2141596: mov    esi,r15d
    0x2141599: lea    rdx,[rsp+0x28]
    0x214159e: lea    rcx,[rsp+0x78]
    0x21415a3: mov    r8,rbp
    0x21415a6: mov    r9,rax
    0x21415a9: call   1e144d0 <GameCore::AI::UnitInfluenceJob::Intialize(GameCore::PlayerTypes, Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >*, Types::Vector<long, Types::LinearAlloc::Default<1u, 0u> >*, Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >*, Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >*, Platform::CriticalSection*)@plt>
    0x21415ae: add    rbx,0x58
    0x21415b2: cmp    r14,rbx
    0x21415b5: jne    2141560
    0x21415b7: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x21415bc: mov    r15,QWORD PTR [rsp+0x48]
    0x21415c1: mov    rdi,rax
    0x21415c4: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x21415c9: mov    r14,rax
    0x21415cc: lea    rbx,[rsp+0x100]
    0x21415d4: mov    rdi,rbx
    0x21415d7: call   1f754b0 <Types::Vector<GameCore::AI::UnitInfluenceJob, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x21415dc: cmp    eax,0x2
    0x21415df: jb     2141616
    0x21415e1: mov    ebp,0x1
    0x21415e6: mov    rdi,rbx
    0x21415e9: mov    rsi,rbp
    0x21415ec: call   1e7abf0 <Types::Vector<GameCore::AI::UnitInfluenceJob, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x21415f1: mov    rdi,r14
    0x21415f4: mov    rsi,rax
    0x21415f7: lea    rdx,[rip+0xce9765]        # 2e2ad63 <typeinfo name for GameCore::Message::Slot<GameCore::AI::Homeland, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::Homeland*, void (GameCore::AI::Homeland::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0xb3>
    0x21415fe: call   1f5f3f0 <GameCore::AI::GlobalAi::SubmitJob(Platform::Job&, char const*)@plt>
    0x2141603: add    rbp,0x1
    0x2141607: mov    rdi,rbx
    0x214160a: call   1f754b0 <Types::Vector<GameCore::AI::UnitInfluenceJob, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x214160f: mov    eax,eax
    0x2141611: cmp    rbp,rax
    0x2141614: jb     21415e6
    0x2141616: mov    rdi,r14
    0x2141619: call   1f564d0 <GameCore::AI::GlobalAi::RunJobs()@plt>
    0x214161e: xor    esi,esi
    0x2141620: lea    rdi,[rsp+0x100]
    0x2141628: call   1e7abf0 <Types::Vector<GameCore::AI::UnitInfluenceJob, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x214162d: mov    rcx,QWORD PTR [rax]
    0x2141630: xor    esi,esi
    0x2141632: mov    rdi,rax
    0x2141635: call   QWORD PTR [rcx+0x10]
    0x2141638: mov    rdi,r14
    0x214163b: call   1f4b450 <GameCore::AI::GlobalAi::WaitForJobs()@plt>
    0x2141640: lea    rdi,[rsp+0x90]
    0x2141648: call   1e458f0 <Platform::CriticalSection::~CriticalSection()@plt>
    0x214164d: lea    rdi,[rsp+0x100]
    0x2141655: call   1dff280 <Types::Vector<GameCore::AI::UnitInfluenceJob, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x214165a: lea    rdi,[rsp+0x78]
    0x214165f: call   1f44b80 <Types::Vector<long, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2141664: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x2141669: mov    rdi,rax
    0x214166c: call   1e3d4f0 <GameCore::Game::Instance::DecrementGameStateLock()@plt>
    0x2141671: mov    QWORD PTR [rsp+0x48],r15
    0x2141676: lea    rbx,[rsp+0x28]
    0x214167b: mov    rdi,rbx
    0x214167e: call   1e76280 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2141683: mov    rbp,QWORD PTR [rsp+0x18]
    0x2141688: mov    rdi,rbp
    0x214168b: call   1e16f80 <GameCore::Player::Instance::GetDistricts() const@plt>
    0x2141690: mov    rdi,rax
    0x2141693: call   1e6ffc0 <GameCore::Player::Districts::Begin() const@plt>
    0x2141698: mov    QWORD PTR [rsp+0x90],rax
    0x21416a0: mov    rdi,rbp
    0x21416a3: call   1e16f80 <GameCore::Player::Instance::GetDistricts() const@plt>
    0x21416a8: mov    rdi,rax
    0x21416ab: call   1e65640 <GameCore::Player::Districts::End() const@plt>
    0x21416b0: mov    QWORD PTR [rsp+0x28],rax
    0x21416b5: lea    rdi,[rsp+0x90]
    0x21416bd: mov    rsi,rbx
    0x21416c0: mov    rbx,rdi
    0x21416c3: call   1f19e70 <RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x21416c8: test   al,al
    0x21416ca: je     21418d3
    0x21416d0: mov    rdi,rbx
    0x21416d3: call   1e339d0 <RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x21416d8: mov    rbx,rax
    0x21416db: mov    rdi,r12
    0x21416de: mov    rsi,rbx
    0x21416e1: call   1f24ef0 <GameCore::AI::InfluenceMap::ShouldIgnoreDistrict(GameCore::District::Instance const&) const@plt>
    0x21416e6: test   al,al
    0x21416e8: jne    2141892
    0x21416ee: mov    rdi,rbx
    0x21416f1: call   1fa72e0 <GameCore::District::Instance::GetPlot() const@plt>
    0x21416f6: mov    QWORD PTR [rsp+0x20],rax
    0x21416fb: xor    edx,edx
    0x21416fd: lea    r14,[rsp+0xf8]
    0x2141705: mov    rdi,r14
    0x2141708: mov    rsi,rbx
    0x214170b: call   1fabdd0 <GameCore::District::Instance::GetDefenseStrength(bool) const@plt>
    0x2141710: xor    esi,esi
    0x2141712: lea    rbp,[rsp+0x28]
    0x2141717: mov    rdi,rbp
    0x214171a: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x214171f: mov    rdi,r14
    0x2141722: mov    rsi,rbp
    0x2141725: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x214172a: test   al,al
    0x214172c: je     2141771
    0x214172e: xor    edx,edx
    0x2141730: lea    rbp,[rsp+0x28]
    0x2141735: mov    rdi,rbp
    0x2141738: mov    rsi,rbx
    0x214173b: call   1fabdd0 <GameCore::District::Instance::GetDefenseStrength(bool) const@plt>
    0x2141740: mov    rdi,rbp
    0x2141743: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2141748: mov    r14d,eax
    0x214174b: mov    rdi,QWORD PTR [rsp+0x10]
    0x2141750: call   1f1a710 <FAutoVariable<Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::InfluenceMap>::edit()@plt>
    0x2141755: mov    rbp,rax
    0x2141758: mov    rdi,QWORD PTR [rsp+0x20]
    0x214175d: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x2141762: movsxd rsi,eax
    0x2141765: mov    rdi,rbp
    0x2141768: call   1e14e90 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x214176d: add    WORD PTR [rax],r14w
    0x2141771: mov    rdi,rbx
    0x2141774: call   1f72090 <GameCore::District::Instance::CanAttack() const@plt>
    0x2141779: test   al,al
    0x214177b: je     2141860
    0x2141781: xor    edx,edx
    0x2141783: lea    rbp,[rsp+0x28]
    0x2141788: mov    rdi,rbp
    0x214178b: mov    rsi,rbx
    0x214178e: call   1e76b50 <GameCore::District::Instance::GetAttackStrength(bool) const@plt>
    0x2141793: mov    rdi,rbp
    0x2141796: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x214179b: mov    DWORD PTR [rsp+0x58],eax
    0x214179f: mov    rdi,rbx
    0x21417a2: call   1f497f0 <GameCore::District::Instance::GetAttackRange() const@plt>
    0x21417a7: mov    r15d,eax
    0x21417aa: neg    eax
    0x21417ac: mov    DWORD PTR [rsp+0x44],eax
    0x21417b0: cmp    r15d,eax
    0x21417b3: jl     2141892
    0x21417b9: mov    eax,r15d
    0x21417bc: not    eax
    0x21417be: mov    DWORD PTR [rsp+0x64],eax
    0x21417c2: mov    eax,DWORD PTR [rsp+0x44]
    0x21417c6: mov    ebp,eax
    0x21417c8: nop    DWORD PTR [rax+rax*1+0x0]
    0x21417d0: mov    r14d,DWORD PTR [rsp+0x64]
    0x21417d5: cmp    r15d,DWORD PTR [rsp+0x44]
    0x21417da: jl     214184c
    0x21417dc: nop    DWORD PTR [rax+0x0]
    0x21417e0: add    r14d,0x1
    0x21417e4: lea    rbx,[rsp+0x118]
    0x21417ec: mov    rdi,rbx
    0x21417ef: mov    rsi,QWORD PTR [rsp+0x20]
    0x21417f4: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x21417f9: mov    rdi,r13
    0x21417fc: mov    rsi,rbx
    0x21417ff: mov    edx,ebp
    0x2141801: mov    ecx,r14d
    0x2141804: mov    r8d,r15d
    0x2141807: call   1f786b0 <GameCore::Map::IInstance::GetPlotFromDeltaWithRangeCheck(GameCore::PlotCoord, int, int, int) const@plt>
    0x214180c: mov    r12,rax
    0x214180f: mov    eax,r14d
    0x2141812: or     eax,ebp
    0x2141814: je     2141847
    0x2141816: test   r12,r12
    0x2141819: je     2141847
    0x214181b: mov    rdi,QWORD PTR [rsp+0x10]
    0x2141820: call   1f1a710 <FAutoVariable<Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::InfluenceMap>::edit()@plt>
    0x2141825: mov    r13,rax
    0x2141828: mov    rdi,r12
    0x214182b: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x2141830: movsxd rsi,eax
    0x2141833: mov    rdi,r13
    0x2141836: mov    r13,QWORD PTR [rsp+0x70]
    0x214183b: call   1e14e90 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2141840: mov    ecx,DWORD PTR [rsp+0x58]
    0x2141844: add    WORD PTR [rax],cx
    0x2141847: cmp    r14d,r15d
    0x214184a: jl     21417e0
    0x214184c: lea    eax,[rbp+0x1]
    0x214184f: cmp    ebp,r15d
    0x2141852: mov    ebp,eax
    0x2141854: jl     21417d0
    0x214185a: jmp    2141892
    0x214185c: nop    DWORD PTR [rax+0x0]
    0x2141860: lea    rbx,[rsp+0x150]
    0x2141868: mov    rdi,rbx
    0x214186b: mov    rsi,QWORD PTR [rsp+0x50]
    0x2141870: call   2141cd0 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::function<GameCore::AI::InfluenceMap::UpdateInfluenceMap()::$_1, void>(GameCore::AI::InfluenceMap::UpdateInfluenceMap()::$_1)>
    0x2141875: mov    edx,0x1
    0x214187a: mov    rdi,r13
    0x214187d: mov    rsi,QWORD PTR [rsp+0x20]
    0x2141882: mov    rcx,rbx
    0x2141885: call   1e8b0a0 <GameCore::Map::IInstance::IterateRing(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<void (GameCore::Map::Plot::Instance const*)>) const@plt>
    0x214188a: mov    rdi,rbx
    0x214188d: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x2141892: lea    rbx,[rsp+0x90]
    0x214189a: mov    rdi,rbx
    0x214189d: call   1ee88e0 <RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x21418a2: mov    rdi,QWORD PTR [rsp+0x18]
    0x21418a7: call   1e16f80 <GameCore::Player::Instance::GetDistricts() const@plt>
    0x21418ac: mov    rdi,rax
    0x21418af: call   1e65640 <GameCore::Player::Districts::End() const@plt>
    0x21418b4: mov    QWORD PTR [rsp+0x28],rax
    0x21418b9: mov    rdi,rbx
    0x21418bc: lea    rsi,[rsp+0x28]
    0x21418c1: call   1f19e70 <RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x21418c6: test   al,al
    0x21418c8: mov    r12,QWORD PTR [rsp+0x50]
    0x21418cd: jne    21416d0
    0x21418d3: mov    r15,QWORD PTR [rsp+0x48]
    0x21418d8: mov    rbp,QWORD PTR [rsp+0xe8]
    0x21418e0: jmp    214190e
    0x21418e2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21418f0: mov    edi,DWORD PTR [r15]
    0x21418f3: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x21418f8: mov    r14,rax
    0x21418fb: mov    rdi,r12
    0x21418fe: mov    rsi,r14
    0x2141901: call   1f362d0 <GameCore::AI::InfluenceMap::ShouldIgnorePlayer(GameCore::Player::Instance const&) const@plt>
    0x2141906: test   al,al
    0x2141908: je     2141360
    0x214190e: add    r15,0x4
    0x2141912: cmp    r15,rbp
    0x2141915: jne    21418f0
    0x2141917: mov    rdi,QWORD PTR [r12+0x98]
    0x214191f: call   1e16f80 <GameCore::Player::Instance::GetDistricts() const@plt>
    0x2141924: mov    rbx,rax
    0x2141927: mov    rdi,rbx
    0x214192a: call   1e6ffc0 <GameCore::Player::Districts::Begin() const@plt>
    0x214192f: mov    QWORD PTR [rsp+0x28],rax
    0x2141934: mov    QWORD PTR [rsp+0x20],rbx
    0x2141939: mov    rdi,rbx
    0x214193c: call   1e65640 <GameCore::Player::Districts::End() const@plt>
    0x2141941: mov    QWORD PTR [rsp+0x90],rax
    0x2141949: lea    rdi,[rsp+0x28]
    0x214194e: lea    rsi,[rsp+0x90]
    0x2141956: call   1f19e70 <RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x214195b: test   al,al
    0x214195d: je     2141ac6
    0x2141963: lea    r14,[rsp+0x28]
    0x2141968: lea    r15,[rsp+0x90]
    0x2141970: mov    rdi,r14
    0x2141973: call   1e339d0 <RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x2141978: mov    rbx,rax
    0x214197b: mov    rdi,rbx
    0x214197e: call   1fa72e0 <GameCore::District::Instance::GetPlot() const@plt>
    0x2141983: mov    r12,rax
    0x2141986: xor    edx,edx
    0x2141988: lea    rbp,[rsp+0xf0]
    0x2141990: mov    rdi,rbp
    0x2141993: mov    rsi,rbx
    0x2141996: call   1fabdd0 <GameCore::District::Instance::GetDefenseStrength(bool) const@plt>
    0x214199b: xor    esi,esi
    0x214199d: mov    rdi,r15
    0x21419a0: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21419a5: mov    rdi,rbp
    0x21419a8: mov    rsi,r15
    0x21419ab: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x21419b0: test   al,al
    0x21419b2: je     21419d9
    0x21419b4: mov    rdi,QWORD PTR [rsp+0x10]
    0x21419b9: call   1f1a710 <FAutoVariable<Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::InfluenceMap>::edit()@plt>
    0x21419be: mov    rbp,rax
    0x21419c1: mov    rdi,r12
    0x21419c4: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x21419c9: movsxd rsi,eax
    0x21419cc: mov    rdi,rbp
    0x21419cf: call   1e14e90 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x21419d4: mov    WORD PTR [rax],0x0
    0x21419d9: mov    rdi,rbx
    0x21419dc: call   1f72090 <GameCore::District::Instance::CanAttack() const@plt>
    0x21419e1: test   al,al
    0x21419e3: je     2141a99
    0x21419e9: mov    QWORD PTR [rsp+0x58],r12
    0x21419ee: mov    r12,r15
    0x21419f1: mov    r15,r14
    0x21419f4: mov    rdi,rbx
    0x21419f7: call   1f9b530 <GameCore::District::Instance::GetLocation() const@plt>
    0x21419fc: mov    rbp,rax
    0x21419ff: xor    edx,edx
    0x2141a01: mov    rdi,r12
    0x2141a04: mov    rsi,rbx
    0x2141a07: call   1e76b50 <GameCore::District::Instance::GetAttackStrength(bool) const@plt>
    0x2141a0c: mov    rdi,r12
    0x2141a0f: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2141a14: mov    r13d,eax
    0x2141a17: mov    rdi,rbx
    0x2141a1a: call   1f497f0 <GameCore::District::Instance::GetAttackRange() const@plt>
    0x2141a1f: mov    DWORD PTR [rsp+0x18],eax
    0x2141a23: mov    rax,QWORD PTR [rsp+0x50]
    0x2141a28: mov    QWORD PTR [rsp+0x90],rax
    0x2141a30: mov    WORD PTR [rsp+0x98],r13w
    0x2141a39: mov    r13,QWORD PTR [rsp+0x70]
    0x2141a3e: lea    rdi,[rsp+0x9c]
    0x2141a46: mov    rsi,rbp
    0x2141a49: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2141a4e: lea    rbx,[rsp+0x180]
    0x2141a56: mov    rdi,rbx
    0x2141a59: mov    rbp,r12
    0x2141a5c: mov    rsi,r12
    0x2141a5f: call   2141cf0 <GameCore::AI::InfluenceMap::UpdateInfluenceMap()::$_2::$_2($_2 const&)>
    0x2141a64: lea    r14,[rsp+0x120]
    0x2141a6c: mov    rdi,r14
    0x2141a6f: mov    rsi,rbx
    0x2141a72: call   2141d10 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::function<GameCore::AI::InfluenceMap::UpdateInfluenceMap()::$_2, void>(GameCore::AI::InfluenceMap::UpdateInfluenceMap()::$_2)>
    0x2141a77: mov    rdi,r13
    0x2141a7a: mov    rsi,QWORD PTR [rsp+0x58]
    0x2141a7f: mov    edx,DWORD PTR [rsp+0x18]
    0x2141a83: mov    rcx,r14
    0x2141a86: call   1f7fbd0 <GameCore::Map::IInstance::IterateNeighbors(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<void (GameCore::Map::Plot::Instance const*)>) const@plt>
    0x2141a8b: mov    rdi,r14
    0x2141a8e: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x2141a93: mov    r14,r15
    0x2141a96: mov    r15,rbp
    0x2141a99: mov    rdi,r14
    0x2141a9c: call   1ee88e0 <RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x2141aa1: mov    rdi,QWORD PTR [rsp+0x20]
    0x2141aa6: call   1e65640 <GameCore::Player::Districts::End() const@plt>
    0x2141aab: mov    QWORD PTR [rsp+0x90],rax
    0x2141ab3: mov    rdi,r14
    0x2141ab6: mov    rsi,r15
    0x2141ab9: call   1f19e70 <RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x2141abe: test   al,al
    0x2141ac0: jne    2141970
    0x2141ac6: mov    eax,DWORD PTR [rsp+0x60]
    0x2141aca: test   eax,eax
    0x2141acc: jle    2141b35
    0x2141ace: mov    r14d,eax
    0x2141ad1: xor    ebx,ebx
    0x2141ad3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2141ae0: mov    rax,QWORD PTR [r13+0x0]
    0x2141ae4: mov    rdi,r13
    0x2141ae7: mov    esi,ebx
    0x2141ae9: call   QWORD PTR [rax+0x48]
    0x2141aec: mov    rdi,rax
    0x2141aef: call   1f76400 <GameCore::Map::Plot::Instance::GetFeatureType() const@plt>
    0x2141af4: mov    ebp,eax
    0x2141af6: cmp    ebp,0xffffffff
    0x2141af9: je     2141b2c
    0x2141afb: call   1e9cba0 <GameCore::Definitions::GetFeatureDefinitions()@plt>
    0x2141b00: mov    rdi,rax
    0x2141b03: mov    esi,ebp
    0x2141b05: call   1e7a770 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::At(unsigned int) const@plt>
    0x2141b0a: mov    rdi,rax
    0x2141b0d: call   1f09ba0 <GameCore::Definition::Feature::GetDangerValue() const@plt>
    0x2141b12: mov    ebp,eax
    0x2141b14: mov    rdi,QWORD PTR [rsp+0x10]
    0x2141b19: call   1f1a710 <FAutoVariable<Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::InfluenceMap>::edit()@plt>
    0x2141b1e: mov    rdi,rax
    0x2141b21: mov    rsi,rbx
    0x2141b24: call   1e14e90 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2141b29: add    WORD PTR [rax],bp
    0x2141b2c: add    rbx,0x1
    0x2141b30: cmp    r14,rbx
    0x2141b33: jne    2141ae0
    0x2141b35: add    rsp,0x198
    0x2141b3c: pop    rbx
    0x2141b3d: pop    r12
    0x2141b3f: pop    r13
    0x2141b41: pop    r14
    0x2141b43: pop    r15
    0x2141b45: pop    rbp
    0x2141b46: ret
    0x2141b47: mov    rbx,rax
    0x2141b4a: jmp    2141b9a
    0x2141b4c: mov    rbx,rax
    0x2141b4f: jmp    2141b9a
    0x2141b51: mov    rbx,rax
    0x2141b54: jmp    2141ba7
    0x2141b56: mov    rbx,rax
    0x2141b59: jmp    2141ba7
    0x2141b5b: jmp    2141bcf
    0x2141b5d: jmp    2141bcf
    0x2141b5f: jmp    2141b8a
    0x2141b61: jmp    2141b76
    0x2141b63: jmp    2141b8a
    0x2141b65: jmp    2141bcf
    0x2141b67: jmp    2141bcf
    0x2141b69: mov    rbx,rax
    0x2141b6c: lea    rdi,[rsp+0x150]
    0x2141b74: jmp    2141bbe
    0x2141b76: mov    rbx,rax
    0x2141b79: lea    rdi,[rsp+0x90]
    0x2141b81: call   1e147b0 <Platform::Job::~Job()@plt>
    0x2141b86: jmp    2141bd2
    0x2141b88: jmp    2141bcf
    0x2141b8a: mov    rbx,rax
    0x2141b8d: lea    rdi,[rsp+0x90]
    0x2141b95: call   1e458f0 <Platform::CriticalSection::~CriticalSection()@plt>
    0x2141b9a: lea    rdi,[rsp+0x100]
    0x2141ba2: call   1dff280 <Types::Vector<GameCore::AI::UnitInfluenceJob, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2141ba7: lea    rdi,[rsp+0x78]
    0x2141bac: call   1f44b80 <Types::Vector<long, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2141bb1: jmp    2141bd2
    0x2141bb3: mov    rbx,rax
    0x2141bb6: lea    rdi,[rsp+0x120]
    0x2141bbe: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x2141bc3: mov    rdi,rbx
    0x2141bc6: call   1f76d40 <_Unwind_Resume@plt>
    0x2141bcb: jmp    2141bcf
    0x2141bcd: jmp    2141bcf
    0x2141bcf: mov    rbx,rax
    0x2141bd2: lea    rdi,[rsp+0x28]
    0x2141bd7: call   1e76280 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2141bdc: mov    rdi,rbx
    0x2141bdf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2141230";
}
// XP2 pending 0x2141d50
uint GameCore::AI::InfluenceMap::NumCells() const {
    /* XP2 assembly
    0x2141d50: add    rdi,0xc0
    0x2141d57: jmp    1fad870 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    */
    throw "TODO: reconstruct 0x2141d50";
}
// XP2 pending 0x2141d60
int GameCore::AI::InfluenceMap::GetInfluence(int index) const {
    /* XP2 assembly
    0x2141d60: push   rbp
    0x2141d61: push   r14
    0x2141d63: push   rbx
    0x2141d64: mov    ebp,esi
    0x2141d66: mov    rbx,rdi
    0x2141d69: add    rbx,0xc0
    0x2141d70: mov    rdi,rbx
    0x2141d73: call   1fad870 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2141d78: xor    r14d,r14d
    0x2141d7b: test   ebp,ebp
    0x2141d7d: js     2141d9e
    0x2141d7f: test   eax,eax
    0x2141d81: je     2141d9e
    0x2141d83: mov    rdi,rbx
    0x2141d86: call   1fad870 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2141d8b: cmp    eax,ebp
    0x2141d8d: jbe    2141d9e
    0x2141d8f: movsxd rsi,ebp
    0x2141d92: mov    rdi,rbx
    0x2141d95: call   1f37ef0 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x2141d9a: movsx  r14d,WORD PTR [rax]
    0x2141d9e: mov    eax,r14d
    0x2141da1: pop    rbx
    0x2141da2: pop    r14
    0x2141da4: pop    rbp
    0x2141da5: ret
    */
    throw "TODO: reconstruct 0x2141d60";
}
// XP2 pending 0x2141db0
int GameCore::AI::InfluenceMap::GetInfluence(const GameCore::PlotCoord & plot) const {
    /* XP2 assembly
    0x2141db0: push   r14
    0x2141db2: push   rbx
    0x2141db3: push   rax
    0x2141db4: mov    rbx,rsi
    0x2141db7: mov    r14,rdi
    0x2141dba: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2141dbf: mov    rdi,rax
    0x2141dc2: mov    rsi,rbx
    0x2141dc5: call   1ebe460 <GameCore::Map::IInstance::GetPlotIndex(GameCore::PlotCoord const&) const@plt>
    0x2141dca: mov    rdi,r14
    0x2141dcd: mov    esi,eax
    0x2141dcf: add    rsp,0x8
    0x2141dd3: pop    rbx
    0x2141dd4: pop    r14
    0x2141dd6: jmp    1e13e10 <GameCore::AI::InfluenceMap::GetInfluence(int) const@plt>
    */
    throw "TODO: reconstruct 0x2141db0";
}
// XP2 pending 0x2141de0
int GameCore::AI::InfluenceMap::GetReligiousInfluence(int index) const {
    /* XP2 assembly
    0x2141de0: push   rbp
    0x2141de1: push   r14
    0x2141de3: push   rbx
    0x2141de4: mov    ebp,esi
    0x2141de6: mov    rbx,rdi
    0x2141de9: add    rbx,0xe8
    0x2141df0: mov    rdi,rbx
    0x2141df3: call   1fad870 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2141df8: xor    r14d,r14d
    0x2141dfb: test   ebp,ebp
    0x2141dfd: js     2141e1e
    0x2141dff: test   eax,eax
    0x2141e01: je     2141e1e
    0x2141e03: mov    rdi,rbx
    0x2141e06: call   1fad870 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2141e0b: cmp    eax,ebp
    0x2141e0d: jbe    2141e1e
    0x2141e0f: movsxd rsi,ebp
    0x2141e12: mov    rdi,rbx
    0x2141e15: call   1f37ef0 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x2141e1a: movsx  r14d,WORD PTR [rax]
    0x2141e1e: mov    eax,r14d
    0x2141e21: pop    rbx
    0x2141e22: pop    r14
    0x2141e24: pop    rbp
    0x2141e25: ret
    */
    throw "TODO: reconstruct 0x2141de0";
}
// XP2 pending 0x2141e30
const GameCore::Map::Plot::Instance * GameCore::AI::InfluenceMap::GetSafestMovePlotFor(GameCore::Unit::Instance * unit, GameCore::FixedPoint range, const GameCore::AI::InfluenceMap::LocationVector * excludedPlots, bool canSwap, GameCore::PlotCoord goal, int needMovesLeft) const {
    /* XP2 assembly
    0x2141e30: push   rbp
    0x2141e31: push   r15
    0x2141e33: push   r14
    0x2141e35: push   r13
    0x2141e37: push   r12
    0x2141e39: push   rbx
    0x2141e3a: sub    rsp,0xb8
    0x2141e41: mov    r14,r9
    0x2141e44: mov    DWORD PTR [rsp+0x94],r8d
    0x2141e4c: mov    QWORD PTR [rsp+0x20],rcx
    0x2141e51: mov    rbx,rsi
    0x2141e54: mov    QWORD PTR [rsp+0xa0],rdi
    0x2141e5c: lea    rdi,[rsp+0x58]
    0x2141e61: xor    ebp,ebp
    0x2141e63: xor    esi,esi
    0x2141e65: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2141e6a: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2141e6f: mov    r15,rax
    0x2141e72: mov    rdi,rbx
    0x2141e75: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x2141e7a: mov    r13,rax
    0x2141e7d: test   r13,r13
    0x2141e80: je     2142472
    0x2141e86: mov    QWORD PTR [rsp+0x70],r15
    0x2141e8b: mov    QWORD PTR [rsp+0x80],r14
    0x2141e93: mov    rdi,rbx
    0x2141e96: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2141e9b: lea    rdi,[rsp+0xb0]
    0x2141ea3: mov    rsi,rax
    0x2141ea6: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2141eab: call   1f055e0 <GameCore::Game::Fallout::Manager::Get()@plt>
    0x2141eb0: mov    QWORD PTR [rsp+0xa8],rax
    0x2141eb8: mov    QWORD PTR [rsp+0x68],rbx
    0x2141ebd: mov    rdi,rbx
    0x2141ec0: call   1f0a840 <GameCore::Unit::Instance::GetReligion() const@plt>
    0x2141ec5: mov    rdi,rax
    0x2141ec8: call   1fb8cd0 <GameCore::Unit::Religion::GetSpreadCharges() const@plt>
    0x2141ecd: mov    DWORD PTR [rsp+0x90],eax
    0x2141ed4: mov    rdi,r13
    0x2141ed7: call   1e47e90 <GameCore::AI::Planning::Instance::begin() const@plt>
    0x2141edc: mov    r12,rax
    0x2141edf: mov    rdi,r13
    0x2141ee2: call   1eb6950 <GameCore::AI::Planning::Instance::end() const@plt>
    0x2141ee7: mov    r15,rax
    0x2141eea: xor    eax,eax
    0x2141eec: cmp    r12,r15
    0x2141eef: je     2141f36
    0x2141ef1: mov    QWORD PTR [rsp+0x18],rax
    0x2141ef6: mov    r14d,DWORD PTR [rsp+0xf0]
    0x2141efe: mov    DWORD PTR [rsp+0x60],0xffffffff
    0x2141f06: xor    ebp,ebp
    0x2141f08: xor    eax,eax
    0x2141f0a: mov    QWORD PTR [rsp+0x38],rax
    0x2141f0f: xor    eax,eax
    0x2141f11: mov    QWORD PTR [rsp+0x88],rax
    0x2141f19: xor    eax,eax
    0x2141f1b: mov    QWORD PTR [rsp+0x40],rax
    0x2141f20: mov    DWORD PTR [rsp+0x10],0x0
    0x2141f28: xor    eax,eax
    0x2141f2a: mov    QWORD PTR [rsp+0x30],rax
    0x2141f2f: mov    rbx,QWORD PTR [rsp+0x20]
    0x2141f34: jmp    2141f70
    0x2141f36: mov    QWORD PTR [rsp+0x30],rax
    0x2141f3b: jmp    214246d
    0x2141f40: mov    r14,QWORD PTR [rsp+0x30]
    0x2141f45: mov    r8d,DWORD PTR [rsp+0x10]
    0x2141f4a: mov    rax,QWORD PTR [rsp+0x40]
    0x2141f4f: mov    esi,eax
    0x2141f51: mov    edi,ebx
    0x2141f53: mov    rax,QWORD PTR [rsp+0x38]
    0x2141f58: mov    edx,eax
    0x2141f5a: mov    ebp,ecx
    0x2141f5c: jmp    2142138
    0x2141f61: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2141f70: cmp    DWORD PTR [r12+0x8],0x1
    0x2141f76: ja     2142460
    0x2141f7c: test   rbx,rbx
    0x2141f7f: je     2141fe4
    0x2141f81: mov    r13,r15
    0x2141f84: mov    r15,rbp
    0x2141f87: mov    rdi,rbx
    0x2141f8a: call   1f78eb0 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2141f8f: mov    rbp,rax
    0x2141f92: mov    rdi,rbx
    0x2141f95: call   1e3acf0 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2141f9a: mov    rbx,rax
    0x2141f9d: cmp    rbp,rbx
    0x2141fa0: je     2141fc8
    0x2141fa2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2141fb0: mov    rdi,rbp
    0x2141fb3: mov    rsi,r12
    0x2141fb6: call   1f71b90 <GameCore::TPlotCoord2<int>::operator==(GameCore::TPlotCoord2<int> const&) const@plt>
    0x2141fbb: test   al,al
    0x2141fbd: jne    2141fc8
    0x2141fbf: add    rbp,0x8
    0x2141fc3: cmp    rbx,rbp
    0x2141fc6: jne    2141fb0
    0x2141fc8: mov    rbx,QWORD PTR [rsp+0x20]
    0x2141fcd: mov    rdi,rbx
    0x2141fd0: call   1e3acf0 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2141fd5: cmp    rbp,rax
    0x2141fd8: mov    rbp,r15
    0x2141fdb: mov    r15,r13
    0x2141fde: jne    2142460
    0x2141fe4: lea    r13,[r12+0xc]
    0x2141fe9: lea    rbx,[rsp+0x98]
    0x2141ff1: mov    rdi,rbx
    0x2141ff4: mov    esi,r14d
    0x2141ff7: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2141ffc: mov    rdi,r13
    0x2141fff: mov    rsi,rbx
    0x2142002: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x2142007: test   al,al
    0x2142009: je     2142015
    0x214200b: mov    rbx,QWORD PTR [rsp+0x20]
    0x2142010: jmp    2142460
    0x2142015: mov    rbx,QWORD PTR [rsp+0x70]
    0x214201a: mov    rax,QWORD PTR [rbx]
    0x214201d: mov    rdi,rbx
    0x2142020: mov    rsi,r12
    0x2142023: call   QWORD PTR [rax+0x78]
    0x2142026: mov    r14,rax
    0x2142029: mov    rdi,r14
    0x214202c: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x2142031: mov    rdi,QWORD PTR [rsp+0xa8]
    0x2142039: mov    esi,eax
    0x214203b: call   1f49cf0 <GameCore::Game::Fallout::Manager::HasFallout(int) const@plt>
    0x2142040: test   al,al
    0x2142042: je     2142056
    0x2142044: mov    r14d,DWORD PTR [rsp+0xf0]
    0x214204c: mov    rbx,QWORD PTR [rsp+0x20]
    0x2142051: jmp    2142460
    0x2142056: mov    QWORD PTR [rsp+0x48],rbp
    0x214205b: mov    rax,QWORD PTR [r14]
    0x214205e: mov    rdi,r14
    0x2142061: call   QWORD PTR [rax+0x38]
    0x2142064: lea    rbp,[rsp+0x98]
    0x214206c: mov    rdi,rbp
    0x214206f: mov    rsi,rax
    0x2142072: call   1f2e3f0 <GameCore::Map::Plot::CityAttributes::GetWorkingCity() const@plt>
    0x2142077: mov    rdi,rbp
    0x214207a: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x214207f: mov    DWORD PTR [rsp+0x54],eax
    0x2142083: mov    rax,QWORD PTR [r14]
    0x2142086: mov    rdi,r14
    0x2142089: call   QWORD PTR [rax+0x38]
    0x214208c: mov    rdi,rax
    0x214208f: call   1f985f0 <GameCore::Map::Plot::CityAttributes::GetDistrictType() const@plt>
    0x2142094: mov    DWORD PTR [rsp+0xc],eax
    0x2142098: mov    rax,QWORD PTR [rbx]
    0x214209b: mov    rdi,rbx
    0x214209e: call   QWORD PTR [rax+0xc0]
    0x21420a4: mov    rbp,rax
    0x21420a7: mov    rbx,QWORD PTR [rsp+0x68]
    0x21420ac: mov    rdi,rbx
    0x21420af: call   1ebee30 <GameCore::Unit::IInstance::GetLocationLayer() const@plt>
    0x21420b4: mov    rdi,rbp
    0x21420b7: mov    rsi,r12
    0x21420ba: mov    edx,eax
    0x21420bc: call   1e3c3f0 <GameCore::Map::UnitContainer::GetUnits(GameCore::PlotCoord const&, unsigned int) const@plt>
    0x21420c1: mov    rbp,rax
    0x21420c4: mov    BYTE PTR [rsp+0x17],0x0
    0x21420c9: cmp    BYTE PTR [rsp+0x94],0x0
    0x21420d1: jne    21420ec
    0x21420d3: mov    rdi,rbx
    0x21420d6: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x21420db: xor    edx,edx
    0x21420dd: mov    rdi,rax
    0x21420e0: mov    rsi,rbp
    0x21420e3: call   1f60130 <GameCore::Unit::Placement::GetFriendlyUnitsOfTypeCount(GameCore::Formation::Instance const*, GameCore::Map::ComponentIDFixedVector const&, bool)@plt>
    0x21420e8: test   eax,eax
    0x21420ea: jne    214210f
    0x21420ec: mov    rdi,rbx
    0x21420ef: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x21420f4: mov    rdi,rax
    0x21420f7: mov    rsi,rbp
    0x21420fa: lea    rdx,[rsp+0x17]
    0x21420ff: call   1f4f6a0 <GameCore::Unit::Placement::HasVisibleEnemyUnit(GameCore::Formation::Instance const*, GameCore::Map::ComponentIDFixedVector const&, bool*)@plt>
    0x2142104: cmp    BYTE PTR [rsp+0x17],0x0
    0x2142109: je     2142149
    0x214210b: test   al,al
    0x214210d: je     2142149
    0x214210f: mov    r14,QWORD PTR [rsp+0x30]
    0x2142114: mov    r8d,DWORD PTR [rsp+0x10]
    0x2142119: mov    rax,QWORD PTR [rsp+0x40]
    0x214211e: mov    esi,eax
    0x2142120: mov    rax,QWORD PTR [rsp+0x88]
    0x2142128: mov    edi,eax
    0x214212a: mov    rax,QWORD PTR [rsp+0x38]
    0x214212f: mov    edx,eax
    0x2142131: mov    rax,QWORD PTR [rsp+0x48]
    0x2142136: mov    ebp,eax
    0x2142138: mov    rax,QWORD PTR [rsp+0x18]
    0x214213d: mov    ecx,eax
    0x214213f: mov    rbx,QWORD PTR [rsp+0x20]
    0x2142144: jmp    2142422
    0x2142149: mov    rdi,r14
    0x214214c: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x2142151: mov    rbx,QWORD PTR [rsp+0xa0]
    0x2142159: mov    rdi,rbx
    0x214215c: mov    esi,eax
    0x214215e: call   1e13e10 <GameCore::AI::InfluenceMap::GetInfluence(int) const@plt>
    0x2142163: mov    ecx,eax
    0x2142165: cmp    DWORD PTR [rsp+0x90],0x0
    0x214216d: jle    2142187
    0x214216f: mov    rdi,r14
    0x2142172: mov    ebp,ecx
    0x2142174: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x2142179: mov    rdi,rbx
    0x214217c: mov    esi,eax
    0x214217e: call   1f20900 <GameCore::AI::InfluenceMap::GetReligiousInfluence(int) const@plt>
    0x2142183: mov    ecx,ebp
    0x2142185: add    ecx,eax
    0x2142187: mov    ebp,DWORD PTR [rsp+0xc]
    0x214218b: mov    DWORD PTR [rsp+0xc],ecx
    0x214218f: test   ecx,ecx
    0x2142191: setle  bl
    0x2142194: mov    rdi,QWORD PTR [rsp+0x68]
    0x2142199: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x214219e: xor    ecx,ecx
    0x21421a0: cmp    ebp,0xffffffff
    0x21421a3: mov    BYTE PTR [rsp+0x2f],bl
    0x21421a7: je     21421db
    0x21421a9: cmp    DWORD PTR [rsp+0x54],eax
    0x21421ad: jne    21421db
    0x21421af: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x21421b4: mov    rdi,rax
    0x21421b7: mov    esi,ebp
    0x21421b9: call   1ecc450 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::At(unsigned int) const@plt>
    0x21421be: lea    rbx,[rsp+0x98]
    0x21421c6: mov    rdi,rbx
    0x21421c9: mov    rsi,rax
    0x21421cc: call   1ed93b0 <GameCore::Definition::District::GetHitPoints() const@plt>
    0x21421d1: mov    rdi,rbx
    0x21421d4: call   1fac600 <GameCore::Optional<int>::IsValid() const@plt>
    0x21421d9: mov    ecx,eax
    0x21421db: mov    DWORD PTR [rsp+0x54],ecx
    0x21421df: mov    rdi,r14
    0x21421e2: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x21421e7: mov    ebp,eax
    0x21421e9: mov    rbx,QWORD PTR [rsp+0x68]
    0x21421ee: mov    rdi,rbx
    0x21421f1: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x21421f6: mov    DWORD PTR [rsp+0x7c],ebp
    0x21421fa: cmp    ebp,eax
    0x21421fc: mov    ebp,eax
    0x21421fe: sete   BYTE PTR [rsp+0x16]
    0x2142203: mov    rdi,r14
    0x2142206: call   1fb9660 <GameCore::Map::Plot::Instance::IsWater() const@plt>
    0x214220b: mov    BYTE PTR [rsp+0xb],al
    0x214220f: mov    rdi,rbx
    0x2142212: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2142217: mov    rdi,QWORD PTR [rsp+0x70]
    0x214221c: mov    rsi,rax
    0x214221f: mov    rdx,r12
    0x2142222: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x2142227: mov    DWORD PTR [rsp+0x64],eax
    0x214222b: cmp    QWORD PTR [rsp+0x30],0x0
    0x2142231: mov    rbx,QWORD PTR [rsp+0x88]
    0x2142239: je     21423cd
    0x214223f: test   BYTE PTR [rsp+0x40],0x1
    0x2142244: jne    214225d
    0x2142246: mov    esi,0x1
    0x214224b: mov    rdi,QWORD PTR [rsp+0x68]
    0x2142250: call   1f0cb90 <GameCore::Unit::Instance::GetCombat(bool) const@plt>
    0x2142255: test   eax,eax
    0x2142257: je     21422f6
    0x214225d: cmp    BYTE PTR [rsp+0x54],0x0
    0x2142262: je     2142280
    0x2142264: test   bl,0x1
    0x2142267: je     21423cd
    0x214226d: mov    eax,DWORD PTR [rsp+0xc]
    0x2142271: cmp    eax,DWORD PTR [rsp+0x18]
    0x2142275: jge    2142327
    0x214227b: jmp    21423cd
    0x2142280: test   bl,0x1
    0x2142283: jne    21422aa
    0x2142285: cmp    DWORD PTR [rsp+0xc],0x0
    0x214228a: jg     21422aa
    0x214228c: test   BYTE PTR [rsp+0x48],0x1
    0x2142291: je     21423cd
    0x2142297: test   BYTE PTR [rsp+0x38],0x1
    0x214229c: jne    21422e0
    0x214229e: cmp    DWORD PTR [rsp+0x7c],ebp
    0x21422a2: je     21423cd
    0x21422a8: jmp    21422e0
    0x21422aa: cmp    DWORD PTR [rsp+0x7c],ebp
    0x21422ae: jne    214233f
    0x21422b4: mov    rcx,QWORD PTR [rsp+0x48]
    0x21422b9: mov    eax,ecx
    0x21422bb: or     al,bl
    0x21422bd: test   al,0x1
    0x21422bf: jne    2141f40
    0x21422c5: test   BYTE PTR [rsp+0x38],0x1
    0x21422ca: je     21423cd
    0x21422d0: mov    eax,DWORD PTR [rsp+0xc]
    0x21422d4: cmp    eax,DWORD PTR [rsp+0x18]
    0x21422d8: jl     21423cd
    0x21422de: jne    2142327
    0x21422e0: mov    rdi,r13
    0x21422e3: lea    rsi,[rsp+0x58]
    0x21422e8: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x21422ed: test   al,al
    0x21422ef: je     2142327
    0x21422f1: jmp    21423cd
    0x21422f6: mov    rdi,QWORD PTR [rsp+0x68]
    0x21422fb: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x2142300: mov    rdi,rax
    0x2142303: call   1f05c80 <GameCore::Formation::Instance::GetUnitCount() const@plt>
    0x2142308: cmp    DWORD PTR [rsp+0xc],0x0
    0x214230d: jle    214225d
    0x2142313: cmp    BYTE PTR [rsp+0xb],0x0
    0x2142318: je     214225d
    0x214231e: cmp    eax,0x1
    0x2142321: jne    214225d
    0x2142327: mov    r14,QWORD PTR [rsp+0x30]
    0x214232c: mov    r8d,DWORD PTR [rsp+0x10]
    0x2142331: mov    rax,QWORD PTR [rsp+0x40]
    0x2142336: mov    esi,eax
    0x2142338: mov    edi,ebx
    0x214233a: jmp    214212a
    0x214233f: mov    rdi,QWORD PTR [rsp+0x80]
    0x2142347: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x214234c: test   al,al
    0x214234e: je     21423a7
    0x2142350: cmp    DWORD PTR [rsp+0x60],0x0
    0x2142355: js     2142372
    0x2142357: mov    rdi,QWORD PTR [rsp+0x70]
    0x214235c: mov    rsi,r12
    0x214235f: mov    rdx,QWORD PTR [rsp+0x80]
    0x2142367: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x214236c: cmp    eax,DWORD PTR [rsp+0x60]
    0x2142370: jge    21423a7
    0x2142372: xor    esi,esi
    0x2142374: mov    rdi,QWORD PTR [rsp+0x68]
    0x2142379: call   1f0cb90 <GameCore::Unit::Instance::GetCombat(bool) const@plt>
    0x214237e: test   eax,eax
    0x2142380: jg     21423cd
    0x2142382: mov    rdi,QWORD PTR [rsp+0x70]
    0x2142387: mov    rsi,r12
    0x214238a: mov    rdx,QWORD PTR [rsp+0x80]
    0x2142392: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x2142397: mov    ecx,DWORD PTR [rsp+0xc]
    0x214239b: cmp    ecx,DWORD PTR [rsp+0x18]
    0x214239f: jl     21423cd
    0x21423a1: test   eax,eax
    0x21423a3: jle    21423b1
    0x21423a5: jmp    21423cd
    0x21423a7: mov    eax,DWORD PTR [rsp+0xc]
    0x21423ab: cmp    eax,DWORD PTR [rsp+0x18]
    0x21423af: jl     21423cd
    0x21423b1: mov    eax,DWORD PTR [rsp+0xc]
    0x21423b5: cmp    eax,DWORD PTR [rsp+0x18]
    0x21423b9: jne    2142327
    0x21423bf: mov    eax,DWORD PTR [rsp+0x64]
    0x21423c3: cmp    eax,DWORD PTR [rsp+0x10]
    0x21423c7: jle    2142327
    0x21423cd: lea    rdi,[rsp+0x58]
    0x21423d2: mov    rsi,r13
    0x21423d5: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x21423da: mov    rbx,QWORD PTR [rsp+0x80]
    0x21423e2: mov    rdi,rbx
    0x21423e5: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x21423ea: test   al,al
    0x21423ec: mov    bpl,BYTE PTR [rsp+0x2f]
    0x21423f1: je     2142407
    0x21423f3: mov    rdi,QWORD PTR [rsp+0x70]
    0x21423f8: mov    rsi,r12
    0x21423fb: mov    rdx,rbx
    0x21423fe: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x2142403: mov    DWORD PTR [rsp+0x60],eax
    0x2142407: mov    rbx,QWORD PTR [rsp+0x20]
    0x214240c: mov    ecx,DWORD PTR [rsp+0xc]
    0x2142410: mov    edi,DWORD PTR [rsp+0x54]
    0x2142414: mov    sil,BYTE PTR [rsp+0xb]
    0x2142419: mov    r8d,DWORD PTR [rsp+0x64]
    0x214241e: mov    dl,BYTE PTR [rsp+0x16]
    0x2142422: mov    QWORD PTR [rsp+0x30],r14
    0x2142427: mov    DWORD PTR [rsp+0x10],r8d
    0x214242c: mov    eax,esi
    0x214242e: mov    QWORD PTR [rsp+0x40],rax
    0x2142433: mov    eax,edi
    0x2142435: mov    QWORD PTR [rsp+0x88],rax
    0x214243d: mov    eax,edx
    0x214243f: mov    QWORD PTR [rsp+0x38],rax
    0x2142444: mov    eax,ecx
    0x2142446: mov    QWORD PTR [rsp+0x18],rax
    0x214244b: mov    r14d,DWORD PTR [rsp+0xf0]
    0x2142453: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2142460: add    r12,0x10
    0x2142464: cmp    r12,r15
    0x2142467: jne    2141f70
    0x214246d: mov    rbp,QWORD PTR [rsp+0x30]
    0x2142472: mov    rax,rbp
    0x2142475: add    rsp,0xb8
    0x214247c: pop    rbx
    0x214247d: pop    r12
    0x214247f: pop    r13
    0x2142481: pop    r14
    0x2142483: pop    r15
    0x2142485: pop    rbp
    0x2142486: ret
    */
    throw "TODO: reconstruct 0x2141e30";
}
// XP2 pending 0x2708950
const short * GameCore::AI::InfluenceMap::front() const {
    /* XP2 assembly
    0x2708950: add    rdi,0xc0
    0x2708957: jmp    1eee6f0 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::data() const@plt>
    */
    throw "TODO: reconstruct 0x2708950";
}
// XP2 pending 0x21411b0
void GameCore::AI::InfluenceMap::Allocate() {
    /* XP2 assembly
    0x21411b0: push   rbp
    0x21411b1: push   rbx
    0x21411b2: push   rax
    0x21411b3: mov    rbx,rdi
    0x21411b6: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x21411bb: test   rax,rax
    0x21411be: je     214121a
    0x21411c0: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x21411c5: mov    rdi,rax
    0x21411c8: call   1f5e000 <GameCore::Map::IInstance::GetPlotCount() const@plt>
    0x21411cd: mov    ebp,eax
    0x21411cf: test   ebp,ebp
    0x21411d1: jle    214121a
    0x21411d3: lea    rdi,[rbx+0xb0]
    0x21411da: call   1f1a710 <FAutoVariable<Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::InfluenceMap>::edit()@plt>
    0x21411df: mov    WORD PTR [rsp+0x6],0x0
    0x21411e6: lea    rdx,[rsp+0x6]
    0x21411eb: mov    rdi,rax
    0x21411ee: mov    esi,ebp
    0x21411f0: call   1e90a10 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, short const&)@plt>
    0x21411f5: add    rbx,0xd8
    0x21411fc: mov    rdi,rbx
    0x21411ff: call   1f1a710 <FAutoVariable<Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::InfluenceMap>::edit()@plt>
    0x2141204: mov    WORD PTR [rsp+0x4],0x0
    0x214120b: lea    rdx,[rsp+0x4]
    0x2141210: mov    rdi,rax
    0x2141213: mov    esi,ebp
    0x2141215: call   1e90a10 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, short const&)@plt>
    0x214121a: add    rsp,0x8
    0x214121e: pop    rbx
    0x214121f: pop    rbp
    0x2141220: ret
    */
    throw "TODO: reconstruct 0x21411b0";
}
// XP2 pending 0x2141bf0
bool GameCore::AI::InfluenceMap::ShouldIgnorePlayer(const GameCore::Player::Instance & player) const {
    /* XP2 assembly
    0x2141bf0: push   rbx
    0x2141bf1: mov    rbx,rsi
    0x2141bf4: mov    rdi,QWORD PTR [rdi+0x98]
    0x2141bfb: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2141c00: mov    rdi,rbx
    0x2141c03: mov    esi,eax
    0x2141c05: call   1f09ab0 <GameCore::Player::Instance::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x2141c0a: xor    al,0x1
    0x2141c0c: pop    rbx
    0x2141c0d: ret
    */
    throw "TODO: reconstruct 0x2141bf0";
}
// XP2 pending 0x2141c10
bool GameCore::AI::InfluenceMap::ShouldIgnoreUnit(const GameCore::Unit::Instance & unit) const {
    /* XP2 assembly
    0x2141c10: push   r14
    0x2141c12: push   rbx
    0x2141c13: push   rax
    0x2141c14: mov    rbx,rsi
    0x2141c17: mov    rdi,QWORD PTR [rdi+0x98]
    0x2141c1e: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2141c23: mov    edi,eax
    0x2141c25: call   1e0fe80 <GameCore::Context::Globals::GetPlayerVisibility(GameCore::PlayerTypes)@plt>
    0x2141c2a: mov    r14,rax
    0x2141c2d: mov    rdi,rbx
    0x2141c30: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x2141c35: test   al,al
    0x2141c37: jne    2141c6c
    0x2141c39: mov    rdi,rbx
    0x2141c3c: call   1e094b0 <GameCore::Unit::Instance::IsCombat() const@plt>
    0x2141c41: test   al,al
    0x2141c43: je     2141c6c
    0x2141c45: mov    rdi,rbx
    0x2141c48: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2141c4d: mov    rdi,rax
    0x2141c50: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x2141c55: test   al,al
    0x2141c57: je     2141c6c
    0x2141c59: mov    rdi,r14
    0x2141c5c: mov    rsi,rbx
    0x2141c5f: call   1e6a4f0 <GameCore::Map::Player::Visibility::Instance::IsVisible(GameCore::Unit::Instance const*) const@plt>
    0x2141c64: test   al,al
    0x2141c66: je     2141c6c
    0x2141c68: xor    eax,eax
    0x2141c6a: jmp    2141c6e
    0x2141c6c: mov    al,0x1
    0x2141c6e: add    rsp,0x8
    0x2141c72: pop    rbx
    0x2141c73: pop    r14
    0x2141c75: ret
    */
    throw "TODO: reconstruct 0x2141c10";
}
// XP2 pending 0x2142490
bool GameCore::AI::InfluenceMap::ShouldIgnoreCity(const GameCore::City::Instance & city) const {
    /* XP2 assembly
    0x2142490: push   r14
    0x2142492: push   rbx
    0x2142493: push   rax
    0x2142494: mov    r14,rsi
    0x2142497: mov    rdi,QWORD PTR [rdi+0x98]
    0x214249e: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21424a3: mov    edi,eax
    0x21424a5: call   1e0fe80 <GameCore::Context::Globals::GetPlayerVisibility(GameCore::PlayerTypes)@plt>
    0x21424aa: mov    rbx,rax
    0x21424ad: mov    rdi,r14
    0x21424b0: call   1f8bf40 <GameCore::City::IInstance::GetPlot() const@plt>
    0x21424b5: mov    rdi,rax
    0x21424b8: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x21424bd: mov    rdi,rbx
    0x21424c0: mov    esi,eax
    0x21424c2: call   1e6db60 <GameCore::Map::Player::Visibility::Instance::IsVisible(unsigned int) const@plt>
    0x21424c7: xor    al,0x1
    0x21424c9: add    rsp,0x8
    0x21424cd: pop    rbx
    0x21424ce: pop    r14
    0x21424d0: ret
    */
    throw "TODO: reconstruct 0x2142490";
}
// XP2 pending 0x2141c80
bool GameCore::AI::InfluenceMap::ShouldIgnoreDistrict(const GameCore::District::Instance & district) const {
    /* XP2 assembly
    0x2141c80: push   r14
    0x2141c82: push   rbx
    0x2141c83: push   rax
    0x2141c84: mov    r14,rsi
    0x2141c87: mov    rdi,QWORD PTR [rdi+0x98]
    0x2141c8e: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2141c93: mov    edi,eax
    0x2141c95: call   1e0fe80 <GameCore::Context::Globals::GetPlayerVisibility(GameCore::PlayerTypes)@plt>
    0x2141c9a: mov    rbx,rax
    0x2141c9d: mov    rdi,r14
    0x2141ca0: call   1fa72e0 <GameCore::District::Instance::GetPlot() const@plt>
    0x2141ca5: mov    rdi,rax
    0x2141ca8: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x2141cad: mov    rdi,rbx
    0x2141cb0: mov    esi,eax
    0x2141cb2: call   1e6db60 <GameCore::Map::Player::Visibility::Instance::IsVisible(unsigned int) const@plt>
    0x2141cb7: xor    al,0x1
    0x2141cb9: add    rsp,0x8
    0x2141cbd: pop    rbx
    0x2141cbe: pop    r14
    0x2141cc0: ret
    */
    throw "TODO: reconstruct 0x2141c80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::UnitInfluenceJob
// XP2 pending 0x21434a0
GameCore::AI::UnitInfluenceJob::~UnitInfluenceJob() {
    /* XP2 assembly
    0x21434a0: push   rbx
    0x21434a1: mov    rbx,rdi
    0x21434a4: call   1e147b0 <Platform::Job::~Job()@plt>
    0x21434a9: mov    rdi,rbx
    0x21434ac: pop    rbx
    0x21434ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x21434a0";
}
// XP2 pending 0x2145220
GameCore::AI::UnitInfluenceJob::UnitInfluenceJob(GameCore::AI::UnitInfluenceJob &&) {
    /* XP2 assembly
    0x2145220: push   r14
    0x2145222: push   rbx
    0x2145223: push   rax
    0x2145224: mov    r14,rsi
    0x2145227: mov    rbx,rdi
    0x214522a: call   1ea7950 <Platform::Job::Job(Platform::Job const&)@plt>
    0x214522f: mov    rax,QWORD PTR [rip+0x19d2eda]        # 3b18110 <vtable for GameCore::AI::UnitInfluenceJob+0xfaa08>
    0x2145236: add    rax,0x10
    0x214523a: mov    QWORD PTR [rbx],rax
    0x214523d: movups xmm0,XMMWORD PTR [r14+0x28]
    0x2145242: movups xmm1,XMMWORD PTR [r14+0x38]
    0x2145247: movups xmm2,XMMWORD PTR [r14+0x48]
    0x214524c: movups XMMWORD PTR [rbx+0x48],xmm2
    0x2145250: movups XMMWORD PTR [rbx+0x38],xmm1
    0x2145254: movups XMMWORD PTR [rbx+0x28],xmm0
    0x2145258: add    rsp,0x8
    0x214525c: pop    rbx
    0x214525d: pop    r14
    0x214525f: ret
    */
    throw "TODO: reconstruct 0x2145220";
}
// XP2 pending 0x2142af0
GameCore::AI::UnitInfluenceJob::UnitInfluenceJob() {
    /* XP2 assembly
    0x2142af0: push   rbx
    0x2142af1: mov    rbx,rdi
    0x2142af4: call   1f4b010 <Platform::Job::Job()@plt>
    0x2142af9: mov    rax,QWORD PTR [rip+0x19d5610]        # 3b18110 <vtable for GameCore::AI::UnitInfluenceJob+0xfaa08>
    0x2142b00: add    rax,0x10
    0x2142b04: mov    QWORD PTR [rbx],rax
    0x2142b07: mov    QWORD PTR [rbx+0x50],0x0
    0x2142b0f: xorps  xmm0,xmm0
    0x2142b12: movups XMMWORD PTR [rbx+0x30],xmm0
    0x2142b16: mov    QWORD PTR [rbx+0x40],0x0
    0x2142b1e: pop    rbx
    0x2142b1f: ret
    */
    throw "TODO: reconstruct 0x2142af0";
}
// XP2 pending 0x2142b20
void GameCore::AI::UnitInfluenceJob::Intialize(GameCore::PlayerTypes eForPlayer, GameCore::AI::UnitVector * paUnits, GameCore::AI::AvailableUnitsVector * paAvailableUnits, GameCore::AI::InfluenceVector * paInfluence, GameCore::AI::InfluenceVector * paReligiousInfluence, Platform::CriticalSection * pkInfluenceLock) {
    /* XP2 assembly
    0x2142b20: mov    rax,QWORD PTR [rsp+0x8]
    0x2142b25: mov    DWORD PTR [rdi+0x28],esi
    0x2142b28: mov    QWORD PTR [rdi+0x30],rdx
    0x2142b2c: mov    QWORD PTR [rdi+0x38],rcx
    0x2142b30: mov    QWORD PTR [rdi+0x40],r8
    0x2142b34: mov    QWORD PTR [rdi+0x48],r9
    0x2142b38: mov    QWORD PTR [rdi+0x50],rax
    0x2142b3c: ret
    */
    throw "TODO: reconstruct 0x2142b20";
}
// XP2 pending 0x21434c0
void GameCore::AI::UnitInfluenceJob::Execute(const uint32 nThreadID) {
    /* XP2 assembly
    0x21434c0: push   r15
    0x21434c2: push   r14
    0x21434c4: push   rbx
    0x21434c5: mov    r14,rdi
    0x21434c8: mov    rdi,QWORD PTR [r14+0x38]
    0x21434cc: call   1f02930 <Types::Vector<long, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x21434d1: test   eax,eax
    0x21434d3: je     2143512
    0x21434d5: mov    r15d,eax
    0x21434d8: xor    ebx,ebx
    0x21434da: nop    WORD PTR [rax+rax*1+0x0]
    0x21434e0: mov    rdi,QWORD PTR [r14+0x38]
    0x21434e4: mov    rsi,rbx
    0x21434e7: call   1f0d830 <Types::Vector<long, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long)@plt>
    0x21434ec: mov    esi,0x1
    0x21434f1: xor    edx,edx
    0x21434f3: mov    rdi,rax
    0x21434f6: call   1e98080 <_InterlockedCompareExchange@plt>
    0x21434fb: test   eax,eax
    0x21434fd: jne    2143509
    0x21434ff: mov    rdi,r14
    0x2143502: mov    esi,ebx
    0x2143504: call   1ececd0 <GameCore::AI::UnitInfluenceJob::ExecuteIndex(unsigned int)@plt>
    0x2143509: add    rbx,0x1
    0x214350d: cmp    r15,rbx
    0x2143510: jne    21434e0
    0x2143512: pop    rbx
    0x2143513: pop    r14
    0x2143515: pop    r15
    0x2143517: ret
    */
    throw "TODO: reconstruct 0x21434c0";
}
// XP2 pending 0x2142b40
void GameCore::AI::UnitInfluenceJob::ExecuteIndex(uint uiIndex) {
    /* XP2 assembly
    0x2142b40: push   rbp
    0x2142b41: push   r15
    0x2142b43: push   r14
    0x2142b45: push   r13
    0x2142b47: push   r12
    0x2142b49: push   rbx
    0x2142b4a: sub    rsp,0xd8
    0x2142b51: mov    r13,rdi
    0x2142b54: mov    rdi,QWORD PTR [r13+0x30]
    0x2142b58: mov    esi,esi
    0x2142b5a: call   1e48980 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long)@plt>
    0x2142b5f: mov    rbx,QWORD PTR [rax]
    0x2142b62: mov    rdi,rbx
    0x2142b65: call   1ec2d60 <GameCore::Unit::Instance::GetRange() const@plt>
    0x2142b6a: mov    r14d,eax
    0x2142b6d: mov    rdi,rbx
    0x2142b70: call   1fb8db0 <GameCore::Unit::Instance::GetMaxMoves() const@plt>
    0x2142b75: mov    rdi,rbx
    0x2142b78: call   1e93350 <GameCore::Unit::Instance::GetBombardCombat() const@plt>
    0x2142b7d: mov    ebp,eax
    0x2142b7f: xor    esi,esi
    0x2142b81: mov    rdi,rbx
    0x2142b84: call   1f0cb90 <GameCore::Unit::Instance::GetCombat(bool) const@plt>
    0x2142b89: mov    r15d,eax
    0x2142b8c: mov    rdi,rbx
    0x2142b8f: test   ebp,ebp
    0x2142b91: jle    2142bcb
    0x2142b93: call   1e93350 <GameCore::Unit::Instance::GetBombardCombat() const@plt>
    0x2142b98: mov    ebp,eax
    0x2142b9a: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x2142b9f: mov    rdi,rax
    0x2142ba2: call   1e06630 <GameCore::Game::GlobalParameters::COMBAT_BOMBARD_VS_UNIT_STRENGTH_MODIFIER() const@plt>
    0x2142ba7: sub    ebp,eax
    0x2142ba9: cmp    r15d,ebp
    0x2142bac: jg     2142bd5
    0x2142bae: mov    rdi,rbx
    0x2142bb1: call   1e93350 <GameCore::Unit::Instance::GetBombardCombat() const@plt>
    0x2142bb6: mov    r12d,eax
    0x2142bb9: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x2142bbe: mov    rdi,rax
    0x2142bc1: call   1e06630 <GameCore::Game::GlobalParameters::COMBAT_BOMBARD_VS_UNIT_STRENGTH_MODIFIER() const@plt>
    0x2142bc6: sub    r12d,eax
    0x2142bc9: jmp    2142bec
    0x2142bcb: call   1e0bfc0 <GameCore::Unit::Instance::GetRangedCombat() const@plt>
    0x2142bd0: cmp    r15d,eax
    0x2142bd3: jle    2142be1
    0x2142bd5: xor    esi,esi
    0x2142bd7: mov    rdi,rbx
    0x2142bda: call   1f0cb90 <GameCore::Unit::Instance::GetCombat(bool) const@plt>
    0x2142bdf: jmp    2142be9
    0x2142be1: mov    rdi,rbx
    0x2142be4: call   1e0bfc0 <GameCore::Unit::Instance::GetRangedCombat() const@plt>
    0x2142be9: mov    r12d,eax
    0x2142bec: mov    rdi,rbx
    0x2142bef: call   1f0a840 <GameCore::Unit::Instance::GetReligion() const@plt>
    0x2142bf4: mov    rdi,rax
    0x2142bf7: call   1fb8cd0 <GameCore::Unit::Religion::GetSpreadCharges() const@plt>
    0x2142bfc: test   eax,eax
    0x2142bfe: jle    2142c18
    0x2142c00: mov    rdi,rbx
    0x2142c03: call   1f0a840 <GameCore::Unit::Instance::GetReligion() const@plt>
    0x2142c08: mov    rdi,rax
    0x2142c0b: call   1fb89d8 <GameCore::Unit::Religion::GetReligiousStrength() const@plt>
    0x2142c10: mov    r12d,eax
    0x2142c13: mov    bpl,0x1
    0x2142c16: jmp    2142c1a
    0x2142c18: xor    ebp,ebp
    0x2142c1a: mov    rdi,rbx
    0x2142c1d: call   1ec2d60 <GameCore::Unit::Instance::GetRange() const@plt>
    0x2142c22: mov    DWORD PTR [rsp+0x4],eax
    0x2142c26: mov    rdi,rbx
    0x2142c29: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2142c2e: lea    rdi,[rsp+0x28]
    0x2142c33: mov    rsi,rax
    0x2142c36: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2142c3b: lea    rdi,[rsp+0x40]
    0x2142c40: call   1f8be20 <GameCore::AI::Planning::PlotsOnly::PlotsOnly()@plt>
    0x2142c45: call   1eef550 <GameCore::Map::GetInstance()@plt>
    0x2142c4a: mov    QWORD PTR [rsp+0x8],rax
    0x2142c4f: mov    rdi,rbx
    0x2142c52: call   1f59500 <GameCore::Unit::CInstance::GetDomain() const@plt>
    0x2142c57: cmp    eax,0x1
    0x2142c5a: jne    2142c9e
    0x2142c5c: mov    rdi,QWORD PTR [r13+0x50]
    0x2142c60: test   rdi,rdi
    0x2142c63: je     2142c6a
    0x2142c65: call   1f0b7c0 <Platform::CriticalSection::Enter()@plt>
    0x2142c6a: mov    rax,r13
    0x2142c6d: mov    r13d,r12d
    0x2142c70: mov    r12,rax
    0x2142c73: mov    r14d,DWORD PTR [rsp+0x4]
    0x2142c78: mov    eax,r14d
    0x2142c7b: neg    eax
    0x2142c7d: cmp    r14d,eax
    0x2142c80: jge    214309d
    0x2142c86: mov    rdi,QWORD PTR [r12+0x50]
    0x2142c8b: test   rdi,rdi
    0x2142c8e: je     2143081
    0x2142c94: call   1fae9f0 <Platform::CriticalSection::Leave()@plt>
    0x2142c99: jmp    2143081
    0x2142c9e: xor    edx,edx
    0x2142ca0: test   r14d,r14d
    0x2142ca3: setg   dl
    0x2142ca6: lea    rdi,[rsp+0x40]
    0x2142cab: mov    ecx,0x1
    0x2142cb0: mov    rsi,rbx
    0x2142cb3: call   1f32e00 <GameCore::AI::Planning::PlotsOnly::Initialize(GameCore::Unit::Instance const*, bool, int)@plt>
    0x2142cb8: mov    rdi,rbx
    0x2142cbb: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x2142cc0: lea    rsi,[rsp+0x40]
    0x2142cc5: mov    edx,0x1
    0x2142cca: mov    ecx,0x1
    0x2142ccf: mov    r8d,0x311
    0x2142cd5: mov    rdi,rax
    0x2142cd8: call   1edf2f0 <void GameCore::Formation::Movement::BreadthFirstSearch<GameCore::AI::Planning::PlotsOnly>(GameCore::Formation::Instance const*, GameCore::AI::Planning::PlotsOnly&, bool, int, unsigned int)@plt>
    0x2142cdd: lea    rdi,[rsp+0x60]
    0x2142ce2: call   1f42af0 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2142ce7: lea    rdi,[rsp+0x60]
    0x2142cec: mov    esi,0x24
    0x2142cf1: call   1f616d0 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x2142cf6: mov    r15,r13
    0x2142cf9: mov    QWORD PTR [rsp+0x88],rbx
    0x2142d01: lea    rdi,[rsp+0x40]
    0x2142d06: call   1eee250 <GameCore::AI::Planning::PlotsOnly::begin()@plt>
    0x2142d0b: mov    r13,rax
    0x2142d0e: mov    DWORD PTR [rsp+0x38],ebp
    0x2142d12: lea    rdi,[rsp+0x40]
    0x2142d17: call   1ebcfc0 <GameCore::AI::Planning::PlotsOnly::end()@plt>
    0x2142d1c: mov    r14,rax
    0x2142d1f: cmp    r13,r14
    0x2142d22: mov    ebx,DWORD PTR [rsp+0x4]
    0x2142d26: je     2142efd
    0x2142d2c: mov    ebp,ebx
    0x2142d2e: neg    ebp
    0x2142d30: lea    rdx,[rsp+0x28]
    0x2142d35: mov    QWORD PTR [rsp+0x80],r15
    0x2142d3d: mov    DWORD PTR [rsp+0x34],r12d
    0x2142d42: mov    QWORD PTR [rsp+0x78],r14
    0x2142d47: mov    DWORD PTR [rsp+0x3c],ebp
    0x2142d4b: jmp    2142ec0
    0x2142d50: mov    rdi,rbp
    0x2142d53: mov    rsi,r13
    0x2142d56: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2142d5b: mov    rdi,QWORD PTR [rsp+0x8]
    0x2142d60: mov    rsi,rbp
    0x2142d63: mov    rdx,QWORD PTR [rsp+0x10]
    0x2142d68: mov    ecx,r12d
    0x2142d6b: mov    r15d,ebx
    0x2142d6e: mov    r8d,ebx
    0x2142d71: call   1f786b0 <GameCore::Map::IInstance::GetPlotFromDeltaWithRangeCheck(GameCore::PlotCoord, int, int, int) const@plt>
    0x2142d76: mov    r13,rax
    0x2142d79: test   r13,r13
    0x2142d7c: je     2142e70
    0x2142d82: lea    rdi,[rsp+0x40]
    0x2142d87: call   1eee250 <GameCore::AI::Planning::PlotsOnly::begin()@plt>
    0x2142d8c: mov    r14,rax
    0x2142d8f: lea    rdi,[rsp+0x40]
    0x2142d94: call   1ebcfc0 <GameCore::AI::Planning::PlotsOnly::end()@plt>
    0x2142d99: mov    rbx,rax
    0x2142d9c: lea    rdi,[rsp+0x20]
    0x2142da1: mov    rsi,r13
    0x2142da4: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2142da9: cmp    r14,rbx
    0x2142dac: je     2142dca
    0x2142dae: xchg   ax,ax
    0x2142db0: mov    rdi,r14
    0x2142db3: lea    rsi,[rsp+0x20]
    0x2142db8: call   1f71b90 <GameCore::TPlotCoord2<int>::operator==(GameCore::TPlotCoord2<int> const&) const@plt>
    0x2142dbd: test   al,al
    0x2142dbf: jne    2142dca
    0x2142dc1: add    r14,0x8
    0x2142dc5: cmp    rbx,r14
    0x2142dc8: jne    2142db0
    0x2142dca: lea    rdi,[rsp+0x40]
    0x2142dcf: call   1ebcfc0 <GameCore::AI::Planning::PlotsOnly::end()@plt>
    0x2142dd4: cmp    r14,rax
    0x2142dd7: jne    2142e70
    0x2142ddd: lea    rbp,[rsp+0x60]
    0x2142de2: mov    rdi,rbp
    0x2142de5: call   1e08160 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2142dea: mov    rbx,rax
    0x2142ded: mov    rdi,rbp
    0x2142df0: call   1edd650 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2142df5: mov    rbp,rax
    0x2142df8: lea    r14,[rsp+0x20]
    0x2142dfd: mov    rdi,r14
    0x2142e00: mov    rsi,r13
    0x2142e03: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2142e08: cmp    rbx,rbp
    0x2142e0b: je     2142e28
    0x2142e0d: nop    DWORD PTR [rax]
    0x2142e10: mov    rdi,rbx
    0x2142e13: mov    rsi,r14
    0x2142e16: call   1f71b90 <GameCore::TPlotCoord2<int>::operator==(GameCore::TPlotCoord2<int> const&) const@plt>
    0x2142e1b: test   al,al
    0x2142e1d: jne    2142e28
    0x2142e1f: add    rbx,0x8
    0x2142e23: cmp    rbp,rbx
    0x2142e26: jne    2142e10
    0x2142e28: lea    rdi,[rsp+0x60]
    0x2142e2d: call   1edd650 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2142e32: cmp    rbx,rax
    0x2142e35: mov    r15d,DWORD PTR [rsp+0x4]
    0x2142e3a: lea    rbp,[rsp+0x90]
    0x2142e42: jne    2142e70
    0x2142e44: lea    rbx,[rsp+0x20]
    0x2142e49: mov    rdi,rbx
    0x2142e4c: mov    rsi,r13
    0x2142e4f: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2142e54: lea    rdi,[rsp+0x60]
    0x2142e59: mov    rsi,rbx
    0x2142e5c: call   1e480e0 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::PlotCoord&&)@plt>
    0x2142e61: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2142e70: lea    eax,[r12+0x1]
    0x2142e75: mov    ebx,r15d
    0x2142e78: cmp    r12d,ebx
    0x2142e7b: mov    r12d,eax
    0x2142e7e: mov    r13,QWORD PTR [rsp+0x18]
    0x2142e83: jl     2142d50
    0x2142e89: jmp    2142ea3
    0x2142e8b: nop    DWORD PTR [rax+rax*1+0x0]
    0x2142e90: mov    r12d,ebp
    0x2142e93: cmp    ebx,ebp
    0x2142e95: lea    rbp,[rsp+0x90]
    0x2142e9d: jge    2142d50
    0x2142ea3: mov    rcx,QWORD PTR [rsp+0x10]
    0x2142ea8: lea    eax,[rcx+0x1]
    0x2142eab: cmp    ecx,ebx
    0x2142ead: mov    QWORD PTR [rsp+0x10],rax
    0x2142eb2: mov    ebp,DWORD PTR [rsp+0x3c]
    0x2142eb6: jl     2142e90
    0x2142eb8: jmp    2142edd
    0x2142eba: nop    WORD PTR [rax+rax*1+0x0]
    0x2142ec0: mov    rdi,QWORD PTR [rsp+0x8]
    0x2142ec5: mov    rsi,r13
    0x2142ec8: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x2142ecd: mov    eax,ebp
    0x2142ecf: mov    QWORD PTR [rsp+0x10],rax
    0x2142ed4: cmp    ebx,ebp
    0x2142ed6: mov    QWORD PTR [rsp+0x18],r13
    0x2142edb: jge    2142e90
    0x2142edd: add    r13,0x8
    0x2142ee1: mov    r14,QWORD PTR [rsp+0x78]
    0x2142ee6: cmp    r13,r14
    0x2142ee9: mov    r15,QWORD PTR [rsp+0x80]
    0x2142ef1: mov    r12d,DWORD PTR [rsp+0x34]
    0x2142ef6: lea    rdx,[rsp+0x28]
    0x2142efb: jne    2142ec0
    0x2142efd: mov    rdi,QWORD PTR [rsp+0x88]
    0x2142f05: call   1ec88e0 <GameCore::Unit::Instance::GetCombatModifiers() const@plt>
    0x2142f0a: mov    r13,r15
    0x2142f0d: mov    rdi,rax
    0x2142f10: call   1ecf330 <GameCore::Unit::CombatModifiers::CanConductRaid() const@plt>
    0x2142f15: test   al,al
    0x2142f17: je     2142f81
    0x2142f19: lea    rdi,[rsp+0x40]
    0x2142f1e: call   1eee250 <GameCore::AI::Planning::PlotsOnly::begin()@plt>
    0x2142f23: mov    rbx,rax
    0x2142f26: lea    rdi,[rsp+0x40]
    0x2142f2b: call   1ebcfc0 <GameCore::AI::Planning::PlotsOnly::end()@plt>
    0x2142f30: mov    r14,rax
    0x2142f33: cmp    rbx,r14
    0x2142f36: je     2142f81
    0x2142f38: lea    rbp,[rsp+0xa0]
    0x2142f40: lea    r15,[rsp+0x60]
    0x2142f45: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2142f50: mov    rdi,rbp
    0x2142f53: mov    rsi,r15
    0x2142f56: call   1e94dd0 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::function<GameCore::AI::UnitInfluenceJob::ExecuteIndex(unsigned int)::{lambda(GameCore::Map::Plot::Instance const*)#1}, void>(GameCore::AI::UnitInfluenceJob::ExecuteIndex(unsigned int)::{lambda(GameCore::Map::Plot::Instance const*)#1})@plt>
    0x2142f5b: mov    edx,0x1
    0x2142f60: mov    rdi,QWORD PTR [rsp+0x8]
    0x2142f65: mov    rsi,rbx
    0x2142f68: mov    rcx,rbp
    0x2142f6b: call   1e78ac0 <GameCore::Map::IInstance::IterateRing(GameCore::PlotCoord const&, unsigned int, std::__1::function<void (GameCore::Map::Plot::Instance const*)>) const@plt>
    0x2142f70: mov    rdi,rbp
    0x2142f73: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x2142f78: add    rbx,0x8
    0x2142f7c: cmp    r14,rbx
    0x2142f7f: jne    2142f50
    0x2142f81: mov    rdi,QWORD PTR [r13+0x50]
    0x2142f85: test   rdi,rdi
    0x2142f88: mov    r15d,DWORD PTR [rsp+0x38]
    0x2142f8d: je     2142f94
    0x2142f8f: call   1f0b7c0 <Platform::CriticalSection::Enter()@plt>
    0x2142f94: lea    rdi,[rsp+0x40]
    0x2142f99: call   1eee250 <GameCore::AI::Planning::PlotsOnly::begin()@plt>
    0x2142f9e: mov    rbx,rax
    0x2142fa1: lea    rdi,[rsp+0x40]
    0x2142fa6: call   1ebcfc0 <GameCore::AI::Planning::PlotsOnly::end()@plt>
    0x2142fab: mov    r14,rax
    0x2142fae: cmp    rbx,r14
    0x2142fb1: je     2143019
    0x2142fb3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2142fc0: test   r15b,r15b
    0x2142fc3: je     2142ff0
    0x2142fc5: mov    rbp,QWORD PTR [r13+0x48]
    0x2142fc9: mov    rdi,QWORD PTR [rsp+0x8]
    0x2142fce: mov    rsi,rbx
    0x2142fd1: call   1ebe460 <GameCore::Map::IInstance::GetPlotIndex(GameCore::PlotCoord const&) const@plt>
    0x2142fd6: movsxd rsi,eax
    0x2142fd9: mov    rdi,rbp
    0x2142fdc: call   1e2fb10 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long)@plt>
    0x2142fe1: jmp    214300c
    0x2142fe3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2142ff0: mov    rbp,QWORD PTR [r13+0x40]
    0x2142ff4: mov    rdi,QWORD PTR [rsp+0x8]
    0x2142ff9: mov    rsi,rbx
    0x2142ffc: call   1ebe460 <GameCore::Map::IInstance::GetPlotIndex(GameCore::PlotCoord const&) const@plt>
    0x2143001: movsxd rsi,eax
    0x2143004: mov    rdi,rbp
    0x2143007: call   1e2fb10 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long)@plt>
    0x214300c: add    WORD PTR [rax],r12w
    0x2143010: add    rbx,0x8
    0x2143014: cmp    r14,rbx
    0x2143017: jne    2142fc0
    0x2143019: lea    rbp,[rsp+0x60]
    0x214301e: mov    rdi,rbp
    0x2143021: call   1e08160 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2143026: mov    rbx,rax
    0x2143029: mov    rdi,rbp
    0x214302c: call   1edd650 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2143031: mov    r14,rax
    0x2143034: cmp    rbx,r14
    0x2143037: je     2143069
    0x2143039: nop    DWORD PTR [rax+0x0]
    0x2143040: mov    rbp,QWORD PTR [r13+0x40]
    0x2143044: mov    rdi,QWORD PTR [rsp+0x8]
    0x2143049: mov    rsi,rbx
    0x214304c: call   1ebe460 <GameCore::Map::IInstance::GetPlotIndex(GameCore::PlotCoord const&) const@plt>
    0x2143051: movsxd rsi,eax
    0x2143054: mov    rdi,rbp
    0x2143057: call   1e2fb10 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long)@plt>
    0x214305c: add    WORD PTR [rax],r12w
    0x2143060: add    rbx,0x8
    0x2143064: cmp    r14,rbx
    0x2143067: jne    2143040
    0x2143069: mov    rdi,QWORD PTR [r13+0x50]
    0x214306d: test   rdi,rdi
    0x2143070: je     2143077
    0x2143072: call   1fae9f0 <Platform::CriticalSection::Leave()@plt>
    0x2143077: lea    rdi,[rsp+0x60]
    0x214307c: call   1f47f30 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2143081: lea    rdi,[rsp+0x40]
    0x2143086: call   1e8a760 <GameCore::AI::Planning::PlotsOnly::~PlotsOnly()@plt>
    0x214308b: add    rsp,0xd8
    0x2143092: pop    rbx
    0x2143093: pop    r12
    0x2143095: pop    r13
    0x2143097: pop    r14
    0x2143099: pop    r15
    0x214309b: pop    rbp
    0x214309c: ret
    0x214309d: mov    ecx,r14d
    0x21430a0: not    ecx
    0x21430a2: mov    DWORD PTR [rsp+0x10],ecx
    0x21430a6: lea    r15,[rsp+0x98]
    0x21430ae: mov    ebx,eax
    0x21430b0: mov    DWORD PTR [rsp+0x18],eax
    0x21430b4: mov    ebp,DWORD PTR [rsp+0x10]
    0x21430b8: cmp    r14d,eax
    0x21430bb: jl     2143103
    0x21430bd: nop    DWORD PTR [rax]
    0x21430c0: add    ebp,0x1
    0x21430c3: mov    rdi,r15
    0x21430c6: lea    rsi,[rsp+0x28]
    0x21430cb: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x21430d0: mov    rdi,QWORD PTR [rsp+0x8]
    0x21430d5: mov    rsi,r15
    0x21430d8: mov    edx,ebx
    0x21430da: mov    ecx,ebp
    0x21430dc: mov    r8d,r14d
    0x21430df: call   1fb2e20 <GameCore::Map::IInstance::GetPlotIndexFromDeltaWithRangeCheck(GameCore::PlotCoord, int, int, int) const@plt>
    0x21430e4: test   eax,eax
    0x21430e6: js     21430f9
    0x21430e8: mov    rdi,QWORD PTR [r12+0x40]
    0x21430ed: movsxd rsi,eax
    0x21430f0: call   1e2fb10 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long)@plt>
    0x21430f5: add    WORD PTR [rax],r13w
    0x21430f9: mov    r14d,DWORD PTR [rsp+0x4]
    0x21430fe: cmp    ebp,r14d
    0x2143101: jl     21430c0
    0x2143103: lea    eax,[rbx+0x1]
    0x2143106: cmp    ebx,r14d
    0x2143109: mov    ebx,eax
    0x214310b: mov    eax,DWORD PTR [rsp+0x18]
    0x214310f: jl     21430b4
    0x2143111: jmp    2142c86
    0x2143116: jmp    214314a
    0x2143118: jmp    214314a
    0x214311a: jmp    214314a
    0x214311c: jmp    214314a
    0x214311e: jmp    214314a
    0x2143120: jmp    214314a
    0x2143122: jmp    2143159
    0x2143124: jmp    214314a
    0x2143126: jmp    2143159
    0x2143128: jmp    2143159
    0x214312a: jmp    214314a
    0x214312c: jmp    214314a
    0x214312e: jmp    214314a
    0x2143130: mov    rbx,rax
    0x2143133: lea    rdi,[rsp+0xa0]
    0x214313b: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x2143140: jmp    214314d
    0x2143142: jmp    214314a
    0x2143144: jmp    214314a
    0x2143146: jmp    214314a
    0x2143148: jmp    214314a
    0x214314a: mov    rbx,rax
    0x214314d: lea    rdi,[rsp+0x60]
    0x2143152: call   1f47f30 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2143157: jmp    214315c
    0x2143159: mov    rbx,rax
    0x214315c: lea    rdi,[rsp+0x40]
    0x2143161: call   1e8a760 <GameCore::AI::Planning::PlotsOnly::~PlotsOnly()@plt>
    0x2143166: mov    rdi,rbx
    0x2143169: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2142b40";
}
#endif // XP2 scaffold
