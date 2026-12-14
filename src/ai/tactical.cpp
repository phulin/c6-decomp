
#if 0 // XP2 scaffold
// GameCore::AI::CombatOrders
// XP2 pending 0x21a73f0
GameCore::AI::CombatOrders::CombatOrders(GameCore::AI::CombatOrders &&) {
    /* XP2 assembly
    0x21a73f0: push   r14
    0x21a73f2: push   rbx
    0x21a73f3: push   rax
    0x21a73f4: mov    rbx,rsi
    0x21a73f7: mov    r14,rdi
    0x21a73fa: call   1e253c0 <GameCore::Player::UnitID::UnitID(GameCore::Player::UnitID&&)@plt>
    0x21a73ff: lea    rdi,[r14+0x8]
    0x21a7403: lea    rsi,[rbx+0x8]
    0x21a7407: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x21a740c: lea    rdi,[r14+0x10]
    0x21a7410: lea    rsi,[rbx+0x10]
    0x21a7414: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x21a7419: lea    rdi,[r14+0x18]
    0x21a741d: lea    rsi,[rbx+0x18]
    0x21a7421: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x21a7426: mov    rax,QWORD PTR [rbx+0x2d]
    0x21a742a: mov    QWORD PTR [r14+0x2d],rax
    0x21a742e: movups xmm0,XMMWORD PTR [rbx+0x20]
    0x21a7432: movups XMMWORD PTR [r14+0x20],xmm0
    0x21a7437: add    rsp,0x8
    0x21a743b: pop    rbx
    0x21a743c: pop    r14
    0x21a743e: ret
    */
    throw "TODO: reconstruct 0x21a73f0";
}
// XP2 pending 0x21a75e0
GameCore::AI::CombatOrders::CombatOrders(const GameCore::AI::CombatOrders &) {
    /* XP2 assembly
    0x21a75e0: push   r14
    0x21a75e2: push   rbx
    0x21a75e3: push   rax
    0x21a75e4: mov    rbx,rsi
    0x21a75e7: mov    r14,rdi
    0x21a75ea: call   1f2d3a0 <GameCore::Player::UnitID::UnitID(GameCore::Player::UnitID const&)@plt>
    0x21a75ef: lea    rdi,[r14+0x8]
    0x21a75f3: lea    rsi,[rbx+0x8]
    0x21a75f7: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x21a75fc: lea    rdi,[r14+0x10]
    0x21a7600: lea    rsi,[rbx+0x10]
    0x21a7604: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x21a7609: lea    rdi,[r14+0x18]
    0x21a760d: lea    rsi,[rbx+0x18]
    0x21a7611: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x21a7616: mov    rax,QWORD PTR [rbx+0x2d]
    0x21a761a: mov    QWORD PTR [r14+0x2d],rax
    0x21a761e: movups xmm0,XMMWORD PTR [rbx+0x20]
    0x21a7622: movups XMMWORD PTR [r14+0x20],xmm0
    0x21a7627: add    rsp,0x8
    0x21a762b: pop    rbx
    0x21a762c: pop    r14
    0x21a762e: ret
    */
    throw "TODO: reconstruct 0x21a75e0";
}
// XP2 pending 0x21a7640
GameCore::AI::CombatOrders & GameCore::AI::CombatOrders::operator=(const GameCore::AI::CombatOrders &) {
    /* XP2 assembly
    0x21a7640: push   r14
    0x21a7642: push   rbx
    0x21a7643: push   rax
    0x21a7644: mov    r14,rsi
    0x21a7647: mov    rbx,rdi
    0x21a764a: call   1ee1df0 <GameCore::Player::UnitID::operator=(GameCore::Player::UnitID const&)@plt>
    0x21a764f: movups xmm0,XMMWORD PTR [r14+0x8]
    0x21a7654: movups xmm1,XMMWORD PTR [r14+0x18]
    0x21a7659: movups xmm2,XMMWORD PTR [r14+0x25]
    0x21a765e: movups XMMWORD PTR [rbx+0x8],xmm0
    0x21a7662: movups XMMWORD PTR [rbx+0x18],xmm1
    0x21a7666: movups XMMWORD PTR [rbx+0x25],xmm2
    0x21a766a: mov    rax,rbx
    0x21a766d: add    rsp,0x8
    0x21a7671: pop    rbx
    0x21a7672: pop    r14
    0x21a7674: ret
    */
    throw "TODO: reconstruct 0x21a7640";
}
// XP2 pending 0x21a7330
GameCore::AI::CombatOrders::CombatOrders() {
    /* XP2 assembly
    0x21a7330: push   rbx
    0x21a7331: mov    rbx,rdi
    0x21a7334: call   1f3c1d0 <GameCore::Player::UnitID::UnitID()@plt>
    0x21a7339: lea    rdi,[rbx+0x8]
    0x21a733d: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x21a7342: lea    rdi,[rbx+0x10]
    0x21a7346: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x21a734b: lea    rdi,[rbx+0x18]
    0x21a734f: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x21a7354: mov    QWORD PTR [rbx+0x20],0x0
    0x21a735c: mov    DWORD PTR [rbx+0x2c],0xffffffff
    0x21a7363: mov    WORD PTR [rbx+0x30],0x0
    0x21a7369: mov    WORD PTR [rbx+0x33],0x0
    0x21a736f: pop    rbx
    0x21a7370: ret
    */
    throw "TODO: reconstruct 0x21a7330";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::Tactical
// XP2 pending 0x2195820
GameCore::AI::Tactical::Tactical() {
    /* XP2 assembly
    0x2195820: push   rbp
    0x2195821: push   r15
    0x2195823: push   r14
    0x2195825: push   r13
    0x2195827: push   r12
    0x2195829: push   rbx
    0x219582a: sub    rsp,0x58
    0x219582e: mov    rbx,rdi
    0x2195831: lea    rsi,[rip+0xc9a0a0]        # 2e2f8d8 <typeinfo name for GameCore::AI::SiteEvaluationJob+0x28>
    0x2195838: lea    rdi,[rsp+0x10]
    0x219583d: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2195842: call   1e06a60 <AutoVariable::GetSyncManager()@plt>
    0x2195847: lea    rdx,[rsp+0x10]
    0x219584c: mov    rdi,rbx
    0x219584f: mov    rsi,rbx
    0x2195852: mov    rcx,rax
    0x2195855: call   1f2a850 <FAutoArchiveClassContainer<GameCore::AI::Tactical>::FAutoArchiveClassContainer(GameCore::AI::Tactical&, AutoVariableString const&, FGameSyncInterface*)@plt>
    0x219585a: lea    rdi,[rsp+0x10]
    0x219585f: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2195864: mov    BYTE PTR [rbx+0x98],0x0
    0x219586b: mov    QWORD PTR [rbx+0xa0],0x0
    0x2195876: lea    rsi,[rip+0xc94a51]        # 2e2a2ce <typeinfo name for GameCore::Message::Slot<GameCore::AI::GrandStrategic, void, GameCore::City::Instance const*, int>(GameCore::AI::GrandStrategic*, void (GameCore::AI::GrandStrategic::*)(GameCore::City::Instance const*, int))::{lambda(GameCore::City::Instance const*, int)#1}+0xae>
    0x219587d: lea    rdi,[rsp+0x10]
    0x2195882: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2195887: lea    r14,[rbx+0xa8]
    0x219588e: lea    rsi,[rsp+0x10]
    0x2195893: mov    rdi,r14
    0x2195896: mov    rdx,rbx
    0x2195899: call   1ea01a0 <FAutoVariable<GameCore::AI::MoveList, GameCore::AI::Tactical>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x219589e: lea    rdi,[rsp+0x10]
    0x21958a3: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x21958a8: lea    rsi,[rip+0xc949fe]        # 2e2a2ad <typeinfo name for GameCore::Message::Slot<GameCore::AI::GrandStrategic, void, GameCore::City::Instance const*, int>(GameCore::AI::GrandStrategic*, void (GameCore::AI::GrandStrategic::*)(GameCore::City::Instance const*, int))::{lambda(GameCore::City::Instance const*, int)#1}+0x8d>
    0x21958af: lea    rdi,[rsp+0x10]
    0x21958b4: mov    QWORD PTR [rsp+0x50],r14
    0x21958b9: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x21958be: lea    r15,[rbx+0xe8]
    0x21958c5: lea    rcx,[rip+0xc9a304]        # 2e2fbd0 <GameCore::INVALID_ID>
    0x21958cc: lea    rsi,[rsp+0x10]
    0x21958d1: xor    r8d,r8d
    0x21958d4: mov    rdi,r15
    0x21958d7: mov    rdx,rbx
    0x21958da: call   1e0cdb0 <FAutoVariable<unsigned int, GameCore::AI::Tactical>::FAutoVariable(AutoVariableString const&, FAutoArchive&, unsigned int const&, bool)@plt>
    0x21958df: lea    rdi,[rsp+0x10]
    0x21958e4: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x21958e9: lea    rdi,[rbx+0x100]
    0x21958f0: mov    rsi,rbx
    0x21958f3: call   1fb7050 <GameCore::AI::TacticalAiControlCallbacks::TacticalAiControlCallbacks(GameCore::AI::Tactical*)@plt>
    0x21958f8: lea    rsi,[rip+0xc99fe6]        # 2e2f8e5 <typeinfo name for GameCore::AI::SiteEvaluationJob+0x35>
    0x21958ff: lea    rdi,[rsp+0x10]
    0x2195904: mov    QWORD PTR [rsp+0x48],r15
    0x2195909: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x219590e: lea    r12,[rbx+0x110]
    0x2195915: mov    DWORD PTR [rsp+0x34],0x1
    0x219591d: lea    rsi,[rsp+0x10]
    0x2195922: lea    rcx,[rsp+0x34]
    0x2195927: xor    r8d,r8d
    0x219592a: mov    rdi,r12
    0x219592d: mov    rdx,rbx
    0x2195930: call   1f6fdd0 <FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::Tactical>::FAutoVariable(AutoVariableString const&, FAutoArchive&, GameCore::AI::Control::ControlPriority&&, bool)@plt>
    0x2195935: lea    rdi,[rsp+0x10]
    0x219593a: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x219593f: lea    rbp,[rbx+0x128]
    0x2195946: mov    rdi,rbp
    0x2195949: mov    QWORD PTR [rsp+0x40],r12
    0x219594e: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2195953: lea    r13,[rbx+0x138]
    0x219595a: mov    rdi,r13
    0x219595d: mov    QWORD PTR [rsp+0x38],rbp
    0x2195962: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2195967: lea    r14,[rbx+0x148]
    0x219596e: mov    rdi,r14
    0x2195971: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2195976: lea    r15,[rbx+0x158]
    0x219597d: mov    rdi,r15
    0x2195980: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2195985: lea    r12,[rbx+0x168]
    0x219598c: mov    rdi,r12
    0x219598f: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2195994: lea    rbp,[rbx+0x180]
    0x219599b: mov    rdi,rbp
    0x219599e: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x21959a3: lea    rdi,[rbx+0x198]
    0x21959aa: call   1eb2400 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x21959af: add    rsp,0x58
    0x21959b3: pop    rbx
    0x21959b4: pop    r12
    0x21959b6: pop    r13
    0x21959b8: pop    r14
    0x21959ba: pop    r15
    0x21959bc: pop    rbp
    0x21959bd: ret
    0x21959be: mov    QWORD PTR [rsp+0x8],rax
    0x21959c3: mov    rdi,rbp
    0x21959c6: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21959cb: jmp    21959d2
    0x21959cd: mov    QWORD PTR [rsp+0x8],rax
    0x21959d2: mov    rdi,r12
    0x21959d5: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21959da: jmp    21959e1
    0x21959dc: mov    QWORD PTR [rsp+0x8],rax
    0x21959e1: mov    rdi,r15
    0x21959e4: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21959e9: jmp    21959f0
    0x21959eb: mov    QWORD PTR [rsp+0x8],rax
    0x21959f0: mov    rdi,r14
    0x21959f3: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21959f8: jmp    21959ff
    0x21959fa: mov    QWORD PTR [rsp+0x8],rax
    0x21959ff: mov    rdi,r13
    0x2195a02: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2195a07: mov    rdi,QWORD PTR [rsp+0x38]
    0x2195a0c: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2195a11: mov    rdi,QWORD PTR [rsp+0x40]
    0x2195a16: call   1ea4900 <FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::Tactical>::~FAutoVariable()@plt>
    0x2195a1b: mov    rdi,QWORD PTR [rsp+0x48]
    0x2195a20: call   1e9f880 <FAutoVariable<unsigned int, GameCore::AI::Tactical>::~FAutoVariable()@plt>
    0x2195a25: mov    rdi,QWORD PTR [rsp+0x50]
    0x2195a2a: call   1e4f1a0 <FAutoVariable<GameCore::AI::MoveList, GameCore::AI::Tactical>::~FAutoVariable()@plt>
    0x2195a2f: mov    rdi,rbx
    0x2195a32: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x2195a37: mov    rdi,QWORD PTR [rsp+0x8]
    0x2195a3c: call   1f76d40 <_Unwind_Resume@plt>
    0x2195a41: mov    QWORD PTR [rsp+0x8],rax
    0x2195a46: jmp    2195a07
    0x2195a48: mov    QWORD PTR [rsp+0x8],rax
    0x2195a4d: jmp    2195a11
    0x2195a4f: mov    QWORD PTR [rsp+0x8],rax
    0x2195a54: lea    rdi,[rsp+0x10]
    0x2195a59: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2195a5e: jmp    2195a1b
    0x2195a60: mov    QWORD PTR [rsp+0x8],rax
    0x2195a65: jmp    2195a1b
    0x2195a67: mov    QWORD PTR [rsp+0x8],rax
    0x2195a6c: lea    rdi,[rsp+0x10]
    0x2195a71: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2195a76: jmp    2195a25
    0x2195a78: mov    QWORD PTR [rsp+0x8],rax
    0x2195a7d: jmp    2195a25
    0x2195a7f: mov    QWORD PTR [rsp+0x8],rax
    0x2195a84: lea    rdi,[rsp+0x10]
    0x2195a89: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2195a8e: jmp    2195a2f
    0x2195a90: mov    QWORD PTR [rsp+0x8],rax
    0x2195a95: jmp    2195a2f
    0x2195a97: mov    QWORD PTR [rsp+0x8],rax
    0x2195a9c: lea    rdi,[rsp+0x10]
    0x2195aa1: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2195aa6: mov    rdi,QWORD PTR [rsp+0x8]
    0x2195aab: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2195820";
}
// XP2 pending 0x2195ab0
GameCore::AI::Tactical::~Tactical() {
    /* XP2 assembly
    0x2195ab0: push   rbx
    0x2195ab1: mov    rbx,rdi
    0x2195ab4: lea    rdi,[rbx+0x198]
    0x2195abb: call   1e59ea0 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2195ac0: lea    rdi,[rbx+0x180]
    0x2195ac7: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2195acc: lea    rdi,[rbx+0x168]
    0x2195ad3: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2195ad8: lea    rdi,[rbx+0x158]
    0x2195adf: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2195ae4: lea    rdi,[rbx+0x148]
    0x2195aeb: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2195af0: lea    rdi,[rbx+0x138]
    0x2195af7: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2195afc: lea    rdi,[rbx+0x128]
    0x2195b03: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2195b08: lea    rdi,[rbx+0x110]
    0x2195b0f: call   1ea4900 <FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::Tactical>::~FAutoVariable()@plt>
    0x2195b14: lea    rdi,[rbx+0xe8]
    0x2195b1b: call   1e9f880 <FAutoVariable<unsigned int, GameCore::AI::Tactical>::~FAutoVariable()@plt>
    0x2195b20: lea    rdi,[rbx+0xa8]
    0x2195b27: call   1e4f1a0 <FAutoVariable<GameCore::AI::MoveList, GameCore::AI::Tactical>::~FAutoVariable()@plt>
    0x2195b2c: mov    rdi,rbx
    0x2195b2f: pop    rbx
    0x2195b30: jmp    1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    */
    throw "TODO: reconstruct 0x2195ab0";
}
// XP2 pending 0x2195b70
bool GameCore::AI::Tactical::Initialize(GameCore::Player::Instance * pPlayer) {
    /* XP2 assembly
    0x2195b70: push   rbp
    0x2195b71: push   r15
    0x2195b73: push   r14
    0x2195b75: push   r12
    0x2195b77: push   rbx
    0x2195b78: sub    rsp,0xd0
    0x2195b7f: mov    r14,rsi
    0x2195b82: mov    r15,rdi
    0x2195b85: cmp    BYTE PTR [r15+0x98],0x0
    0x2195b8d: jne    2195dfb
    0x2195b93: mov    QWORD PTR [r15+0xa0],r14
    0x2195b9a: mov    rdi,r15
    0x2195b9d: call   1f63e40 <GameCore::AI::Tactical::InitArchive()@plt>
    0x2195ba2: call   1ebab60 <GameCore::Definitions::GetUnitAiTypeDefinitions()@plt>
    0x2195ba7: mov    esi,0x1b7a9571
    0x2195bac: mov    rdi,rax
    0x2195baf: call   1f6fa40 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType>::FindIndex(unsigned int) const@plt>
    0x2195bb4: mov    DWORD PTR [r15+0x1b0],eax
    0x2195bbb: mov    rdi,r14
    0x2195bbe: call   1f7cfc0 <GameCore::AI::GlobalAi::HasAiPersonality(GameCore::Player::Instance const*)@plt>
    0x2195bc3: test   al,al
    0x2195bc5: je     2195c37
    0x2195bc7: mov    rdi,r14
    0x2195bca: call   1f82820 <GameCore::AI::GlobalAi::GetLeaderType(GameCore::Player::Instance const*)@plt>
    0x2195bcf: mov    ebx,eax
    0x2195bd1: cmp    ebx,0xffffffff
    0x2195bd4: je     2195c23
    0x2195bd6: call   1f50f90 <GameCore::Definitions::GetLeaderDefinitions()@plt>
    0x2195bdb: mov    rdi,rax
    0x2195bde: mov    esi,ebx
    0x2195be0: call   1f8e8b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>::At(unsigned int) const@plt>
    0x2195be5: mov    rdi,rax
    0x2195be8: call   1e61160 <GameCore::Definition::Leader::GetLeaderType() const@plt>
    0x2195bed: mov    r12,rax
    0x2195bf0: lea    rdi,[r15+0xa8]
    0x2195bf7: call   1ef8860 <FAutoVariable<GameCore::AI::MoveList, GameCore::AI::Tactical>::edit()@plt>
    0x2195bfc: mov    rbx,rax
    0x2195bff: mov    rdi,r14
    0x2195c02: call   1f5a0e0 <GameCore::Player::Instance::GetCivilizationType() const@plt>
    0x2195c07: mov    ebp,eax
    0x2195c09: mov    rdi,r14
    0x2195c0c: call   1ec16c0 <GameCore::Player::Instance::GetHandicap() const@plt>
    0x2195c11: xor    ecx,ecx
    0x2195c13: mov    rdi,rbx
    0x2195c16: mov    rsi,r12
    0x2195c19: mov    edx,ebp
    0x2195c1b: mov    r8d,eax
    0x2195c1e: call   1e30ec0 <GameCore::AI::MoveList::Initialize(char const*, GameCore::CivilizationTypes, GameCore::AI::MoveListType, GameCore::HandicapTypes)@plt>
    0x2195c23: lea    rdi,[r15+0xa8]
    0x2195c2a: call   1ef8860 <FAutoVariable<GameCore::AI::MoveList, GameCore::AI::Tactical>::edit()@plt>
    0x2195c2f: mov    rdi,rax
    0x2195c32: call   1f167f0 <GameCore::AI::MoveList::Update()@plt>
    0x2195c37: mov    rdi,QWORD PTR [r15+0xa0]
    0x2195c3e: call   1f0aff0 <GameCore::Player::Instance::GetAiControlManager()@plt>
    0x2195c43: lea    rsi,[r15+0x100]
    0x2195c4a: mov    rdi,rax
    0x2195c4d: call   1edf310 <GameCore::AI::Control::Manager::CreateController(GameCore::AI::Control::Callbacks*)@plt>
    0x2195c52: mov    rbx,rax
    0x2195c55: test   rbx,rbx
    0x2195c58: je     2195c81
    0x2195c5a: mov    esi,0x1
    0x2195c5f: mov    rdi,rbx
    0x2195c62: call   1e7d3a0 <GameCore::AI::Control::Instance::SetRunPriority(GameCore::AI::Control::ControlPriority)@plt>
    0x2195c67: mov    rdi,rbx
    0x2195c6a: call   1f91f40 <GameCore::AI::Control::Instance::GetID() const@plt>
    0x2195c6f: mov    DWORD PTR [rsp],eax
    0x2195c72: lea    rdi,[r15+0xe8]
    0x2195c79: mov    rsi,rsp
    0x2195c7c: call   1ed2c00 <FAutoVariable<unsigned int, GameCore::AI::Tactical>::operator=(unsigned int&&)@plt>
    0x2195c81: mov    rdi,QWORD PTR [r15+0xa0]
    0x2195c88: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x2195c8d: lea    rbx,[rax+0x1f8]
    0x2195c94: mov    rdx,QWORD PTR [rip+0x1983b6d]        # 3b19808 <GameCore::AI::Tactical::DoTurnActivate(GameCore::AI::Control::ControlPriority, bool)+0x19838c8>
    0x2195c9b: lea    rbp,[rsp+0xa0]
    0x2195ca3: xor    ecx,ecx
    0x2195ca5: mov    rdi,rbp
    0x2195ca8: mov    rsi,r15
    0x2195cab: call   1e08270 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)> GameCore::Message::Slot<GameCore::AI::Tactical, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::Tactical*, void (GameCore::AI::Tactical::*)(GameCore::AI::Control::ControlPriority, bool))@plt>
    0x2195cb0: mov    rdi,rsp
    0x2195cb3: mov    rsi,rbx
    0x2195cb6: mov    rdx,rbp
    0x2195cb9: call   1e24950 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>)@plt>
    0x2195cbe: lea    rdi,[r15+0x128]
    0x2195cc5: mov    rsi,rsp
    0x2195cc8: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2195ccd: mov    rdi,rsp
    0x2195cd0: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2195cd5: lea    rdi,[rsp+0xa0]
    0x2195cdd: call   1ea0ea0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::~function()@plt>
    0x2195ce2: mov    rdi,QWORD PTR [r15+0xa0]
    0x2195ce9: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x2195cee: lea    rbx,[rax+0x210]
    0x2195cf5: mov    rdx,QWORD PTR [rip+0x1989f7c]        # 3b1fc78 <GameCore::AI::Tactical::DoTurn(GameCore::AI::Control::ControlPriority)+0x1989d18>
    0x2195cfc: lea    rbp,[rsp+0x70]
    0x2195d01: xor    ecx,ecx
    0x2195d03: mov    rdi,rbp
    0x2195d06: mov    rsi,r15
    0x2195d09: call   1eaf400 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)> GameCore::Message::Slot<GameCore::AI::Tactical, bool, GameCore::AI::Control::ControlPriority>(GameCore::AI::Tactical*, bool (GameCore::AI::Tactical::*)(GameCore::AI::Control::ControlPriority))@plt>
    0x2195d0e: mov    rdi,rsp
    0x2195d11: mov    rsi,rbx
    0x2195d14: mov    rdx,rbp
    0x2195d17: call   1e335a0 <GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorAnd<bool> >::Subscribe(std::__1::function<bool (GameCore::AI::Control::ControlPriority)>)@plt>
    0x2195d1c: lea    rdi,[r15+0x138]
    0x2195d23: mov    rsi,rsp
    0x2195d26: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2195d2b: mov    rdi,rsp
    0x2195d2e: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2195d33: lea    rdi,[rsp+0x70]
    0x2195d38: call   1fb6860 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)>::~function()@plt>
    0x2195d3d: mov    rdi,QWORD PTR [r15+0xa0]
    0x2195d44: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x2195d49: lea    rbx,[rax+0x240]
    0x2195d50: mov    rdx,QWORD PTR [rip+0x19828b1]        # 3b18608 <GameCore::AI::Tactical::DoTurnEnd(GameCore::AI::Control::ControlPriority)+0x1982678>
    0x2195d57: lea    rbp,[rsp+0x40]
    0x2195d5c: xor    ecx,ecx
    0x2195d5e: mov    rdi,rbp
    0x2195d61: mov    rsi,r15
    0x2195d64: call   1e55a40 <std::__1::function<void (GameCore::AI::Control::ControlPriority)> GameCore::Message::Slot<GameCore::AI::Tactical, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::Tactical*, void (GameCore::AI::Tactical::*)(GameCore::AI::Control::ControlPriority))@plt>
    0x2195d69: mov    rdi,rsp
    0x2195d6c: mov    rsi,rbx
    0x2195d6f: mov    rdx,rbp
    0x2195d72: call   1e65d60 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::AI::Control::ControlPriority)>)@plt>
    0x2195d77: lea    rdi,[r15+0x148]
    0x2195d7e: mov    rsi,rsp
    0x2195d81: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2195d86: mov    rdi,rsp
    0x2195d89: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2195d8e: lea    rdi,[rsp+0x40]
    0x2195d93: call   1f40550 <std::__1::function<void (GameCore::AI::Control::ControlPriority)>::~function()@plt>
    0x2195d98: mov    rdi,QWORD PTR [r15+0xa0]
    0x2195d9f: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x2195da4: lea    rbx,[rax+0x228]
    0x2195dab: mov    rdx,QWORD PTR [rip+0x19857be]        # 3b1b570 <GameCore::AI::Tactical::OnTurnDeactivate(GameCore::AI::Control::ControlPriority)+0x1985510>
    0x2195db2: lea    rbp,[rsp+0x10]
    0x2195db7: xor    ecx,ecx
    0x2195db9: mov    rdi,rbp
    0x2195dbc: mov    rsi,r15
    0x2195dbf: call   1e55a40 <std::__1::function<void (GameCore::AI::Control::ControlPriority)> GameCore::Message::Slot<GameCore::AI::Tactical, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::Tactical*, void (GameCore::AI::Tactical::*)(GameCore::AI::Control::ControlPriority))@plt>
    0x2195dc4: mov    rdi,rsp
    0x2195dc7: mov    rsi,rbx
    0x2195dca: mov    rdx,rbp
    0x2195dcd: call   1e65d60 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::AI::Control::ControlPriority)>)@plt>
    0x2195dd2: lea    rdi,[r15+0x158]
    0x2195dd9: mov    rsi,rsp
    0x2195ddc: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2195de1: mov    rdi,rsp
    0x2195de4: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2195de9: lea    rdi,[rsp+0x10]
    0x2195dee: call   1f40550 <std::__1::function<void (GameCore::AI::Control::ControlPriority)>::~function()@plt>
    0x2195df3: mov    BYTE PTR [r15+0x98],0x1
    0x2195dfb: mov    al,0x1
    0x2195dfd: add    rsp,0xd0
    0x2195e04: pop    rbx
    0x2195e05: pop    r12
    0x2195e07: pop    r14
    0x2195e09: pop    r15
    0x2195e0b: pop    rbp
    0x2195e0c: ret
    0x2195e0d: mov    rbx,rax
    0x2195e10: mov    rdi,rsp
    0x2195e13: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2195e18: jmp    2195e1d
    0x2195e1a: mov    rbx,rax
    0x2195e1d: lea    rdi,[rsp+0x10]
    0x2195e22: jmp    2195e39
    0x2195e24: mov    rbx,rax
    0x2195e27: mov    rdi,rsp
    0x2195e2a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2195e2f: jmp    2195e34
    0x2195e31: mov    rbx,rax
    0x2195e34: lea    rdi,[rsp+0x40]
    0x2195e39: call   1f40550 <std::__1::function<void (GameCore::AI::Control::ControlPriority)>::~function()@plt>
    0x2195e3e: mov    rdi,rbx
    0x2195e41: call   1f76d40 <_Unwind_Resume@plt>
    0x2195e46: mov    rbx,rax
    0x2195e49: mov    rdi,rsp
    0x2195e4c: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2195e51: jmp    2195e56
    0x2195e53: mov    rbx,rax
    0x2195e56: lea    rdi,[rsp+0x70]
    0x2195e5b: call   1fb6860 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)>::~function()@plt>
    0x2195e60: mov    rdi,rbx
    0x2195e63: call   1f76d40 <_Unwind_Resume@plt>
    0x2195e68: mov    rbx,rax
    0x2195e6b: mov    rdi,rsp
    0x2195e6e: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2195e73: jmp    2195e78
    0x2195e75: mov    rbx,rax
    0x2195e78: lea    rdi,[rsp+0xa0]
    0x2195e80: call   1ea0ea0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::~function()@plt>
    0x2195e85: mov    rdi,rbx
    0x2195e88: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2195b70";
}
// XP2 pending 0x2196310
void GameCore::AI::Tactical::AddPlayerAgenda(GameCore::AgendaTypes agenda) {
    /* XP2 assembly
    0x2196310: push   rbp
    0x2196311: push   r15
    0x2196313: push   r14
    0x2196315: push   rbx
    0x2196316: push   rax
    0x2196317: mov    r14d,esi
    0x219631a: mov    rbx,rdi
    0x219631d: lea    rbp,[rbx+0xa8]
    0x2196324: mov    rdi,rbp
    0x2196327: call   1ef8860 <FAutoVariable<GameCore::AI::MoveList, GameCore::AI::Tactical>::edit()@plt>
    0x219632c: mov    r15,rax
    0x219632f: mov    rdi,QWORD PTR [rbx+0xa0]
    0x2196336: call   1ec16c0 <GameCore::Player::Instance::GetHandicap() const@plt>
    0x219633b: xor    edx,edx
    0x219633d: mov    rdi,r15
    0x2196340: mov    esi,r14d
    0x2196343: mov    ecx,eax
    0x2196345: call   1f11800 <GameCore::AI::MoveList::Modify(GameCore::AgendaTypes, GameCore::AI::MoveListType, GameCore::HandicapTypes)@plt>
    0x219634a: mov    rdi,rbp
    0x219634d: call   1ef8860 <FAutoVariable<GameCore::AI::MoveList, GameCore::AI::Tactical>::edit()@plt>
    0x2196352: mov    rdi,rax
    0x2196355: add    rsp,0x8
    0x2196359: pop    rbx
    0x219635a: pop    r14
    0x219635c: pop    r15
    0x219635e: pop    rbp
    0x219635f: jmp    1f167f0 <GameCore::AI::MoveList::Update()@plt>
    */
    throw "TODO: reconstruct 0x2196310";
}
// XP2 pending 0x2196370
bool GameCore::AI::Tactical::IsInitialized() const {
    /* XP2 assembly
    0x2196370: mov    al,BYTE PTR [rdi+0x98]
    0x2196376: ret
    */
    throw "TODO: reconstruct 0x2196370";
}
// XP2 pending 0x2196380
void GameCore::AI::Tactical::Uninitialize() {
    /* XP2 assembly
    0x2196380: push   r14
    0x2196382: push   rbx
    0x2196383: push   rax
    0x2196384: mov    rbx,rdi
    0x2196387: mov    BYTE PTR [rbx+0x98],0x0
    0x219638e: mov    esi,0xffffffff
    0x2196393: call   1ece0b0 <FAutoArchive::SetID(unsigned long)@plt>
    0x2196398: lea    r14,[rbx+0xe8]
    0x219639f: lea    rsi,[rip+0xc9982a]        # 2e2fbd0 <GameCore::INVALID_ID>
    0x21963a6: mov    rdi,r14
    0x21963a9: call   1eb10a0 <FAutoVariable<unsigned int, GameCore::AI::Tactical>::operator!=(unsigned int const&) const@plt>
    0x21963ae: test   al,al
    0x21963b0: je     21963db
    0x21963b2: mov    rdi,QWORD PTR [rbx+0xa0]
    0x21963b9: call   1f0aff0 <GameCore::Player::Instance::GetAiControlManager()@plt>
    0x21963be: mov    esi,DWORD PTR [rbx+0xf8]
    0x21963c4: mov    rdi,rax
    0x21963c7: call   1f11270 <GameCore::AI::Control::Manager::DestroyController(unsigned int)@plt>
    0x21963cc: lea    rsi,[rip+0xc997fd]        # 2e2fbd0 <GameCore::INVALID_ID>
    0x21963d3: mov    rdi,r14
    0x21963d6: call   1f96a10 <void CopyAssignment<unsigned int, FAutoVariable<unsigned int, GameCore::AI::Tactical> >(FAutoVariable<unsigned int, GameCore::AI::Tactical>&, unsigned int const&)@plt>
    0x21963db: mov    rdi,QWORD PTR [rbx+0xa0]
    0x21963e2: test   rdi,rdi
    0x21963e5: je     219645f
    0x21963e7: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x21963ec: lea    rdi,[rax+0x1f8]
    0x21963f3: lea    rsi,[rbx+0x128]
    0x21963fa: call   1e2fe60 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x21963ff: mov    rdi,QWORD PTR [rbx+0xa0]
    0x2196406: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x219640b: lea    rdi,[rax+0x210]
    0x2196412: lea    rsi,[rbx+0x138]
    0x2196419: call   1f26440 <GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorAnd<bool> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x219641e: mov    rdi,QWORD PTR [rbx+0xa0]
    0x2196425: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x219642a: lea    rdi,[rax+0x240]
    0x2196431: lea    rsi,[rbx+0x148]
    0x2196438: call   1f10db0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x219643d: mov    rdi,QWORD PTR [rbx+0xa0]
    0x2196444: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x2196449: lea    rdi,[rax+0x228]
    0x2196450: add    rbx,0x158
    0x2196457: mov    rsi,rbx
    0x219645a: call   1f10db0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x219645f: add    rsp,0x8
    0x2196463: pop    rbx
    0x2196464: pop    r14
    0x2196466: ret
    */
    throw "TODO: reconstruct 0x2196380";
}
// XP2 pending 0x2195f40
void GameCore::AI::Tactical::DoTurnActivate(GameCore::AI::Control::ControlPriority priority, bool firstActivation) {
    /* XP2 assembly
    0x2195f40: cmp    DWORD PTR [rdi+0x120],esi
    0x2195f46: jne    2195f51
    0x2195f48: test   dl,dl
    0x2195f4a: je     2195f51
    0x2195f4c: jmp    1e67cc0 <GameCore::AI::Tactical::EstablishPriorities()@plt>
    0x2195f51: ret
    */
    throw "TODO: reconstruct 0x2195f40";
}
// XP2 pending 0x2195f60
bool GameCore::AI::Tactical::DoTurn(GameCore::AI::Control::ControlPriority priority) {
    /* XP2 assembly
    0x2195f60: push   rbx
    0x2195f61: mov    rbx,rdi
    0x2195f64: cmp    DWORD PTR [rbx+0x120],esi
    0x2195f6a: jne    2195f8c
    0x2195f6c: mov    rdi,QWORD PTR [rbx+0xa0]
    0x2195f73: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x2195f78: test   al,al
    0x2195f7a: jne    2195f8c
    0x2195f7c: mov    rdi,rbx
    0x2195f7f: call   1f66180 <GameCore::AI::Tactical::RecruitUnits()@plt>
    0x2195f84: mov    rdi,rbx
    0x2195f87: call   1e7ff70 <GameCore::AI::Tactical::AssignMoves()@plt>
    0x2195f8c: mov    al,0x1
    0x2195f8e: pop    rbx
    0x2195f8f: ret
    */
    throw "TODO: reconstruct 0x2195f60";
}
// XP2 pending 0x2195f90
void GameCore::AI::Tactical::DoTurnEnd(GameCore::AI::Control::ControlPriority priority) {
    /* XP2 assembly
    0x2195f90: push   r15
    0x2195f92: push   r14
    0x2195f94: push   rbx
    0x2195f95: sub    rsp,0x20
    0x2195f99: mov    r14,rdi
    0x2195f9c: lea    rbx,[rsp+0x8]
    0x2195fa1: mov    rdi,rbx
    0x2195fa4: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2195fa9: mov    rdi,QWORD PTR [r14+0xa0]
    0x2195fb0: call   1f0aff0 <GameCore::Player::Instance::GetAiControlManager()@plt>
    0x2195fb5: mov    esi,DWORD PTR [r14+0xf8]
    0x2195fbc: mov    rdi,rax
    0x2195fbf: mov    rdx,rbx
    0x2195fc2: call   1f27580 <GameCore::AI::Control::Manager::GetMyUnits(unsigned int, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x2195fc7: lea    r15,[rsp+0x8]
    0x2195fcc: mov    rdi,r15
    0x2195fcf: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2195fd4: mov    rbx,rax
    0x2195fd7: mov    rdi,r15
    0x2195fda: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2195fdf: cmp    rbx,rax
    0x2195fe2: je     2196029
    0x2195fe4: lea    r15,[rsp+0x8]
    0x2195fe9: nop    DWORD PTR [rax+0x0]
    0x2195ff0: mov    rdi,QWORD PTR [r14+0xa0]
    0x2195ff7: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x2195ffc: mov    esi,DWORD PTR [rbx]
    0x2195ffe: mov    rdi,rax
    0x2196001: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x2196006: test   rax,rax
    0x2196009: je     2196018
    0x219600b: mov    esi,0xffffffff
    0x2196010: mov    rdi,rax
    0x2196013: call   1e67db0 <GameCore::Unit::Instance::SetAiController(unsigned int)@plt>
    0x2196018: add    rbx,0x4
    0x219601c: mov    rdi,r15
    0x219601f: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2196024: cmp    rbx,rax
    0x2196027: jne    2195ff0
    0x2196029: lea    rdi,[rsp+0x8]
    0x219602e: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2196033: add    rsp,0x20
    0x2196037: pop    rbx
    0x2196038: pop    r14
    0x219603a: pop    r15
    0x219603c: ret
    0x219603d: jmp    219603f
    0x219603f: mov    rbx,rax
    0x2196042: lea    rdi,[rsp+0x8]
    0x2196047: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x219604c: mov    rdi,rbx
    0x219604f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2195f90";
}
// XP2 pending 0x219db00
void GameCore::AI::Tactical::PlanCombatMoves(const GameCore::AI::Tactical::UnitList & units, const GameCore::AI::TargetList & targets, GameCore::AI::CombatOrderVector & orders, bool mustBeEqualAttack, bool maximizeSurvival) {
    /* XP2 assembly
    0x219db00: push   rbp
    0x219db01: push   r15
    0x219db03: push   r14
    0x219db05: push   r13
    0x219db07: push   r12
    0x219db09: push   rbx
    0x219db0a: sub    rsp,0x268
    0x219db11: mov    ebx,r9d
    0x219db14: mov    DWORD PTR [rsp+0x50],r8d
    0x219db19: mov    r14,rcx
    0x219db1c: mov    r13,rdx
    0x219db1f: mov    r15,rsi
    0x219db22: mov    rdi,r15
    0x219db25: call   1e95680 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x219db2a: test   eax,eax
    0x219db2c: je     219e731
    0x219db32: mov    rdi,r14
    0x219db35: call   1e50630 <Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x219db3a: mov    rdi,r15
    0x219db3d: call   1e95680 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x219db42: mov    esi,eax
    0x219db44: mov    rdi,r14
    0x219db47: call   1e0bed0 <Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned long)@plt>
    0x219db4c: lea    rdi,[rsp+0x40]
    0x219db51: movss  xmm0,DWORD PTR [rip+0xc91d7b]        # 2e2f8d4 <typeinfo name for GameCore::AI::SiteEvaluationJob+0x24>
    0x219db59: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x219db5e: lea    rdi,[rsp+0xb8]
    0x219db66: call   21a0d00 <Types::Vector<GameCore::AI::Tactical::PlanCombatMoves(Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> > const&, GameCore::AI::TargetList const&, Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >&, bool, bool)::TargetDamageInfo, Types::LinearAlloc::Default<1u, 0u> >::Vector()>
    0x219db6b: mov    rdi,r13
    0x219db6e: call   1facfd0 <GameCore::AI::TargetList::size() const@plt>
    0x219db73: mov    esi,eax
    0x219db75: lea    rdi,[rsp+0xb8]
    0x219db7d: call   21a0d30 <Types::Vector<GameCore::AI::Tactical::PlanCombatMoves(Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> > const&, GameCore::AI::TargetList const&, Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >&, bool, bool)::TargetDamageInfo, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)>
    0x219db82: mov    DWORD PTR [rsp+0x94],ebx
    0x219db89: lea    rdi,[rsp+0x108]
    0x219db91: call   21a0d50 <Types::Vector<GameCore::AI::Tactical::PlanCombatMoves(Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> > const&, GameCore::AI::TargetList const&, Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >&, bool, bool)::PlotInfo, Types::LinearAlloc::Default<1u, 0u> >::Vector()>
    0x219db96: mov    rdi,r13
    0x219db99: call   1eceb80 <GameCore::AI::TargetList::begin() const@plt>
    0x219db9e: mov    r12,rax
    0x219dba1: mov    rdi,r13
    0x219dba4: call   1f24370 <GameCore::AI::TargetList::end() const@plt>
    0x219dba9: mov    rbp,rax
    0x219dbac: cmp    r12,rbp
    0x219dbaf: mov    QWORD PTR [rsp+0xd0],r14
    0x219dbb7: mov    QWORD PTR [rsp+0x58],r15
    0x219dbbc: je     219e2ea
    0x219dbc2: lea    rax,[rsp+0xb8]
    0x219dbca: mov    QWORD PTR [rsp+0xe8],r13
    0x219dbd2: mov    QWORD PTR [rsp+0xe0],rbp
    0x219dbda: mov    rdi,rax
    0x219dbdd: call   21a0d80 <Types::Vector<GameCore::AI::Tactical::PlanCombatMoves(Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> > const&, GameCore::AI::TargetList const&, Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >&, bool, bool)::TargetDamageInfo, Types::LinearAlloc::Default<1u, 0u> >::emplace_back()>
    0x219dbe2: mov    rbx,rax
    0x219dbe5: lea    rsi,[r12+0x10]
    0x219dbea: mov    rdi,rbx
    0x219dbed: mov    QWORD PTR [rsp+0xf0],rsi
    0x219dbf5: call   1faf400 <GameCore::Player::ComponentID::operator=(GameCore::Player::ComponentID const&)@plt>
    0x219dbfa: mov    rdi,r13
    0x219dbfd: call   1eceb80 <GameCore::AI::TargetList::begin() const@plt>
    0x219dc02: mov    r15,rax
    0x219dc05: mov    rdi,rbx
    0x219dc08: call   1f53740 <GameCore::Player::ComponentID::GetType() const@plt>
    0x219dc0d: cmp    eax,0x1
    0x219dc10: mov    QWORD PTR [rsp+0x38],rbx
    0x219dc15: jne    219dce0
    0x219dc1b: mov    rdi,rbx
    0x219dc1e: call   1e34320 <GameCore::Unit::CManager::GetUnit(GameCore::Player::ComponentID const&)@plt>
    0x219dc23: mov    r14,rax
    0x219dc26: test   r14,r14
    0x219dc29: je     219ddd0
    0x219dc2f: mov    rdi,r14
    0x219dc32: call   1f5a5b0 <GameCore::Unit::Instance::GetMaxDamage() const@plt>
    0x219dc37: lea    rdi,[rsp+0x60]
    0x219dc3c: mov    esi,eax
    0x219dc3e: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x219dc43: lea    rdi,[rsp+0x98]
    0x219dc4b: lea    rsi,[rsp+0x40]
    0x219dc50: lea    rdx,[rsp+0x60]
    0x219dc55: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x219dc5a: lea    rdi,[rsp+0x98]
    0x219dc62: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x219dc67: mov    ebp,eax
    0x219dc69: mov    rdi,r14
    0x219dc6c: call   1ed2cd0 <GameCore::Unit::Instance::GetDamage() const@plt>
    0x219dc71: sub    ebp,eax
    0x219dc73: mov    DWORD PTR [rbx+0x10],ebp
    0x219dc76: mov    rdi,r14
    0x219dc79: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x219dc7e: mov    rax,QWORD PTR [rax]
    0x219dc81: mov    QWORD PTR [rbx+0x8],rax
    0x219dc85: mov    eax,DWORD PTR [r12]
    0x219dc89: mov    rcx,QWORD PTR [rip+0x197df70]        # 3b1bc00 <GameCore::AI::TARGET_CIVILIAN-0xe4cb8>
    0x219dc90: cmp    eax,DWORD PTR [rcx]
    0x219dc92: sete   cl
    0x219dc95: mov    rdx,QWORD PTR [rip+0x19705b4]        # 3b0e250 <GameCore::AI::TARGET_TRADER-0xf2664>
    0x219dc9c: cmp    eax,DWORD PTR [rdx]
    0x219dc9e: sete   al
    0x219dca1: or     al,cl
    0x219dca3: mov    BYTE PTR [rbx+0x1d],al
    0x219dca6: mov    eax,DWORD PTR [r12]
    0x219dcaa: mov    rcx,QWORD PTR [rip+0x196b30f]        # 3b08fc0 <GameCore::AI::TARGET_RELIGIOUS_UNIT-0xf78f0>
    0x219dcb1: cmp    eax,DWORD PTR [rcx]
    0x219dcb3: sete   BYTE PTR [rbx+0x1e]
    0x219dcb7: mov    rdi,r14
    0x219dcba: call   1f58620 <GameCore::Unit::Instance::IsBarbarian() const@plt>
    0x219dcbf: mov    BYTE PTR [rbx+0x1f],al
    0x219dcc2: mov    eax,DWORD PTR [r12]
    0x219dcc6: mov    rcx,QWORD PTR [rip+0x1970583]        # 3b0e250 <GameCore::AI::TARGET_TRADER-0xf2664>
    0x219dccd: cmp    eax,DWORD PTR [rcx]
    0x219dccf: sete   BYTE PTR [rbx+0x20]
    0x219dcd3: jmp    219ddd0
    0x219dcd8: nop    DWORD PTR [rax+rax*1+0x0]
    0x219dce0: mov    rdi,rbx
    0x219dce3: call   1f53740 <GameCore::Player::ComponentID::GetType() const@plt>
    0x219dce8: cmp    eax,0x3
    0x219dceb: jne    219e2c0
    0x219dcf1: mov    rdi,QWORD PTR [rsp+0x38]
    0x219dcf6: call   1eb3f60 <GameCore::City::CManager::GetDistrict(GameCore::Player::ComponentID const&)@plt>
    0x219dcfb: mov    rbp,rax
    0x219dcfe: test   rbp,rbp
    0x219dd01: je     219e2c0
    0x219dd07: mov    rdi,rbp
    0x219dd0a: call   1f72090 <GameCore::District::Instance::CanAttack() const@plt>
    0x219dd0f: test   al,al
    0x219dd11: jne    219dd23
    0x219dd13: mov    rdi,rbp
    0x219dd16: call   1eb3f80 <GameCore::District::Instance::IsCityCenter() const@plt>
    0x219dd1b: test   al,al
    0x219dd1d: je     219e2c0
    0x219dd23: mov    esi,0x5e97d629
    0x219dd28: mov    rdi,rbp
    0x219dd2b: call   1fb8d38 <GameCore::District::Instance::GetMaxDamage(GameCore::DefenseTypes) const@plt>
    0x219dd30: lea    rdi,[rsp+0x60]
    0x219dd35: mov    esi,eax
    0x219dd37: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x219dd3c: lea    rdi,[rsp+0x98]
    0x219dd44: lea    rsi,[rsp+0x40]
    0x219dd49: lea    rdx,[rsp+0x60]
    0x219dd4e: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x219dd53: lea    rdi,[rsp+0x98]
    0x219dd5b: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x219dd60: mov    ebx,eax
    0x219dd62: mov    esi,0x5e97d629
    0x219dd67: mov    rdi,rbp
    0x219dd6a: call   1fb9488 <GameCore::District::Instance::GetDamage(GameCore::DefenseTypes) const@plt>
    0x219dd6f: sub    ebx,eax
    0x219dd71: mov    rax,QWORD PTR [rsp+0x38]
    0x219dd76: mov    DWORD PTR [rax+0x10],ebx
    0x219dd79: mov    rdi,rbp
    0x219dd7c: call   1f9b530 <GameCore::District::Instance::GetLocation() const@plt>
    0x219dd81: mov    rax,QWORD PTR [rax]
    0x219dd84: mov    rbx,QWORD PTR [rsp+0x38]
    0x219dd89: mov    QWORD PTR [rbx+0x8],rax
    0x219dd8d: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x219dd92: mov    rdi,rax
    0x219dd95: call   1f52320 <GameCore::Game::GlobalParameters::COMBAT_HEAL_CITY_GARRISON() const@plt>
    0x219dd9a: mov    DWORD PTR [rbx+0x18],eax
    0x219dd9d: mov    esi,0x6da56a3d
    0x219dda2: mov    rdi,rbp
    0x219dda5: call   1fb8d38 <GameCore::District::Instance::GetMaxDamage(GameCore::DefenseTypes) const@plt>
    0x219ddaa: mov    r14d,eax
    0x219ddad: mov    esi,0x6da56a3d
    0x219ddb2: mov    rdi,rbp
    0x219ddb5: call   1fb9488 <GameCore::District::Instance::GetDamage(GameCore::DefenseTypes) const@plt>
    0x219ddba: cmp    r14d,eax
    0x219ddbd: mov    rbx,QWORD PTR [rsp+0x38]
    0x219ddc2: setg   BYTE PTR [rbx+0x1c]
    0x219ddc6: cs nop WORD PTR [rax+rax*1+0x0]
    0x219ddd0: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x219ddd5: mov    rcx,QWORD PTR [rax]
    0x219ddd8: mov    rdi,rax
    0x219dddb: call   QWORD PTR [rcx+0xc0]
    0x219dde1: mov    QWORD PTR [rsp+0xd8],rax
    0x219dde9: mov    rbx,QWORD PTR [rsp+0x58]
    0x219ddee: mov    rdi,rbx
    0x219ddf1: call   1ef2e90 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x219ddf6: mov    r14,rax
    0x219ddf9: mov    rdi,rbx
    0x219ddfc: call   1e323d0 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x219de01: mov    QWORD PTR [rsp+0xf8],rax
    0x219de09: cmp    r14,rax
    0x219de0c: je     219e2c0
    0x219de12: mov    rax,r12
    0x219de15: sub    rax,r15
    0x219de18: shr    rax,0x3
    0x219de1c: imul   eax,eax,0xcccccccd
    0x219de22: mov    DWORD PTR [rsp+0x8c],eax
    0x219de29: xor    r13d,r13d
    0x219de2c: mov    QWORD PTR [rsp+0x18],r12
    0x219de31: jmp    219de40
    0x219de33: add    r13d,0x1
    0x219de37: jmp    219e2a9
    0x219de3c: nop    DWORD PTR [rax+0x0]
    0x219de40: mov    rbx,QWORD PTR [r14]
    0x219de43: lea    rdi,[rsp+0x80]
    0x219de4b: mov    rsi,rbx
    0x219de4e: call   1e750e0 <GameCore::Unit::Instance::GetMovesRemaining() const@plt>
    0x219de53: xor    esi,esi
    0x219de55: lea    rbp,[rsp+0x98]
    0x219de5d: mov    rdi,rbp
    0x219de60: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x219de65: lea    rdi,[rsp+0x80]
    0x219de6d: mov    rsi,rbp
    0x219de70: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x219de75: test   al,al
    0x219de77: je     219e2a0
    0x219de7d: mov    rdi,rbx
    0x219de80: call   1faff50 <GameCore::Unit::Instance::HasMoved() const@plt>
    0x219de85: mov    r15d,eax
    0x219de88: mov    rdi,rbx
    0x219de8b: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x219de90: test   rax,rax
    0x219de93: je     219e2a4
    0x219de99: mov    QWORD PTR [rsp+0x20],rbx
    0x219de9e: mov    rdi,rbx
    0x219dea1: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x219dea6: mov    rbx,rax
    0x219dea9: lea    rbp,[rsp+0x138]
    0x219deb1: mov    rdi,rbp
    0x219deb4: mov    rsi,QWORD PTR [rsp+0x38]
    0x219deb9: call   1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    0x219debe: mov    edx,0xffffffff
    0x219dec3: mov    rdi,rbx
    0x219dec6: mov    rsi,rbp
    0x219dec9: call   1f99d80 <GameCore::AI::Planning::Instance::TargetInfo(GameCore::Player::ComponentID, GameCore::AI::AiTargetType) const@plt>
    0x219dece: mov    rbp,rax
    0x219ded1: mov    r12,QWORD PTR [rsp+0x18]
    0x219ded6: test   rbp,rbp
    0x219ded9: je     219de33
    0x219dedf: mov    rbx,QWORD PTR [rsp+0x20]
    0x219dee4: mov    rdi,rbx
    0x219dee7: call   1f29750 <GameCore::Unit::IInstance::GetDefinition() const@plt>
    0x219deec: mov    rdi,rax
    0x219deef: call   1e63ca0 <GameCore::Definition::Unit::IsUseMaxMeleeTrainedStrength() const@plt>
    0x219def4: mov    BYTE PTR [rsp+0xe],al
    0x219def8: mov    rdi,rbx
    0x219defb: call   1ebee30 <GameCore::Unit::IInstance::GetLocationLayer() const@plt>
    0x219df00: mov    DWORD PTR [rsp+0x90],eax
    0x219df07: cmp    DWORD PTR [rbp+0x18],0x0
    0x219df0b: mov    r12d,r15d
    0x219df0e: jle    219e2a0
    0x219df14: xor    r12b,0x1
    0x219df18: xor    eax,eax
    0x219df1a: mov    QWORD PTR [rsp+0x10],rax
    0x219df1f: mov    QWORD PTR [rsp+0x28],rbp
    0x219df24: mov    DWORD PTR [rsp+0x4c],r13d
    0x219df29: mov    BYTE PTR [rsp+0xf],r12b
    0x219df2e: xchg   ax,ax
    0x219df30: mov    al,0x1
    0x219df32: mov    bl,0x1
    0x219df34: cmp    BYTE PTR [rsp+0x50],0x0
    0x219df39: je     219df76
    0x219df3b: mov    rcx,QWORD PTR [rsp+0x18]
    0x219df40: mov    ecx,DWORD PTR [rcx]
    0x219df42: mov    rdx,QWORD PTR [rip+0x19683ff]        # 3b06348 <GameCore::AI::TARGET_HIGH_PRIORITY_UNIT-0xfa57c>
    0x219df49: cmp    ecx,DWORD PTR [rdx]
    0x219df4b: sete   cl
    0x219df4e: or     cl,BYTE PTR [rsp+0xe]
    0x219df52: mov    bl,0x1
    0x219df54: jne    219df76
    0x219df56: mov    rsi,QWORD PTR [rsp+0x10]
    0x219df5b: mov    ecx,DWORD PTR [rbp+rsi*4+0x94]
    0x219df62: mov    edx,DWORD PTR [rbp+rsi*4+0xac]
    0x219df69: add    ecx,DWORD PTR [rbp+rsi*4+0x7c]
    0x219df6d: add    edx,DWORD PTR [rbp+rsi*4+0x64]
    0x219df71: cmp    ecx,edx
    0x219df73: setle  bl
    0x219df76: cmp    BYTE PTR [rsp+0x94],0x0
    0x219df7e: je     219dfdd
    0x219df80: mov    rcx,QWORD PTR [rsp+0x18]
    0x219df85: mov    ecx,DWORD PTR [rcx]
    0x219df87: mov    rdx,QWORD PTR [rip+0x19683ba]        # 3b06348 <GameCore::AI::TARGET_HIGH_PRIORITY_UNIT-0xfa57c>
    0x219df8e: cmp    ecx,DWORD PTR [rdx]
    0x219df90: sete   cl
    0x219df93: or     cl,BYTE PTR [rsp+0xe]
    0x219df97: jne    219dfdd
    0x219df99: mov    r12,r14
    0x219df9c: mov    rax,QWORD PTR [rsp+0x10]
    0x219dfa1: mov    r15d,DWORD PTR [rbp+rax*4+0x7c]
    0x219dfa6: mov    r13d,DWORD PTR [rbp+rax*4+0x94]
    0x219dfae: mov    r14,QWORD PTR [rsp+0x20]
    0x219dfb3: mov    rdi,r14
    0x219dfb6: call   1f5a5b0 <GameCore::Unit::Instance::GetMaxDamage() const@plt>
    0x219dfbb: mov    ebp,eax
    0x219dfbd: add    r13d,r15d
    0x219dfc0: mov    rdi,r14
    0x219dfc3: call   1ed2cd0 <GameCore::Unit::Instance::GetDamage() const@plt>
    0x219dfc8: sub    ebp,eax
    0x219dfca: cmp    r13d,ebp
    0x219dfcd: setle  al
    0x219dfd0: mov    r14,r12
    0x219dfd3: mov    r12b,BYTE PTR [rsp+0xf]
    0x219dfd8: mov    rbp,QWORD PTR [rsp+0x28]
    0x219dfdd: and    bl,al
    0x219dfdf: cmp    bl,0x1
    0x219dfe2: jne    219e270
    0x219dfe8: mov    rax,QWORD PTR [rsp+0x10]
    0x219dfed: mov    eax,DWORD PTR [rbp+rax*4+0x4c]
    0x219dff1: mov    DWORD PTR [rsp+0x48],eax
    0x219dff5: mov    rdi,QWORD PTR [rsp+0x20]
    0x219dffa: call   1f73000 <GameCore::Unit::IInstance::GetAIType() const@plt>
    0x219dfff: mov    rcx,QWORD PTR [rsp+0x10]
    0x219e004: lea    rcx,[rcx*8+0x1c]
    0x219e00c: add    rcx,rbp
    0x219e00f: mov    QWORD PTR [rsp+0x30],rcx
    0x219e014: cmp    eax,0x4
    0x219e017: jne    219e038
    0x219e019: mov    rdi,QWORD PTR [rsp+0x20]
    0x219e01e: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x219e023: mov    rdi,QWORD PTR [rsp+0x30]
    0x219e028: mov    rsi,rax
    0x219e02b: call   1fac980 <GameCore::TPlotCoord2<int>::operator!=(GameCore::TPlotCoord2<int> const&) const@plt>
    0x219e030: test   al,al
    0x219e032: jne    219e270
    0x219e038: cmp    DWORD PTR [rsp+0x48],0x1
    0x219e03d: setne  al
    0x219e040: or     al,r12b
    0x219e043: jne    219e064
    0x219e045: mov    rdi,QWORD PTR [rsp+0x20]
    0x219e04a: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x219e04f: mov    rdi,QWORD PTR [rsp+0x30]
    0x219e054: mov    rsi,rax
    0x219e057: call   1fac980 <GameCore::TPlotCoord2<int>::operator!=(GameCore::TPlotCoord2<int> const&) const@plt>
    0x219e05c: test   al,al
    0x219e05e: jne    219e270
    0x219e064: mov    rdi,QWORD PTR [rsp+0xd8]
    0x219e06c: mov    rsi,QWORD PTR [rsp+0x30]
    0x219e071: mov    edx,DWORD PTR [rsp+0x90]
    0x219e078: call   1e3c3f0 <GameCore::Map::UnitContainer::GetUnits(GameCore::PlotCoord const&, unsigned int) const@plt>
    0x219e07d: mov    rbp,rax
    0x219e080: mov    rdi,rbp
    0x219e083: call   1f28b90 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::size() const@plt>
    0x219e088: test   eax,eax
    0x219e08a: je     219e18d
    0x219e090: mov    rdi,rbp
    0x219e093: call   1e20be0 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::begin() const@plt>
    0x219e098: mov    rbx,rax
    0x219e09b: mov    rdi,rbp
    0x219e09e: call   1fa7910 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::end() const@plt>
    0x219e0a3: mov    r15,rax
    0x219e0a6: cmp    rbx,rax
    0x219e0a9: je     219e18d
    0x219e0af: nop
    0x219e0b0: mov    rdi,rbx
    0x219e0b3: call   1e34320 <GameCore::Unit::CManager::GetUnit(GameCore::Player::ComponentID const&)@plt>
    0x219e0b8: mov    r13,rax
    0x219e0bb: test   r13,r13
    0x219e0be: je     219e180
    0x219e0c4: mov    rdi,r13
    0x219e0c7: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x219e0cc: test   al,al
    0x219e0ce: jne    219e180
    0x219e0d4: mov    rdi,rbx
    0x219e0d7: mov    rsi,QWORD PTR [rsp+0xf0]
    0x219e0df: call   1fa6cc0 <GameCore::Player::ComponentID::operator!=(GameCore::Player::ComponentID const&) const@plt>
    0x219e0e4: test   al,al
    0x219e0e6: je     219e180
    0x219e0ec: mov    rdi,rbx
    0x219e0ef: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x219e0f4: mov    ebp,eax
    0x219e0f6: mov    rdi,QWORD PTR [rsp+0x20]
    0x219e0fb: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x219e100: cmp    ebp,eax
    0x219e102: jne    219e14c
    0x219e104: mov    rdi,r13
    0x219e107: call   1e0b440 <GameCore::Unit::Instance::GetAiController() const@plt>
    0x219e10c: mov    ebp,eax
    0x219e10e: mov    rdi,QWORD PTR [rsp+0x20]
    0x219e113: call   1e0b440 <GameCore::Unit::Instance::GetAiController() const@plt>
    0x219e118: cmp    ebp,eax
    0x219e11a: jne    219e14c
    0x219e11c: lea    rdi,[rsp+0x78]
    0x219e121: mov    rsi,r13
    0x219e124: call   1e750e0 <GameCore::Unit::Instance::GetMovesRemaining() const@plt>
    0x219e129: xor    esi,esi
    0x219e12b: lea    rbp,[rsp+0x98]
    0x219e133: mov    rdi,rbp
    0x219e136: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x219e13b: lea    rdi,[rsp+0x78]
    0x219e140: mov    rsi,rbp
    0x219e143: call   1f24c70 <FixedPointT<8u>::operator==(FixedPointT<8u> const&) const@plt>
    0x219e148: test   al,al
    0x219e14a: je     219e180
    0x219e14c: mov    rdi,QWORD PTR [rsp+0x20]
    0x219e151: call   1faa410 <GameCore::Unit::CInstance::GetFormationClass() const@plt>
    0x219e156: mov    ebp,eax
    0x219e158: mov    rdi,rbx
    0x219e15b: call   1e34320 <GameCore::Unit::CManager::GetUnit(GameCore::Player::ComponentID const&)@plt>
    0x219e160: mov    rdi,rax
    0x219e163: call   1faa410 <GameCore::Unit::CInstance::GetFormationClass() const@plt>
    0x219e168: cmp    ebp,eax
    0x219e16a: mov    rbp,QWORD PTR [rsp+0x28]
    0x219e16f: je     219e270
    0x219e175: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x219e180: add    rbx,0x8
    0x219e184: cmp    r15,rbx
    0x219e187: jne    219e0b0
    0x219e18d: mov    rax,QWORD PTR [rsp+0x28]
    0x219e192: mov    rcx,QWORD PTR [rsp+0x10]
    0x219e197: mov    ecx,DWORD PTR [rax+rcx*4+0x64]
    0x219e19b: lea    rdi,[rsp+0x98]
    0x219e1a3: mov    esi,DWORD PTR [rsp+0x4c]
    0x219e1a7: mov    edx,DWORD PTR [rsp+0x8c]
    0x219e1ae: mov    r8d,DWORD PTR [rsp+0x48]
    0x219e1b3: call   21a0db0 <GameCore::AI::Tactical::PlanCombatMoves(Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> > const&, GameCore::AI::TargetList const&, Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >&, bool, bool)::AttackInfo::AttackInfo(int, int, int, int)>
    0x219e1b8: lea    r13,[rsp+0x108]
    0x219e1c0: mov    rdi,r13
    0x219e1c3: call   21a0dd0 <Types::Vector<GameCore::AI::Tactical::PlanCombatMoves(Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> > const&, GameCore::AI::TargetList const&, Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >&, bool, bool)::PlotInfo, Types::LinearAlloc::Default<1u, 0u> >::begin()>
    0x219e1c8: mov    rbx,rax
    0x219e1cb: mov    rdi,r13
    0x219e1ce: call   21a0de0 <Types::Vector<GameCore::AI::Tactical::PlanCombatMoves(Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> > const&, GameCore::AI::TargetList const&, Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >&, bool, bool)::PlotInfo, Types::LinearAlloc::Default<1u, 0u> >::end()>
    0x219e1d3: mov    rbp,rax
    0x219e1d6: lea    rdi,[rsp+0x100]
    0x219e1de: mov    rsi,QWORD PTR [rsp+0x30]
    0x219e1e3: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x219e1e8: cmp    rbx,rbp
    0x219e1eb: je     219e20d
    0x219e1ed: nop    DWORD PTR [rax]
    0x219e1f0: lea    rdi,[rsp+0x100]
    0x219e1f8: mov    rsi,rbx
    0x219e1fb: call   21a1b30 <GameCore::AI::Tactical::PlanCombatMoves(Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> > const&, GameCore::AI::TargetList const&, Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >&, bool, bool)::$_8::operator()(GameCore::AI::Tactical::PlanCombatMoves(Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> > const&, GameCore::AI::TargetList const&, Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >&, bool, bool)::PlotInfo const&) const>
    0x219e200: test   al,al
    0x219e202: jne    219e20d
    0x219e204: add    rbx,0x28
    0x219e208: cmp    rbp,rbx
    0x219e20b: jne    219e1f0
    0x219e20d: mov    rdi,r13
    0x219e210: call   21a0de0 <Types::Vector<GameCore::AI::Tactical::PlanCombatMoves(Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> > const&, GameCore::AI::TargetList const&, Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >&, bool, bool)::PlotInfo, Types::LinearAlloc::Default<1u, 0u> >::end()>
    0x219e215: cmp    rbx,rax
    0x219e218: je     219e235
    0x219e21a: add    rbx,0x8
    0x219e21e: mov    rdi,rbx
    0x219e221: lea    rsi,[rsp+0x98]
    0x219e229: call   21a0e00 <Types::Vector<GameCore::AI::Tactical::PlanCombatMoves(Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> > const&, GameCore::AI::TargetList const&, Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >&, bool, bool)::AttackInfo, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::Tactical::PlanCombatMoves(Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> > const&, GameCore::AI::TargetList const&, Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >&, bool, bool)::AttackInfo const&)>
    0x219e22e: mov    rbp,QWORD PTR [rsp+0x28]
    0x219e233: jmp    219e270
    0x219e235: mov    rdi,r13
    0x219e238: call   21a0e50 <Types::Vector<GameCore::AI::Tactical::PlanCombatMoves(Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> > const&, GameCore::AI::TargetList const&, Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >&, bool, bool)::PlotInfo, Types::LinearAlloc::Default<1u, 0u> >::emplace_back()>
    0x219e23d: mov    rbp,QWORD PTR [rsp+0x28]
    0x219e242: lea    rsi,[rsp+0x98]
    0x219e24a: mov    rcx,QWORD PTR [rsp+0x30]
    0x219e24f: mov    rcx,QWORD PTR [rcx]
    0x219e252: mov    QWORD PTR [rax],rcx
    0x219e255: add    rax,0x8
    0x219e259: mov    rdi,rax
    0x219e25c: call   21a0e00 <Types::Vector<GameCore::AI::Tactical::PlanCombatMoves(Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> > const&, GameCore::AI::TargetList const&, Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >&, bool, bool)::AttackInfo, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::Tactical::PlanCombatMoves(Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> > const&, GameCore::AI::TargetList const&, Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >&, bool, bool)::AttackInfo const&)>
    0x219e261: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x219e270: mov    rax,QWORD PTR [rsp+0x10]
    0x219e275: mov    rdx,rax
    0x219e278: add    rdx,0x1
    0x219e27c: movsxd rax,DWORD PTR [rbp+0x18]
    0x219e280: mov    rcx,rdx
    0x219e283: mov    QWORD PTR [rsp+0x10],rcx
    0x219e288: cmp    rdx,rax
    0x219e28b: mov    r13d,DWORD PTR [rsp+0x4c]
    0x219e290: jl     219df30
    0x219e296: cs nop WORD PTR [rax+rax*1+0x0]
    0x219e2a0: add    r13d,0x1
    0x219e2a4: mov    r12,QWORD PTR [rsp+0x18]
    0x219e2a9: add    r14,0x8
    0x219e2ad: cmp    r14,QWORD PTR [rsp+0xf8]
    0x219e2b5: jne    219de40
    0x219e2bb: nop    DWORD PTR [rax+rax*1+0x0]
    0x219e2c0: add    r12,0x28
    0x219e2c4: mov    rbp,QWORD PTR [rsp+0xe0]
    0x219e2cc: cmp    r12,rbp
    0x219e2cf: mov    r15,QWORD PTR [rsp+0x58]
    0x219e2d4: mov    r13,QWORD PTR [rsp+0xe8]
    0x219e2dc: lea    rax,[rsp+0xb8]
    0x219e2e4: jne    219dbda
    0x219e2ea: mov    rdi,r15
    0x219e2ed: call   1e95680 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x219e2f2: mov    ebp,eax
    0x219e2f4: lea    r14,[rsp+0x108]
    0x219e2fc: mov    rdi,r14
    0x219e2ff: call   21a0e80 <Types::Vector<GameCore::AI::Tactical::PlanCombatMoves(Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> > const&, GameCore::AI::TargetList const&, Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >&, bool, bool)::PlotInfo, Types::LinearAlloc::Default<1u, 0u> >::size() const>
    0x219e304: mov    r13d,eax
    0x219e307: lea    rdi,[rsp+0x1d0]
    0x219e30f: call   21a0e90 <std::__1::function<void (eastl::vector<int, eastl::allocator>&)>::function<GameCore::AI::Tactical::PlanCombatMoves(Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> > const&, GameCore::AI::TargetList const&, Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >&, bool, bool)::$_9, void>(GameCore::AI::Tactical::PlanCombatMoves(Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> > const&, GameCore::AI::TargetList const&, Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >&, bool, bool)::$_9)>
    0x219e314: lea    rdi,[rsp+0x1a0]
    0x219e31c: mov    rsi,r14
    0x219e31f: lea    rbx,[rsp+0xb8]
    0x219e327: mov    rdx,rbx
    0x219e32a: call   21a0ea0 <std::__1::function<unsigned int (unsigned int, unsigned int, int)>::function<GameCore::AI::Tactical::PlanCombatMoves(Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> > const&, GameCore::AI::TargetList const&, Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >&, bool, bool)::$_10, void>(GameCore::AI::Tactical::PlanCombatMoves(Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> > const&, GameCore::AI::TargetList const&, Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >&, bool, bool)::$_10)>
    0x219e32f: lea    rdi,[rsp+0x170]
    0x219e337: call   21a0ec0 <std::__1::function<unsigned int (unsigned int, unsigned int)>::function<GameCore::AI::Tactical::PlanCombatMoves(Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> > const&, GameCore::AI::TargetList const&, Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >&, bool, bool)::$_11, void>(GameCore::AI::Tactical::PlanCombatMoves(Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> > const&, GameCore::AI::TargetList const&, Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >&, bool, bool)::$_11)>
    0x219e33c: lea    rdi,[rsp+0x140]
    0x219e344: call   21a0ed0 <std::__1::function<unsigned int (unsigned int)>::function<GameCore::AI::Tactical::PlanCombatMoves(Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> > const&, GameCore::AI::TargetList const&, Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >&, bool, bool)::$_12, void>(GameCore::AI::Tactical::PlanCombatMoves(Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> > const&, GameCore::AI::TargetList const&, Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >&, bool, bool)::$_12)>
    0x219e349: mov    QWORD PTR [rsp+0x120],r15
    0x219e351: mov    QWORD PTR [rsp+0x128],r14
    0x219e359: mov    QWORD PTR [rsp+0x130],rbx
    0x219e361: sub    rsp,0x20
    0x219e365: mov    rax,QWORD PTR [rsp+0x150]
    0x219e36d: mov    QWORD PTR [rsp+0x10],rax
    0x219e372: movups xmm0,XMMWORD PTR [rsp+0x140]
    0x219e37a: movups XMMWORD PTR [rsp],xmm0
    0x219e37e: lea    r14,[rsp+0x250]
    0x219e386: mov    rdi,r14
    0x219e389: call   21a0ee0 <std::__1::function<int (unsigned int, int, int, int)>::function<GameCore::AI::Tactical::PlanCombatMoves(Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> > const&, GameCore::AI::TargetList const&, Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >&, bool, bool)::$_0, void>(GameCore::AI::Tactical::PlanCombatMoves(Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> > const&, GameCore::AI::TargetList const&, Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >&, bool, bool)::$_0)>
    0x219e38e: add    rsp,0x20
    0x219e392: mov    r12,r15
    0x219e395: lea    r15,[rsp+0x200]
    0x219e39d: mov    rdi,r15
    0x219e3a0: call   21a0f10 <std::__1::function<eastl::vector<int, eastl::allocator> (eastl::vector<int, eastl::allocator>, eastl::vector<int, eastl::allocator>, unsigned int)>::function<GameCore::AI::Tactical::PlanCombatMoves(Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> > const&, GameCore::AI::TargetList const&, Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >&, bool, bool)::$_13, void>(GameCore::AI::Tactical::PlanCombatMoves(Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> > const&, GameCore::AI::TargetList const&, Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >&, bool, bool)::$_13)>
    0x219e3a5: lea    rdi,[rsp+0x98]
    0x219e3ad: mov    esi,ebp
    0x219e3af: mov    edx,r13d
    0x219e3b2: lea    rcx,[rsp+0x1d0]
    0x219e3ba: lea    r8,[rsp+0x1a0]
    0x219e3c2: lea    r9,[rsp+0x170]
    0x219e3ca: push   0x1
    0x219e3cc: push   r15
    0x219e3ce: push   r14
    0x219e3d0: lea    rax,[rsp+0x158]
    0x219e3d8: push   rax
    0x219e3d9: call   1e75030 <GameCore::GENERALIZEDASSIGNMENT_ALGORITHM::generalized_assignment(unsigned int, unsigned int, std::__1::function<void (eastl::vector<int, eastl::allocator>&)>, std::__1::function<unsigned int (unsigned int, unsigned int, int)>, std::__1::function<unsigned int (unsigned int, unsigned int)>, std::__1::function<unsigned int (unsigned int)>, std::__1::function<int (unsigned int, int, int, int)>, std::__1::function<eastl::vector<int, eastl::allocator> (eastl::vector<int, eastl::allocator>, eastl::vector<int, eastl::allocator>, unsigned int)>, unsigned int)@plt>
    0x219e3de: add    rsp,0x20
    0x219e3e2: lea    rdi,[rsp+0x200]
    0x219e3ea: call   1e26890 <std::__1::function<eastl::vector<int, eastl::allocator> (eastl::vector<int, eastl::allocator>, eastl::vector<int, eastl::allocator>, unsigned int)>::~function()@plt>
    0x219e3ef: lea    rdi,[rsp+0x230]
    0x219e3f7: call   1edd2d0 <std::__1::function<int (unsigned int, int, int, int)>::~function()@plt>
    0x219e3fc: lea    rdi,[rsp+0x140]
    0x219e404: call   1ebd1e0 <std::__1::function<unsigned int (unsigned int)>::~function()@plt>
    0x219e409: lea    rdi,[rsp+0x170]
    0x219e411: call   1ea8130 <std::__1::function<unsigned int (unsigned int, unsigned int)>::~function()@plt>
    0x219e416: lea    rdi,[rsp+0x1a0]
    0x219e41e: call   1eebaf0 <std::__1::function<unsigned int (unsigned int, unsigned int, int)>::~function()@plt>
    0x219e423: lea    rdi,[rsp+0x1d0]
    0x219e42b: call   1f9f950 <std::__1::function<void (eastl::vector<int, eastl::allocator>&)>::~function()@plt>
    0x219e430: mov    rdi,r12
    0x219e433: call   1e95680 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x219e438: test   eax,eax
    0x219e43a: mov    r15,QWORD PTR [rsp+0xd0]
    0x219e442: je     219e6e1
    0x219e448: xor    ebx,ebx
    0x219e44a: lea    r14,[rsp+0x98]
    0x219e452: lea    r13,[rsp+0x88]
    0x219e45a: nop    WORD PTR [rax+rax*1+0x0]
    0x219e460: mov    rdi,r12
    0x219e463: mov    rsi,rbx
    0x219e466: call   1e789d0 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x219e46b: mov    rbp,rax
    0x219e46e: mov    rdi,r15
    0x219e471: mov    rsi,rbx
    0x219e474: call   1e8c170 <Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x219e479: mov    QWORD PTR [rsp+0x10],rax
    0x219e47e: mov    rdi,r14
    0x219e481: mov    esi,ebx
    0x219e483: call   1eca4c0 <eastl::vector<int, eastl::allocator>::operator[](unsigned int)@plt>
    0x219e488: movsxd rsi,DWORD PTR [rax]
    0x219e48b: test   rsi,rsi
    0x219e48e: js     219e6bd
    0x219e494: mov    QWORD PTR [rsp+0x18],rbp
    0x219e499: lea    rdi,[rsp+0x108]
    0x219e4a1: call   21a0f20 <Types::Vector<GameCore::AI::Tactical::PlanCombatMoves(Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> > const&, GameCore::AI::TargetList const&, Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >&, bool, bool)::PlotInfo, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)>
    0x219e4a6: mov    QWORD PTR [rsp+0x50],rax
    0x219e4ab: lea    r12,[rax+0x8]
    0x219e4af: mov    rdi,r12
    0x219e4b2: call   21a0f40 <Types::Vector<GameCore::AI::Tactical::PlanCombatMoves(Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> > const&, GameCore::AI::TargetList const&, Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >&, bool, bool)::AttackInfo, Types::LinearAlloc::Default<1u, 0u> >::begin() const>
    0x219e4b7: mov    r15,rax
    0x219e4ba: mov    rdi,r12
    0x219e4bd: call   21a0f50 <Types::Vector<GameCore::AI::Tactical::PlanCombatMoves(Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> > const&, GameCore::AI::TargetList const&, Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >&, bool, bool)::AttackInfo, Types::LinearAlloc::Default<1u, 0u> >::end() const>
    0x219e4c2: mov    rbp,rax
    0x219e4c5: mov    DWORD PTR [rsp+0x60],ebx
    0x219e4c9: cmp    r15,rbp
    0x219e4cc: je     219e4ea
    0x219e4ce: xchg   ax,ax
    0x219e4d0: lea    rdi,[rsp+0x60]
    0x219e4d5: mov    rsi,r15
    0x219e4d8: call   21a2cc0 <GameCore::AI::Tactical::PlanCombatMoves(Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> > const&, GameCore::AI::TargetList const&, Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >&, bool, bool)::$_14::operator()(GameCore::AI::Tactical::PlanCombatMoves(Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> > const&, GameCore::AI::TargetList const&, Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >&, bool, bool)::AttackInfo const&) const>
    0x219e4dd: test   al,al
    0x219e4df: jne    219e4ea
    0x219e4e1: add    r15,0x14
    0x219e4e5: cmp    rbp,r15
    0x219e4e8: jne    219e4d0
    0x219e4ea: mov    rdi,r12
    0x219e4ed: call   21a0f50 <Types::Vector<GameCore::AI::Tactical::PlanCombatMoves(Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> > const&, GameCore::AI::TargetList const&, Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >&, bool, bool)::AttackInfo, Types::LinearAlloc::Default<1u, 0u> >::end() const>
    0x219e4f2: cmp    r15,rax
    0x219e4f5: je     219e5c0
    0x219e4fb: lea    rbp,[rsp+0x60]
    0x219e500: movsxd rsi,DWORD PTR [r15+0x4]
    0x219e504: lea    rdi,[rsp+0xb8]
    0x219e50c: call   21a0f70 <Types::Vector<GameCore::AI::Tactical::PlanCombatMoves(Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> > const&, GameCore::AI::TargetList const&, Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >&, bool, bool)::TargetDamageInfo, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)>
    0x219e511: lea    rsi,[rax+0x28]
    0x219e515: mov    rdi,rbp
    0x219e518: call   1eaacc0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x219e51d: mov    rdi,rbp
    0x219e520: call   1ee5b30 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x219e525: mov    r14,rax
    0x219e528: mov    rdi,rbp
    0x219e52b: call   1f0e410 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x219e530: cmp    r14,rax
    0x219e533: je     219e551
    0x219e535: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x219e540: mov    ecx,DWORD PTR [r14]
    0x219e543: cmp    rbx,rcx
    0x219e546: je     219e551
    0x219e548: add    r14,0x4
    0x219e54c: cmp    rax,r14
    0x219e54f: jne    219e540
    0x219e551: mov    rdi,rbp
    0x219e554: call   1f0e410 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x219e559: cmp    r14,rax
    0x219e55c: jne    219e5b8
    0x219e55e: add    r15,0x14
    0x219e562: mov    rdi,r12
    0x219e565: call   21a0f50 <Types::Vector<GameCore::AI::Tactical::PlanCombatMoves(Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> > const&, GameCore::AI::TargetList const&, Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >&, bool, bool)::AttackInfo, Types::LinearAlloc::Default<1u, 0u> >::end() const>
    0x219e56a: mov    rbp,rax
    0x219e56d: mov    DWORD PTR [rsp+0x88],ebx
    0x219e574: cmp    r15,rbp
    0x219e577: je     219e598
    0x219e579: nop    DWORD PTR [rax+0x0]
    0x219e580: mov    rdi,r13
    0x219e583: mov    rsi,r15
    0x219e586: call   21a2cd0 <GameCore::AI::Tactical::PlanCombatMoves(Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> > const&, GameCore::AI::TargetList const&, Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >&, bool, bool)::$_15::operator()(GameCore::AI::Tactical::PlanCombatMoves(Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> > const&, GameCore::AI::TargetList const&, Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >&, bool, bool)::AttackInfo const&) const>
    0x219e58b: test   al,al
    0x219e58d: jne    219e598
    0x219e58f: add    r15,0x14
    0x219e593: cmp    rbp,r15
    0x219e596: jne    219e580
    0x219e598: lea    rbp,[rsp+0x60]
    0x219e59d: mov    rdi,rbp
    0x219e5a0: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x219e5a5: mov    rdi,r12
    0x219e5a8: call   21a0f50 <Types::Vector<GameCore::AI::Tactical::PlanCombatMoves(Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> > const&, GameCore::AI::TargetList const&, Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >&, bool, bool)::AttackInfo, Types::LinearAlloc::Default<1u, 0u> >::end() const>
    0x219e5ad: cmp    r15,rax
    0x219e5b0: jne    219e500
    0x219e5b6: jmp    219e5c0
    0x219e5b8: mov    rdi,rbp
    0x219e5bb: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x219e5c0: mov    rdi,r12
    0x219e5c3: call   21a0f50 <Types::Vector<GameCore::AI::Tactical::PlanCombatMoves(Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> > const&, GameCore::AI::TargetList const&, Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >&, bool, bool)::AttackInfo, Types::LinearAlloc::Default<1u, 0u> >::end() const>
    0x219e5c8: cmp    r15,rax
    0x219e5cb: lea    r14,[rsp+0x98]
    0x219e5d3: mov    r12,QWORD PTR [rsp+0x18]
    0x219e5d8: je     219e6bd
    0x219e5de: mov    rsi,QWORD PTR [r12]
    0x219e5e2: lea    rbp,[rsp+0x60]
    0x219e5e7: mov    rdi,rbp
    0x219e5ea: call   1f16bf0 <GameCore::Unit::IInstance::GetComponentID() const@plt>
    0x219e5ef: mov    rsi,rbp
    0x219e5f2: mov    rbp,r12
    0x219e5f5: mov    r12,QWORD PTR [rsp+0x10]
    0x219e5fa: mov    rdi,r12
    0x219e5fd: call   1f1e760 <GameCore::Player::UnitID::operator=(GameCore::Player::UnitID&&)@plt>
    0x219e602: mov    rax,QWORD PTR [rsp+0x50]
    0x219e607: mov    rax,QWORD PTR [rax]
    0x219e60a: mov    QWORD PTR [r12+0x10],rax
    0x219e60f: mov    rdi,QWORD PTR [rbp+0x0]
    0x219e613: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x219e618: mov    rax,QWORD PTR [rax]
    0x219e61b: mov    QWORD PTR [r12+0x8],rax
    0x219e620: cmp    DWORD PTR [r15+0xc],0x1
    0x219e625: jne    219e650
    0x219e627: movsxd rsi,DWORD PTR [r15+0x4]
    0x219e62b: lea    r12,[rsp+0xb8]
    0x219e633: mov    rdi,r12
    0x219e636: call   21a0f70 <Types::Vector<GameCore::AI::Tactical::PlanCombatMoves(Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> > const&, GameCore::AI::TargetList const&, Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >&, bool, bool)::TargetDamageInfo, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)>
    0x219e63b: lea    rsi,[rax+0x8]
    0x219e63f: lea    rdi,[rsp+0x60]
    0x219e644: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x219e649: mov    rcx,QWORD PTR [rsp+0x18]
    0x219e64e: jmp    219e667
    0x219e650: lea    rdi,[rsp+0x60]
    0x219e655: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x219e65a: mov    rcx,QWORD PTR [rsp+0x18]
    0x219e65f: lea    r12,[rsp+0xb8]
    0x219e667: mov    rax,QWORD PTR [rsp+0x60]
    0x219e66c: mov    rbp,QWORD PTR [rsp+0x10]
    0x219e671: mov    QWORD PTR [rbp+0x18],rax
    0x219e675: mov    DWORD PTR [rbp+0x2c],0x1
    0x219e67c: mov    rdi,QWORD PTR [rcx]
    0x219e67f: call   1ed2cd0 <GameCore::Unit::Instance::GetDamage() const@plt>
    0x219e684: mov    DWORD PTR [rbp+0x24],eax
    0x219e687: movsxd rsi,DWORD PTR [r15+0x4]
    0x219e68b: mov    rdi,r12
    0x219e68e: call   21a0f70 <Types::Vector<GameCore::AI::Tactical::PlanCombatMoves(Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> > const&, GameCore::AI::TargetList const&, Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >&, bool, bool)::TargetDamageInfo, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)>
    0x219e693: mov    al,BYTE PTR [rax+0x1e]
    0x219e696: mov    BYTE PTR [rbp+0x32],al
    0x219e699: movsxd rsi,DWORD PTR [r15+0x4]
    0x219e69d: mov    rdi,r12
    0x219e6a0: call   21a0f70 <Types::Vector<GameCore::AI::Tactical::PlanCombatMoves(Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> > const&, GameCore::AI::TargetList const&, Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >&, bool, bool)::TargetDamageInfo, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)>
    0x219e6a5: mov    al,BYTE PTR [rax+0x1d]
    0x219e6a8: mov    BYTE PTR [rbp+0x33],al
    0x219e6ab: movsxd rsi,DWORD PTR [r15+0x4]
    0x219e6af: mov    rdi,r12
    0x219e6b2: call   21a0f70 <Types::Vector<GameCore::AI::Tactical::PlanCombatMoves(Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> > const&, GameCore::AI::TargetList const&, Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >&, bool, bool)::TargetDamageInfo, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)>
    0x219e6b7: mov    al,BYTE PTR [rax+0x20]
    0x219e6ba: mov    BYTE PTR [rbp+0x34],al
    0x219e6bd: add    rbx,0x1
    0x219e6c1: mov    r12,QWORD PTR [rsp+0x58]
    0x219e6c6: mov    rdi,r12
    0x219e6c9: call   1e95680 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x219e6ce: mov    eax,eax
    0x219e6d0: cmp    rbx,rax
    0x219e6d3: mov    r15,QWORD PTR [rsp+0xd0]
    0x219e6db: jb     219e460
    0x219e6e1: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x219e6e6: mov    r14,rax
    0x219e6e9: mov    rdi,r15
    0x219e6ec: call   1fb3b60 <Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x219e6f1: mov    rbx,rax
    0x219e6f4: mov    rdi,r15
    0x219e6f7: call   1e141a0 <Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x219e6fc: mov    rdi,rbx
    0x219e6ff: mov    rsi,rax
    0x219e702: mov    rdx,r14
    0x219e705: call   21a0f90 <void eastl::stable_sort<GameCore::AI::CombatOrders*, GameCore::AI::Tactical::PlanCombatMoves(Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> > const&, GameCore::AI::TargetList const&, Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >&, bool, bool)::$_16>(GameCore::AI::CombatOrders*, GameCore::AI::CombatOrders*, GameCore::AI::Tactical::PlanCombatMoves(Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> > const&, GameCore::AI::TargetList const&, Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >&, bool, bool)::$_16)>
    0x219e70a: lea    rdi,[rsp+0x98]
    0x219e712: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x219e717: lea    rdi,[rsp+0x108]
    0x219e71f: call   21a0fc0 <Types::Vector<GameCore::AI::Tactical::PlanCombatMoves(Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> > const&, GameCore::AI::TargetList const&, Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >&, bool, bool)::PlotInfo, Types::LinearAlloc::Default<1u, 0u> >::~Vector()>
    0x219e724: lea    rdi,[rsp+0xb8]
    0x219e72c: call   21a0ff0 <Types::Vector<GameCore::AI::Tactical::PlanCombatMoves(Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> > const&, GameCore::AI::TargetList const&, Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >&, bool, bool)::TargetDamageInfo, Types::LinearAlloc::Default<1u, 0u> >::~Vector()>
    0x219e731: add    rsp,0x268
    0x219e738: pop    rbx
    0x219e739: pop    r12
    0x219e73b: pop    r13
    0x219e73d: pop    r14
    0x219e73f: pop    r15
    0x219e741: pop    rbp
    0x219e742: ret
    0x219e743: jmp    219e82b
    0x219e748: jmp    219e82b
    0x219e74d: mov    rbx,rax
    0x219e750: lea    rdi,[rsp+0x200]
    0x219e758: call   1e26890 <std::__1::function<eastl::vector<int, eastl::allocator> (eastl::vector<int, eastl::allocator>, eastl::vector<int, eastl::allocator>, unsigned int)>::~function()@plt>
    0x219e75d: lea    rdi,[rsp+0x230]
    0x219e765: call   1edd2d0 <std::__1::function<int (unsigned int, int, int, int)>::~function()@plt>
    0x219e76a: lea    rdi,[rsp+0x140]
    0x219e772: call   1ebd1e0 <std::__1::function<unsigned int (unsigned int)>::~function()@plt>
    0x219e777: lea    rdi,[rsp+0x170]
    0x219e77f: call   1ea8130 <std::__1::function<unsigned int (unsigned int, unsigned int)>::~function()@plt>
    0x219e784: lea    rdi,[rsp+0x1a0]
    0x219e78c: call   1eebaf0 <std::__1::function<unsigned int (unsigned int, unsigned int, int)>::~function()@plt>
    0x219e791: lea    rdi,[rsp+0x1d0]
    0x219e799: call   1f9f950 <std::__1::function<void (eastl::vector<int, eastl::allocator>&)>::~function()@plt>
    0x219e79e: jmp    219e83b
    0x219e7a3: mov    rbx,rax
    0x219e7a6: jmp    219e83b
    0x219e7ab: mov    rbx,rax
    0x219e7ae: jmp    219e83b
    0x219e7b3: mov    rbx,rax
    0x219e7b6: jmp    219e848
    0x219e7bb: mov    rbx,rax
    0x219e7be: jmp    219e848
    0x219e7c3: mov    rbx,rax
    0x219e7c6: jmp    219e83b
    0x219e7c8: mov    rbx,rax
    0x219e7cb: jmp    219e83b
    0x219e7cd: mov    rbx,rax
    0x219e7d0: jmp    219e83b
    0x219e7d2: mov    rbx,rax
    0x219e7d5: jmp    219e83b
    0x219e7d7: mov    rbx,rax
    0x219e7da: jmp    219e83b
    0x219e7dc: mov    rbx,rax
    0x219e7df: jmp    219e83b
    0x219e7e1: mov    rbx,rax
    0x219e7e4: jmp    219e83b
    0x219e7e6: jmp    219e82b
    0x219e7e8: jmp    219e82b
    0x219e7ea: mov    rbx,rax
    0x219e7ed: jmp    219e83b
    0x219e7ef: mov    rbx,rax
    0x219e7f2: jmp    219e83b
    0x219e7f4: mov    rbx,rax
    0x219e7f7: jmp    219e83b
    0x219e7f9: mov    rbx,rax
    0x219e7fc: jmp    219e83b
    0x219e7fe: mov    rbx,rax
    0x219e801: jmp    219e83b
    0x219e803: mov    rbx,rax
    0x219e806: jmp    219e83b
    0x219e808: mov    rbx,rax
    0x219e80b: jmp    219e83b
    0x219e80d: mov    rbx,rax
    0x219e810: jmp    219e83b
    0x219e812: mov    rbx,rax
    0x219e815: jmp    219e83b
    0x219e817: mov    rbx,rax
    0x219e81a: jmp    219e83b
    0x219e81c: mov    rbx,rax
    0x219e81f: jmp    219e83b
    0x219e821: mov    rbx,rax
    0x219e824: jmp    219e83b
    0x219e826: mov    rbx,rax
    0x219e829: jmp    219e83b
    0x219e82b: mov    rbx,rax
    0x219e82e: lea    rdi,[rsp+0x98]
    0x219e836: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x219e83b: lea    rdi,[rsp+0x108]
    0x219e843: call   21a0fc0 <Types::Vector<GameCore::AI::Tactical::PlanCombatMoves(Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> > const&, GameCore::AI::TargetList const&, Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >&, bool, bool)::PlotInfo, Types::LinearAlloc::Default<1u, 0u> >::~Vector()>
    0x219e848: lea    rdi,[rsp+0xb8]
    0x219e850: call   21a0ff0 <Types::Vector<GameCore::AI::Tactical::PlanCombatMoves(Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> > const&, GameCore::AI::TargetList const&, Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >&, bool, bool)::TargetDamageInfo, Types::LinearAlloc::Default<1u, 0u> >::~Vector()>
    0x219e855: mov    rdi,rbx
    0x219e858: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x219db00";
}
// XP2 pending 0x219e910
void GameCore::AI::Tactical::ExecuteAttack(const GameCore::AI::CombatOrderVector & orders) {
    /* XP2 assembly
    0x219e910: push   rbp
    0x219e911: push   r15
    0x219e913: push   r14
    0x219e915: push   r13
    0x219e917: push   r12
    0x219e919: push   rbx
    0x219e91a: sub    rsp,0x48
    0x219e91e: mov    rbx,rsi
    0x219e921: mov    r12,rdi
    0x219e924: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x219e929: mov    rcx,QWORD PTR [rax]
    0x219e92c: mov    rdi,rax
    0x219e92f: call   QWORD PTR [rcx+0xc0]
    0x219e935: mov    QWORD PTR [rsp+0x30],rax
    0x219e93a: mov    rdi,QWORD PTR [r12+0xa0]
    0x219e942: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x219e947: mov    QWORD PTR [rsp],rax
    0x219e94b: mov    rdi,rbx
    0x219e94e: call   1eeed70 <Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x219e953: mov    rbp,rax
    0x219e956: mov    QWORD PTR [rsp+0x8],rbx
    0x219e95b: mov    rdi,rbx
    0x219e95e: call   1e1fce0 <Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x219e963: mov    rbx,rax
    0x219e966: cmp    rbp,rbx
    0x219e969: je     219eacd
    0x219e96f: lea    r13,[rsp+0x10]
    0x219e974: mov    QWORD PTR [rsp+0x38],rbx
    0x219e979: nop    DWORD PTR [rax+0x0]
    0x219e980: cmp    DWORD PTR [rbp+0x2c],0x0
    0x219e984: js     219eac0
    0x219e98a: mov    rdi,rbp
    0x219e98d: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x219e992: mov    rdi,QWORD PTR [rsp]
    0x219e996: mov    esi,eax
    0x219e998: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x219e99d: mov    r14,rax
    0x219e9a0: test   r14,r14
    0x219e9a3: je     219eac0
    0x219e9a9: mov    rdi,r14
    0x219e9ac: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x219e9b1: test   al,al
    0x219e9b3: jne    219eac0
    0x219e9b9: mov    rdi,r14
    0x219e9bc: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x219e9c1: lea    r15,[rbp+0x10]
    0x219e9c5: mov    rdi,rax
    0x219e9c8: mov    rsi,r15
    0x219e9cb: call   1fac980 <GameCore::TPlotCoord2<int>::operator!=(GameCore::TPlotCoord2<int> const&) const@plt>
    0x219e9d0: test   al,al
    0x219e9d2: je     219eac0
    0x219e9d8: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x219e9dd: mov    rbx,r13
    0x219e9e0: mov    r13,rax
    0x219e9e3: mov    rax,QWORD PTR [r13+0x0]
    0x219e9e7: mov    rax,QWORD PTR [rax+0x68]
    0x219e9eb: mov    QWORD PTR [rsp+0x40],rax
    0x219e9f0: mov    esi,DWORD PTR [rbp+0x10]
    0x219e9f3: mov    edx,DWORD PTR [rbp+0x14]
    0x219e9f6: xor    ecx,ecx
    0x219e9f8: mov    rdi,rbx
    0x219e9fb: call   1f4f220 <GameCore::Unit::Operations::SwapUnits::MakeRequest(int, int, int)@plt>
    0x219ea00: xor    ecx,ecx
    0x219ea02: mov    rdi,r13
    0x219ea05: mov    r13,rbx
    0x219ea08: mov    rsi,r14
    0x219ea0b: mov    rdx,r13
    0x219ea0e: call   QWORD PTR [rsp+0x40]
    0x219ea12: mov    rdi,r13
    0x219ea15: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x219ea1a: mov    rdi,r14
    0x219ea1d: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x219ea22: mov    rdi,rax
    0x219ea25: mov    rsi,r15
    0x219ea28: call   1fac980 <GameCore::TPlotCoord2<int>::operator!=(GameCore::TPlotCoord2<int> const&) const@plt>
    0x219ea2d: test   al,al
    0x219ea2f: mov    rbx,QWORD PTR [rsp+0x38]
    0x219ea34: je     219eac0
    0x219ea3a: mov    rdi,r14
    0x219ea3d: call   1ebee30 <GameCore::Unit::IInstance::GetLocationLayer() const@plt>
    0x219ea42: mov    rdi,QWORD PTR [rsp+0x30]
    0x219ea47: mov    rsi,r15
    0x219ea4a: mov    edx,eax
    0x219ea4c: call   1e3c3f0 <GameCore::Map::UnitContainer::GetUnits(GameCore::PlotCoord const&, unsigned int) const@plt>
    0x219ea51: mov    r15,rax
    0x219ea54: mov    rdi,QWORD PTR [r12+0xa0]
    0x219ea5c: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x219ea61: mov    edi,eax
    0x219ea63: mov    rsi,r15
    0x219ea66: call   1ecf1c0 <GameCore::Unit::Placement::HasVisibleEnemyUnit(GameCore::PlayerTypes, GameCore::Map::ComponentIDFixedVector const&)@plt>
    0x219ea6b: test   al,al
    0x219ea6d: jne    219eac0
    0x219ea6f: mov    rdi,r14
    0x219ea72: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x219ea77: xor    edx,edx
    0x219ea79: mov    rdi,rax
    0x219ea7c: mov    rsi,r15
    0x219ea7f: call   1f60130 <GameCore::Unit::Placement::GetFriendlyUnitsOfTypeCount(GameCore::Formation::Instance const*, GameCore::Map::ComponentIDFixedVector const&, bool)@plt>
    0x219ea84: test   eax,eax
    0x219ea86: jne    219eac0
    0x219ea88: mov    esi,DWORD PTR [rbp+0x10]
    0x219ea8b: mov    edx,DWORD PTR [rbp+0x14]
    0x219ea8e: xor    ecx,ecx
    0x219ea90: mov    rdi,r13
    0x219ea93: call   1f3e370 <GameCore::Unit::Operations::MoveTo::MakeRequest(int, int, int)@plt>
    0x219ea98: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x219ea9d: mov    r8,QWORD PTR [rax]
    0x219eaa0: xor    ecx,ecx
    0x219eaa2: mov    rdi,rax
    0x219eaa5: mov    rsi,r14
    0x219eaa8: mov    rdx,r13
    0x219eaab: call   QWORD PTR [r8+0x68]
    0x219eaaf: mov    rdi,r13
    0x219eab2: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x219eab7: nop    WORD PTR [rax+rax*1+0x0]
    0x219eac0: add    rbp,0x38
    0x219eac4: cmp    rbx,rbp
    0x219eac7: jne    219e980
    0x219eacd: mov    rbp,QWORD PTR [rsp+0x8]
    0x219ead2: mov    rdi,rbp
    0x219ead5: call   1eeed70 <Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x219eada: mov    rbx,rax
    0x219eadd: mov    rdi,rbp
    0x219eae0: call   1e1fce0 <Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x219eae5: mov    rbp,rax
    0x219eae8: cmp    rbx,rbp
    0x219eaeb: je     219ec69
    0x219eaf1: lea    r13,[rsp+0x10]
    0x219eaf6: jmp    219ec50
    0x219eafb: nop    DWORD PTR [rax+rax*1+0x0]
    0x219eb00: mov    rdi,rbx
    0x219eb03: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x219eb08: mov    rdi,QWORD PTR [rsp]
    0x219eb0c: mov    esi,eax
    0x219eb0e: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x219eb13: mov    r14,rax
    0x219eb16: test   r14,r14
    0x219eb19: je     219ec60
    0x219eb1f: mov    rdi,r14
    0x219eb22: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x219eb27: test   al,al
    0x219eb29: jne    219ec60
    0x219eb2f: mov    rdi,r14
    0x219eb32: call   1f16830 <GameCore::Unit::Instance::CanMove() const@plt>
    0x219eb37: test   al,al
    0x219eb39: je     219ec60
    0x219eb3f: mov    rdi,r14
    0x219eb42: call   1e93350 <GameCore::Unit::Instance::GetBombardCombat() const@plt>
    0x219eb47: test   eax,eax
    0x219eb49: jle    219ec60
    0x219eb4f: lea    r15,[rbx+0x18]
    0x219eb53: mov    rdi,r15
    0x219eb56: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x219eb5b: test   al,al
    0x219eb5d: je     219eb91
    0x219eb5f: mov    rdi,r13
    0x219eb62: call   1eb4ce0 <GameCore::Unit::Operations::Request::Request()@plt>
    0x219eb67: mov    rdi,r15
    0x219eb6a: mov    rsi,r13
    0x219eb6d: call   1ed63a0 <GameCore::Unit::Operations::RangeAttack::MakeRequest(GameCore::PlotCoord const&, GameCore::Unit::Operations::Request*)@plt>
    0x219eb72: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x219eb77: mov    r8,QWORD PTR [rax]
    0x219eb7a: xor    ecx,ecx
    0x219eb7c: mov    rdi,rax
    0x219eb7f: mov    rsi,r14
    0x219eb82: mov    rdx,r13
    0x219eb85: call   QWORD PTR [r8+0x68]
    0x219eb89: mov    rdi,r13
    0x219eb8c: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x219eb91: cmp    BYTE PTR [rbx+0x34],0x0
    0x219eb95: je     219ebd9
    0x219eb97: mov    rdi,r13
    0x219eb9a: call   1e1c280 <GameCore::Unit::Commands::PlunderTradeRoute::MakeRequest()@plt>
    0x219eb9f: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x219eba4: mov    r9,QWORD PTR [rax]
    0x219eba7: xor    ecx,ecx
    0x219eba9: xor    r8d,r8d
    0x219ebac: mov    rdi,rax
    0x219ebaf: mov    rsi,r14
    0x219ebb2: mov    rdx,r13
    0x219ebb5: call   QWORD PTR [r9+0x50]
    0x219ebb9: test   al,al
    0x219ebbb: je     219ebd1
    0x219ebbd: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x219ebc2: mov    rcx,QWORD PTR [rax]
    0x219ebc5: mov    rdi,rax
    0x219ebc8: mov    rsi,r14
    0x219ebcb: mov    rdx,r13
    0x219ebce: call   QWORD PTR [rcx+0x60]
    0x219ebd1: mov    rdi,r13
    0x219ebd4: call   1f27520 <GameCore::Unit::Commands::Command::~Command()@plt>
    0x219ebd9: cmp    BYTE PTR [rbx+0x32],0x0
    0x219ebdd: je     219ec21
    0x219ebdf: mov    rdi,r13
    0x219ebe2: call   1f58ea0 <GameCore::Unit::Commands::CondemnHeretic::MakeRequest()@plt>
    0x219ebe7: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x219ebec: mov    r9,QWORD PTR [rax]
    0x219ebef: xor    ecx,ecx
    0x219ebf1: xor    r8d,r8d
    0x219ebf4: mov    rdi,rax
    0x219ebf7: mov    rsi,r14
    0x219ebfa: mov    rdx,r13
    0x219ebfd: call   QWORD PTR [r9+0x50]
    0x219ec01: test   al,al
    0x219ec03: je     219ec19
    0x219ec05: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x219ec0a: mov    rcx,QWORD PTR [rax]
    0x219ec0d: mov    rdi,rax
    0x219ec10: mov    rsi,r14
    0x219ec13: mov    rdx,r13
    0x219ec16: call   QWORD PTR [rcx+0x60]
    0x219ec19: mov    rdi,r13
    0x219ec1c: call   1f27520 <GameCore::Unit::Commands::Command::~Command()@plt>
    0x219ec21: mov    rdi,r14
    0x219ec24: call   1e3c890 <GameCore::Unit::Instance::FinishMoves()@plt>
    0x219ec29: mov    esi,0x1
    0x219ec2e: mov    rdi,r14
    0x219ec31: call   1f0b140 <GameCore::Unit::Instance::SetProcessedTurn(bool)@plt>
    0x219ec36: mov    rdi,r14
    0x219ec39: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x219ec3e: mov    rdi,r12
    0x219ec41: mov    esi,eax
    0x219ec43: call   1faca40 <GameCore::AI::Tactical::RemoveUnitFromTurnList(unsigned int)@plt>
    0x219ec48: jmp    219ec60
    0x219ec4a: nop    WORD PTR [rax+rax*1+0x0]
    0x219ec50: cmp    DWORD PTR [rbx+0x2c],0x0
    0x219ec54: js     219ec60
    0x219ec56: cmp    BYTE PTR [rbx+0x33],0x0
    0x219ec5a: je     219eb00
    0x219ec60: add    rbx,0x38
    0x219ec64: cmp    rbp,rbx
    0x219ec67: jne    219ec50
    0x219ec69: mov    rbp,QWORD PTR [rsp+0x8]
    0x219ec6e: mov    rdi,rbp
    0x219ec71: call   1eeed70 <Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x219ec76: mov    rbx,rax
    0x219ec79: mov    rdi,rbp
    0x219ec7c: call   1e1fce0 <Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x219ec81: mov    r13,rax
    0x219ec84: cmp    rbx,r13
    0x219ec87: jne    219ee50
    0x219ec8d: jmp    219ee69
    0x219ec92: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x219eca0: mov    rdi,rbx
    0x219eca3: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x219eca8: mov    rdi,QWORD PTR [rsp]
    0x219ecac: mov    esi,eax
    0x219ecae: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x219ecb3: mov    r14,rax
    0x219ecb6: xor    r15d,r15d
    0x219ecb9: xor    esi,esi
    0x219ecbb: mov    rdi,r14
    0x219ecbe: call   1f0cb90 <GameCore::Unit::Instance::GetCombat(bool) const@plt>
    0x219ecc3: mov    ebp,eax
    0x219ecc5: mov    rdi,r14
    0x219ecc8: call   1e0bfc0 <GameCore::Unit::Instance::GetRangedCombat() const@plt>
    0x219eccd: cmp    ebp,eax
    0x219eccf: jle    219ed06
    0x219ecd1: mov    rdi,r14
    0x219ecd4: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x219ecd9: test   rax,rax
    0x219ecdc: je     219ee42
    0x219ece2: mov    rdi,r14
    0x219ece5: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x219ecea: lea    rsi,[rbx+0x18]
    0x219ecee: mov    edx,0x1
    0x219ecf3: xor    ecx,ecx
    0x219ecf5: xor    r8d,r8d
    0x219ecf8: xor    r9d,r9d
    0x219ecfb: mov    rdi,rax
    0x219ecfe: call   1f246d0 <GameCore::AI::Planning::Instance::CanReach(GameCore::PlotCoord const&, unsigned int, bool, unsigned int, GameCore::PlotCoord*) const@plt>
    0x219ed03: mov    r15d,eax
    0x219ed06: test   r14,r14
    0x219ed09: je     219ee60
    0x219ed0f: mov    rdi,r14
    0x219ed12: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x219ed17: test   al,al
    0x219ed19: jne    219ee60
    0x219ed1f: mov    rdi,r14
    0x219ed22: call   1f16830 <GameCore::Unit::Instance::CanMove() const@plt>
    0x219ed27: test   al,al
    0x219ed29: je     219ee60
    0x219ed2f: mov    rdi,r14
    0x219ed32: call   1e0bfc0 <GameCore::Unit::Instance::GetRangedCombat() const@plt>
    0x219ed37: test   eax,eax
    0x219ed39: setle  al
    0x219ed3c: or     r15b,al
    0x219ed3f: jne    219ee60
    0x219ed45: lea    rbp,[rbx+0x18]
    0x219ed49: mov    rdi,rbp
    0x219ed4c: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x219ed51: test   al,al
    0x219ed53: lea    r15,[rsp+0x10]
    0x219ed58: je     219ed8b
    0x219ed5a: mov    rdi,r15
    0x219ed5d: call   1eb4ce0 <GameCore::Unit::Operations::Request::Request()@plt>
    0x219ed62: mov    rdi,rbp
    0x219ed65: mov    rsi,r15
    0x219ed68: call   1ed63a0 <GameCore::Unit::Operations::RangeAttack::MakeRequest(GameCore::PlotCoord const&, GameCore::Unit::Operations::Request*)@plt>
    0x219ed6d: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x219ed72: mov    rbp,QWORD PTR [rax]
    0x219ed75: xor    ecx,ecx
    0x219ed77: mov    rdi,rax
    0x219ed7a: mov    rsi,r14
    0x219ed7d: mov    rdx,r15
    0x219ed80: call   QWORD PTR [rbp+0x68]
    0x219ed83: mov    rdi,r15
    0x219ed86: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x219ed8b: cmp    BYTE PTR [rbx+0x34],0x0
    0x219ed8f: je     219edd2
    0x219ed91: mov    rdi,r15
    0x219ed94: call   1e1c280 <GameCore::Unit::Commands::PlunderTradeRoute::MakeRequest()@plt>
    0x219ed99: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x219ed9e: mov    rbp,QWORD PTR [rax]
    0x219eda1: xor    ecx,ecx
    0x219eda3: xor    r8d,r8d
    0x219eda6: mov    rdi,rax
    0x219eda9: mov    rsi,r14
    0x219edac: mov    rdx,r15
    0x219edaf: call   QWORD PTR [rbp+0x50]
    0x219edb2: test   al,al
    0x219edb4: je     219edca
    0x219edb6: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x219edbb: mov    rcx,QWORD PTR [rax]
    0x219edbe: mov    rdi,rax
    0x219edc1: mov    rsi,r14
    0x219edc4: mov    rdx,r15
    0x219edc7: call   QWORD PTR [rcx+0x60]
    0x219edca: mov    rdi,r15
    0x219edcd: call   1f27520 <GameCore::Unit::Commands::Command::~Command()@plt>
    0x219edd2: cmp    BYTE PTR [rbx+0x32],0x0
    0x219edd6: je     219ee19
    0x219edd8: mov    rdi,r15
    0x219eddb: call   1f58ea0 <GameCore::Unit::Commands::CondemnHeretic::MakeRequest()@plt>
    0x219ede0: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x219ede5: mov    rbp,QWORD PTR [rax]
    0x219ede8: xor    ecx,ecx
    0x219edea: xor    r8d,r8d
    0x219eded: mov    rdi,rax
    0x219edf0: mov    rsi,r14
    0x219edf3: mov    rdx,r15
    0x219edf6: call   QWORD PTR [rbp+0x50]
    0x219edf9: test   al,al
    0x219edfb: je     219ee11
    0x219edfd: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x219ee02: mov    rcx,QWORD PTR [rax]
    0x219ee05: mov    rdi,rax
    0x219ee08: mov    rsi,r14
    0x219ee0b: mov    rdx,r15
    0x219ee0e: call   QWORD PTR [rcx+0x60]
    0x219ee11: mov    rdi,r15
    0x219ee14: call   1f27520 <GameCore::Unit::Commands::Command::~Command()@plt>
    0x219ee19: mov    rdi,r14
    0x219ee1c: call   1e3c890 <GameCore::Unit::Instance::FinishMoves()@plt>
    0x219ee21: mov    esi,0x1
    0x219ee26: mov    rdi,r14
    0x219ee29: call   1f0b140 <GameCore::Unit::Instance::SetProcessedTurn(bool)@plt>
    0x219ee2e: mov    rdi,r14
    0x219ee31: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x219ee36: mov    rdi,r12
    0x219ee39: mov    esi,eax
    0x219ee3b: call   1faca40 <GameCore::AI::Tactical::RemoveUnitFromTurnList(unsigned int)@plt>
    0x219ee40: jmp    219ee60
    0x219ee42: xor    r15d,r15d
    0x219ee45: test   r14,r14
    0x219ee48: jne    219ed0f
    0x219ee4e: jmp    219ee60
    0x219ee50: cmp    DWORD PTR [rbx+0x2c],0x0
    0x219ee54: js     219ee60
    0x219ee56: cmp    BYTE PTR [rbx+0x33],0x0
    0x219ee5a: je     219eca0
    0x219ee60: add    rbx,0x38
    0x219ee64: cmp    r13,rbx
    0x219ee67: jne    219ee50
    0x219ee69: mov    rbp,QWORD PTR [rsp+0x8]
    0x219ee6e: mov    rdi,rbp
    0x219ee71: call   1eeed70 <Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x219ee76: mov    rbx,rax
    0x219ee79: mov    rdi,rbp
    0x219ee7c: call   1e1fce0 <Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x219ee81: mov    r14,rax
    0x219ee84: cmp    rbx,r14
    0x219ee87: je     219efed
    0x219ee8d: lea    r15,[rsp+0x10]
    0x219ee92: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x219eea0: cmp    DWORD PTR [rbx+0x2c],0x0
    0x219eea4: js     219efe0
    0x219eeaa: mov    rdi,rbx
    0x219eead: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x219eeb2: mov    rdi,QWORD PTR [rsp]
    0x219eeb6: mov    esi,eax
    0x219eeb8: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x219eebd: mov    r13,rax
    0x219eec0: test   r13,r13
    0x219eec3: je     219efe0
    0x219eec9: mov    rdi,r13
    0x219eecc: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x219eed1: test   al,al
    0x219eed3: jne    219efe0
    0x219eed9: lea    rbp,[rbx+0x18]
    0x219eedd: mov    rdi,rbp
    0x219eee0: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x219eee5: test   al,al
    0x219eee7: je     219ef29
    0x219eee9: mov    rdi,r15
    0x219eeec: call   1eb4ce0 <GameCore::Unit::Operations::Request::Request()@plt>
    0x219eef1: mov    rdi,rbp
    0x219eef4: mov    rsi,r15
    0x219eef7: call   1e574e0 <GameCore::Unit::Operations::MoveTo::MakeRequest(GameCore::PlotCoord const&, GameCore::Unit::Operations::Request*)@plt>
    0x219eefc: mov    rdi,QWORD PTR [rsp+0x18]
    0x219ef01: mov    esi,0x10
    0x219ef06: call   1dfea20 <GameCore::SharedParameters::Instance::SetModifiers(unsigned int)@plt>
    0x219ef0b: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x219ef10: mov    rbp,QWORD PTR [rax]
    0x219ef13: xor    ecx,ecx
    0x219ef15: mov    rdi,rax
    0x219ef18: mov    rsi,r13
    0x219ef1b: mov    rdx,r15
    0x219ef1e: call   QWORD PTR [rbp+0x68]
    0x219ef21: mov    rdi,r15
    0x219ef24: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x219ef29: cmp    BYTE PTR [rbx+0x34],0x0
    0x219ef2d: je     219ef70
    0x219ef2f: mov    rdi,r15
    0x219ef32: call   1e1c280 <GameCore::Unit::Commands::PlunderTradeRoute::MakeRequest()@plt>
    0x219ef37: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x219ef3c: mov    rbp,QWORD PTR [rax]
    0x219ef3f: xor    ecx,ecx
    0x219ef41: xor    r8d,r8d
    0x219ef44: mov    rdi,rax
    0x219ef47: mov    rsi,r13
    0x219ef4a: mov    rdx,r15
    0x219ef4d: call   QWORD PTR [rbp+0x50]
    0x219ef50: test   al,al
    0x219ef52: je     219ef68
    0x219ef54: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x219ef59: mov    rcx,QWORD PTR [rax]
    0x219ef5c: mov    rdi,rax
    0x219ef5f: mov    rsi,r13
    0x219ef62: mov    rdx,r15
    0x219ef65: call   QWORD PTR [rcx+0x60]
    0x219ef68: mov    rdi,r15
    0x219ef6b: call   1f27520 <GameCore::Unit::Commands::Command::~Command()@plt>
    0x219ef70: cmp    BYTE PTR [rbx+0x32],0x0
    0x219ef74: je     219efb7
    0x219ef76: mov    rdi,r15
    0x219ef79: call   1f58ea0 <GameCore::Unit::Commands::CondemnHeretic::MakeRequest()@plt>
    0x219ef7e: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x219ef83: mov    rbp,QWORD PTR [rax]
    0x219ef86: xor    ecx,ecx
    0x219ef88: xor    r8d,r8d
    0x219ef8b: mov    rdi,rax
    0x219ef8e: mov    rsi,r13
    0x219ef91: mov    rdx,r15
    0x219ef94: call   QWORD PTR [rbp+0x50]
    0x219ef97: test   al,al
    0x219ef99: je     219efaf
    0x219ef9b: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x219efa0: mov    rcx,QWORD PTR [rax]
    0x219efa3: mov    rdi,rax
    0x219efa6: mov    rsi,r13
    0x219efa9: mov    rdx,r15
    0x219efac: call   QWORD PTR [rcx+0x60]
    0x219efaf: mov    rdi,r15
    0x219efb2: call   1f27520 <GameCore::Unit::Commands::Command::~Command()@plt>
    0x219efb7: mov    rdi,r13
    0x219efba: call   1e3c890 <GameCore::Unit::Instance::FinishMoves()@plt>
    0x219efbf: mov    esi,0x1
    0x219efc4: mov    rdi,r13
    0x219efc7: call   1f0b140 <GameCore::Unit::Instance::SetProcessedTurn(bool)@plt>
    0x219efcc: mov    rdi,r13
    0x219efcf: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x219efd4: mov    rdi,r12
    0x219efd7: mov    esi,eax
    0x219efd9: call   1faca40 <GameCore::AI::Tactical::RemoveUnitFromTurnList(unsigned int)@plt>
    0x219efde: xchg   ax,ax
    0x219efe0: add    rbx,0x38
    0x219efe4: cmp    r14,rbx
    0x219efe7: jne    219eea0
    0x219efed: add    rsp,0x48
    0x219eff1: pop    rbx
    0x219eff2: pop    r12
    0x219eff4: pop    r13
    0x219eff6: pop    r14
    0x219eff8: pop    r15
    0x219effa: pop    rbp
    0x219effb: ret
    0x219effc: jmp    219f00c
    0x219effe: jmp    219f00c
    0x219f000: jmp    219f023
    0x219f002: jmp    219f023
    0x219f004: jmp    219f00c
    0x219f006: jmp    219f023
    0x219f008: jmp    219f023
    0x219f00a: jmp    219f00c
    0x219f00c: mov    rbx,rax
    0x219f00f: lea    rdi,[rsp+0x10]
    0x219f014: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x219f019: mov    rdi,rbx
    0x219f01c: call   1f76d40 <_Unwind_Resume@plt>
    0x219f021: jmp    219f023
    0x219f023: mov    rbx,rax
    0x219f026: lea    rdi,[rsp+0x10]
    0x219f02b: call   1f27520 <GameCore::Unit::Commands::Command::~Command()@plt>
    0x219f030: mov    rdi,rbx
    0x219f033: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x219e910";
}
// XP2 pending 0x2196490
void GameCore::AI::Tactical::RecruitUnits() {
    /* XP2 assembly
    0x2196490: push   r15
    0x2196492: push   r14
    0x2196494: push   rbx
    0x2196495: sub    rsp,0x10
    0x2196499: mov    rbx,rdi
    0x219649c: lea    r14,[rbx+0x168]
    0x21964a3: mov    rdi,r14
    0x21964a6: call   1f19490 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x21964ab: lea    r15,[rsp+0x8]
    0x21964b0: mov    rdi,r15
    0x21964b3: call   1e423a0 <GameCore::AI::TacticalAiRecruiter::TacticalAiRecruiter()@plt>
    0x21964b8: mov    rdi,QWORD PTR [rbx+0xa0]
    0x21964bf: call   1f0aff0 <GameCore::Player::Instance::GetAiControlManager()@plt>
    0x21964c4: mov    edx,DWORD PTR [rbx+0xf8]
    0x21964ca: mov    esi,0x3
    0x21964cf: xor    r8d,r8d
    0x21964d2: xor    r9d,r9d
    0x21964d5: mov    rdi,rax
    0x21964d8: mov    rcx,r15
    0x21964db: call   1e4f5a0 <GameCore::AI::Control::Manager::RecruitUnits(GameCore::AI::Control::ControlPriority, unsigned int, GameCore::AI::Control::UnitEvaluator*, int, bool) const@plt>
    0x21964e0: mov    rdi,QWORD PTR [rbx+0xa0]
    0x21964e7: call   1f0aff0 <GameCore::Player::Instance::GetAiControlManager()@plt>
    0x21964ec: mov    esi,DWORD PTR [rbx+0xf8]
    0x21964f2: mov    rdi,rax
    0x21964f5: mov    rdx,r14
    0x21964f8: call   1f27580 <GameCore::AI::Control::Manager::GetMyUnits(unsigned int, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x21964fd: add    rsp,0x10
    0x2196501: pop    rbx
    0x2196502: pop    r14
    0x2196504: pop    r15
    0x2196506: ret
    */
    throw "TODO: reconstruct 0x2196490";
}
// XP2 pending 0x2196470
void GameCore::AI::Tactical::EstablishPriorities() {
    /* XP2 assembly
    0x2196470: push   rax
    0x2196471: add    rdi,0xa8
    0x2196478: call   1ef8860 <FAutoVariable<GameCore::AI::MoveList, GameCore::AI::Tactical>::edit()@plt>
    0x219647d: mov    rdi,rax
    0x2196480: pop    rax
    0x2196481: jmp    1f167f0 <GameCore::AI::MoveList::Update()@plt>
    */
    throw "TODO: reconstruct 0x2196470";
}
// XP2 pending 0x2196510
void GameCore::AI::Tactical::AssignMoves() {
    /* XP2 assembly
    0x2196510: push   rbp
    0x2196511: push   r15
    0x2196513: push   r14
    0x2196515: push   r13
    0x2196517: push   r12
    0x2196519: push   rbx
    0x219651a: sub    rsp,0x28
    0x219651e: mov    QWORD PTR [rsp+0x8],rdi
    0x2196523: lea    rbp,[rdi+0xb8]
    0x219652a: mov    rdi,rbp
    0x219652d: call   1e47140 <GameCore::AI::MoveList::begin() const@plt>
    0x2196532: mov    rbx,rax
    0x2196535: mov    QWORD PTR [rsp+0x20],rbp
    0x219653a: mov    rdi,rbp
    0x219653d: call   1e17af0 <GameCore::AI::MoveList::end() const@plt>
    0x2196542: cmp    rbx,rax
    0x2196545: je     219690c
    0x219654b: mov    rax,QWORD PTR [rsp+0x8]
    0x2196550: lea    rcx,[rax+0x198]
    0x2196557: mov    QWORD PTR [rsp+0x18],rcx
    0x219655c: lea    r14,[rax+0x180]
    0x2196563: lea    rbp,[rax+0x168]
    0x219656a: mov    QWORD PTR [rsp+0x10],r14
    0x219656f: jmp    21967c0
    0x2196574: mov    rcx,QWORD PTR [rip+0x198226d]        # 3b187e8 <GameCore::AI::MOVE_CHASE_TARGET-0xe8048>
    0x219657b: cmp    eax,DWORD PTR [rcx]
    0x219657d: jne    219658e
    0x219657f: mov    rdi,QWORD PTR [rsp+0x8]
    0x2196584: call   1f3a130 <GameCore::AI::Tactical::PlotChaseTargetMoves()@plt>
    0x2196589: jmp    2196873
    0x219658e: mov    rcx,QWORD PTR [rip+0x1972cc3]        # 3b09258 <GameCore::AI::MOVE_COASTAL_RAID-0xf7610>
    0x2196595: cmp    eax,DWORD PTR [rcx]
    0x2196597: jne    21965a8
    0x2196599: mov    rdi,QWORD PTR [rsp+0x8]
    0x219659e: call   1f13870 <GameCore::AI::Tactical::PlotCoastalRaids()@plt>
    0x21965a3: jmp    2196873
    0x21965a8: mov    rcx,QWORD PTR [rip+0x197f659]        # 3b15c08 <GameCore::AI::MOVE_DEFEND_CAMP-0xeac18>
    0x21965af: cmp    eax,DWORD PTR [rcx]
    0x21965b1: jne    21965c2
    0x21965b3: mov    rdi,QWORD PTR [rsp+0x8]
    0x21965b8: call   1ea1720 <GameCore::AI::Tactical::PlotCampDefenseMoves()@plt>
    0x21965bd: jmp    2196873
    0x21965c2: mov    rcx,QWORD PTR [rip+0x198123f]        # 3b17808 <GameCore::AI::MOVE_GATHER_GOODY_HUT-0xe903c>
    0x21965c9: cmp    eax,DWORD PTR [rcx]
    0x21965cb: jne    21965dc
    0x21965cd: mov    rdi,QWORD PTR [rsp+0x8]
    0x21965d2: call   1e13dc0 <GameCore::AI::Tactical::PlotGoodyHutMoves()@plt>
    0x21965d7: jmp    2196873
    0x21965dc: mov    rcx,QWORD PTR [rip+0x197d7e5]        # 3b13dc8 <GameCore::AI::MOVE_HEAL-0xeca60>
    0x21965e3: cmp    eax,DWORD PTR [rcx]
    0x21965e5: jne    21965f6
    0x21965e7: mov    rdi,QWORD PTR [rsp+0x8]
    0x21965ec: call   1f01130 <GameCore::AI::Tactical::PlotHealMoves()@plt>
    0x21965f1: jmp    2196873
    0x21965f6: mov    rcx,QWORD PTR [rip+0x1987c1b]        # 3b1e218 <GameCore::AI::MOVE_MAKE_MILITARY_FORMATION-0xe2614>
    0x21965fd: cmp    eax,DWORD PTR [rcx]
    0x21965ff: jne    2196610
    0x2196601: mov    rdi,QWORD PTR [rsp+0x8]
    0x2196606: call   1eb2ce0 <GameCore::AI::Tactical::PlotMakeFormationMoves()@plt>
    0x219660b: jmp    2196873
    0x2196610: mov    rcx,QWORD PTR [rip+0x1983e19]        # 3b1a430 <GameCore::AI::MOVE_PILLAGE_IMPROVEMENT-0xe6408>
    0x2196617: cmp    eax,DWORD PTR [rcx]
    0x2196619: jne    2196624
    0x219661b: mov    rax,QWORD PTR [rip+0x1970386]        # 3b069a8 <GameCore::AI::TARGET_ENEMY_IMPROVEMENT-0xf9f20>
    0x2196622: jmp    2196636
    0x2196624: mov    rcx,QWORD PTR [rip+0x196f8dd]        # 3b05f08 <GameCore::AI::MOVE_PILLAGE_DISTRICT-0xfa934>
    0x219662b: cmp    eax,DWORD PTR [rcx]
    0x219662d: jne    2196647
    0x219662f: mov    rax,QWORD PTR [rip+0x1974732]        # 3b0ad68 <GameCore::AI::TARGET_ENEMY_PASSIVE_DISTRICT-0xf5b38>
    0x2196636: mov    esi,DWORD PTR [rax]
    0x2196638: mov    rdi,QWORD PTR [rsp+0x8]
    0x219663d: call   1e8e010 <GameCore::AI::Tactical::PlotPillageMoves(GameCore::AI::AiTargetType)@plt>
    0x2196642: jmp    2196873
    0x2196647: mov    rcx,QWORD PTR [rip+0x1974a7a]        # 3b0b0c8 <GameCore::AI::MOVE_PLUNDER_TRADER-0xf5778>
    0x219664e: cmp    eax,DWORD PTR [rcx]
    0x2196650: jne    2196661
    0x2196652: mov    rdi,QWORD PTR [rsp+0x8]
    0x2196657: call   1e55ac0 <GameCore::AI::Tactical::PlotPlunderTrader()@plt>
    0x219665c: jmp    2196873
    0x2196661: mov    rcx,QWORD PTR [rip+0x197c1a8]        # 3b12810 <GameCore::AI::MOVE_PROMOTE_UNIT-0xee03c>
    0x2196668: cmp    eax,DWORD PTR [rcx]
    0x219666a: jne    219667b
    0x219666c: mov    rdi,QWORD PTR [rsp+0x8]
    0x2196671: call   1f71220 <GameCore::AI::Tactical::PlotPromotionMoves()@plt>
    0x2196676: jmp    2196873
    0x219667b: mov    rcx,QWORD PTR [rip+0x198224e]        # 3b188d0 <GameCore::AI::MOVE_TO_SAFETY-0xe7f24>
    0x2196682: cmp    eax,DWORD PTR [rcx]
    0x2196684: jne    2196695
    0x2196686: mov    rdi,QWORD PTR [rsp+0x8]
    0x219668b: call   1e8dbe0 <GameCore::AI::Tactical::PlotMoveToSafety()@plt>
    0x2196690: jmp    2196873
    0x2196695: mov    rcx,QWORD PTR [rip+0x197768c]        # 3b0dd28 <GameCore::AI::MOVE_WANDER-0xf2b0c>
    0x219669c: cmp    eax,DWORD PTR [rcx]
    0x219669e: jne    21966af
    0x21966a0: mov    rdi,QWORD PTR [rsp+0x8]
    0x21966a5: call   1e69720 <GameCore::AI::Tactical::PlotWanderMoves()@plt>
    0x21966aa: jmp    2196873
    0x21966af: mov    rcx,QWORD PTR [rip+0x197eed2]        # 3b15588 <GameCore::AI::MOVE_WANDER_NEAR_CAMP-0xeb2d0>
    0x21966b6: cmp    eax,DWORD PTR [rcx]
    0x21966b8: jne    21966c9
    0x21966ba: mov    rdi,QWORD PTR [rsp+0x8]
    0x21966bf: call   1e968f0 <GameCore::AI::Tactical::PlotWanderNearCampMoves()@plt>
    0x21966c4: jmp    2196873
    0x21966c9: mov    rcx,QWORD PTR [rip+0x197d800]        # 3b13ed0 <GameCore::AI::MOVE_WANDER_NEAR_CITY-0xec994>
    0x21966d0: cmp    eax,DWORD PTR [rcx]
    0x21966d2: jne    21966e3
    0x21966d4: mov    rdi,QWORD PTR [rsp+0x8]
    0x21966d9: call   1e5a6d0 <GameCore::AI::Tactical::PlotWanderNearCityMoves()@plt>
    0x21966de: jmp    2196873
    0x21966e3: mov    rcx,QWORD PTR [rip+0x197eb1e]        # 3b15208 <GameCore::AI::MOVE_ATTACK_ENEMY_DISTRICT-0xeb608>
    0x21966ea: cmp    eax,DWORD PTR [rcx]
    0x21966ec: jne    21966fd
    0x21966ee: mov    rdi,QWORD PTR [rsp+0x8]
    0x21966f3: call   1f3d4d0 <GameCore::AI::Tactical::PlotAttackDistrictMoves()@plt>
    0x21966f8: jmp    2196873
    0x21966fd: mov    rcx,QWORD PTR [rip+0x19753f4]        # 3b0baf8 <GameCore::AI::MOVE_AIR_ASSAULT-0xf4d7c>
    0x2196704: cmp    eax,DWORD PTR [rcx]
    0x2196706: jne    2196717
    0x2196708: mov    rdi,QWORD PTR [rsp+0x8]
    0x219670d: call   1f046f0 <GameCore::AI::Tactical::PlotAirAssaultMoves()@plt>
    0x2196712: jmp    2196873
    0x2196717: mov    rcx,QWORD PTR [rip+0x1983c8a]        # 3b1a3a8 <GameCore::AI::MOVE_AIR_DEPLOY-0xe64c8>
    0x219671e: cmp    eax,DWORD PTR [rcx]
    0x2196720: jne    2196731
    0x2196722: mov    rdi,QWORD PTR [rsp+0x8]
    0x2196727: call   1eb21e0 <GameCore::AI::Tactical::PlotAirDeployMoves()@plt>
    0x219672c: jmp    2196873
    0x2196731: mov    rcx,QWORD PTR [rip+0x197cea0]        # 3b135d8 <GameCore::AI::MOVE_AIR_REBASE-0xed2a0>
    0x2196738: cmp    eax,DWORD PTR [rcx]
    0x219673a: jne    219674b
    0x219673c: mov    rdi,QWORD PTR [rsp+0x8]
    0x2196741: call   1e19500 <GameCore::AI::Tactical::PlotAirRebaseMoves()@plt>
    0x2196746: jmp    2196873
    0x219674b: mov    rcx,QWORD PTR [rip+0x19799c6]        # 3b10118 <GameCore::AI::MOVE_ATTACK_LEADER_FORMATION-0xf06fc>
    0x2196752: cmp    eax,DWORD PTR [rcx]
    0x2196754: jne    2196765
    0x2196756: mov    rdi,QWORD PTR [rsp+0x8]
    0x219675b: call   1e60ae0 <GameCore::AI::Tactical::PlotLeaderFormationMoves()@plt>
    0x2196760: jmp    2196873
    0x2196765: mov    rcx,QWORD PTR [rip+0x198a0f4]        # 3b20860 <GameCore::AI::MOVE_ATTACK_SUPPORT_FORMATION-0xdffb8>
    0x219676c: cmp    eax,DWORD PTR [rcx]
    0x219676e: jne    219677f
    0x2196770: mov    rdi,QWORD PTR [rsp+0x8]
    0x2196775: call   1f6bd40 <GameCore::AI::Tactical::PlotSupportFormationMoves()@plt>
    0x219677a: jmp    2196873
    0x219677f: mov    rcx,QWORD PTR [rip+0x19790e2]        # 3b0f868 <GameCore::AI::MOVE_BARBARIAN_RAMPAGE-0xf1014>
    0x2196786: cmp    eax,DWORD PTR [rcx]
    0x2196788: jne    2196799
    0x219678a: mov    rdi,QWORD PTR [rsp+0x8]
    0x219678f: call   1eeeb40 <GameCore::AI::Tactical::PlotBarbarianRampageMoves()@plt>
    0x2196794: jmp    2196873
    0x2196799: mov    rcx,QWORD PTR [rip+0x1982090]        # 3b18830 <GameCore::AI::MOVE_ZOMBIE_HORDE-0xe8050>
    0x21967a0: cmp    eax,DWORD PTR [rcx]
    0x21967a2: jne    2196873
    0x21967a8: mov    rdi,QWORD PTR [rsp+0x8]
    0x21967ad: call   1f28130 <GameCore::AI::Tactical::PlotZombieHordeMoves()@plt>
    0x21967b2: jmp    2196873
    0x21967b7: nop    WORD PTR [rax+rax*1+0x0]
    0x21967c0: mov    rdi,QWORD PTR [rsp+0x18]
    0x21967c5: call   1edace0 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x21967ca: mov    rdi,r14
    0x21967cd: call   1f19490 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x21967d2: mov    rdi,rbx
    0x21967d5: call   1f04c30 <GameCore::AI::Move::GetType() const@plt>
    0x21967da: mov    rcx,QWORD PTR [rip+0x197bad7]        # 3b122b8 <GameCore::AI::MOVE_ATTACK_CAMP-0xee56c>
    0x21967e1: cmp    eax,DWORD PTR [rcx]
    0x21967e3: jne    2196800
    0x21967e5: mov    rdi,QWORD PTR [rsp+0x8]
    0x21967ea: call   1ee5050 <GameCore::AI::Tactical::PlotBarbarianCampMoves()@plt>
    0x21967ef: jmp    2196873
    0x21967f4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2196800: mov    rcx,QWORD PTR [rip+0x1989799]        # 3b1ffa0 <GameCore::AI::MOVE_ATTACK_CIVILIANS-0xe086c>
    0x2196807: cmp    eax,DWORD PTR [rcx]
    0x2196809: jne    2196820
    0x219680b: mov    rdi,QWORD PTR [rsp+0x8]
    0x2196810: call   1fa4ee0 <GameCore::AI::Tactical::PlotCivilianAttackMoves()@plt>
    0x2196815: jmp    2196873
    0x2196817: nop    WORD PTR [rax+rax*1+0x0]
    0x2196820: mov    rcx,QWORD PTR [rip+0x1987311]        # 3b1db38 <GameCore::AI::MOVE_ATTACK_HIGH_PRIORITY-0xe2cc8>
    0x2196827: cmp    eax,DWORD PTR [rcx]
    0x2196829: jne    219683b
    0x219682b: mov    rax,QWORD PTR [rip+0x196fb16]        # 3b06348 <GameCore::AI::TARGET_HIGH_PRIORITY_UNIT-0xfa57c>
    0x2196832: mov    esi,DWORD PTR [rax]
    0x2196834: mov    edx,0x1
    0x2196839: jmp    2196869
    0x219683b: mov    rcx,QWORD PTR [rip+0x197c866]        # 3b130a8 <GameCore::AI::MOVE_ATTACK_MEDIUM_PRIORITY-0xed75c>
    0x2196842: cmp    eax,DWORD PTR [rcx]
    0x2196844: jne    219684f
    0x2196846: mov    rax,QWORD PTR [rip+0x1985ed3]        # 3b1c720 <GameCore::AI::TARGET_MEDIUM_PRIORITY_UNIT-0xe41a0>
    0x219684d: jmp    2196865
    0x219684f: mov    rcx,QWORD PTR [rip+0x197f1ea]        # 3b15a40 <GameCore::AI::MOVE_ATTACK_LOW_PRIORITY-0xeadc8>
    0x2196856: cmp    eax,DWORD PTR [rcx]
    0x2196858: jne    2196574
    0x219685e: mov    rax,QWORD PTR [rip+0x1989813]        # 3b20078 <GameCore::AI::TARGET_LOW_PRIORITY_UNIT-0xe0844>
    0x2196865: mov    esi,DWORD PTR [rax]
    0x2196867: xor    edx,edx
    0x2196869: mov    rdi,QWORD PTR [rsp+0x8]
    0x219686e: call   1e84790 <GameCore::AI::Tactical::PlotAttackUnitMoves(GameCore::AI::AiTargetType, bool)@plt>
    0x2196873: mov    rdi,r14
    0x2196876: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x219687b: mov    r12,rax
    0x219687e: mov    rdi,r14
    0x2196881: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2196886: mov    r14,rax
    0x2196889: cmp    r12,r14
    0x219688c: jne    2196899
    0x219688e: jmp    21968f0
    0x2196890: add    r12,0x4
    0x2196894: cmp    r12,r14
    0x2196897: je     21968f0
    0x2196899: mov    r13d,DWORD PTR [r12]
    0x219689d: mov    rdi,rbp
    0x21968a0: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x21968a5: mov    r15,rax
    0x21968a8: mov    rdi,rbp
    0x21968ab: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x21968b0: cmp    r15,rax
    0x21968b3: je     21968ce
    0x21968b5: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21968c0: cmp    DWORD PTR [r15],r13d
    0x21968c3: je     21968ce
    0x21968c5: add    r15,0x4
    0x21968c9: cmp    rax,r15
    0x21968cc: jne    21968c0
    0x21968ce: mov    rdi,rbp
    0x21968d1: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x21968d6: cmp    r15,rax
    0x21968d9: je     2196890
    0x21968db: mov    rdi,rbp
    0x21968de: mov    rsi,r15
    0x21968e1: call   1ebf5c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::erase(unsigned int*)@plt>
    0x21968e6: jmp    2196890
    0x21968e8: nop    DWORD PTR [rax+rax*1+0x0]
    0x21968f0: add    rbx,0x8
    0x21968f4: mov    rdi,QWORD PTR [rsp+0x20]
    0x21968f9: call   1e17af0 <GameCore::AI::MoveList::end() const@plt>
    0x21968fe: cmp    rbx,rax
    0x2196901: mov    r14,QWORD PTR [rsp+0x10]
    0x2196906: jne    21967c0
    0x219690c: add    rsp,0x28
    0x2196910: pop    rbx
    0x2196911: pop    r12
    0x2196913: pop    r13
    0x2196915: pop    r14
    0x2196917: pop    r15
    0x2196919: pop    rbp
    0x219691a: ret
    */
    throw "TODO: reconstruct 0x2196510";
}
// XP2 pending 0x219c2d0
void GameCore::AI::Tactical::GatherUnitMoveList() {
    /* XP2 assembly
    0x219c2d0: push   rbp
    0x219c2d1: push   r15
    0x219c2d3: push   r14
    0x219c2d5: push   r13
    0x219c2d7: push   r12
    0x219c2d9: push   rbx
    0x219c2da: sub    rsp,0x38
    0x219c2de: mov    r12,rdi
    0x219c2e1: mov    rdi,QWORD PTR [r12+0xa0]
    0x219c2e9: call   1f9dbc0 <GameCore::Player::Instance::EditUnits()@plt>
    0x219c2ee: mov    r14,rax
    0x219c2f1: lea    r15,[r12+0x198]
    0x219c2f9: mov    rdi,r15
    0x219c2fc: call   1edace0 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x219c301: add    r12,0x168
    0x219c308: mov    rdi,r12
    0x219c30b: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x219c310: mov    rbx,rax
    0x219c313: mov    rdi,r12
    0x219c316: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x219c31b: cmp    rbx,rax
    0x219c31e: je     219c3aa
    0x219c324: lea    r13,[rsp+0x8]
    0x219c329: nop    DWORD PTR [rax+0x0]
    0x219c330: mov    esi,DWORD PTR [rbx]
    0x219c332: mov    rdi,r14
    0x219c335: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x219c33a: mov    rbp,rax
    0x219c33d: test   rbp,rbp
    0x219c340: je     219c399
    0x219c342: mov    rdi,rbp
    0x219c345: call   1e07700 <GameCore::Unit::IInstance::HasProcessedTurn() const@plt>
    0x219c34a: test   al,al
    0x219c34c: jne    219c399
    0x219c34e: mov    rdi,r13
    0x219c351: call   1ef1d60 <GameCore::AI::TacticalUnit::TacticalUnit()@plt>
    0x219c356: mov    rdi,rbp
    0x219c359: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x219c35e: mov    rdi,r13
    0x219c361: mov    esi,eax
    0x219c363: call   1f11390 <GameCore::AI::TacticalUnit::SetID(int)@plt>
    0x219c368: mov    rdi,rbp
    0x219c36b: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x219c370: mov    rdi,r13
    0x219c373: mov    esi,eax
    0x219c375: call   1e7b280 <GameCore::AI::TacticalUnit::SetUnitType(GameCore::UnitTypes)@plt>
    0x219c37a: xor    esi,esi
    0x219c37c: mov    rdi,rbp
    0x219c37f: call   1f0cb90 <GameCore::Unit::Instance::GetCombat(bool) const@plt>
    0x219c384: mov    rdi,r13
    0x219c387: mov    esi,eax
    0x219c389: call   1fb2bb0 <GameCore::AI::TacticalUnit::SetAuxIntData(int)@plt>
    0x219c38e: mov    rdi,r15
    0x219c391: mov    rsi,r13
    0x219c394: call   1f4b590 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::TacticalUnit const&)@plt>
    0x219c399: add    rbx,0x4
    0x219c39d: mov    rdi,r12
    0x219c3a0: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x219c3a5: cmp    rbx,rax
    0x219c3a8: jne    219c330
    0x219c3aa: add    rsp,0x38
    0x219c3ae: pop    rbx
    0x219c3af: pop    r12
    0x219c3b1: pop    r13
    0x219c3b3: pop    r14
    0x219c3b5: pop    r15
    0x219c3b7: pop    rbp
    0x219c3b8: ret
    */
    throw "TODO: reconstruct 0x219c2d0";
}
// XP2 pending 0x219c3c0
bool GameCore::AI::Tactical::FindUnitsInStrikingDistance(const GameCore::Map::Plot::Instance * plot, int numTurns, bool allowRangeFire, bool ignoreMeleeInCombatDistrict, GameCore::UnitAITypes excludedUnits) {
    /* XP2 assembly
    0x219c3c0: push   rbp
    0x219c3c1: push   r15
    0x219c3c3: push   r14
    0x219c3c5: push   r13
    0x219c3c7: push   r12
    0x219c3c9: push   rbx
    0x219c3ca: sub    rsp,0x78
    0x219c3ce: mov    ebp,r9d
    0x219c3d1: mov    DWORD PTR [rsp+0x34],r8d
    0x219c3d6: mov    DWORD PTR [rsp+0x30],ecx
    0x219c3da: mov    DWORD PTR [rsp+0x2c],edx
    0x219c3de: mov    QWORD PTR [rsp+0x20],rsi
    0x219c3e3: mov    rbx,rdi
    0x219c3e6: lea    r15,[rbx+0x198]
    0x219c3ed: mov    rdi,r15
    0x219c3f0: call   1edace0 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x219c3f5: mov    rdi,QWORD PTR [rbx+0xa0]
    0x219c3fc: call   1f9dbc0 <GameCore::Player::Instance::EditUnits()@plt>
    0x219c401: mov    r12,rax
    0x219c404: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x219c409: mov    QWORD PTR [rsp+0x38],rbx
    0x219c40e: lea    r14,[rbx+0x168]
    0x219c415: mov    rdi,r14
    0x219c418: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x219c41d: mov    r13,rax
    0x219c420: mov    rdi,r14
    0x219c423: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x219c428: cmp    r13,rax
    0x219c42b: je     219c6e5
    0x219c431: xor    eax,eax
    0x219c433: mov    QWORD PTR [rsp+0x10],rax
    0x219c438: mov    QWORD PTR [rsp+0x18],r15
    0x219c43d: mov    DWORD PTR [rsp+0xc],ebp
    0x219c441: jmp    219c4e0
    0x219c446: mov    rdi,rbx
    0x219c449: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x219c44e: mov    rcx,QWORD PTR [rax]
    0x219c451: mov    rdi,rax
    0x219c454: call   QWORD PTR [rcx+0x38]
    0x219c457: mov    rdi,rax
    0x219c45a: call   1f985f0 <GameCore::Map::Plot::CityAttributes::GetDistrictType() const@plt>
    0x219c45f: mov    ebp,eax
    0x219c461: cmp    ebp,0xffffffff
    0x219c464: je     219c562
    0x219c46a: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x219c46f: mov    rdi,rax
    0x219c472: mov    esi,ebp
    0x219c474: call   1ecc450 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::At(unsigned int) const@plt>
    0x219c479: lea    rcx,[rsp+0x48]
    0x219c47e: mov    rdi,rcx
    0x219c481: mov    rsi,rax
    0x219c484: call   1ed93b0 <GameCore::Definition::District::GetHitPoints() const@plt>
    0x219c489: lea    rdi,[rsp+0x48]
    0x219c48e: call   1fac600 <GameCore::Optional<int>::IsValid() const@plt>
    0x219c493: test   al,al
    0x219c495: je     219c562
    0x219c49b: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x219c4a0: mov    rdi,rax
    0x219c4a3: mov    esi,ebp
    0x219c4a5: call   1ecc450 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::At(unsigned int) const@plt>
    0x219c4aa: lea    rbp,[rsp+0x40]
    0x219c4af: mov    rdi,rbp
    0x219c4b2: mov    rsi,rax
    0x219c4b5: call   1ed93b0 <GameCore::Definition::District::GetHitPoints() const@plt>
    0x219c4ba: mov    rdi,rbp
    0x219c4bd: call   1eed380 <GameCore::Optional<int>::Get()@plt>
    0x219c4c2: cmp    DWORD PTR [rax],0x0
    0x219c4c5: jg     219c6c2
    0x219c4cb: jmp    219c562
    0x219c4d0: mov    QWORD PTR [rsp+0x10],rbx
    0x219c4d5: jmp    219c6c2
    0x219c4da: nop    WORD PTR [rax+rax*1+0x0]
    0x219c4e0: mov    esi,DWORD PTR [r13+0x0]
    0x219c4e4: mov    rdi,r12
    0x219c4e7: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x219c4ec: mov    rbx,rax
    0x219c4ef: test   rbx,rbx
    0x219c4f2: je     219c6d0
    0x219c4f8: mov    rdi,rbx
    0x219c4fb: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x219c500: test   al,al
    0x219c502: jne    219c6d0
    0x219c508: cmp    ebp,0xffffffff
    0x219c50b: je     219c52f
    0x219c50d: mov    rdi,rbx
    0x219c510: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x219c515: mov    rcx,QWORD PTR [rsp+0x38]
    0x219c51a: mov    esi,DWORD PTR [rcx+0x1b0]
    0x219c520: mov    edi,eax
    0x219c522: call   1f756d0 <GameCore::AI::UnitProduction::HasUnitAiType(GameCore::UnitTypes, GameCore::UnitAITypes)@plt>
    0x219c527: test   al,al
    0x219c529: jne    219c6d0
    0x219c52f: mov    rdi,rbx
    0x219c532: call   1e094b0 <GameCore::Unit::Instance::IsCombat() const@plt>
    0x219c537: test   al,al
    0x219c539: je     219c6d0
    0x219c53f: cmp    BYTE PTR [rsp+0x34],0x0
    0x219c544: je     219c562
    0x219c546: mov    rdi,rbx
    0x219c549: call   1ec2d60 <GameCore::Unit::Instance::GetRange() const@plt>
    0x219c54e: test   eax,eax
    0x219c550: jne    219c562
    0x219c552: mov    rdi,rbx
    0x219c555: call   1e93350 <GameCore::Unit::Instance::GetBombardCombat() const@plt>
    0x219c55a: test   eax,eax
    0x219c55c: je     219c446
    0x219c562: mov    rdi,rbx
    0x219c565: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x219c56a: mov    rbp,rax
    0x219c56d: test   rbp,rbp
    0x219c570: je     219c6c2
    0x219c576: lea    rax,[rsp+0x48]
    0x219c57b: mov    rdi,rax
    0x219c57e: mov    rsi,QWORD PTR [rsp+0x20]
    0x219c583: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x219c588: xor    r15d,r15d
    0x219c58b: mov    r8d,0x0
    0x219c591: cmp    BYTE PTR [rsp+0x30],0x0
    0x219c596: je     219c5b1
    0x219c598: mov    rdi,rbx
    0x219c59b: call   1e0bfc0 <GameCore::Unit::Instance::GetRangedCombat() const@plt>
    0x219c5a0: test   eax,eax
    0x219c5a2: setg   r15b
    0x219c5a6: mov    rdi,rbx
    0x219c5a9: call   1ec2d60 <GameCore::Unit::Instance::GetRange() const@plt>
    0x219c5ae: mov    r8d,eax
    0x219c5b1: movzx  ecx,r15b
    0x219c5b5: xor    r9d,r9d
    0x219c5b8: mov    rdi,rbp
    0x219c5bb: lea    rbp,[rsp+0x48]
    0x219c5c0: mov    rsi,rbp
    0x219c5c3: mov    edx,DWORD PTR [rsp+0x2c]
    0x219c5c7: call   1f246d0 <GameCore::AI::Planning::Instance::CanReach(GameCore::PlotCoord const&, unsigned int, bool, unsigned int, GameCore::PlotCoord*) const@plt>
    0x219c5cc: test   al,al
    0x219c5ce: je     219c6bd
    0x219c5d4: mov    rdi,rbx
    0x219c5d7: call   1f73000 <GameCore::Unit::IInstance::GetAIType() const@plt>
    0x219c5dc: cmp    eax,0x4
    0x219c5df: mov    r15,QWORD PTR [rsp+0x18]
    0x219c5e4: jne    219c5f6
    0x219c5e6: mov    rdi,r15
    0x219c5e9: call   1e77db0 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x219c5ee: test   eax,eax
    0x219c5f0: je     219c4d0
    0x219c5f6: mov    rax,QWORD PTR [rsp+0x10]
    0x219c5fb: test   rax,rax
    0x219c5fe: je     219c65e
    0x219c600: mov    r15,rax
    0x219c603: mov    rdi,rbp
    0x219c606: call   1ef1d60 <GameCore::AI::TacticalUnit::TacticalUnit()@plt>
    0x219c60b: mov    rdi,r15
    0x219c60e: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x219c613: mov    rdi,rbp
    0x219c616: mov    esi,eax
    0x219c618: call   1f11390 <GameCore::AI::TacticalUnit::SetID(int)@plt>
    0x219c61d: mov    rdi,r15
    0x219c620: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x219c625: mov    rdi,rbp
    0x219c628: mov    esi,eax
    0x219c62a: call   1e7b280 <GameCore::AI::TacticalUnit::SetUnitType(GameCore::UnitTypes)@plt>
    0x219c62f: mov    rdi,r15
    0x219c632: mov    r15,QWORD PTR [rsp+0x18]
    0x219c637: call   1e0bfc0 <GameCore::Unit::Instance::GetRangedCombat() const@plt>
    0x219c63c: mov    rdi,rbp
    0x219c63f: mov    esi,eax
    0x219c641: call   1fb2bb0 <GameCore::AI::TacticalUnit::SetAuxIntData(int)@plt>
    0x219c646: mov    rdi,rbp
    0x219c649: mov    rsi,QWORD PTR [rsp+0x20]
    0x219c64e: call   1e625d0 <GameCore::AI::TacticalUnit::SetTarget(GameCore::Map::Plot::Instance const*)@plt>
    0x219c653: mov    rdi,r15
    0x219c656: mov    rsi,rbp
    0x219c659: call   1f4b590 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::TacticalUnit const&)@plt>
    0x219c65e: mov    rdi,rbp
    0x219c661: call   1ef1d60 <GameCore::AI::TacticalUnit::TacticalUnit()@plt>
    0x219c666: mov    rdi,rbx
    0x219c669: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x219c66e: mov    rdi,rbp
    0x219c671: mov    esi,eax
    0x219c673: call   1f11390 <GameCore::AI::TacticalUnit::SetID(int)@plt>
    0x219c678: mov    rdi,rbx
    0x219c67b: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x219c680: mov    rdi,rbp
    0x219c683: mov    esi,eax
    0x219c685: call   1e7b280 <GameCore::AI::TacticalUnit::SetUnitType(GameCore::UnitTypes)@plt>
    0x219c68a: mov    rdi,rbx
    0x219c68d: call   1e0bfc0 <GameCore::Unit::Instance::GetRangedCombat() const@plt>
    0x219c692: mov    rdi,rbp
    0x219c695: mov    esi,eax
    0x219c697: call   1fb2bb0 <GameCore::AI::TacticalUnit::SetAuxIntData(int)@plt>
    0x219c69c: mov    rdi,rbp
    0x219c69f: mov    rsi,QWORD PTR [rsp+0x20]
    0x219c6a4: call   1e625d0 <GameCore::AI::TacticalUnit::SetTarget(GameCore::Map::Plot::Instance const*)@plt>
    0x219c6a9: mov    rdi,r15
    0x219c6ac: mov    rsi,rbp
    0x219c6af: call   1f4b590 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::TacticalUnit const&)@plt>
    0x219c6b4: xor    eax,eax
    0x219c6b6: mov    QWORD PTR [rsp+0x10],rax
    0x219c6bb: jmp    219c6c2
    0x219c6bd: mov    r15,QWORD PTR [rsp+0x18]
    0x219c6c2: mov    ebp,DWORD PTR [rsp+0xc]
    0x219c6c6: cs nop WORD PTR [rax+rax*1+0x0]
    0x219c6d0: add    r13,0x4
    0x219c6d4: mov    rdi,r14
    0x219c6d7: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x219c6dc: cmp    r13,rax
    0x219c6df: jne    219c4e0
    0x219c6e5: mov    rdi,r15
    0x219c6e8: call   1f0fe40 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x219c6ed: mov    rbx,rax
    0x219c6f0: mov    rdi,r15
    0x219c6f3: call   1f3f0a0 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x219c6f8: mov    rdi,rbx
    0x219c6fb: mov    rsi,rax
    0x219c6fe: call   1fa5310 <void eastl::stable_sort<GameCore::AI::TacticalUnit*>(GameCore::AI::TacticalUnit*, GameCore::AI::TacticalUnit*)@plt>
    0x219c703: mov    rdi,r15
    0x219c706: call   1e77db0 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x219c70b: test   eax,eax
    0x219c70d: setne  al
    0x219c710: add    rsp,0x78
    0x219c714: pop    rbx
    0x219c715: pop    r12
    0x219c717: pop    r13
    0x219c719: pop    r14
    0x219c71b: pop    r15
    0x219c71d: pop    rbp
    0x219c71e: ret
    */
    throw "TODO: reconstruct 0x219c3c0";
}
// XP2 pending 0x2196d80
void GameCore::AI::Tactical::PlotAttackUnitMoves(GameCore::AI::AiTargetType targetType, bool allowPoorOdds) {
    /* XP2 assembly
    0x2196d80: push   rbp
    0x2196d81: push   r15
    0x2196d83: push   r14
    0x2196d85: push   r13
    0x2196d87: push   r12
    0x2196d89: push   rbx
    0x2196d8a: sub    rsp,0xd8
    0x2196d91: mov    r13d,edx
    0x2196d94: mov    r14,rdi
    0x2196d97: mov    DWORD PTR [rsp+0xc],esi
    0x2196d9b: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2196da0: mov    rcx,QWORD PTR [rax]
    0x2196da3: mov    esi,0xa5819a7c
    0x2196da8: mov    rdi,rax
    0x2196dab: call   QWORD PTR [rcx+0x48]
    0x2196dae: mov    QWORD PTR [rsp+0x18],rax
    0x2196db3: mov    rdi,QWORD PTR [r14+0xa0]
    0x2196dba: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x2196dbf: mov    rdi,rax
    0x2196dc2: call   1f0e640 <GameCore::AI::Targets::begin() const@plt>
    0x2196dc7: mov    rbp,rax
    0x2196dca: mov    rdi,QWORD PTR [r14+0xa0]
    0x2196dd1: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x2196dd6: mov    rdi,rax
    0x2196dd9: call   1e9b5b0 <GameCore::AI::Targets::end() const@plt>
    0x2196dde: cmp    rbp,rax
    0x2196de1: je     2197201
    0x2196de7: lea    r12,[r14+0x198]
    0x2196dee: xor    r13b,0x1
    0x2196df2: mov    rbx,QWORD PTR [rip+0x19721c7]        # 3b08fc0 <GameCore::AI::TARGET_RELIGIOUS_UNIT-0xf78f0>
    0x2196df9: mov    DWORD PTR [rsp+0x2c],r13d
    0x2196dfe: mov    QWORD PTR [rsp+0x68],r12
    0x2196e03: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2196e10: mov    eax,DWORD PTR [rbp+0x0]
    0x2196e13: mov    ecx,DWORD PTR [rsp+0xc]
    0x2196e17: cmp    eax,ecx
    0x2196e19: je     2196e32
    0x2196e1b: mov    rdx,QWORD PTR [rip+0x1989256]        # 3b20078 <GameCore::AI::TARGET_LOW_PRIORITY_UNIT-0xe0844>
    0x2196e22: cmp    ecx,DWORD PTR [rdx]
    0x2196e24: jne    21971e0
    0x2196e2a: cmp    eax,DWORD PTR [rbx]
    0x2196e2c: jne    21971e0
    0x2196e32: cmp    eax,DWORD PTR [rbx]
    0x2196e34: jne    2196e67
    0x2196e36: mov    rdi,QWORD PTR [r14+0xa0]
    0x2196e3d: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2196e42: mov    rbx,rax
    0x2196e45: lea    rdi,[rbp+0x10]
    0x2196e49: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x2196e4e: mov    rdi,rbx
    0x2196e51: mov    rbx,QWORD PTR [rip+0x1972168]        # 3b08fc0 <GameCore::AI::TARGET_RELIGIOUS_UNIT-0xf78f0>
    0x2196e58: mov    esi,eax
    0x2196e5a: call   1fb8b98 <GameCore::Player::Diplomacy::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x2196e5f: test   al,al
    0x2196e61: je     21971e0
    0x2196e67: lea    rdi,[rbp+0x10]
    0x2196e6b: call   1e34320 <GameCore::Unit::CManager::GetUnit(GameCore::Player::ComponentID const&)@plt>
    0x2196e70: mov    r15,rax
    0x2196e73: test   r15,r15
    0x2196e76: je     21971e0
    0x2196e7c: mov    rdi,r15
    0x2196e7f: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x2196e84: test   al,al
    0x2196e86: jne    21971e0
    0x2196e8c: mov    rdi,r15
    0x2196e8f: call   1f5a5b0 <GameCore::Unit::Instance::GetMaxDamage() const@plt>
    0x2196e94: mov    rdi,r15
    0x2196e97: call   1ed2cd0 <GameCore::Unit::Instance::GetDamage() const@plt>
    0x2196e9c: mov    rdi,r15
    0x2196e9f: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x2196ea4: mov    ecx,DWORD PTR [rsp+0xc]
    0x2196ea8: xor    r8d,r8d
    0x2196eab: mov    rdx,QWORD PTR [rip+0x196f496]        # 3b06348 <GameCore::AI::TARGET_HIGH_PRIORITY_UNIT-0xfa57c>
    0x2196eb2: cmp    ecx,DWORD PTR [rdx]
    0x2196eb4: setne  r8b
    0x2196eb8: mov    edx,0x2
    0x2196ebd: mov    ecx,0x1
    0x2196ec2: mov    r9d,0xffffffff
    0x2196ec8: mov    rdi,r14
    0x2196ecb: mov    rsi,rax
    0x2196ece: call   1e9a350 <GameCore::AI::Tactical::FindUnitsInStrikingDistance(GameCore::Map::Plot::Instance const*, int, bool, bool, GameCore::UnitAITypes)@plt>
    0x2196ed3: test   al,al
    0x2196ed5: je     21971e0
    0x2196edb: lea    rbx,[rsp+0x88]
    0x2196ee3: mov    rdi,rbx
    0x2196ee6: call   1f691f0 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2196eeb: mov    rdi,r12
    0x2196eee: call   1e77db0 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2196ef3: mov    esi,eax
    0x2196ef5: mov    rdi,rbx
    0x2196ef8: call   1e1ce10 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x2196efd: mov    rdi,r12
    0x2196f00: call   1f0fe40 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2196f05: mov    rbx,rax
    0x2196f08: mov    rdi,r12
    0x2196f0b: call   1f3f0a0 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2196f10: mov    r12,rax
    0x2196f13: cmp    rbx,r12
    0x2196f16: je     2196f67
    0x2196f18: nop    DWORD PTR [rax+rax*1+0x0]
    0x2196f20: mov    rdi,QWORD PTR [r14+0xa0]
    0x2196f27: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x2196f2c: mov    r13,rax
    0x2196f2f: mov    rdi,rbx
    0x2196f32: call   1f1d730 <GameCore::AI::TacticalUnit::GetID() const@plt>
    0x2196f37: mov    rdi,r13
    0x2196f3a: mov    esi,eax
    0x2196f3c: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x2196f41: mov    QWORD PTR [rsp+0xb8],rax
    0x2196f49: lea    rdi,[rsp+0x88]
    0x2196f51: lea    rsi,[rsp+0xb8]
    0x2196f59: call   1f25cc0 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::Unit::Instance const*&&)@plt>
    0x2196f5e: add    rbx,0x30
    0x2196f62: cmp    r12,rbx
    0x2196f65: jne    2196f20
    0x2196f67: lea    rdi,[rsp+0x70]
    0x2196f6c: call   1ea6d30 <Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2196f71: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2196f76: mov    r12,rax
    0x2196f79: mov    rdi,r15
    0x2196f7c: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2196f81: mov    rbx,rax
    0x2196f84: mov    eax,DWORD PTR [rbp+0x0]
    0x2196f87: mov    DWORD PTR [rsp+0x10],eax
    0x2196f8b: mov    rdi,QWORD PTR [r14+0xa0]
    0x2196f92: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x2196f97: mov    rdi,rax
    0x2196f9a: call   1f7cf30 <GameCore::AI::Targets::GetTargetList() const@plt>
    0x2196f9f: mov    r13,rax
    0x2196fa2: mov    eax,DWORD PTR [rsp+0x10]
    0x2196fa6: mov    DWORD PTR [rsp+0xa0],eax
    0x2196fad: mov    QWORD PTR [rsp+0xa8],r12
    0x2196fb5: lea    rdi,[rsp+0xb0]
    0x2196fbd: mov    rsi,rbx
    0x2196fc0: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2196fc5: lea    rbx,[rsp+0xb8]
    0x2196fcd: mov    rdi,rbx
    0x2196fd0: mov    rsi,r13
    0x2196fd3: lea    rdx,[rsp+0xa0]
    0x2196fdb: call   219e860 <GameCore::AI::TargetList GameCore::AI::TargetList::Filter<GameCore::AI::Tactical::PlotAttackUnitMoves(GameCore::AI::AiTargetType, bool)::$_1>(GameCore::AI::Tactical::PlotAttackUnitMoves(GameCore::AI::AiTargetType, bool)::$_1) const>
    0x2196fe0: mov    r13d,DWORD PTR [rsp+0x2c]
    0x2196fe5: movzx  r8d,r13b
    0x2196fe9: lea    rsi,[rsp+0x88]
    0x2196ff1: mov    rdx,rbx
    0x2196ff4: lea    rcx,[rsp+0x70]
    0x2196ff9: mov    r9d,r8d
    0x2196ffc: call   1e06a70 <GameCore::AI::Tactical::PlanCombatMoves(Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> > const&, GameCore::AI::TargetList const&, Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >&, bool, bool)@plt>
    0x2197001: mov    rdi,rbx
    0x2197004: call   1f8df90 <GameCore::AI::TargetList::~TargetList()@plt>
    0x2197009: cmp    QWORD PTR [rsp+0x18],0x0
    0x219700f: je     21971ae
    0x2197015: mov    rdi,QWORD PTR [rsp+0x18]
    0x219701a: mov    rax,QWORD PTR [rdi]
    0x219701d: call   QWORD PTR [rax+0x38]
    0x2197020: test   al,al
    0x2197022: je     21971ae
    0x2197028: lea    rbx,[rsp+0x70]
    0x219702d: mov    rdi,rbx
    0x2197030: call   1fb3b60 <Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2197035: mov    r12,rax
    0x2197038: mov    rdi,rbx
    0x219703b: call   1e141a0 <Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2197040: mov    QWORD PTR [rsp+0x60],rax
    0x2197045: cmp    r12,rax
    0x2197048: je     21971ae
    0x219704e: cmp    DWORD PTR [r12+0x2c],0x0
    0x2197054: js     219719f
    0x219705a: mov    rdi,QWORD PTR [r14+0xa0]
    0x2197061: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x2197066: mov    rbx,rax
    0x2197069: mov    rdi,r12
    0x219706c: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x2197071: mov    rdi,rbx
    0x2197074: mov    esi,eax
    0x2197076: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x219707b: mov    QWORD PTR [rsp+0x10],rax
    0x2197080: mov    rax,QWORD PTR [rsp+0x18]
    0x2197085: mov    rax,QWORD PTR [rax]
    0x2197088: mov    r13,QWORD PTR [rax+0x10]
    0x219708c: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2197091: mov    rdi,rax
    0x2197094: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2197099: mov    DWORD PTR [rsp+0x28],eax
    0x219709d: mov    rdi,QWORD PTR [r14+0xa0]
    0x21970a4: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21970a9: mov    DWORD PTR [rsp+0x24],eax
    0x21970ad: lea    rdi,[rsp+0xc]
    0x21970b2: call   1e02a70 <GameCore::AI::Targets::TargetName(GameCore::AI::AiTargetType const&)@plt>
    0x21970b7: mov    QWORD PTR [rsp+0x58],rax
    0x21970bc: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x21970c1: mov    rbx,rax
    0x21970c4: mov    rdi,r15
    0x21970c7: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x21970cc: mov    rdi,rbx
    0x21970cf: mov    esi,eax
    0x21970d1: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x21970d6: mov    rdi,rax
    0x21970d9: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x21970de: mov    QWORD PTR [rsp+0x50],rax
    0x21970e3: mov    rdi,r15
    0x21970e6: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x21970eb: mov    QWORD PTR [rsp+0x48],rax
    0x21970f0: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x21970f5: mov    rbx,rax
    0x21970f8: mov    rdi,QWORD PTR [rsp+0x10]
    0x21970fd: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x2197102: mov    rdi,rbx
    0x2197105: mov    esi,eax
    0x2197107: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x219710c: mov    rdi,rax
    0x219710f: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x2197114: mov    QWORD PTR [rsp+0x40],rax
    0x2197119: mov    rdi,QWORD PTR [rsp+0x10]
    0x219711e: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x2197123: mov    ebx,eax
    0x2197125: mov    eax,DWORD PTR [r12+0x20]
    0x219712a: mov    QWORD PTR [rsp+0x38],rax
    0x219712f: mov    eax,DWORD PTR [r12+0x10]
    0x2197134: mov    QWORD PTR [rsp+0x30],rax
    0x2197139: mov    QWORD PTR [rsp+0x10],r13
    0x219713e: mov    r13d,DWORD PTR [r12+0x14]
    0x2197143: mov    r10d,DWORD PTR [r12+0x18]
    0x2197148: mov    r11d,DWORD PTR [r12+0x1c]
    0x219714d: sub    rsp,0x8
    0x2197151: mov    eax,0x0
    0x2197156: mov    rdi,QWORD PTR [rsp+0x20]
    0x219715b: lea    rsi,[rip+0xc933cf]        # 2e2a531 <typeinfo name for GameCore::Message::Slot<GameCore::AI::GrandStrategic, void, GameCore::City::Instance const*, int>(GameCore::AI::GrandStrategic*, void (GameCore::AI::GrandStrategic::*)(GameCore::City::Instance const*, int))::{lambda(GameCore::City::Instance const*, int)#1}+0x311>
    0x2197162: mov    edx,DWORD PTR [rsp+0x30]
    0x2197166: mov    ecx,DWORD PTR [rsp+0x2c]
    0x219716a: lea    r8,[rip+0xd6d5ac]        # 2f0471d <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x1dd>
    0x2197171: mov    r9,QWORD PTR [rsp+0x60]
    0x2197176: push   r11
    0x2197178: push   r10
    0x219717a: push   r13
    0x219717c: push   QWORD PTR [rsp+0x50]
    0x2197180: push   QWORD PTR [rsp+0x60]
    0x2197184: push   rbx
    0x2197185: push   QWORD PTR [rsp+0x78]
    0x2197189: push   QWORD PTR [rsp+0x88]
    0x2197190: push   QWORD PTR [rsp+0x98]
    0x2197197: call   QWORD PTR [rsp+0x60]
    0x219719b: add    rsp,0x50
    0x219719f: add    r12,0x38
    0x21971a3: cmp    QWORD PTR [rsp+0x60],r12
    0x21971a8: jne    219704e
    0x21971ae: mov    rdi,r14
    0x21971b1: lea    rsi,[rsp+0x70]
    0x21971b6: call   1e8d030 <GameCore::AI::Tactical::ExecuteAttack(Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x21971bb: lea    rdi,[rsp+0x70]
    0x21971c0: call   1ee3350 <Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21971c5: lea    rdi,[rsp+0x88]
    0x21971cd: call   1e76280 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21971d2: mov    r12,QWORD PTR [rsp+0x68]
    0x21971d7: mov    rbx,QWORD PTR [rip+0x1971de2]        # 3b08fc0 <GameCore::AI::TARGET_RELIGIOUS_UNIT-0xf78f0>
    0x21971de: xchg   ax,ax
    0x21971e0: add    rbp,0x28
    0x21971e4: mov    rdi,QWORD PTR [r14+0xa0]
    0x21971eb: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x21971f0: mov    rdi,rax
    0x21971f3: call   1e9b5b0 <GameCore::AI::Targets::end() const@plt>
    0x21971f8: cmp    rbp,rax
    0x21971fb: jne    2196e10
    0x2197201: add    rsp,0xd8
    0x2197208: pop    rbx
    0x2197209: pop    r12
    0x219720b: pop    r13
    0x219720d: pop    r14
    0x219720f: pop    r15
    0x2197211: pop    rbp
    0x2197212: ret
    0x2197213: mov    rbx,rax
    0x2197216: lea    rdi,[rsp+0xb8]
    0x219721e: call   1f8df90 <GameCore::AI::TargetList::~TargetList()@plt>
    0x2197223: jmp    2197234
    0x2197225: jmp    2197231
    0x2197227: jmp    2197231
    0x2197229: jmp    2197231
    0x219722b: jmp    2197240
    0x219722d: jmp    2197231
    0x219722f: jmp    2197240
    0x2197231: mov    rbx,rax
    0x2197234: lea    rdi,[rsp+0x70]
    0x2197239: call   1ee3350 <Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x219723e: jmp    2197243
    0x2197240: mov    rbx,rax
    0x2197243: lea    rdi,[rsp+0x88]
    0x219724b: call   1e76280 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2197250: mov    rdi,rbx
    0x2197253: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2196d80";
}
// XP2 pending 0x21998f0
void GameCore::AI::Tactical::PlotAttackDistrictMoves() {
    /* XP2 assembly
    0x21998f0: push   rbp
    0x21998f1: push   r15
    0x21998f3: push   r14
    0x21998f5: push   r13
    0x21998f7: push   r12
    0x21998f9: push   rbx
    0x21998fa: sub    rsp,0xa8
    0x2199901: mov    r15,rdi
    0x2199904: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2199909: mov    rcx,QWORD PTR [rax]
    0x219990c: mov    esi,0xa5819a7c
    0x2199911: mov    rdi,rax
    0x2199914: call   QWORD PTR [rcx+0x48]
    0x2199917: mov    QWORD PTR [rsp+0x8],rax
    0x219991c: mov    rdi,QWORD PTR [r15+0xa0]
    0x2199923: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x2199928: mov    rdi,rax
    0x219992b: call   1f0e640 <GameCore::AI::Targets::begin() const@plt>
    0x2199930: mov    r13,rax
    0x2199933: mov    rdi,QWORD PTR [r15+0xa0]
    0x219993a: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x219993f: mov    rdi,rax
    0x2199942: call   1e9b5b0 <GameCore::AI::Targets::end() const@plt>
    0x2199947: cmp    r13,rax
    0x219994a: je     2199c91
    0x2199950: lea    rbx,[r15+0x198]
    0x2199957: mov    rbp,QWORD PTR [rip+0x197a7ba]        # 3b14118 <GameCore::AI::TARGET_ENEMY_COMBAT_DISTRICT-0xec784>
    0x219995e: mov    QWORD PTR [rsp+0x40],rbx
    0x2199963: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2199970: mov    eax,DWORD PTR [r13+0x0]
    0x2199974: cmp    eax,DWORD PTR [rbp+0x0]
    0x2199977: jne    2199c70
    0x219997d: lea    rdi,[r13+0x10]
    0x2199981: call   1eb3f60 <GameCore::City::CManager::GetDistrict(GameCore::Player::ComponentID const&)@plt>
    0x2199986: mov    r14,rax
    0x2199989: test   r14,r14
    0x219998c: je     2199c70
    0x2199992: mov    rdi,r14
    0x2199995: call   1fa72e0 <GameCore::District::Instance::GetPlot() const@plt>
    0x219999a: mov    edx,0x2
    0x219999f: mov    ecx,0x1
    0x21999a4: mov    r8d,0x1
    0x21999aa: mov    r9d,0xffffffff
    0x21999b0: mov    rdi,r15
    0x21999b3: mov    rsi,rax
    0x21999b6: call   1e9a350 <GameCore::AI::Tactical::FindUnitsInStrikingDistance(GameCore::Map::Plot::Instance const*, int, bool, bool, GameCore::UnitAITypes)@plt>
    0x21999bb: test   al,al
    0x21999bd: je     2199c70
    0x21999c3: lea    rbp,[rsp+0x60]
    0x21999c8: mov    rdi,rbp
    0x21999cb: call   1f691f0 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x21999d0: mov    rdi,rbx
    0x21999d3: call   1e77db0 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x21999d8: mov    esi,eax
    0x21999da: mov    rdi,rbp
    0x21999dd: call   1e1ce10 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x21999e2: mov    rdi,rbx
    0x21999e5: call   1f0fe40 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x21999ea: mov    rbp,rax
    0x21999ed: mov    rdi,rbx
    0x21999f0: call   1f3f0a0 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x21999f5: mov    r12,rax
    0x21999f8: cmp    rbp,r12
    0x21999fb: je     2199a44
    0x21999fd: nop    DWORD PTR [rax]
    0x2199a00: mov    rdi,QWORD PTR [r15+0xa0]
    0x2199a07: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x2199a0c: mov    rbx,rax
    0x2199a0f: mov    rdi,rbp
    0x2199a12: call   1f1d730 <GameCore::AI::TacticalUnit::GetID() const@plt>
    0x2199a17: mov    rdi,rbx
    0x2199a1a: mov    esi,eax
    0x2199a1c: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x2199a21: mov    QWORD PTR [rsp+0x88],rax
    0x2199a29: lea    rdi,[rsp+0x60]
    0x2199a2e: lea    rsi,[rsp+0x88]
    0x2199a36: call   1f25cc0 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::Unit::Instance const*&&)@plt>
    0x2199a3b: add    rbp,0x30
    0x2199a3f: cmp    r12,rbp
    0x2199a42: jne    2199a00
    0x2199a44: lea    rdi,[rsp+0x48]
    0x2199a49: call   1ea6d30 <Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2199a4e: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2199a53: mov    rbx,rax
    0x2199a56: mov    rdi,r14
    0x2199a59: call   1f9b530 <GameCore::District::Instance::GetLocation() const@plt>
    0x2199a5e: mov    rbp,rax
    0x2199a61: mov    rdi,QWORD PTR [r15+0xa0]
    0x2199a68: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x2199a6d: mov    rdi,rax
    0x2199a70: call   1f7cf30 <GameCore::AI::Targets::GetTargetList() const@plt>
    0x2199a75: mov    r12,rax
    0x2199a78: mov    QWORD PTR [rsp+0x78],rbx
    0x2199a7d: lea    rdi,[rsp+0x80]
    0x2199a85: mov    rsi,rbp
    0x2199a88: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2199a8d: lea    rbx,[rsp+0x88]
    0x2199a95: mov    rdi,rbx
    0x2199a98: mov    rsi,r12
    0x2199a9b: lea    rdx,[rsp+0x78]
    0x2199aa0: call   219f040 <GameCore::AI::TargetList GameCore::AI::TargetList::Filter<GameCore::AI::Tactical::PlotAttackDistrictMoves()::$_2>(GameCore::AI::Tactical::PlotAttackDistrictMoves()::$_2) const>
    0x2199aa5: xor    r8d,r8d
    0x2199aa8: mov    r9d,0x1
    0x2199aae: lea    rsi,[rsp+0x60]
    0x2199ab3: mov    rdx,rbx
    0x2199ab6: lea    rcx,[rsp+0x48]
    0x2199abb: call   1e06a70 <GameCore::AI::Tactical::PlanCombatMoves(Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> > const&, GameCore::AI::TargetList const&, Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >&, bool, bool)@plt>
    0x2199ac0: mov    rdi,rbx
    0x2199ac3: call   1f8df90 <GameCore::AI::TargetList::~TargetList()@plt>
    0x2199ac8: cmp    QWORD PTR [rsp+0x8],0x0
    0x2199ace: je     2199c34
    0x2199ad4: mov    rdi,QWORD PTR [rsp+0x8]
    0x2199ad9: mov    rax,QWORD PTR [rdi]
    0x2199adc: call   QWORD PTR [rax+0x38]
    0x2199adf: test   al,al
    0x2199ae1: je     2199c34
    0x2199ae7: lea    rbx,[rsp+0x48]
    0x2199aec: mov    rdi,rbx
    0x2199aef: call   1fb3b60 <Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2199af4: mov    r12,rax
    0x2199af7: mov    rdi,rbx
    0x2199afa: call   1e141a0 <Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2199aff: mov    QWORD PTR [rsp+0x38],rax
    0x2199b04: cmp    r12,rax
    0x2199b07: je     2199c34
    0x2199b0d: cmp    DWORD PTR [r12+0x2c],0x0
    0x2199b13: js     2199c25
    0x2199b19: mov    rdi,QWORD PTR [r15+0xa0]
    0x2199b20: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x2199b25: mov    rbx,rax
    0x2199b28: mov    rdi,r12
    0x2199b2b: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x2199b30: mov    rdi,rbx
    0x2199b33: mov    esi,eax
    0x2199b35: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x2199b3a: mov    rbp,rax
    0x2199b3d: mov    rax,QWORD PTR [rsp+0x8]
    0x2199b42: mov    rax,QWORD PTR [rax]
    0x2199b45: mov    rax,QWORD PTR [rax+0x10]
    0x2199b49: mov    QWORD PTR [rsp+0x30],rax
    0x2199b4e: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2199b53: mov    rdi,rax
    0x2199b56: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2199b5b: mov    DWORD PTR [rsp+0x14],eax
    0x2199b5f: mov    rdi,QWORD PTR [r15+0xa0]
    0x2199b66: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2199b6b: mov    DWORD PTR [rsp+0x10],eax
    0x2199b6f: mov    rdi,QWORD PTR [rip+0x197a5a2]        # 3b14118 <GameCore::AI::TARGET_ENEMY_COMBAT_DISTRICT-0xec784>
    0x2199b76: call   1e02a70 <GameCore::AI::Targets::TargetName(GameCore::AI::AiTargetType const&)@plt>
    0x2199b7b: mov    QWORD PTR [rsp+0x28],rax
    0x2199b80: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x2199b85: mov    rbx,rax
    0x2199b88: mov    rdi,r14
    0x2199b8b: call   1fb92a0 <GameCore::District::Instance::GetType() const@plt>
    0x2199b90: mov    rdi,rbx
    0x2199b93: mov    esi,eax
    0x2199b95: call   1ecc450 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::At(unsigned int) const@plt>
    0x2199b9a: mov    rdi,rax
    0x2199b9d: call   1e5d3e0 <GameCore::Definition::District::GetDistrictType() const@plt>
    0x2199ba2: mov    QWORD PTR [rsp+0x20],rax
    0x2199ba7: mov    rdi,r14
    0x2199baa: call   1fb96d0 <GameCore::District::Instance::GetID() const@plt>
    0x2199baf: mov    QWORD PTR [rsp+0x18],rax
    0x2199bb4: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2199bb9: mov    rbx,rax
    0x2199bbc: mov    rdi,rbp
    0x2199bbf: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x2199bc4: mov    rdi,rbx
    0x2199bc7: mov    esi,eax
    0x2199bc9: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x2199bce: mov    rdi,rax
    0x2199bd1: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x2199bd6: mov    rbx,rax
    0x2199bd9: mov    rdi,rbp
    0x2199bdc: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x2199be1: mov    ebp,eax
    0x2199be3: mov    r10d,DWORD PTR [r12+0x20]
    0x2199be8: sub    rsp,0x8
    0x2199bec: mov    eax,0x0
    0x2199bf1: mov    rdi,QWORD PTR [rsp+0x10]
    0x2199bf6: lea    rsi,[rip+0xc95daf]        # 2e2f9ac <typeinfo name for GameCore::AI::SiteEvaluationJob+0xfc>
    0x2199bfd: mov    edx,DWORD PTR [rsp+0x1c]
    0x2199c01: mov    ecx,DWORD PTR [rsp+0x18]
    0x2199c05: lea    r8,[rip+0xc95dd6]        # 2e2f9e2 <typeinfo name for GameCore::AI::SiteEvaluationJob+0x132>
    0x2199c0c: mov    r9,QWORD PTR [rsp+0x30]
    0x2199c11: push   r10
    0x2199c13: push   rbp
    0x2199c14: push   rbx
    0x2199c15: push   QWORD PTR [rsp+0x38]
    0x2199c19: push   QWORD PTR [rsp+0x48]
    0x2199c1d: call   QWORD PTR [rsp+0x60]
    0x2199c21: add    rsp,0x30
    0x2199c25: add    r12,0x38
    0x2199c29: cmp    QWORD PTR [rsp+0x38],r12
    0x2199c2e: jne    2199b0d
    0x2199c34: mov    rdi,r15
    0x2199c37: lea    rsi,[rsp+0x48]
    0x2199c3c: call   1e8d030 <GameCore::AI::Tactical::ExecuteAttack(Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2199c41: lea    rdi,[rsp+0x48]
    0x2199c46: call   1ee3350 <Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2199c4b: lea    rdi,[rsp+0x60]
    0x2199c50: call   1e76280 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2199c55: mov    rbx,QWORD PTR [rsp+0x40]
    0x2199c5a: mov    rbp,QWORD PTR [rip+0x197a4b7]        # 3b14118 <GameCore::AI::TARGET_ENEMY_COMBAT_DISTRICT-0xec784>
    0x2199c61: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2199c70: add    r13,0x28
    0x2199c74: mov    rdi,QWORD PTR [r15+0xa0]
    0x2199c7b: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x2199c80: mov    rdi,rax
    0x2199c83: call   1e9b5b0 <GameCore::AI::Targets::end() const@plt>
    0x2199c88: cmp    r13,rax
    0x2199c8b: jne    2199970
    0x2199c91: add    rsp,0xa8
    0x2199c98: pop    rbx
    0x2199c99: pop    r12
    0x2199c9b: pop    r13
    0x2199c9d: pop    r14
    0x2199c9f: pop    r15
    0x2199ca1: pop    rbp
    0x2199ca2: ret
    0x2199ca3: mov    rbx,rax
    0x2199ca6: lea    rdi,[rsp+0x88]
    0x2199cae: call   1f8df90 <GameCore::AI::TargetList::~TargetList()@plt>
    0x2199cb3: jmp    2199cc2
    0x2199cb5: jmp    2199cbf
    0x2199cb7: jmp    2199cbf
    0x2199cb9: jmp    2199cce
    0x2199cbb: jmp    2199cce
    0x2199cbd: jmp    2199cbf
    0x2199cbf: mov    rbx,rax
    0x2199cc2: lea    rdi,[rsp+0x48]
    0x2199cc7: call   1ee3350 <Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2199ccc: jmp    2199cd1
    0x2199cce: mov    rbx,rax
    0x2199cd1: lea    rdi,[rsp+0x60]
    0x2199cd6: call   1e76280 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2199cdb: mov    rdi,rbx
    0x2199cde: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21998f0";
}
// XP2 pending 0x2196920
void GameCore::AI::Tactical::PlotBarbarianCampMoves() {
    /* XP2 assembly
    0x2196920: push   rbp
    0x2196921: push   r15
    0x2196923: push   r14
    0x2196925: push   r13
    0x2196927: push   r12
    0x2196929: push   rbx
    0x219692a: sub    rsp,0x58
    0x219692e: mov    r15,rdi
    0x2196931: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2196936: mov    rcx,QWORD PTR [rax]
    0x2196939: mov    esi,0xa5819a7c
    0x219693e: mov    rdi,rax
    0x2196941: call   QWORD PTR [rcx+0x48]
    0x2196944: mov    r14,rax
    0x2196947: mov    rdi,QWORD PTR [r15+0xa0]
    0x219694e: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x2196953: mov    rdi,rax
    0x2196956: call   1f0e640 <GameCore::AI::Targets::begin() const@plt>
    0x219695b: mov    rbx,rax
    0x219695e: mov    rdi,QWORD PTR [r15+0xa0]
    0x2196965: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x219696a: mov    rdi,rax
    0x219696d: call   1e9b5b0 <GameCore::AI::Targets::end() const@plt>
    0x2196972: cmp    rbx,rax
    0x2196975: je     2196b31
    0x219697b: lea    rax,[r15+0x198]
    0x2196982: mov    QWORD PTR [rsp+0x20],rax
    0x2196987: mov    r13,QWORD PTR [rip+0x19736aa]        # 3b0a038 <GameCore::AI::TARGET_BARBARIAN_CAMP-0xf6870>
    0x219698e: mov    QWORD PTR [rsp+0x18],r14
    0x2196993: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21969a0: mov    eax,DWORD PTR [rbx]
    0x21969a2: cmp    eax,DWORD PTR [r13+0x0]
    0x21969a6: jne    2196b10
    0x21969ac: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x21969b1: mov    rcx,QWORD PTR [rax]
    0x21969b4: lea    r12,[rbx+0x4]
    0x21969b8: mov    rdi,rax
    0x21969bb: mov    rsi,r12
    0x21969be: call   QWORD PTR [rcx+0x78]
    0x21969c1: mov    rbp,rax
    0x21969c4: test   rbp,rbp
    0x21969c7: je     2196b10
    0x21969cd: mov    edx,0x2
    0x21969d2: mov    ecx,0xffffffff
    0x21969d7: mov    rdi,r15
    0x21969da: mov    rsi,rbp
    0x21969dd: call   1fa5d30 <GameCore::AI::Tactical::FindClosestUnit(GameCore::Map::Plot::Instance const*, int, GameCore::UnitAITypes)@plt>
    0x21969e2: test   al,al
    0x21969e4: je     2196b10
    0x21969ea: test   r14,r14
    0x21969ed: je     2196aef
    0x21969f3: mov    rax,QWORD PTR [r14]
    0x21969f6: mov    rdi,r14
    0x21969f9: call   QWORD PTR [rax+0x38]
    0x21969fc: test   al,al
    0x21969fe: je     2196aef
    0x2196a04: mov    rax,QWORD PTR [r14]
    0x2196a07: mov    rax,QWORD PTR [rax+0x10]
    0x2196a0b: mov    QWORD PTR [rsp+0x38],rax
    0x2196a10: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2196a15: mov    rdi,rax
    0x2196a18: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2196a1d: mov    DWORD PTR [rsp+0x14],eax
    0x2196a21: mov    rdi,QWORD PTR [r15+0xa0]
    0x2196a28: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2196a2d: mov    DWORD PTR [rsp+0x10],eax
    0x2196a31: mov    rdi,r13
    0x2196a34: call   1e02a70 <GameCore::AI::Targets::TargetName(GameCore::AI::AiTargetType const&)@plt>
    0x2196a39: mov    QWORD PTR [rsp+0x30],rax
    0x2196a3e: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2196a43: mov    QWORD PTR [rsp+0x8],rax
    0x2196a48: xor    esi,esi
    0x2196a4a: mov    r14,QWORD PTR [rsp+0x20]
    0x2196a4f: mov    rdi,r14
    0x2196a52: call   1f393b0 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2196a57: mov    rdi,rax
    0x2196a5a: call   1e744d0 <GameCore::AI::TacticalUnit::GetUnitType() const@plt>
    0x2196a5f: mov    rdi,QWORD PTR [rsp+0x8]
    0x2196a64: mov    esi,eax
    0x2196a66: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x2196a6b: mov    rdi,rax
    0x2196a6e: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x2196a73: mov    QWORD PTR [rsp+0x8],rax
    0x2196a78: xor    esi,esi
    0x2196a7a: mov    rdi,r14
    0x2196a7d: call   1f393b0 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2196a82: mov    rdi,rax
    0x2196a85: call   1f1d730 <GameCore::AI::TacticalUnit::GetID() const@plt>
    0x2196a8a: mov    QWORD PTR [rsp+0x28],rax
    0x2196a8f: lea    rdi,[rsp+0x48]
    0x2196a94: mov    rsi,rbp
    0x2196a97: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2196a9c: mov    r14d,DWORD PTR [rsp+0x48]
    0x2196aa1: lea    rdi,[rsp+0x40]
    0x2196aa6: mov    rsi,rbp
    0x2196aa9: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2196aae: mov    ebp,DWORD PTR [rsp+0x44]
    0x2196ab2: mov    eax,0x0
    0x2196ab7: mov    rdi,QWORD PTR [rsp+0x18]
    0x2196abc: lea    rsi,[rip+0xc98e7c]        # 2e2f93f <typeinfo name for GameCore::AI::SiteEvaluationJob+0x8f>
    0x2196ac3: mov    edx,DWORD PTR [rsp+0x14]
    0x2196ac7: mov    ecx,DWORD PTR [rsp+0x10]
    0x2196acb: lea    r8,[rip+0xc98e92]        # 2e2f964 <typeinfo name for GameCore::AI::SiteEvaluationJob+0xb4>
    0x2196ad2: mov    r9,QWORD PTR [rsp+0x30]
    0x2196ad7: push   rbp
    0x2196ad8: push   r14
    0x2196ada: mov    r14,QWORD PTR [rsp+0x28]
    0x2196adf: push   QWORD PTR [rsp+0x38]
    0x2196ae3: push   QWORD PTR [rsp+0x20]
    0x2196ae7: call   QWORD PTR [rsp+0x58]
    0x2196aeb: add    rsp,0x20
    0x2196aef: lea    rbp,[rsp+0x50]
    0x2196af4: mov    rdi,rbp
    0x2196af7: mov    rsi,r12
    0x2196afa: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2196aff: mov    edx,0x1
    0x2196b04: mov    rdi,r15
    0x2196b07: mov    rsi,rbp
    0x2196b0a: call   1ede050 <GameCore::AI::Tactical::ExecuteMoveToPlot(GameCore::PlotCoord, bool)@plt>
    0x2196b0f: nop
    0x2196b10: add    rbx,0x28
    0x2196b14: mov    rdi,QWORD PTR [r15+0xa0]
    0x2196b1b: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x2196b20: mov    rdi,rax
    0x2196b23: call   1e9b5b0 <GameCore::AI::Targets::end() const@plt>
    0x2196b28: cmp    rbx,rax
    0x2196b2b: jne    21969a0
    0x2196b31: add    rsp,0x58
    0x2196b35: pop    rbx
    0x2196b36: pop    r12
    0x2196b38: pop    r13
    0x2196b3a: pop    r14
    0x2196b3c: pop    r15
    0x2196b3e: pop    rbp
    0x2196b3f: ret
    */
    throw "TODO: reconstruct 0x2196920";
}
// XP2 pending 0x219b860
void GameCore::AI::Tactical::PlotBarbarianRampageMoves() {
    /* XP2 assembly
    0x219b860: push   rbp
    0x219b861: push   r15
    0x219b863: push   r14
    0x219b865: push   r13
    0x219b867: push   r12
    0x219b869: push   rbx
    0x219b86a: sub    rsp,0xb8
    0x219b871: mov    r14,rdi
    0x219b874: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x219b879: mov    rcx,QWORD PTR [rax]
    0x219b87c: mov    esi,0xa5819a7c
    0x219b881: mov    rdi,rax
    0x219b884: call   QWORD PTR [rcx+0x48]
    0x219b887: mov    r12,rax
    0x219b88a: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x219b88f: mov    QWORD PTR [rsp+0x28],rax
    0x219b894: call   1f58d00 <GameCore::Barbarian::Manager::Get()@plt>
    0x219b899: mov    rbp,rax
    0x219b89c: mov    rdi,QWORD PTR [r14+0xa0]
    0x219b8a3: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x219b8a8: mov    QWORD PTR [rsp+0x38],rax
    0x219b8ad: lea    rbx,[rsp+0x68]
    0x219b8b2: mov    rdi,rbx
    0x219b8b5: call   1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x219b8ba: mov    QWORD PTR [rsp+0x40],rbp
    0x219b8bf: mov    rdi,rbp
    0x219b8c2: mov    rsi,rbx
    0x219b8c5: call   1e17c30 <GameCore::Barbarian::Manager::GetRampagingTribes(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x219b8ca: lea    rbx,[r14+0x168]
    0x219b8d1: mov    rdi,rbx
    0x219b8d4: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x219b8d9: mov    r13,rax
    0x219b8dc: mov    rdi,rbx
    0x219b8df: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x219b8e4: mov    rbp,rax
    0x219b8e7: cmp    r13,rbp
    0x219b8ea: mov    rbx,QWORD PTR [rsp+0x38]
    0x219b8ef: je     219bd6d
    0x219b8f5: lea    rax,[r14+0x198]
    0x219b8fc: mov    QWORD PTR [rsp+0x58],rax
    0x219b901: mov    QWORD PTR [rsp+0x48],rbp
    0x219b906: cs nop WORD PTR [rax+rax*1+0x0]
    0x219b910: mov    esi,DWORD PTR [r13+0x0]
    0x219b914: mov    rdi,rbx
    0x219b917: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x219b91c: mov    r15,rax
    0x219b91f: test   r15,r15
    0x219b922: je     219bd60
    0x219b928: mov    rdi,r15
    0x219b92b: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x219b930: test   al,al
    0x219b932: jne    219bd60
    0x219b938: mov    rdi,r15
    0x219b93b: call   1f28580 <GameCore::Unit::Instance::GetBarbarianTribeIndex() const@plt>
    0x219b940: test   eax,eax
    0x219b942: js     219bd60
    0x219b948: lea    rbp,[rsp+0x68]
    0x219b94d: mov    rdi,rbp
    0x219b950: call   1ee5b30 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x219b955: mov    rbx,rax
    0x219b958: mov    rdi,rbp
    0x219b95b: call   1f0e410 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x219b960: mov    rbp,rax
    0x219b963: mov    rdi,r15
    0x219b966: call   1f28580 <GameCore::Unit::Instance::GetBarbarianTribeIndex() const@plt>
    0x219b96b: cmp    rbx,rbp
    0x219b96e: je     219b97d
    0x219b970: cmp    DWORD PTR [rbx],eax
    0x219b972: je     219b97d
    0x219b974: add    rbx,0x4
    0x219b978: cmp    rbp,rbx
    0x219b97b: jne    219b970
    0x219b97d: lea    rdi,[rsp+0x68]
    0x219b982: call   1f0e410 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x219b987: cmp    rbx,rax
    0x219b98a: mov    rbx,QWORD PTR [rsp+0x38]
    0x219b98f: mov    rbp,QWORD PTR [rsp+0x48]
    0x219b994: je     219bd60
    0x219b99a: mov    rdi,r15
    0x219b99d: call   1f28580 <GameCore::Unit::Instance::GetBarbarianTribeIndex() const@plt>
    0x219b9a2: mov    rdi,QWORD PTR [rsp+0x40]
    0x219b9a7: mov    esi,eax
    0x219b9a9: call   1f14790 <GameCore::Barbarian::Manager::GetRampageTarget(int) const@plt>
    0x219b9ae: mov    DWORD PTR [rsp+0x8],eax
    0x219b9b2: cmp    eax,0xffffffff
    0x219b9b5: je     219bd60
    0x219b9bb: mov    QWORD PTR [rsp+0x20],r12
    0x219b9c0: mov    rdi,QWORD PTR [r14+0xa0]
    0x219b9c7: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x219b9cc: mov    rbx,rax
    0x219b9cf: mov    rdi,rbx
    0x219b9d2: call   1f0e640 <GameCore::AI::Targets::begin() const@plt>
    0x219b9d7: mov    r12,rax
    0x219b9da: mov    rdi,rbx
    0x219b9dd: call   1e9b5b0 <GameCore::AI::Targets::end() const@plt>
    0x219b9e2: mov    rcx,rax
    0x219b9e5: mov    QWORD PTR [rsp+0x30],r14
    0x219b9ea: cmp    r12,rcx
    0x219b9ed: mov    ebx,DWORD PTR [rsp+0x8]
    0x219b9f1: je     219bcd8
    0x219b9f7: xor    eax,eax
    0x219b9f9: mov    QWORD PTR [rsp+0x10],rax
    0x219b9fe: mov    al,0x1
    0x219ba00: mov    DWORD PTR [rsp+0xc],eax
    0x219ba04: mov    DWORD PTR [rsp+0x1c],0x0
    0x219ba0c: mov    QWORD PTR [rsp+0x50],rcx
    0x219ba11: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x219ba20: lea    r14,[r12+0x10]
    0x219ba25: mov    rdi,r14
    0x219ba28: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x219ba2d: cmp    eax,ebx
    0x219ba2f: jne    219bb2a
    0x219ba35: test   BYTE PTR [rsp+0xc],0x1
    0x219ba3a: jne    219ba68
    0x219ba3c: cmp    QWORD PTR [rsp+0x10],0x0
    0x219ba42: je     219ba68
    0x219ba44: mov    rdi,r15
    0x219ba47: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x219ba4c: lea    rsi,[r12+0x4]
    0x219ba51: mov    rdi,QWORD PTR [rsp+0x28]
    0x219ba56: mov    rdx,rax
    0x219ba59: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x219ba5e: cmp    DWORD PTR [rsp+0x1c],eax
    0x219ba62: jle    219bb2a
    0x219ba68: mov    rdi,r15
    0x219ba6b: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x219ba70: mov    rbp,rax
    0x219ba73: lea    rbx,[rsp+0x80]
    0x219ba7b: mov    rdi,rbx
    0x219ba7e: mov    rsi,r14
    0x219ba81: call   1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    0x219ba86: mov    edx,DWORD PTR [r12]
    0x219ba8a: mov    rdi,rbp
    0x219ba8d: mov    rbp,QWORD PTR [rsp+0x48]
    0x219ba92: mov    rsi,rbx
    0x219ba95: call   1f99d80 <GameCore::AI::Planning::Instance::TargetInfo(GameCore::Player::ComponentID, GameCore::AI::AiTargetType) const@plt>
    0x219ba9a: test   rax,rax
    0x219ba9d: je     219bb26
    0x219baa3: cmp    DWORD PTR [rax+0x18],0x0
    0x219baa7: jle    219bad1
    0x219baa9: mov    rdi,r15
    0x219baac: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x219bab1: lea    rsi,[r12+0x4]
    0x219bab6: mov    rdi,QWORD PTR [rsp+0x28]
    0x219babb: mov    rdx,rax
    0x219babe: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x219bac3: mov    DWORD PTR [rsp+0x1c],eax
    0x219bac7: mov    DWORD PTR [rsp+0xc],0x0
    0x219bacf: jmp    219bb1e
    0x219bad1: cmp    QWORD PTR [rsp+0x10],0x0
    0x219bad7: je     219bb00
    0x219bad9: test   BYTE PTR [rsp+0xc],0x1
    0x219bade: je     219bb26
    0x219bae0: mov    rdi,r15
    0x219bae3: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x219bae8: lea    rsi,[r12+0x4]
    0x219baed: mov    rdi,QWORD PTR [rsp+0x28]
    0x219baf2: mov    rdx,rax
    0x219baf5: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x219bafa: cmp    DWORD PTR [rsp+0x1c],eax
    0x219bafe: jle    219bb26
    0x219bb00: mov    rdi,r15
    0x219bb03: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x219bb08: lea    rsi,[r12+0x4]
    0x219bb0d: mov    rdi,QWORD PTR [rsp+0x28]
    0x219bb12: mov    rdx,rax
    0x219bb15: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x219bb1a: mov    DWORD PTR [rsp+0x1c],eax
    0x219bb1e: mov    rax,r12
    0x219bb21: mov    QWORD PTR [rsp+0x10],rax
    0x219bb26: mov    ebx,DWORD PTR [rsp+0x8]
    0x219bb2a: add    r12,0x28
    0x219bb2e: mov    rcx,QWORD PTR [rsp+0x50]
    0x219bb33: cmp    rcx,r12
    0x219bb36: jne    219ba20
    0x219bb3c: cmp    QWORD PTR [rsp+0x10],0x0
    0x219bb42: je     219bcd8
    0x219bb48: lea    rdi,[rsp+0x88]
    0x219bb50: call   1ef1d60 <GameCore::AI::TacticalUnit::TacticalUnit()@plt>
    0x219bb55: mov    rdi,r15
    0x219bb58: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x219bb5d: lea    rdi,[rsp+0x88]
    0x219bb65: mov    esi,eax
    0x219bb67: call   1f11390 <GameCore::AI::TacticalUnit::SetID(int)@plt>
    0x219bb6c: mov    rdi,r15
    0x219bb6f: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x219bb74: lea    rdi,[rsp+0x88]
    0x219bb7c: mov    esi,eax
    0x219bb7e: call   1e7b280 <GameCore::AI::TacticalUnit::SetUnitType(GameCore::UnitTypes)@plt>
    0x219bb83: mov    rdi,QWORD PTR [rsp+0x28]
    0x219bb88: mov    rax,QWORD PTR [rdi]
    0x219bb8b: mov    rcx,QWORD PTR [rsp+0x10]
    0x219bb90: lea    rbx,[rcx+0x4]
    0x219bb94: mov    rsi,rbx
    0x219bb97: call   QWORD PTR [rax+0x78]
    0x219bb9a: lea    rbp,[rsp+0x88]
    0x219bba2: mov    rdi,rbp
    0x219bba5: mov    rsi,rax
    0x219bba8: call   1e625d0 <GameCore::AI::TacticalUnit::SetTarget(GameCore::Map::Plot::Instance const*)@plt>
    0x219bbad: mov    rdi,QWORD PTR [rsp+0x58]
    0x219bbb2: mov    rsi,rbp
    0x219bbb5: call   1f4b590 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::TacticalUnit const&)@plt>
    0x219bbba: cmp    QWORD PTR [rsp+0x20],0x0
    0x219bbc0: je     219bc9a
    0x219bbc6: mov    rdi,QWORD PTR [rsp+0x20]
    0x219bbcb: mov    rax,QWORD PTR [rdi]
    0x219bbce: call   QWORD PTR [rax+0x38]
    0x219bbd1: test   al,al
    0x219bbd3: je     219bc9a
    0x219bbd9: mov    rax,QWORD PTR [rsp+0x20]
    0x219bbde: mov    rax,QWORD PTR [rax]
    0x219bbe1: mov    rax,QWORD PTR [rax+0x10]
    0x219bbe5: mov    QWORD PTR [rsp+0x50],rax
    0x219bbea: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x219bbef: mov    rdi,rax
    0x219bbf2: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x219bbf7: mov    DWORD PTR [rsp+0xc],eax
    0x219bbfb: mov    rax,QWORD PTR [rsp+0x30]
    0x219bc00: mov    rdi,QWORD PTR [rax+0xa0]
    0x219bc07: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x219bc0c: mov    DWORD PTR [rsp+0x8],eax
    0x219bc10: mov    rdi,QWORD PTR [rsp+0x10]
    0x219bc15: call   1e02a70 <GameCore::AI::Targets::TargetName(GameCore::AI::AiTargetType const&)@plt>
    0x219bc1a: mov    r12,rax
    0x219bc1d: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x219bc22: mov    rbp,rax
    0x219bc25: mov    rdi,r15
    0x219bc28: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x219bc2d: mov    rdi,rbp
    0x219bc30: mov    esi,eax
    0x219bc32: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x219bc37: mov    rdi,rax
    0x219bc3a: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x219bc3f: mov    r14,rax
    0x219bc42: mov    rdi,r15
    0x219bc45: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x219bc4a: mov    r10d,eax
    0x219bc4d: mov    rax,QWORD PTR [rsp+0x10]
    0x219bc52: mov    r11d,DWORD PTR [rax+0x4]
    0x219bc56: mov    ebp,DWORD PTR [rax+0x8]
    0x219bc59: sub    rsp,0x8
    0x219bc5d: mov    eax,0x0
    0x219bc62: mov    rdi,QWORD PTR [rsp+0x28]
    0x219bc67: lea    rsi,[rip+0xc93d08]        # 2e2f976 <typeinfo name for GameCore::AI::SiteEvaluationJob+0xc6>
    0x219bc6e: mov    edx,DWORD PTR [rsp+0x14]
    0x219bc72: mov    ecx,DWORD PTR [rsp+0x10]
    0x219bc76: lea    r8,[rip+0xc5ed55]        # 2dfa9d2 <_fini+0x9fe>
    0x219bc7d: mov    r9,r12
    0x219bc80: push   rbp
    0x219bc81: push   r11
    0x219bc83: push   r10
    0x219bc85: push   r14
    0x219bc87: lea    rbp,[rip+0xdefcc9]        # 2f8b957 <typeinfo name for GameCore::WorldBuilder::Map::PlotFeatureHandler+0x407>
    0x219bc8e: push   rbp
    0x219bc8f: call   QWORD PTR [rsp+0x80]
    0x219bc96: add    rsp,0x30
    0x219bc9a: mov    rdi,QWORD PTR [rsp+0x28]
    0x219bc9f: mov    rax,QWORD PTR [rdi]
    0x219bca2: mov    rsi,rbx
    0x219bca5: call   QWORD PTR [rax+0x78]
    0x219bca8: xor    ecx,ecx
    0x219bcaa: xor    r8d,r8d
    0x219bcad: mov    rdi,QWORD PTR [rsp+0x30]
    0x219bcb2: mov    rsi,QWORD PTR [rsp+0x10]
    0x219bcb7: mov    rdx,rax
    0x219bcba: call   1eb1a70 <GameCore::AI::Tactical::ExecuteAttack(GameCore::AI::AiTarget const&, GameCore::Map::Plot::Instance const*, bool, bool)@plt>
    0x219bcbf: mov    r14,QWORD PTR [rsp+0x30]
    0x219bcc4: mov    r12,QWORD PTR [rsp+0x20]
    0x219bcc9: mov    rbx,QWORD PTR [rsp+0x38]
    0x219bcce: mov    rbp,QWORD PTR [rsp+0x48]
    0x219bcd3: jmp    219bd60
    0x219bcd8: mov    rdi,QWORD PTR [rsp+0x40]
    0x219bcdd: call   1e32b20 <GameCore::Barbarian::Manager::GetClansManager() const@plt>
    0x219bce2: call   1f5ef20 <GameCore::Barbarian::ClansManager::IsActive()@plt>
    0x219bce7: test   al,al
    0x219bce9: mov    r14,QWORD PTR [rsp+0x30]
    0x219bcee: mov    r12,QWORD PTR [rsp+0x20]
    0x219bcf3: mov    rbx,QWORD PTR [rsp+0x38]
    0x219bcf8: je     219bd60
    0x219bcfa: mov    rdi,r15
    0x219bcfd: call   1f28580 <GameCore::Unit::Instance::GetBarbarianTribeIndex() const@plt>
    0x219bd02: mov    rdi,QWORD PTR [rsp+0x40]
    0x219bd07: mov    esi,eax
    0x219bd09: call   1ef5f10 <GameCore::Barbarian::Manager::GetTribe(int) const@plt>
    0x219bd0e: test   rax,rax
    0x219bd11: je     219bd60
    0x219bd13: mov    esi,0x10
    0x219bd18: mov    rdi,rax
    0x219bd1b: mov    edx,DWORD PTR [rsp+0x8]
    0x219bd1f: call   1ed22b0 <GameCore::Barbarian::Instance::GetNearestPlayerCity(int, GameCore::PlayerTypes) const@plt>
    0x219bd24: test   rax,rax
    0x219bd27: je     219bd60
    0x219bd29: mov    rdi,rax
    0x219bd2c: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x219bd31: lea    rcx,[rsp+0x60]
    0x219bd36: mov    rdi,rcx
    0x219bd39: mov    rsi,rax
    0x219bd3c: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x219bd41: xor    ecx,ecx
    0x219bd43: mov    rdi,r14
    0x219bd46: mov    rsi,r15
    0x219bd49: lea    rdx,[rsp+0x60]
    0x219bd4e: call   1e34f90 <GameCore::AI::Tactical::MoveToEmptySpaceNearTarget(GameCore::Unit::Instance*, GameCore::PlotCoord, bool)@plt>
    0x219bd53: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x219bd60: add    r13,0x4
    0x219bd64: cmp    r13,rbp
    0x219bd67: jne    219b910
    0x219bd6d: lea    rdi,[rsp+0x68]
    0x219bd72: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x219bd77: add    rsp,0xb8
    0x219bd7e: pop    rbx
    0x219bd7f: pop    r12
    0x219bd81: pop    r13
    0x219bd83: pop    r14
    0x219bd85: pop    r15
    0x219bd87: pop    rbp
    0x219bd88: ret
    0x219bd89: jmp    219bd9d
    0x219bd8b: jmp    219bd9d
    0x219bd8d: jmp    219bd9d
    0x219bd8f: jmp    219bd9d
    0x219bd91: jmp    219bd9d
    0x219bd93: jmp    219bd9d
    0x219bd95: jmp    219bd9d
    0x219bd97: jmp    219bd9d
    0x219bd99: jmp    219bd9d
    0x219bd9b: jmp    219bd9d
    0x219bd9d: mov    rbx,rax
    0x219bda0: lea    rdi,[rsp+0x68]
    0x219bda5: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x219bdaa: mov    rdi,rbx
    0x219bdad: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x219b860";
}
// XP2 pending 0x21975e0
void GameCore::AI::Tactical::PlotCampDefenseMoves() {
    /* XP2 assembly
    0x21975e0: push   rbp
    0x21975e1: push   r15
    0x21975e3: push   r14
    0x21975e5: push   r13
    0x21975e7: push   r12
    0x21975e9: push   rbx
    0x21975ea: sub    rsp,0x48
    0x21975ee: mov    r15,rdi
    0x21975f1: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x21975f6: mov    rcx,QWORD PTR [rax]
    0x21975f9: mov    esi,0xa5819a7c
    0x21975fe: mov    rdi,rax
    0x2197601: call   QWORD PTR [rcx+0x48]
    0x2197604: mov    r14,rax
    0x2197607: mov    rdi,QWORD PTR [r15+0xa0]
    0x219760e: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x2197613: mov    rdi,rax
    0x2197616: call   1f0e640 <GameCore::AI::Targets::begin() const@plt>
    0x219761b: mov    rbx,rax
    0x219761e: mov    rdi,QWORD PTR [r15+0xa0]
    0x2197625: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x219762a: mov    rdi,rax
    0x219762d: call   1e9b5b0 <GameCore::AI::Targets::end() const@plt>
    0x2197632: cmp    rbx,rax
    0x2197635: je     21977da
    0x219763b: lea    rax,[r15+0x198]
    0x2197642: mov    QWORD PTR [rsp+0x18],rax
    0x2197647: mov    rbp,QWORD PTR [rip+0x19729ea]        # 3b0a038 <GameCore::AI::TARGET_BARBARIAN_CAMP-0xf6870>
    0x219764e: lea    r13,[rsp+0x8]
    0x2197653: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2197660: mov    eax,DWORD PTR [rbx]
    0x2197662: cmp    eax,DWORD PTR [rbp+0x0]
    0x2197665: jne    21977b9
    0x219766b: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2197670: mov    rcx,QWORD PTR [rax]
    0x2197673: lea    rsi,[rbx+0x4]
    0x2197677: mov    rdi,rax
    0x219767a: call   QWORD PTR [rcx+0x78]
    0x219767d: mov    r12,rax
    0x2197680: mov    edx,0x3
    0x2197685: mov    ecx,0x4
    0x219768a: mov    rdi,r15
    0x219768d: mov    rsi,r12
    0x2197690: call   1fa5d30 <GameCore::AI::Tactical::FindClosestUnit(GameCore::Map::Plot::Instance const*, int, GameCore::UnitAITypes)@plt>
    0x2197695: test   al,al
    0x2197697: je     21977b9
    0x219769d: test   r14,r14
    0x21976a0: je     21977a3
    0x21976a6: mov    rax,QWORD PTR [r14]
    0x21976a9: mov    rdi,r14
    0x21976ac: call   QWORD PTR [rax+0x38]
    0x21976af: test   al,al
    0x21976b1: je     21977a3
    0x21976b7: mov    rax,QWORD PTR [r14]
    0x21976ba: mov    rax,QWORD PTR [rax+0x10]
    0x21976be: mov    QWORD PTR [rsp+0x38],rax
    0x21976c3: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x21976c8: mov    rdi,rax
    0x21976cb: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x21976d0: mov    DWORD PTR [rsp+0x14],eax
    0x21976d4: mov    rdi,QWORD PTR [r15+0xa0]
    0x21976db: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21976e0: mov    DWORD PTR [rsp+0x10],eax
    0x21976e4: mov    rdi,rbp
    0x21976e7: call   1e02a70 <GameCore::AI::Targets::TargetName(GameCore::AI::AiTargetType const&)@plt>
    0x21976ec: mov    QWORD PTR [rsp+0x30],rax
    0x21976f1: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x21976f6: mov    r13,rax
    0x21976f9: xor    esi,esi
    0x21976fb: mov    rbp,QWORD PTR [rsp+0x18]
    0x2197700: mov    rdi,rbp
    0x2197703: call   1f393b0 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2197708: mov    rdi,rax
    0x219770b: call   1e744d0 <GameCore::AI::TacticalUnit::GetUnitType() const@plt>
    0x2197710: mov    rdi,r13
    0x2197713: mov    esi,eax
    0x2197715: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x219771a: mov    rdi,rax
    0x219771d: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x2197722: mov    QWORD PTR [rsp+0x28],rax
    0x2197727: xor    esi,esi
    0x2197729: mov    rdi,rbp
    0x219772c: call   1f393b0 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2197731: mov    rdi,rax
    0x2197734: call   1f1d730 <GameCore::AI::TacticalUnit::GetID() const@plt>
    0x2197739: mov    QWORD PTR [rsp+0x20],rax
    0x219773e: lea    rdi,[rsp+0x8]
    0x2197743: mov    rsi,r12
    0x2197746: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x219774b: mov    r13d,DWORD PTR [rsp+0x8]
    0x2197750: lea    rdi,[rsp+0x40]
    0x2197755: mov    rsi,r12
    0x2197758: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x219775d: mov    ebp,DWORD PTR [rsp+0x44]
    0x2197761: mov    eax,0x0
    0x2197766: mov    rdi,r14
    0x2197769: lea    rsi,[rip+0xc981cf]        # 2e2f93f <typeinfo name for GameCore::AI::SiteEvaluationJob+0x8f>
    0x2197770: mov    edx,DWORD PTR [rsp+0x14]
    0x2197774: mov    ecx,DWORD PTR [rsp+0x10]
    0x2197778: lea    r8,[rip+0xc9821a]        # 2e2f999 <typeinfo name for GameCore::AI::SiteEvaluationJob+0xe9>
    0x219777f: mov    r9,QWORD PTR [rsp+0x30]
    0x2197784: push   rbp
    0x2197785: push   r13
    0x2197787: lea    r13,[rsp+0x18]
    0x219778c: mov    rbp,QWORD PTR [rip+0x19728a5]        # 3b0a038 <GameCore::AI::TARGET_BARBARIAN_CAMP-0xf6870>
    0x2197793: push   QWORD PTR [rsp+0x30]
    0x2197797: push   QWORD PTR [rsp+0x40]
    0x219779b: call   QWORD PTR [rsp+0x58]
    0x219779f: add    rsp,0x20
    0x21977a3: mov    rdi,r13
    0x21977a6: mov    rsi,r12
    0x21977a9: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x21977ae: mov    rdi,r15
    0x21977b1: mov    rsi,r13
    0x21977b4: call   1e2da20 <GameCore::AI::Tactical::ExecuteCampDefense(GameCore::PlotCoord const&)@plt>
    0x21977b9: add    rbx,0x28
    0x21977bd: mov    rdi,QWORD PTR [r15+0xa0]
    0x21977c4: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x21977c9: mov    rdi,rax
    0x21977cc: call   1e9b5b0 <GameCore::AI::Targets::end() const@plt>
    0x21977d1: cmp    rbx,rax
    0x21977d4: jne    2197660
    0x21977da: add    rsp,0x48
    0x21977de: pop    rbx
    0x21977df: pop    r12
    0x21977e1: pop    r13
    0x21977e3: pop    r14
    0x21977e5: pop    r15
    0x21977e7: pop    rbp
    0x21977e8: ret
    */
    throw "TODO: reconstruct 0x21975e0";
}
// XP2 pending 0x2197260
void GameCore::AI::Tactical::PlotChaseTargetMoves() {
    /* XP2 assembly
    0x2197260: push   rbx
    0x2197261: mov    rbx,rdi
    0x2197264: call   1e69d80 <GameCore::AI::Tactical::GatherUnitMoveList()@plt>
    0x2197269: lea    rdi,[rbx+0x198]
    0x2197270: call   1e77db0 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2197275: test   eax,eax
    0x2197277: je     2197282
    0x2197279: mov    rdi,rbx
    0x219727c: pop    rbx
    0x219727d: jmp    1fa6440 <GameCore::AI::Tactical::ExecuteChaseTargetMoves()@plt>
    0x2197282: pop    rbx
    0x2197283: ret
    */
    throw "TODO: reconstruct 0x2197260";
}
// XP2 pending 0x2196b40
void GameCore::AI::Tactical::PlotCivilianAttackMoves() {
    /* XP2 assembly
    0x2196b40: push   rbp
    0x2196b41: push   r15
    0x2196b43: push   r14
    0x2196b45: push   r13
    0x2196b47: push   r12
    0x2196b49: push   rbx
    0x2196b4a: sub    rsp,0x38
    0x2196b4e: mov    r15,rdi
    0x2196b51: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2196b56: mov    rcx,QWORD PTR [rax]
    0x2196b59: mov    esi,0xa5819a7c
    0x2196b5e: mov    rdi,rax
    0x2196b61: call   QWORD PTR [rcx+0x48]
    0x2196b64: mov    r14,rax
    0x2196b67: mov    rdi,QWORD PTR [r15+0xa0]
    0x2196b6e: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x2196b73: mov    rdi,rax
    0x2196b76: call   1f0e640 <GameCore::AI::Targets::begin() const@plt>
    0x2196b7b: mov    rbx,rax
    0x2196b7e: mov    rdi,QWORD PTR [r15+0xa0]
    0x2196b85: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x2196b8a: mov    rdi,rax
    0x2196b8d: call   1e9b5b0 <GameCore::AI::Targets::end() const@plt>
    0x2196b92: cmp    rbx,rax
    0x2196b95: je     2196d71
    0x2196b9b: lea    rax,[r15+0x198]
    0x2196ba2: mov    QWORD PTR [rsp+0x30],rax
    0x2196ba7: mov    r13,QWORD PTR [rip+0x1985052]        # 3b1bc00 <GameCore::AI::TARGET_CIVILIAN-0xe4cb8>
    0x2196bae: xchg   ax,ax
    0x2196bb0: mov    eax,DWORD PTR [rbx]
    0x2196bb2: cmp    eax,DWORD PTR [r13+0x0]
    0x2196bb6: jne    2196d50
    0x2196bbc: lea    rdi,[rbx+0x10]
    0x2196bc0: call   1ee48d0 <GameCore::Unit::CManager::EditUnit(GameCore::Player::ComponentID const&)@plt>
    0x2196bc5: mov    rbp,rax
    0x2196bc8: test   rbp,rbp
    0x2196bcb: je     2196d50
    0x2196bd1: mov    rdi,rbp
    0x2196bd4: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x2196bd9: test   al,al
    0x2196bdb: jne    2196d50
    0x2196be1: mov    rdi,rbp
    0x2196be4: call   1f5a5b0 <GameCore::Unit::Instance::GetMaxDamage() const@plt>
    0x2196be9: mov    rdi,rbp
    0x2196bec: call   1ed2cd0 <GameCore::Unit::Instance::GetDamage() const@plt>
    0x2196bf1: mov    rdi,rbp
    0x2196bf4: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x2196bf9: mov    edx,0x2
    0x2196bfe: xor    ecx,ecx
    0x2196c00: xor    r8d,r8d
    0x2196c03: mov    r9d,0xffffffff
    0x2196c09: mov    rdi,r15
    0x2196c0c: mov    rsi,rax
    0x2196c0f: call   1e9a350 <GameCore::AI::Tactical::FindUnitsInStrikingDistance(GameCore::Map::Plot::Instance const*, int, bool, bool, GameCore::UnitAITypes)@plt>
    0x2196c14: test   al,al
    0x2196c16: je     2196d50
    0x2196c1c: test   r14,r14
    0x2196c1f: je     2196d36
    0x2196c25: mov    rax,QWORD PTR [r14]
    0x2196c28: mov    rdi,r14
    0x2196c2b: call   QWORD PTR [rax+0x38]
    0x2196c2e: test   al,al
    0x2196c30: je     2196d36
    0x2196c36: mov    rax,QWORD PTR [r14]
    0x2196c39: mov    rax,QWORD PTR [rax+0x10]
    0x2196c3d: mov    QWORD PTR [rsp+0x28],rax
    0x2196c42: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2196c47: mov    rdi,rax
    0x2196c4a: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2196c4f: mov    DWORD PTR [rsp+0x4],eax
    0x2196c53: mov    rdi,QWORD PTR [r15+0xa0]
    0x2196c5a: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2196c5f: mov    DWORD PTR [rsp],eax
    0x2196c62: mov    rdi,r13
    0x2196c65: call   1e02a70 <GameCore::AI::Targets::TargetName(GameCore::AI::AiTargetType const&)@plt>
    0x2196c6a: mov    QWORD PTR [rsp+0x20],rax
    0x2196c6f: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2196c74: mov    r12,rax
    0x2196c77: mov    rdi,rbp
    0x2196c7a: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x2196c7f: mov    rdi,r12
    0x2196c82: mov    esi,eax
    0x2196c84: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x2196c89: mov    rdi,rax
    0x2196c8c: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x2196c91: mov    QWORD PTR [rsp+0x18],rax
    0x2196c96: mov    rdi,rbp
    0x2196c99: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x2196c9e: mov    QWORD PTR [rsp+0x10],rax
    0x2196ca3: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2196ca8: mov    r12,rax
    0x2196cab: xor    esi,esi
    0x2196cad: mov    rbp,QWORD PTR [rsp+0x30]
    0x2196cb2: mov    rdi,rbp
    0x2196cb5: call   1f393b0 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2196cba: mov    rdi,rax
    0x2196cbd: call   1e744d0 <GameCore::AI::TacticalUnit::GetUnitType() const@plt>
    0x2196cc2: mov    rdi,r12
    0x2196cc5: mov    esi,eax
    0x2196cc7: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x2196ccc: mov    rdi,rax
    0x2196ccf: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x2196cd4: mov    QWORD PTR [rsp+0x8],rax
    0x2196cd9: xor    esi,esi
    0x2196cdb: mov    rdi,rbp
    0x2196cde: call   1f393b0 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2196ce3: mov    rdi,rax
    0x2196ce6: call   1f1d730 <GameCore::AI::TacticalUnit::GetID() const@plt>
    0x2196ceb: mov    r12d,eax
    0x2196cee: mov    rdi,rbp
    0x2196cf1: call   1e77db0 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2196cf6: mov    ebp,eax
    0x2196cf8: sub    rsp,0x8
    0x2196cfc: mov    eax,0x0
    0x2196d01: mov    rdi,r14
    0x2196d04: lea    rsi,[rip+0xc98cec]        # 2e2f9f7 <typeinfo name for GameCore::AI::SiteEvaluationJob+0x147>
    0x2196d0b: mov    edx,DWORD PTR [rsp+0xc]
    0x2196d0f: mov    ecx,DWORD PTR [rsp+0x8]
    0x2196d13: lea    r8,[rip+0xc98d13]        # 2e2fa2d <typeinfo name for GameCore::AI::SiteEvaluationJob+0x17d>
    0x2196d1a: mov    r9,QWORD PTR [rsp+0x28]
    0x2196d1f: push   rbp
    0x2196d20: push   r12
    0x2196d22: push   QWORD PTR [rsp+0x20]
    0x2196d26: push   QWORD PTR [rsp+0x30]
    0x2196d2a: push   QWORD PTR [rsp+0x40]
    0x2196d2e: call   QWORD PTR [rsp+0x58]
    0x2196d32: add    rsp,0x30
    0x2196d36: mov    rdi,r15
    0x2196d39: mov    rsi,rbx
    0x2196d3c: call   1e047e0 <GameCore::AI::Tactical::ExecuteCivilianAttack(GameCore::AI::AiTarget const&)@plt>
    0x2196d41: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2196d50: add    rbx,0x28
    0x2196d54: mov    rdi,QWORD PTR [r15+0xa0]
    0x2196d5b: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x2196d60: mov    rdi,rax
    0x2196d63: call   1e9b5b0 <GameCore::AI::Targets::end() const@plt>
    0x2196d68: cmp    rbx,rax
    0x2196d6b: jne    2196bb0
    0x2196d71: add    rsp,0x38
    0x2196d75: pop    rbx
    0x2196d76: pop    r12
    0x2196d78: pop    r13
    0x2196d7a: pop    r14
    0x2196d7c: pop    r15
    0x2196d7e: pop    rbp
    0x2196d7f: ret
    */
    throw "TODO: reconstruct 0x2196b40";
}
// XP2 pending 0x2197290
void GameCore::AI::Tactical::PlotCoastalRaids() {
    /* XP2 assembly
    0x2197290: push   rbp
    0x2197291: push   r15
    0x2197293: push   r14
    0x2197295: push   r13
    0x2197297: push   r12
    0x2197299: push   rbx
    0x219729a: sub    rsp,0x88
    0x21972a1: mov    rbp,rdi
    0x21972a4: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x21972a9: mov    rcx,QWORD PTR [rax]
    0x21972ac: mov    esi,0xa5819a7c
    0x21972b1: mov    rdi,rax
    0x21972b4: call   QWORD PTR [rcx+0x48]
    0x21972b7: mov    QWORD PTR [rsp+0x18],rax
    0x21972bc: mov    rdi,QWORD PTR [rbp+0xa0]
    0x21972c3: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x21972c8: mov    rdi,rax
    0x21972cb: call   1f0e640 <GameCore::AI::Targets::begin() const@plt>
    0x21972d0: mov    rbx,rax
    0x21972d3: mov    QWORD PTR [rsp],rbp
    0x21972d7: mov    rdi,QWORD PTR [rbp+0xa0]
    0x21972de: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x21972e3: mov    rdi,rax
    0x21972e6: call   1e9b5b0 <GameCore::AI::Targets::end() const@plt>
    0x21972eb: cmp    rbx,rax
    0x21972ee: je     21975c5
    0x21972f4: mov    rcx,QWORD PTR [rsp]
    0x21972f8: lea    rax,[rcx+0x168]
    0x21972ff: mov    QWORD PTR [rsp+0x50],rax
    0x2197304: lea    rax,[rcx+0x198]
    0x219730b: mov    QWORD PTR [rsp+0x48],rax
    0x2197310: mov    eax,DWORD PTR [rbx]
    0x2197312: mov    rcx,QWORD PTR [rip+0x196f68f]        # 3b069a8 <GameCore::AI::TARGET_ENEMY_IMPROVEMENT-0xf9f20>
    0x2197319: cmp    eax,DWORD PTR [rcx]
    0x219731b: je     219732c
    0x219731d: mov    rcx,QWORD PTR [rip+0x1973a44]        # 3b0ad68 <GameCore::AI::TARGET_ENEMY_PASSIVE_DISTRICT-0xf5b38>
    0x2197324: cmp    eax,DWORD PTR [rcx]
    0x2197326: jne    21975a0
    0x219732c: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2197331: mov    rcx,QWORD PTR [rax]
    0x2197334: lea    rsi,[rbx+0x4]
    0x2197338: mov    rdi,rax
    0x219733b: call   QWORD PTR [rcx+0x78]
    0x219733e: mov    esi,0xffffffff
    0x2197343: mov    QWORD PTR [rsp+0x8],rax
    0x2197348: mov    rdi,rax
    0x219734b: call   1fb8ea8 <GameCore::Map::Plot::Instance::IsCoastalLand(int) const@plt>
    0x2197350: test   al,al
    0x2197352: je     21975a0
    0x2197358: mov    rax,QWORD PTR [rsp]
    0x219735c: mov    rdi,QWORD PTR [rax+0xa0]
    0x2197363: call   1f9dbc0 <GameCore::Player::Instance::EditUnits()@plt>
    0x2197368: mov    r14,rax
    0x219736b: mov    rbp,QWORD PTR [rsp+0x50]
    0x2197370: mov    rdi,rbp
    0x2197373: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2197378: mov    r13,rax
    0x219737b: mov    rdi,rbp
    0x219737e: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2197383: mov    r12,rax
    0x2197386: cmp    r13,r12
    0x2197389: je     21975a0
    0x219738f: nop
    0x2197390: mov    esi,DWORD PTR [r13+0x0]
    0x2197394: mov    rdi,r14
    0x2197397: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x219739c: mov    r15,rax
    0x219739f: test   r15,r15
    0x21973a2: je     2197590
    0x21973a8: mov    rdi,r15
    0x21973ab: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x21973b0: test   al,al
    0x21973b2: jne    2197590
    0x21973b8: mov    rdi,r15
    0x21973bb: call   1f59500 <GameCore::Unit::CInstance::GetDomain() const@plt>
    0x21973c0: test   eax,eax
    0x21973c2: jne    2197590
    0x21973c8: mov    rdi,r15
    0x21973cb: call   1ec88e0 <GameCore::Unit::Instance::GetCombatModifiers() const@plt>
    0x21973d0: mov    rdi,rax
    0x21973d3: call   1ecf330 <GameCore::Unit::CombatModifiers::CanConductRaid() const@plt>
    0x21973d8: test   al,al
    0x21973da: je     2197590
    0x21973e0: lea    rdi,[rsp+0x20]
    0x21973e5: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x21973ea: mov    rdi,r15
    0x21973ed: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x21973f2: test   rax,rax
    0x21973f5: je     2197590
    0x21973fb: mov    rdi,r15
    0x21973fe: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x2197403: mov    rbp,rax
    0x2197406: lea    rax,[rsp+0x58]
    0x219740b: mov    rdi,rax
    0x219740e: mov    rsi,QWORD PTR [rsp+0x8]
    0x2197413: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2197418: mov    edx,0x2
    0x219741d: xor    ecx,ecx
    0x219741f: mov    r8d,0x1
    0x2197425: mov    rdi,rbp
    0x2197428: lea    rsi,[rsp+0x58]
    0x219742d: lea    r9,[rsp+0x20]
    0x2197432: call   1f246d0 <GameCore::AI::Planning::Instance::CanReach(GameCore::PlotCoord const&, unsigned int, bool, unsigned int, GameCore::PlotCoord*) const@plt>
    0x2197437: test   al,al
    0x2197439: je     2197590
    0x219743f: lea    rbp,[rsp+0x58]
    0x2197444: mov    rdi,rbp
    0x2197447: call   1ef1d60 <GameCore::AI::TacticalUnit::TacticalUnit()@plt>
    0x219744c: mov    rdi,r15
    0x219744f: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x2197454: mov    rdi,rbp
    0x2197457: mov    esi,eax
    0x2197459: call   1f11390 <GameCore::AI::TacticalUnit::SetID(int)@plt>
    0x219745e: mov    rdi,r15
    0x2197461: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x2197466: mov    rdi,rbp
    0x2197469: mov    esi,eax
    0x219746b: call   1e7b280 <GameCore::AI::TacticalUnit::SetUnitType(GameCore::UnitTypes)@plt>
    0x2197470: mov    rdi,rbp
    0x2197473: lea    rsi,[rsp+0x20]
    0x2197478: call   1e6c5c0 <GameCore::AI::TacticalUnit::SetIntermediateLocation(GameCore::PlotCoord const&)@plt>
    0x219747d: mov    rdi,rbp
    0x2197480: mov    rsi,QWORD PTR [rsp+0x8]
    0x2197485: call   1e625d0 <GameCore::AI::TacticalUnit::SetTarget(GameCore::Map::Plot::Instance const*)@plt>
    0x219748a: mov    rdi,QWORD PTR [rsp+0x48]
    0x219748f: mov    rsi,rbp
    0x2197492: call   1f4b590 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::TacticalUnit const&)@plt>
    0x2197497: mov    rbp,QWORD PTR [rsp+0x18]
    0x219749c: test   rbp,rbp
    0x219749f: je     2197590
    0x21974a5: mov    rax,QWORD PTR [rbp+0x0]
    0x21974a9: mov    rdi,rbp
    0x21974ac: call   QWORD PTR [rax+0x38]
    0x21974af: test   al,al
    0x21974b1: je     2197590
    0x21974b7: mov    rax,QWORD PTR [rbp+0x0]
    0x21974bb: mov    rax,QWORD PTR [rax+0x10]
    0x21974bf: mov    QWORD PTR [rsp+0x40],rax
    0x21974c4: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x21974c9: mov    rdi,rax
    0x21974cc: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x21974d1: mov    DWORD PTR [rsp+0x14],eax
    0x21974d5: mov    rax,QWORD PTR [rsp]
    0x21974d9: mov    rdi,QWORD PTR [rax+0xa0]
    0x21974e0: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21974e5: mov    DWORD PTR [rsp+0x10],eax
    0x21974e9: mov    rdi,rbx
    0x21974ec: call   1e02a70 <GameCore::AI::Targets::TargetName(GameCore::AI::AiTargetType const&)@plt>
    0x21974f1: mov    QWORD PTR [rsp+0x38],rax
    0x21974f6: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x21974fb: mov    rbp,rax
    0x21974fe: mov    rdi,r15
    0x2197501: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x2197506: mov    rdi,rbp
    0x2197509: mov    esi,eax
    0x219750b: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x2197510: mov    rdi,rax
    0x2197513: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x2197518: mov    QWORD PTR [rsp+0x30],rax
    0x219751d: mov    rdi,r15
    0x2197520: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x2197525: mov    QWORD PTR [rsp+0x28],rax
    0x219752a: mov    r15,QWORD PTR [rsp+0x8]
    0x219752f: mov    rdi,r15
    0x2197532: call   1fb8a58 <GameCore::Map::Plot::Instance::GetX() const@plt>
    0x2197537: mov    ebp,eax
    0x2197539: mov    rdi,r15
    0x219753c: call   1fb8910 <GameCore::Map::Plot::Instance::GetY() const@plt>
    0x2197541: mov    r10d,eax
    0x2197544: sub    rsp,0x8
    0x2197548: mov    eax,0x0
    0x219754d: mov    rdi,QWORD PTR [rsp+0x20]
    0x2197552: lea    rsi,[rip+0xc9841d]        # 2e2f976 <typeinfo name for GameCore::AI::SiteEvaluationJob+0xc6>
    0x2197559: mov    edx,DWORD PTR [rsp+0x1c]
    0x219755d: mov    ecx,DWORD PTR [rsp+0x18]
    0x2197561: lea    r8,[rip+0xc6343c]        # 2dfa9a4 <_fini+0x9d0>
    0x2197568: mov    r9,QWORD PTR [rsp+0x40]
    0x219756d: push   r10
    0x219756f: push   rbp
    0x2197570: push   QWORD PTR [rsp+0x40]
    0x2197574: push   QWORD PTR [rsp+0x50]
    0x2197578: lea    rbp,[rip+0xdf43d8]        # 2f8b957 <typeinfo name for GameCore::WorldBuilder::Map::PlotFeatureHandler+0x407>
    0x219757f: push   rbp
    0x2197580: call   QWORD PTR [rsp+0x70]
    0x2197584: add    rsp,0x30
    0x2197588: nop    DWORD PTR [rax+rax*1+0x0]
    0x2197590: add    r13,0x4
    0x2197594: cmp    r12,r13
    0x2197597: jne    2197390
    0x219759d: nop    DWORD PTR [rax]
    0x21975a0: add    rbx,0x28
    0x21975a4: mov    rax,QWORD PTR [rsp]
    0x21975a8: mov    rdi,QWORD PTR [rax+0xa0]
    0x21975af: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x21975b4: mov    rdi,rax
    0x21975b7: call   1e9b5b0 <GameCore::AI::Targets::end() const@plt>
    0x21975bc: cmp    rbx,rax
    0x21975bf: jne    2197310
    0x21975c5: mov    rdi,QWORD PTR [rsp]
    0x21975c9: call   1ec1a80 <GameCore::AI::Tactical::ExecuteCoastalRaids()@plt>
    0x21975ce: add    rsp,0x88
    0x21975d5: pop    rbx
    0x21975d6: pop    r12
    0x21975d8: pop    r13
    0x21975da: pop    r14
    0x21975dc: pop    r15
    0x21975de: pop    rbp
    0x21975df: ret
    */
    throw "TODO: reconstruct 0x2197290";
}
// XP2 pending 0x21977f0
void GameCore::AI::Tactical::PlotGoodyHutMoves() {
    /* XP2 assembly
    0x21977f0: push   rbp
    0x21977f1: push   r15
    0x21977f3: push   r14
    0x21977f5: push   r13
    0x21977f7: push   r12
    0x21977f9: push   rbx
    0x21977fa: sub    rsp,0x38
    0x21977fe: mov    r15,rdi
    0x2197801: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2197806: mov    rcx,QWORD PTR [rax]
    0x2197809: mov    esi,0xa5819a7c
    0x219780e: mov    rdi,rax
    0x2197811: call   QWORD PTR [rcx+0x48]
    0x2197814: mov    QWORD PTR [rsp],rax
    0x2197818: mov    rdi,QWORD PTR [r15+0xa0]
    0x219781f: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x2197824: mov    rdi,rax
    0x2197827: call   1f0e640 <GameCore::AI::Targets::begin() const@plt>
    0x219782c: mov    rbx,rax
    0x219782f: mov    rdi,QWORD PTR [r15+0xa0]
    0x2197836: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x219783b: mov    rdi,rax
    0x219783e: call   1e9b5b0 <GameCore::AI::Targets::end() const@plt>
    0x2197843: cmp    rbx,rax
    0x2197846: je     21979e2
    0x219784c: lea    rax,[r15+0x198]
    0x2197853: mov    QWORD PTR [rsp+0x10],rax
    0x2197858: mov    r14,QWORD PTR [rip+0x1975e79]        # 3b0d6d8 <GameCore::AI::TARGET_GOODY_HUT-0xf31f8>
    0x219785f: lea    r13,[rsp+0x30]
    0x2197864: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2197870: mov    eax,DWORD PTR [rbx]
    0x2197872: cmp    eax,DWORD PTR [r14]
    0x2197875: jne    21979c1
    0x219787b: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2197880: mov    rcx,QWORD PTR [rax]
    0x2197883: lea    r12,[rbx+0x4]
    0x2197887: mov    rdi,rax
    0x219788a: mov    rsi,r12
    0x219788d: call   QWORD PTR [rcx+0x78]
    0x2197890: mov    edx,0x2
    0x2197895: xor    ecx,ecx
    0x2197897: xor    r8d,r8d
    0x219789a: mov    r9d,0xffffffff
    0x21978a0: mov    rdi,r15
    0x21978a3: mov    rsi,rax
    0x21978a6: call   1e9a350 <GameCore::AI::Tactical::FindUnitsInStrikingDistance(GameCore::Map::Plot::Instance const*, int, bool, bool, GameCore::UnitAITypes)@plt>
    0x21978ab: test   al,al
    0x21978ad: je     21979c1
    0x21978b3: cmp    QWORD PTR [rsp],0x0
    0x21978b8: je     21979a9
    0x21978be: mov    rdi,QWORD PTR [rsp]
    0x21978c2: mov    rax,QWORD PTR [rdi]
    0x21978c5: call   QWORD PTR [rax+0x38]
    0x21978c8: test   al,al
    0x21978ca: je     21979a9
    0x21978d0: mov    rax,QWORD PTR [rsp]
    0x21978d4: mov    rax,QWORD PTR [rax]
    0x21978d7: mov    rax,QWORD PTR [rax+0x10]
    0x21978db: mov    QWORD PTR [rsp+0x28],rax
    0x21978e0: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x21978e5: mov    rdi,rax
    0x21978e8: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x21978ed: mov    DWORD PTR [rsp+0xc],eax
    0x21978f1: mov    rdi,QWORD PTR [r15+0xa0]
    0x21978f8: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21978fd: mov    DWORD PTR [rsp+0x8],eax
    0x2197901: mov    rdi,r14
    0x2197904: call   1e02a70 <GameCore::AI::Targets::TargetName(GameCore::AI::AiTargetType const&)@plt>
    0x2197909: mov    QWORD PTR [rsp+0x20],rax
    0x219790e: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2197913: mov    rbp,rax
    0x2197916: xor    esi,esi
    0x2197918: mov    r13,r14
    0x219791b: mov    r14,QWORD PTR [rsp+0x10]
    0x2197920: mov    rdi,r14
    0x2197923: call   1f393b0 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2197928: mov    rdi,rax
    0x219792b: call   1e744d0 <GameCore::AI::TacticalUnit::GetUnitType() const@plt>
    0x2197930: mov    rdi,rbp
    0x2197933: mov    esi,eax
    0x2197935: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x219793a: mov    rdi,rax
    0x219793d: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x2197942: mov    QWORD PTR [rsp+0x18],rax
    0x2197947: xor    esi,esi
    0x2197949: mov    rdi,r14
    0x219794c: call   1f393b0 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2197951: mov    rdi,rax
    0x2197954: call   1f1d730 <GameCore::AI::TacticalUnit::GetID() const@plt>
    0x2197959: mov    ebp,eax
    0x219795b: mov    rdi,r14
    0x219795e: mov    r14,r13
    0x2197961: call   1e77db0 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2197966: mov    r10d,eax
    0x2197969: mov    eax,0x0
    0x219796e: mov    rdi,QWORD PTR [rsp]
    0x2197972: lea    rsi,[rip+0xc92b6d]        # 2e2a4e6 <typeinfo name for GameCore::Message::Slot<GameCore::AI::GrandStrategic, void, GameCore::City::Instance const*, int>(GameCore::AI::GrandStrategic*, void (GameCore::AI::GrandStrategic::*)(GameCore::City::Instance const*, int))::{lambda(GameCore::City::Instance const*, int)#1}+0x2c6>
    0x2197979: mov    edx,DWORD PTR [rsp+0xc]
    0x219797d: mov    ecx,DWORD PTR [rsp+0x8]
    0x2197981: lea    r8,[rip+0xc980b5]        # 2e2fa3d <typeinfo name for GameCore::AI::SiteEvaluationJob+0x18d>
    0x2197988: mov    r9,QWORD PTR [rsp+0x20]
    0x219798d: push   r10
    0x219798f: push   rbp
    0x2197990: lea    r13,[rsp+0x40]
    0x2197995: push   QWORD PTR [rsp+0x28]
    0x2197999: lea    rbp,[rip+0xd6ac0f]        # 2f025af <Serialization::CurrentVersion+0x203>
    0x21979a0: push   rbp
    0x21979a1: call   QWORD PTR [rsp+0x48]
    0x21979a5: add    rsp,0x20
    0x21979a9: mov    rdi,r13
    0x21979ac: mov    rsi,r12
    0x21979af: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x21979b4: xor    edx,edx
    0x21979b6: mov    rdi,r15
    0x21979b9: mov    rsi,r13
    0x21979bc: call   1ede050 <GameCore::AI::Tactical::ExecuteMoveToPlot(GameCore::PlotCoord, bool)@plt>
    0x21979c1: add    rbx,0x28
    0x21979c5: mov    rdi,QWORD PTR [r15+0xa0]
    0x21979cc: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x21979d1: mov    rdi,rax
    0x21979d4: call   1e9b5b0 <GameCore::AI::Targets::end() const@plt>
    0x21979d9: cmp    rbx,rax
    0x21979dc: jne    2197870
    0x21979e2: add    rsp,0x38
    0x21979e6: pop    rbx
    0x21979e7: pop    r12
    0x21979e9: pop    r13
    0x21979eb: pop    r14
    0x21979ed: pop    r15
    0x21979ef: pop    rbp
    0x21979f0: ret
    */
    throw "TODO: reconstruct 0x21977f0";
}
// XP2 pending 0x2197a00
void GameCore::AI::Tactical::PlotHealMoves() {
    /* XP2 assembly
    0x2197a00: push   rbp
    0x2197a01: push   r15
    0x2197a03: push   r14
    0x2197a05: push   r13
    0x2197a07: push   r12
    0x2197a09: push   rbx
    0x2197a0a: sub    rsp,0x58
    0x2197a0e: mov    r13,rdi
    0x2197a11: lea    r14,[r13+0x198]
    0x2197a18: mov    rdi,r14
    0x2197a1b: call   1edace0 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2197a20: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2197a25: mov    rcx,QWORD PTR [rax]
    0x2197a28: mov    esi,0xa5819a7c
    0x2197a2d: mov    rdi,rax
    0x2197a30: call   QWORD PTR [rcx+0x48]
    0x2197a33: mov    QWORD PTR [rsp+0x10],rax
    0x2197a38: lea    r12,[r13+0x168]
    0x2197a3f: mov    rdi,r12
    0x2197a42: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2197a47: mov    rbx,rax
    0x2197a4a: jmp    2197a54
    0x2197a4c: nop    DWORD PTR [rax+0x0]
    0x2197a50: add    rbx,0x4
    0x2197a54: mov    rdi,r12
    0x2197a57: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2197a5c: cmp    rbx,rax
    0x2197a5f: je     2197bd2
    0x2197a65: mov    rdi,QWORD PTR [r13+0xa0]
    0x2197a6c: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x2197a71: mov    esi,DWORD PTR [rbx]
    0x2197a73: mov    rdi,rax
    0x2197a76: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x2197a7b: mov    rbp,rax
    0x2197a7e: test   rbp,rbp
    0x2197a81: je     2197a50
    0x2197a83: mov    rdi,rbp
    0x2197a86: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x2197a8b: test   al,al
    0x2197a8d: jne    2197a50
    0x2197a8f: mov    rdi,rbp
    0x2197a92: call   1ed2cd0 <GameCore::Unit::Instance::GetDamage() const@plt>
    0x2197a97: test   eax,eax
    0x2197a99: jle    2197a50
    0x2197a9b: mov    rdi,rbp
    0x2197a9e: call   1e0c1a0 <GameCore::Unit::CInstance::IsEmbarked() const@plt>
    0x2197aa3: test   al,al
    0x2197aa5: jne    2197a50
    0x2197aa7: mov    rdi,QWORD PTR [r13+0xa0]
    0x2197aae: call   1ee6be0 <GameCore::Player::Instance::GetInfluenceMap() const@plt>
    0x2197ab3: mov    r15,rax
    0x2197ab6: mov    rdi,rbp
    0x2197ab9: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x2197abe: mov    rdi,rax
    0x2197ac1: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x2197ac6: mov    rdi,r15
    0x2197ac9: mov    esi,eax
    0x2197acb: call   1e13e10 <GameCore::AI::InfluenceMap::GetInfluence(int) const@plt>
    0x2197ad0: test   eax,eax
    0x2197ad2: jg     2197a50
    0x2197ad8: lea    r15,[rsp+0x28]
    0x2197add: mov    rdi,r15
    0x2197ae0: call   1ef1d60 <GameCore::AI::TacticalUnit::TacticalUnit()@plt>
    0x2197ae5: mov    rdi,rbp
    0x2197ae8: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x2197aed: mov    rdi,r15
    0x2197af0: mov    esi,eax
    0x2197af2: call   1f11390 <GameCore::AI::TacticalUnit::SetID(int)@plt>
    0x2197af7: mov    rdi,rbp
    0x2197afa: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x2197aff: mov    rdi,r15
    0x2197b02: mov    esi,eax
    0x2197b04: call   1e7b280 <GameCore::AI::TacticalUnit::SetUnitType(GameCore::UnitTypes)@plt>
    0x2197b09: xor    esi,esi
    0x2197b0b: mov    rdi,rbp
    0x2197b0e: call   1f0cb90 <GameCore::Unit::Instance::GetCombat(bool) const@plt>
    0x2197b13: mov    rdi,r15
    0x2197b16: mov    esi,eax
    0x2197b18: call   1fb2bb0 <GameCore::AI::TacticalUnit::SetAuxIntData(int)@plt>
    0x2197b1d: mov    rdi,r14
    0x2197b20: mov    rsi,r15
    0x2197b23: call   1f4b590 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::TacticalUnit const&)@plt>
    0x2197b28: cmp    QWORD PTR [rsp+0x10],0x0
    0x2197b2e: je     2197a50
    0x2197b34: mov    rdi,QWORD PTR [rsp+0x10]
    0x2197b39: mov    rax,QWORD PTR [rdi]
    0x2197b3c: call   QWORD PTR [rax+0x38]
    0x2197b3f: test   al,al
    0x2197b41: je     2197a50
    0x2197b47: mov    rax,QWORD PTR [rsp+0x10]
    0x2197b4c: mov    rax,QWORD PTR [rax]
    0x2197b4f: mov    rax,QWORD PTR [rax+0x10]
    0x2197b53: mov    QWORD PTR [rsp+0x20],rax
    0x2197b58: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2197b5d: mov    rdi,rax
    0x2197b60: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2197b65: mov    DWORD PTR [rsp+0x1c],eax
    0x2197b69: mov    rdi,QWORD PTR [r13+0xa0]
    0x2197b70: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2197b75: mov    DWORD PTR [rsp+0x18],eax
    0x2197b79: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2197b7e: mov    r15,rax
    0x2197b81: mov    rdi,rbp
    0x2197b84: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x2197b89: mov    rdi,r15
    0x2197b8c: mov    esi,eax
    0x2197b8e: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x2197b93: mov    rdi,rax
    0x2197b96: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x2197b9b: mov    r15,rax
    0x2197b9e: mov    rdi,rbp
    0x2197ba1: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x2197ba6: mov    DWORD PTR [rsp],eax
    0x2197ba9: xor    eax,eax
    0x2197bab: mov    rdi,QWORD PTR [rsp+0x10]
    0x2197bb0: lea    rsi,[rip+0xc92960]        # 2e2a517 <typeinfo name for GameCore::Message::Slot<GameCore::AI::GrandStrategic, void, GameCore::City::Instance const*, int>(GameCore::AI::GrandStrategic*, void (GameCore::AI::GrandStrategic::*)(GameCore::City::Instance const*, int))::{lambda(GameCore::City::Instance const*, int)#1}+0x2f7>
    0x2197bb7: mov    edx,DWORD PTR [rsp+0x1c]
    0x2197bbb: mov    ecx,DWORD PTR [rsp+0x18]
    0x2197bbf: lea    r8,[rip+0xc62dc8]        # 2dfa98e <_fini+0x9ba>
    0x2197bc6: mov    r9,r15
    0x2197bc9: call   QWORD PTR [rsp+0x20]
    0x2197bcd: jmp    2197a50
    0x2197bd2: mov    rdi,r14
    0x2197bd5: call   1e77db0 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2197bda: test   eax,eax
    0x2197bdc: je     2197be6
    0x2197bde: mov    rdi,r13
    0x2197be1: call   1e391c0 <GameCore::AI::Tactical::ExecuteHealMoves()@plt>
    0x2197be6: add    rsp,0x58
    0x2197bea: pop    rbx
    0x2197beb: pop    r12
    0x2197bed: pop    r13
    0x2197bef: pop    r14
    0x2197bf1: pop    r15
    0x2197bf3: pop    rbp
    0x2197bf4: ret
    */
    throw "TODO: reconstruct 0x2197a00";
}
// XP2 pending 0x219aba0
void GameCore::AI::Tactical::PlotLeaderFormationMoves() {
    /* XP2 assembly
    0x219aba0: push   rbp
    0x219aba1: push   r15
    0x219aba3: push   r14
    0x219aba5: push   r13
    0x219aba7: push   r12
    0x219aba9: push   rbx
    0x219abaa: sub    rsp,0x88
    0x219abb1: mov    r13,rdi
    0x219abb4: lea    rdi,[r13+0x198]
    0x219abbb: mov    QWORD PTR [rsp+0x40],rdi
    0x219abc0: call   1edace0 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x219abc5: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x219abca: mov    rcx,QWORD PTR [rax]
    0x219abcd: mov    esi,0xa5819a7c
    0x219abd2: mov    rdi,rax
    0x219abd5: call   QWORD PTR [rcx+0x48]
    0x219abd8: mov    QWORD PTR [rsp+0x30],rax
    0x219abdd: lea    rbp,[r13+0x168]
    0x219abe4: mov    rdi,rbp
    0x219abe7: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x219abec: mov    rbx,rax
    0x219abef: mov    QWORD PTR [rsp+0x50],rbp
    0x219abf4: mov    rdi,rbp
    0x219abf7: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x219abfc: cmp    rbx,rax
    0x219abff: je     219b017
    0x219ac05: lea    r12,[rsp+0x58]
    0x219ac0a: nop    WORD PTR [rax+rax*1+0x0]
    0x219ac10: mov    rdi,QWORD PTR [r13+0xa0]
    0x219ac17: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x219ac1c: mov    esi,DWORD PTR [rbx]
    0x219ac1e: mov    rdi,rax
    0x219ac21: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x219ac26: mov    r15,rax
    0x219ac29: test   r15,r15
    0x219ac2c: je     219b000
    0x219ac32: mov    rdi,r15
    0x219ac35: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x219ac3a: test   al,al
    0x219ac3c: jne    219b000
    0x219ac42: mov    rdi,r15
    0x219ac45: call   1ef9b20 <GameCore::Unit::Instance::GetGreatPerson() const@plt>
    0x219ac4a: mov    rdi,rax
    0x219ac4d: call   1e934a0 <GameCore::Unit::GreatPerson::IsGreatPerson() const@plt>
    0x219ac52: test   al,al
    0x219ac54: je     219b000
    0x219ac5a: mov    rdi,r15
    0x219ac5d: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x219ac62: mov    rdi,rax
    0x219ac65: call   1f1a390 <GameCore::Formation::Instance::GetUnits() const@plt>
    0x219ac6a: mov    rdi,rax
    0x219ac6d: call   1e5bb90 <Types::Vector<unsigned int, Types::LinearAlloc::DefaultInline<unsigned int, 4u, 1u, 51u> >::size() const@plt>
    0x219ac72: cmp    eax,0x1
    0x219ac75: jne    219b000
    0x219ac7b: mov    rdi,r15
    0x219ac7e: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x219ac83: test   rax,rax
    0x219ac86: je     219b000
    0x219ac8c: mov    QWORD PTR [rsp+0x38],rax
    0x219ac91: mov    rdi,QWORD PTR [r13+0xa0]
    0x219ac98: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x219ac9d: mov    rbp,rax
    0x219aca0: mov    rdi,rbp
    0x219aca3: call   1f61d00 <GameCore::Player::Units::begin() const@plt>
    0x219aca8: mov    QWORD PTR [rsp+0x58],rax
    0x219acad: mov    rdi,rbp
    0x219acb0: call   1edecd0 <GameCore::Player::Units::end() const@plt>
    0x219acb5: mov    QWORD PTR [rsp+0x18],rax
    0x219acba: mov    rdi,r12
    0x219acbd: lea    rbp,[rsp+0x18]
    0x219acc2: mov    rsi,rbp
    0x219acc5: call   1f5b630 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x219acca: test   al,al
    0x219accc: je     219acf1
    0x219acce: xor    eax,eax
    0x219acd0: mov    QWORD PTR [rsp+0x10],rax
    0x219acd5: mov    DWORD PTR [rsp+0x28],0x0
    0x219acdd: mov    DWORD PTR [rsp+0xc],0x0
    0x219ace5: xor    eax,eax
    0x219ace7: mov    QWORD PTR [rsp+0x20],rax
    0x219acec: jmp    219adf0
    0x219acf1: xor    ebp,ebp
    0x219acf3: xor    eax,eax
    0x219acf5: mov    QWORD PTR [rsp+0x20],rax
    0x219acfa: cmp    QWORD PTR [rsp+0x30],0x0
    0x219ad00: jne    219af2b
    0x219ad06: jmp    219b000
    0x219ad0b: mov    rdi,r14
    0x219ad0e: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x219ad13: mov    edx,0x2
    0x219ad18: xor    ecx,ecx
    0x219ad1a: xor    r8d,r8d
    0x219ad1d: xor    r9d,r9d
    0x219ad20: mov    rdi,QWORD PTR [rsp+0x38]
    0x219ad25: mov    rsi,rax
    0x219ad28: call   1f246d0 <GameCore::AI::Planning::Instance::CanReach(GameCore::PlotCoord const&, unsigned int, bool, unsigned int, GameCore::PlotCoord*) const@plt>
    0x219ad2d: test   al,al
    0x219ad2f: je     219ad77
    0x219ad31: cmp    QWORD PTR [rsp+0x10],0x0
    0x219ad37: lea    rbp,[rsp+0x18]
    0x219ad3c: je     219ad52
    0x219ad3e: xor    esi,esi
    0x219ad40: mov    rdi,r14
    0x219ad43: call   1f0cb90 <GameCore::Unit::Instance::GetCombat(bool) const@plt>
    0x219ad48: cmp    eax,DWORD PTR [rsp+0xc]
    0x219ad4c: jle    219ae90
    0x219ad52: xor    esi,esi
    0x219ad54: mov    rdi,r14
    0x219ad57: call   1f0cb90 <GameCore::Unit::Instance::GetCombat(bool) const@plt>
    0x219ad5c: mov    DWORD PTR [rsp+0xc],eax
    0x219ad60: mov    rdi,r14
    0x219ad63: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x219ad68: mov    QWORD PTR [rsp+0x20],rax
    0x219ad6d: mov    QWORD PTR [rsp+0x10],r14
    0x219ad72: jmp    219ae90
    0x219ad77: cmp    DWORD PTR [rsp+0xc],0x0
    0x219ad7c: mov    rax,QWORD PTR [rsp+0x10]
    0x219ad81: je     219ad8c
    0x219ad83: test   rax,rax
    0x219ad86: jne    219ae86
    0x219ad8c: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x219ad91: mov    QWORD PTR [rsp+0x48],rax
    0x219ad96: mov    rdi,r14
    0x219ad99: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x219ad9e: mov    rbp,rax
    0x219ada1: mov    rdi,r15
    0x219ada4: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x219ada9: mov    rdi,QWORD PTR [rsp+0x48]
    0x219adae: mov    rsi,rbp
    0x219adb1: mov    rdx,rax
    0x219adb4: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x219adb9: mov    ebp,eax
    0x219adbb: cmp    QWORD PTR [rsp+0x10],0x0
    0x219adc1: je     219adcd
    0x219adc3: cmp    ebp,DWORD PTR [rsp+0x28]
    0x219adc7: jge    219ae86
    0x219adcd: mov    rdi,r14
    0x219add0: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x219add5: mov    QWORD PTR [rsp+0x20],rax
    0x219adda: mov    DWORD PTR [rsp+0x28],ebp
    0x219adde: mov    QWORD PTR [rsp+0x10],r14
    0x219ade3: jmp    219ae86
    0x219ade8: nop    DWORD PTR [rax+rax*1+0x0]
    0x219adf0: mov    rdi,r12
    0x219adf3: call   1ee3800 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x219adf8: mov    r14,rax
    0x219adfb: mov    rdi,r14
    0x219adfe: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x219ae03: test   al,al
    0x219ae05: jne    219ae90
    0x219ae0b: mov    rdi,r14
    0x219ae0e: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x219ae13: mov    rdi,rax
    0x219ae16: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x219ae1b: test   al,al
    0x219ae1d: je     219ae90
    0x219ae1f: mov    rdi,r14
    0x219ae22: call   1e0b440 <GameCore::Unit::Instance::GetAiController() const@plt>
    0x219ae27: cmp    eax,0xffffffff
    0x219ae2a: je     219ae3d
    0x219ae2c: mov    rdi,r14
    0x219ae2f: call   1e0b440 <GameCore::Unit::Instance::GetAiController() const@plt>
    0x219ae34: cmp    eax,DWORD PTR [r13+0xf8]
    0x219ae3b: jne    219ae90
    0x219ae3d: mov    rdi,r14
    0x219ae40: call   1f59500 <GameCore::Unit::CInstance::GetDomain() const@plt>
    0x219ae45: mov    ebp,eax
    0x219ae47: mov    rdi,r15
    0x219ae4a: call   1f59500 <GameCore::Unit::CInstance::GetDomain() const@plt>
    0x219ae4f: cmp    ebp,eax
    0x219ae51: jne    219ae86
    0x219ae53: xor    esi,esi
    0x219ae55: mov    rdi,r14
    0x219ae58: call   1f0cb90 <GameCore::Unit::Instance::GetCombat(bool) const@plt>
    0x219ae5d: test   eax,eax
    0x219ae5f: jle    219ae86
    0x219ae61: mov    rdi,r14
    0x219ae64: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x219ae69: mov    rbp,rax
    0x219ae6c: mov    rdi,r15
    0x219ae6f: call   1faa410 <GameCore::Unit::CInstance::GetFormationClass() const@plt>
    0x219ae74: mov    rdi,rbp
    0x219ae77: mov    esi,eax
    0x219ae79: call   1fb4810 <GameCore::Formation::Instance::IncludesUnitOfClass(GameCore::FormationClassTypes) const@plt>
    0x219ae7e: test   al,al
    0x219ae80: je     219ad0b
    0x219ae86: lea    rbp,[rsp+0x18]
    0x219ae8b: nop    DWORD PTR [rax+rax*1+0x0]
    0x219ae90: mov    rdi,r12
    0x219ae93: call   1f4f740 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x219ae98: mov    rdi,r12
    0x219ae9b: mov    rsi,rbp
    0x219ae9e: call   1f5b630 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x219aea3: test   al,al
    0x219aea5: jne    219adf0
    0x219aeab: mov    rbp,QWORD PTR [rsp+0x10]
    0x219aeb0: test   rbp,rbp
    0x219aeb3: je     219af1d
    0x219aeb5: mov    rdi,r12
    0x219aeb8: call   1ef1d60 <GameCore::AI::TacticalUnit::TacticalUnit()@plt>
    0x219aebd: mov    rdi,r15
    0x219aec0: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x219aec5: mov    rdi,r12
    0x219aec8: mov    esi,eax
    0x219aeca: call   1f11390 <GameCore::AI::TacticalUnit::SetID(int)@plt>
    0x219aecf: mov    rdi,r15
    0x219aed2: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x219aed7: mov    rdi,r12
    0x219aeda: mov    esi,eax
    0x219aedc: call   1e7b280 <GameCore::AI::TacticalUnit::SetUnitType(GameCore::UnitTypes)@plt>
    0x219aee1: mov    rdi,rbp
    0x219aee4: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x219aee9: mov    rdi,r12
    0x219aeec: mov    esi,eax
    0x219aeee: call   1fb2bb0 <GameCore::AI::TacticalUnit::SetAuxIntData(int)@plt>
    0x219aef3: mov    rdi,r12
    0x219aef6: mov    rsi,QWORD PTR [rsp+0x20]
    0x219aefb: call   1e625d0 <GameCore::AI::TacticalUnit::SetTarget(GameCore::Map::Plot::Instance const*)@plt>
    0x219af00: mov    rdi,QWORD PTR [rsp+0x40]
    0x219af05: mov    rsi,r12
    0x219af08: call   1f4b590 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::TacticalUnit const&)@plt>
    0x219af0d: mov    bpl,0x1
    0x219af10: cmp    QWORD PTR [rsp+0x30],0x0
    0x219af16: jne    219af2b
    0x219af18: jmp    219b000
    0x219af1d: xor    ebp,ebp
    0x219af1f: cmp    QWORD PTR [rsp+0x30],0x0
    0x219af25: je     219b000
    0x219af2b: mov    rdi,QWORD PTR [rsp+0x30]
    0x219af30: mov    rax,QWORD PTR [rdi]
    0x219af33: call   QWORD PTR [rax+0x38]
    0x219af36: and    bpl,al
    0x219af39: cmp    bpl,0x1
    0x219af3d: jne    219b000
    0x219af43: mov    rax,QWORD PTR [rsp+0x30]
    0x219af48: mov    rax,QWORD PTR [rax]
    0x219af4b: mov    rax,QWORD PTR [rax+0x10]
    0x219af4f: mov    QWORD PTR [rsp+0x10],rax
    0x219af54: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x219af59: mov    rdi,rax
    0x219af5c: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x219af61: mov    DWORD PTR [rsp+0x38],eax
    0x219af65: mov    rdi,QWORD PTR [r13+0xa0]
    0x219af6c: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x219af71: mov    DWORD PTR [rsp+0xc],eax
    0x219af75: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x219af7a: mov    rbp,rax
    0x219af7d: mov    rdi,r15
    0x219af80: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x219af85: mov    rdi,rbp
    0x219af88: mov    esi,eax
    0x219af8a: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x219af8f: mov    rdi,rax
    0x219af92: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x219af97: mov    QWORD PTR [rsp+0x28],rax
    0x219af9c: mov    rdi,r15
    0x219af9f: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x219afa4: mov    r15d,eax
    0x219afa7: mov    rbp,QWORD PTR [rsp+0x20]
    0x219afac: mov    rdi,rbp
    0x219afaf: call   1fb8a58 <GameCore::Map::Plot::Instance::GetX() const@plt>
    0x219afb4: mov    r14d,eax
    0x219afb7: mov    rdi,rbp
    0x219afba: call   1fb8910 <GameCore::Map::Plot::Instance::GetY() const@plt>
    0x219afbf: mov    ebp,eax
    0x219afc1: sub    rsp,0x8
    0x219afc5: mov    eax,0x0
    0x219afca: mov    rdi,QWORD PTR [rsp+0x38]
    0x219afcf: lea    rsi,[rip+0xc8f5aa]        # 2e2a580 <typeinfo name for GameCore::Message::Slot<GameCore::AI::GrandStrategic, void, GameCore::City::Instance const*, int>(GameCore::AI::GrandStrategic*, void (GameCore::AI::GrandStrategic::*)(GameCore::City::Instance const*, int))::{lambda(GameCore::City::Instance const*, int)#1}+0x360>
    0x219afd6: mov    edx,DWORD PTR [rsp+0x40]
    0x219afda: mov    ecx,DWORD PTR [rsp+0x14]
    0x219afde: lea    r8,[rip+0xc5f89b]        # 2dfa880 <_fini+0x8ac>
    0x219afe5: mov    r9,QWORD PTR [rsp+0x30]
    0x219afea: push   rbp
    0x219afeb: push   r14
    0x219afed: push   r15
    0x219afef: call   QWORD PTR [rsp+0x30]
    0x219aff3: add    rsp,0x20
    0x219aff7: nop    WORD PTR [rax+rax*1+0x0]
    0x219b000: add    rbx,0x4
    0x219b004: mov    rdi,QWORD PTR [rsp+0x50]
    0x219b009: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x219b00e: cmp    rbx,rax
    0x219b011: jne    219ac10
    0x219b017: mov    rdi,QWORD PTR [rsp+0x40]
    0x219b01c: call   1e77db0 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x219b021: test   eax,eax
    0x219b023: je     219b02d
    0x219b025: mov    rdi,r13
    0x219b028: call   1e73f80 <GameCore::AI::Tactical::ExecuteLeaderFormationMoves()@plt>
    0x219b02d: add    rsp,0x88
    0x219b034: pop    rbx
    0x219b035: pop    r12
    0x219b037: pop    r13
    0x219b039: pop    r14
    0x219b03b: pop    r15
    0x219b03d: pop    rbp
    0x219b03e: ret
    */
    throw "TODO: reconstruct 0x219aba0";
}
// XP2 pending 0x219b040
void GameCore::AI::Tactical::PlotSupportFormationMoves() {
    /* XP2 assembly
    0x219b040: push   rbp
    0x219b041: push   r15
    0x219b043: push   r14
    0x219b045: push   r13
    0x219b047: push   r12
    0x219b049: push   rbx
    0x219b04a: sub    rsp,0x88
    0x219b051: mov    r13,rdi
    0x219b054: lea    rdi,[r13+0x198]
    0x219b05b: mov    QWORD PTR [rsp+0x48],rdi
    0x219b060: call   1edace0 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x219b065: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x219b06a: mov    rcx,QWORD PTR [rax]
    0x219b06d: mov    esi,0xa5819a7c
    0x219b072: mov    rdi,rax
    0x219b075: call   QWORD PTR [rcx+0x48]
    0x219b078: mov    QWORD PTR [rsp+0x30],rax
    0x219b07d: lea    rbp,[r13+0x168]
    0x219b084: mov    rdi,rbp
    0x219b087: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x219b08c: mov    rbx,rax
    0x219b08f: mov    QWORD PTR [rsp+0x50],rbp
    0x219b094: mov    rdi,rbp
    0x219b097: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x219b09c: cmp    rbx,rax
    0x219b09f: je     219b837
    0x219b0a5: lea    r12,[rsp+0x58]
    0x219b0aa: lea    r14,[rsp+0x18]
    0x219b0af: nop
    0x219b0b0: mov    rdi,QWORD PTR [r13+0xa0]
    0x219b0b7: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x219b0bc: mov    esi,DWORD PTR [rbx]
    0x219b0be: mov    rdi,rax
    0x219b0c1: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x219b0c6: mov    r15,rax
    0x219b0c9: test   r15,r15
    0x219b0cc: je     219b820
    0x219b0d2: mov    rdi,r15
    0x219b0d5: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x219b0da: test   al,al
    0x219b0dc: jne    219b820
    0x219b0e2: mov    rdi,r15
    0x219b0e5: call   1faa410 <GameCore::Unit::CInstance::GetFormationClass() const@plt>
    0x219b0ea: cmp    eax,0x1
    0x219b0ed: jne    219b3a0
    0x219b0f3: mov    rdi,r15
    0x219b0f6: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x219b0fb: mov    rdi,rax
    0x219b0fe: call   1f1a390 <GameCore::Formation::Instance::GetUnits() const@plt>
    0x219b103: mov    rdi,rax
    0x219b106: call   1e5bb90 <Types::Vector<unsigned int, Types::LinearAlloc::DefaultInline<unsigned int, 4u, 1u, 51u> >::size() const@plt>
    0x219b10b: cmp    eax,0x1
    0x219b10e: jne    219b3a0
    0x219b114: mov    rdi,r15
    0x219b117: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x219b11c: test   rax,rax
    0x219b11f: je     219b820
    0x219b125: mov    QWORD PTR [rsp+0x38],rax
    0x219b12a: mov    rdi,QWORD PTR [r13+0xa0]
    0x219b131: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x219b136: mov    rbp,rax
    0x219b139: mov    rdi,rbp
    0x219b13c: call   1f61d00 <GameCore::Player::Units::begin() const@plt>
    0x219b141: mov    QWORD PTR [rsp+0x58],rax
    0x219b146: mov    rdi,rbp
    0x219b149: call   1edecd0 <GameCore::Player::Units::end() const@plt>
    0x219b14e: mov    QWORD PTR [rsp+0x18],rax
    0x219b153: mov    rdi,r12
    0x219b156: mov    rsi,r14
    0x219b159: call   1f5b630 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x219b15e: test   al,al
    0x219b160: je     219b63a
    0x219b166: xor    eax,eax
    0x219b168: mov    QWORD PTR [rsp+0x10],rax
    0x219b16d: xor    eax,eax
    0x219b16f: mov    QWORD PTR [rsp+0x20],rax
    0x219b174: mov    DWORD PTR [rsp+0xc],0x0
    0x219b17c: mov    DWORD PTR [rsp+0x28],0x0
    0x219b184: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x219b190: mov    rdi,r12
    0x219b193: call   1ee3800 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x219b198: mov    r14,rax
    0x219b19b: mov    rdi,r14
    0x219b19e: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x219b1a3: test   al,al
    0x219b1a5: jne    219b300
    0x219b1ab: mov    rdi,r14
    0x219b1ae: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x219b1b3: mov    rdi,rax
    0x219b1b6: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x219b1bb: test   al,al
    0x219b1bd: je     219b300
    0x219b1c3: mov    rdi,r14
    0x219b1c6: call   1e0b440 <GameCore::Unit::Instance::GetAiController() const@plt>
    0x219b1cb: cmp    eax,0xffffffff
    0x219b1ce: je     219b1e5
    0x219b1d0: mov    rdi,r14
    0x219b1d3: call   1e0b440 <GameCore::Unit::Instance::GetAiController() const@plt>
    0x219b1d8: cmp    eax,DWORD PTR [r13+0xf8]
    0x219b1df: jne    219b300
    0x219b1e5: mov    rdi,r14
    0x219b1e8: call   1f59500 <GameCore::Unit::CInstance::GetDomain() const@plt>
    0x219b1ed: mov    ebp,eax
    0x219b1ef: mov    rdi,r15
    0x219b1f2: call   1f59500 <GameCore::Unit::CInstance::GetDomain() const@plt>
    0x219b1f7: cmp    ebp,eax
    0x219b1f9: jne    219b300
    0x219b1ff: xor    esi,esi
    0x219b201: mov    rdi,r14
    0x219b204: call   1f0cb90 <GameCore::Unit::Instance::GetCombat(bool) const@plt>
    0x219b209: test   eax,eax
    0x219b20b: jle    219b300
    0x219b211: mov    rdi,r14
    0x219b214: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x219b219: mov    rbp,rax
    0x219b21c: mov    rdi,r15
    0x219b21f: call   1faa410 <GameCore::Unit::CInstance::GetFormationClass() const@plt>
    0x219b224: mov    rdi,rbp
    0x219b227: mov    esi,eax
    0x219b229: call   1fb4810 <GameCore::Formation::Instance::IncludesUnitOfClass(GameCore::FormationClassTypes) const@plt>
    0x219b22e: test   al,al
    0x219b230: jne    219b300
    0x219b236: mov    rdi,r14
    0x219b239: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x219b23e: mov    edx,0x2
    0x219b243: xor    ecx,ecx
    0x219b245: xor    r8d,r8d
    0x219b248: xor    r9d,r9d
    0x219b24b: mov    rdi,QWORD PTR [rsp+0x38]
    0x219b250: mov    rsi,rax
    0x219b253: call   1f246d0 <GameCore::AI::Planning::Instance::CanReach(GameCore::PlotCoord const&, unsigned int, bool, unsigned int, GameCore::PlotCoord*) const@plt>
    0x219b258: test   al,al
    0x219b25a: je     219b295
    0x219b25c: cmp    QWORD PTR [rsp+0x10],0x0
    0x219b262: je     219b278
    0x219b264: xor    esi,esi
    0x219b266: mov    rdi,r14
    0x219b269: call   1f0cb90 <GameCore::Unit::Instance::GetCombat(bool) const@plt>
    0x219b26e: cmp    eax,DWORD PTR [rsp+0xc]
    0x219b272: jle    219b300
    0x219b278: xor    esi,esi
    0x219b27a: mov    rdi,r14
    0x219b27d: call   1f0cb90 <GameCore::Unit::Instance::GetCombat(bool) const@plt>
    0x219b282: mov    DWORD PTR [rsp+0xc],eax
    0x219b286: mov    rdi,r14
    0x219b289: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x219b28e: mov    QWORD PTR [rsp+0x20],rax
    0x219b293: jmp    219b2f4
    0x219b295: cmp    DWORD PTR [rsp+0xc],0x0
    0x219b29a: mov    rax,QWORD PTR [rsp+0x10]
    0x219b29f: je     219b2a6
    0x219b2a1: test   rax,rax
    0x219b2a4: jne    219b300
    0x219b2a6: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x219b2ab: mov    QWORD PTR [rsp+0x40],rax
    0x219b2b0: mov    rdi,r14
    0x219b2b3: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x219b2b8: mov    rbp,rax
    0x219b2bb: mov    rdi,r15
    0x219b2be: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x219b2c3: mov    rdi,QWORD PTR [rsp+0x40]
    0x219b2c8: mov    rsi,rbp
    0x219b2cb: mov    rdx,rax
    0x219b2ce: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x219b2d3: mov    ebp,eax
    0x219b2d5: cmp    QWORD PTR [rsp+0x10],0x0
    0x219b2db: je     219b2e3
    0x219b2dd: cmp    ebp,DWORD PTR [rsp+0x28]
    0x219b2e1: jge    219b300
    0x219b2e3: mov    rdi,r14
    0x219b2e6: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x219b2eb: mov    QWORD PTR [rsp+0x20],rax
    0x219b2f0: mov    DWORD PTR [rsp+0x28],ebp
    0x219b2f4: mov    QWORD PTR [rsp+0x10],r14
    0x219b2f9: nop    DWORD PTR [rax+0x0]
    0x219b300: lea    r14,[rsp+0x18]
    0x219b305: mov    rdi,r12
    0x219b308: call   1f4f740 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x219b30d: mov    rdi,r12
    0x219b310: mov    rsi,r14
    0x219b313: call   1f5b630 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x219b318: test   al,al
    0x219b31a: jne    219b190
    0x219b320: mov    rax,QWORD PTR [rsp+0x10]
    0x219b325: test   rax,rax
    0x219b328: je     219b738
    0x219b32e: mov    rbp,rax
    0x219b331: mov    rdi,r12
    0x219b334: call   1ef1d60 <GameCore::AI::TacticalUnit::TacticalUnit()@plt>
    0x219b339: mov    rdi,r15
    0x219b33c: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x219b341: mov    rdi,r12
    0x219b344: mov    esi,eax
    0x219b346: call   1f11390 <GameCore::AI::TacticalUnit::SetID(int)@plt>
    0x219b34b: mov    rdi,r15
    0x219b34e: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x219b353: mov    rdi,r12
    0x219b356: mov    esi,eax
    0x219b358: call   1e7b280 <GameCore::AI::TacticalUnit::SetUnitType(GameCore::UnitTypes)@plt>
    0x219b35d: mov    rdi,rbp
    0x219b360: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x219b365: mov    rdi,r12
    0x219b368: mov    esi,eax
    0x219b36a: call   1fb2bb0 <GameCore::AI::TacticalUnit::SetAuxIntData(int)@plt>
    0x219b36f: mov    rdi,r12
    0x219b372: mov    rsi,QWORD PTR [rsp+0x20]
    0x219b377: call   1e625d0 <GameCore::AI::TacticalUnit::SetTarget(GameCore::Map::Plot::Instance const*)@plt>
    0x219b37c: mov    rdi,QWORD PTR [rsp+0x48]
    0x219b381: mov    rsi,r12
    0x219b384: call   1f4b590 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::TacticalUnit const&)@plt>
    0x219b389: mov    bpl,0x1
    0x219b38c: cmp    QWORD PTR [rsp+0x30],0x0
    0x219b392: jne    219b746
    0x219b398: jmp    219b820
    0x219b39d: nop    DWORD PTR [rax]
    0x219b3a0: mov    rdi,r15
    0x219b3a3: call   1f59500 <GameCore::Unit::CInstance::GetDomain() const@plt>
    0x219b3a8: cmp    eax,0x2
    0x219b3ab: jne    219b820
    0x219b3b1: mov    rdi,r15
    0x219b3b4: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x219b3b9: test   rax,rax
    0x219b3bc: je     219b820
    0x219b3c2: mov    QWORD PTR [rsp+0x38],rax
    0x219b3c7: mov    rdi,QWORD PTR [r13+0xa0]
    0x219b3ce: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x219b3d3: mov    rbp,rax
    0x219b3d6: mov    rdi,rbp
    0x219b3d9: call   1f61d00 <GameCore::Player::Units::begin() const@plt>
    0x219b3de: mov    QWORD PTR [rsp+0x58],rax
    0x219b3e3: mov    rdi,rbp
    0x219b3e6: call   1edecd0 <GameCore::Player::Units::end() const@plt>
    0x219b3eb: mov    QWORD PTR [rsp+0x18],rax
    0x219b3f0: mov    rdi,r12
    0x219b3f3: mov    rsi,r14
    0x219b3f6: call   1f5b630 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x219b3fb: test   al,al
    0x219b3fd: je     219b624
    0x219b403: xor    eax,eax
    0x219b405: mov    QWORD PTR [rsp+0x28],rax
    0x219b40a: mov    DWORD PTR [rsp+0xc],0x0
    0x219b412: xor    eax,eax
    0x219b414: mov    QWORD PTR [rsp+0x20],rax
    0x219b419: xor    eax,eax
    0x219b41b: mov    QWORD PTR [rsp+0x10],rax
    0x219b420: mov    rdi,r12
    0x219b423: call   1ee3800 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x219b428: mov    rbp,rax
    0x219b42b: mov    rdi,rbp
    0x219b42e: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x219b433: test   al,al
    0x219b435: jne    219b590
    0x219b43b: mov    rdi,rbp
    0x219b43e: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x219b443: mov    rdi,rax
    0x219b446: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x219b44b: test   al,al
    0x219b44d: je     219b590
    0x219b453: mov    rdi,rbp
    0x219b456: call   1e0b440 <GameCore::Unit::Instance::GetAiController() const@plt>
    0x219b45b: cmp    eax,0xffffffff
    0x219b45e: jne    219b590
    0x219b464: mov    rdi,rbp
    0x219b467: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x219b46c: mov    rdi,rax
    0x219b46f: call   1f05c80 <GameCore::Formation::Instance::GetUnitCount() const@plt>
    0x219b474: cmp    eax,0x1
    0x219b477: jne    219b590
    0x219b47d: mov    rdi,rbp
    0x219b480: call   1f29750 <GameCore::Unit::IInstance::GetDefinition() const@plt>
    0x219b485: mov    rdi,rax
    0x219b488: call   1f31340 <GameCore::Definition::Unit::GetPseudoYieldReference() const@plt>
    0x219b48d: test   rax,rax
    0x219b490: je     219b590
    0x219b496: mov    rdi,rbp
    0x219b499: call   1f29750 <GameCore::Unit::IInstance::GetDefinition() const@plt>
    0x219b49e: mov    rdi,rax
    0x219b4a1: call   1f31340 <GameCore::Definition::Unit::GetPseudoYieldReference() const@plt>
    0x219b4a6: mov    rdi,rax
    0x219b4a9: call   1f413b0 <GameCore::Definition::PseudoYield::GetCollectionIndex() const@plt>
    0x219b4ae: mov    rcx,QWORD PTR [rip+0x198679b]        # 3b21c50 <GameCore::PSEUDOYIELD_UNIT_SETTLER-0xdead0>
    0x219b4b5: cmp    eax,DWORD PTR [rcx]
    0x219b4b7: jne    219b590
    0x219b4bd: mov    rdi,rbp
    0x219b4c0: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x219b4c5: mov    edx,0x2
    0x219b4ca: xor    ecx,ecx
    0x219b4cc: xor    r8d,r8d
    0x219b4cf: xor    r9d,r9d
    0x219b4d2: mov    rdi,QWORD PTR [rsp+0x38]
    0x219b4d7: mov    rsi,rax
    0x219b4da: call   1f246d0 <GameCore::AI::Planning::Instance::CanReach(GameCore::PlotCoord const&, unsigned int, bool, unsigned int, GameCore::PlotCoord*) const@plt>
    0x219b4df: test   al,al
    0x219b4e1: je     219b521
    0x219b4e3: cmp    QWORD PTR [rsp+0x10],0x0
    0x219b4e9: je     219b4ff
    0x219b4eb: xor    esi,esi
    0x219b4ed: mov    rdi,rbp
    0x219b4f0: call   1f0cb90 <GameCore::Unit::Instance::GetCombat(bool) const@plt>
    0x219b4f5: cmp    eax,DWORD PTR [rsp+0xc]
    0x219b4f9: jle    219b590
    0x219b4ff: xor    esi,esi
    0x219b501: mov    rdi,rbp
    0x219b504: call   1f0cb90 <GameCore::Unit::Instance::GetCombat(bool) const@plt>
    0x219b509: mov    DWORD PTR [rsp+0xc],eax
    0x219b50d: mov    rdi,rbp
    0x219b510: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x219b515: mov    QWORD PTR [rsp+0x20],rax
    0x219b51a: mov    QWORD PTR [rsp+0x10],rbp
    0x219b51f: jmp    219b590
    0x219b521: cmp    QWORD PTR [rsp+0x10],0x0
    0x219b527: je     219b530
    0x219b529: cmp    DWORD PTR [rsp+0xc],0x0
    0x219b52e: jne    219b590
    0x219b530: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x219b535: mov    QWORD PTR [rsp+0x40],rax
    0x219b53a: mov    rdi,rbp
    0x219b53d: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x219b542: mov    r14,rax
    0x219b545: mov    rdi,r15
    0x219b548: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x219b54d: mov    rdi,QWORD PTR [rsp+0x40]
    0x219b552: mov    rsi,r14
    0x219b555: mov    rdx,rax
    0x219b558: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x219b55d: mov    r14d,eax
    0x219b560: cmp    QWORD PTR [rsp+0x10],0x0
    0x219b566: je     219b56f
    0x219b568: cmp    r14d,DWORD PTR [rsp+0x28]
    0x219b56d: jge    219b589
    0x219b56f: mov    rdi,rbp
    0x219b572: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x219b577: mov    QWORD PTR [rsp+0x20],rax
    0x219b57c: mov    QWORD PTR [rsp+0x10],rbp
    0x219b581: mov    eax,r14d
    0x219b584: mov    QWORD PTR [rsp+0x28],rax
    0x219b589: lea    r14,[rsp+0x18]
    0x219b58e: xchg   ax,ax
    0x219b590: mov    rdi,r12
    0x219b593: call   1f4f740 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x219b598: mov    rdi,r12
    0x219b59b: mov    rsi,r14
    0x219b59e: call   1f5b630 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x219b5a3: test   al,al
    0x219b5a5: jne    219b420
    0x219b5ab: mov    rax,QWORD PTR [rsp+0x10]
    0x219b5b0: test   rax,rax
    0x219b5b3: je     219b654
    0x219b5b9: mov    rbp,rax
    0x219b5bc: mov    rdi,r12
    0x219b5bf: call   1ef1d60 <GameCore::AI::TacticalUnit::TacticalUnit()@plt>
    0x219b5c4: mov    rdi,r15
    0x219b5c7: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x219b5cc: mov    rdi,r12
    0x219b5cf: mov    esi,eax
    0x219b5d1: call   1f11390 <GameCore::AI::TacticalUnit::SetID(int)@plt>
    0x219b5d6: mov    rdi,r15
    0x219b5d9: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x219b5de: mov    rdi,r12
    0x219b5e1: mov    esi,eax
    0x219b5e3: call   1e7b280 <GameCore::AI::TacticalUnit::SetUnitType(GameCore::UnitTypes)@plt>
    0x219b5e8: mov    rdi,rbp
    0x219b5eb: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x219b5f0: mov    rdi,r12
    0x219b5f3: mov    esi,eax
    0x219b5f5: call   1fb2bb0 <GameCore::AI::TacticalUnit::SetAuxIntData(int)@plt>
    0x219b5fa: mov    rdi,r12
    0x219b5fd: mov    rsi,QWORD PTR [rsp+0x20]
    0x219b602: call   1e625d0 <GameCore::AI::TacticalUnit::SetTarget(GameCore::Map::Plot::Instance const*)@plt>
    0x219b607: mov    rdi,QWORD PTR [rsp+0x48]
    0x219b60c: mov    rsi,r12
    0x219b60f: call   1f4b590 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::TacticalUnit const&)@plt>
    0x219b614: mov    bpl,0x1
    0x219b617: cmp    QWORD PTR [rsp+0x30],0x0
    0x219b61d: jne    219b662
    0x219b61f: jmp    219b820
    0x219b624: xor    ebp,ebp
    0x219b626: xor    eax,eax
    0x219b628: mov    QWORD PTR [rsp+0x20],rax
    0x219b62d: cmp    QWORD PTR [rsp+0x30],0x0
    0x219b633: jne    219b662
    0x219b635: jmp    219b820
    0x219b63a: xor    ebp,ebp
    0x219b63c: xor    eax,eax
    0x219b63e: mov    QWORD PTR [rsp+0x20],rax
    0x219b643: cmp    QWORD PTR [rsp+0x30],0x0
    0x219b649: jne    219b746
    0x219b64f: jmp    219b820
    0x219b654: xor    ebp,ebp
    0x219b656: cmp    QWORD PTR [rsp+0x30],0x0
    0x219b65c: je     219b820
    0x219b662: mov    rdi,QWORD PTR [rsp+0x30]
    0x219b667: mov    rax,QWORD PTR [rdi]
    0x219b66a: call   QWORD PTR [rax+0x38]
    0x219b66d: and    bpl,al
    0x219b670: cmp    bpl,0x1
    0x219b674: jne    219b820
    0x219b67a: mov    rax,QWORD PTR [rsp+0x30]
    0x219b67f: mov    rax,QWORD PTR [rax]
    0x219b682: mov    rax,QWORD PTR [rax+0x10]
    0x219b686: mov    QWORD PTR [rsp+0x10],rax
    0x219b68b: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x219b690: mov    rdi,rax
    0x219b693: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x219b698: mov    DWORD PTR [rsp+0x38],eax
    0x219b69c: mov    rdi,QWORD PTR [r13+0xa0]
    0x219b6a3: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x219b6a8: mov    DWORD PTR [rsp+0xc],eax
    0x219b6ac: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x219b6b1: mov    r14,rax
    0x219b6b4: mov    rdi,r15
    0x219b6b7: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x219b6bc: mov    rdi,r14
    0x219b6bf: mov    esi,eax
    0x219b6c1: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x219b6c6: mov    rdi,rax
    0x219b6c9: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x219b6ce: mov    r14,rax
    0x219b6d1: mov    rdi,r15
    0x219b6d4: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x219b6d9: mov    QWORD PTR [rsp+0x28],rax
    0x219b6de: mov    rbp,QWORD PTR [rsp+0x20]
    0x219b6e3: mov    rdi,rbp
    0x219b6e6: call   1fb8a58 <GameCore::Map::Plot::Instance::GetX() const@plt>
    0x219b6eb: mov    r15d,eax
    0x219b6ee: mov    rdi,rbp
    0x219b6f1: call   1fb8910 <GameCore::Map::Plot::Instance::GetY() const@plt>
    0x219b6f6: mov    ebp,eax
    0x219b6f8: sub    rsp,0x8
    0x219b6fc: mov    eax,0x0
    0x219b701: mov    rdi,QWORD PTR [rsp+0x38]
    0x219b706: lea    rsi,[rip+0xc8ee73]        # 2e2a580 <typeinfo name for GameCore::Message::Slot<GameCore::AI::GrandStrategic, void, GameCore::City::Instance const*, int>(GameCore::AI::GrandStrategic*, void (GameCore::AI::GrandStrategic::*)(GameCore::City::Instance const*, int))::{lambda(GameCore::City::Instance const*, int)#1}+0x360>
    0x219b70d: mov    edx,DWORD PTR [rsp+0x40]
    0x219b711: mov    ecx,DWORD PTR [rsp+0x14]
    0x219b715: lea    r8,[rip+0xc5f175]        # 2dfa891 <_fini+0x8bd>
    0x219b71c: mov    r9,r14
    0x219b71f: lea    r14,[rsp+0x20]
    0x219b724: push   rbp
    0x219b725: push   r15
    0x219b727: push   QWORD PTR [rsp+0x40]
    0x219b72b: call   QWORD PTR [rsp+0x30]
    0x219b72f: add    rsp,0x20
    0x219b733: jmp    219b820
    0x219b738: xor    ebp,ebp
    0x219b73a: cmp    QWORD PTR [rsp+0x30],0x0
    0x219b740: je     219b820
    0x219b746: mov    rdi,QWORD PTR [rsp+0x30]
    0x219b74b: mov    rax,QWORD PTR [rdi]
    0x219b74e: call   QWORD PTR [rax+0x38]
    0x219b751: and    bpl,al
    0x219b754: cmp    bpl,0x1
    0x219b758: jne    219b820
    0x219b75e: mov    rax,QWORD PTR [rsp+0x30]
    0x219b763: mov    rax,QWORD PTR [rax]
    0x219b766: mov    rax,QWORD PTR [rax+0x10]
    0x219b76a: mov    QWORD PTR [rsp+0x10],rax
    0x219b76f: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x219b774: mov    rdi,rax
    0x219b777: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x219b77c: mov    DWORD PTR [rsp+0x38],eax
    0x219b780: mov    rdi,QWORD PTR [r13+0xa0]
    0x219b787: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x219b78c: mov    DWORD PTR [rsp+0xc],eax
    0x219b790: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x219b795: mov    r14,rax
    0x219b798: mov    rdi,r15
    0x219b79b: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x219b7a0: mov    rdi,r14
    0x219b7a3: mov    esi,eax
    0x219b7a5: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x219b7aa: mov    rdi,rax
    0x219b7ad: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x219b7b2: mov    r14,rax
    0x219b7b5: mov    rdi,r15
    0x219b7b8: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x219b7bd: mov    QWORD PTR [rsp+0x28],rax
    0x219b7c2: mov    rbp,QWORD PTR [rsp+0x20]
    0x219b7c7: mov    rdi,rbp
    0x219b7ca: call   1fb8a58 <GameCore::Map::Plot::Instance::GetX() const@plt>
    0x219b7cf: mov    r15d,eax
    0x219b7d2: mov    rdi,rbp
    0x219b7d5: call   1fb8910 <GameCore::Map::Plot::Instance::GetY() const@plt>
    0x219b7da: mov    ebp,eax
    0x219b7dc: sub    rsp,0x8
    0x219b7e0: mov    eax,0x0
    0x219b7e5: mov    rdi,QWORD PTR [rsp+0x38]
    0x219b7ea: lea    rsi,[rip+0xc8ed8f]        # 2e2a580 <typeinfo name for GameCore::Message::Slot<GameCore::AI::GrandStrategic, void, GameCore::City::Instance const*, int>(GameCore::AI::GrandStrategic*, void (GameCore::AI::GrandStrategic::*)(GameCore::City::Instance const*, int))::{lambda(GameCore::City::Instance const*, int)#1}+0x360>
    0x219b7f1: mov    edx,DWORD PTR [rsp+0x40]
    0x219b7f5: mov    ecx,DWORD PTR [rsp+0x14]
    0x219b7f9: lea    r8,[rip+0xc5f091]        # 2dfa891 <_fini+0x8bd>
    0x219b800: mov    r9,r14
    0x219b803: lea    r14,[rsp+0x20]
    0x219b808: push   rbp
    0x219b809: push   r15
    0x219b80b: push   QWORD PTR [rsp+0x40]
    0x219b80f: call   QWORD PTR [rsp+0x30]
    0x219b813: add    rsp,0x20
    0x219b817: nop    WORD PTR [rax+rax*1+0x0]
    0x219b820: add    rbx,0x4
    0x219b824: mov    rdi,QWORD PTR [rsp+0x50]
    0x219b829: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x219b82e: cmp    rbx,rax
    0x219b831: jne    219b0b0
    0x219b837: mov    rdi,QWORD PTR [rsp+0x48]
    0x219b83c: call   1e77db0 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x219b841: test   eax,eax
    0x219b843: je     219b84d
    0x219b845: mov    rdi,r13
    0x219b848: call   1e73f80 <GameCore::AI::Tactical::ExecuteLeaderFormationMoves()@plt>
    0x219b84d: add    rsp,0x88
    0x219b854: pop    rbx
    0x219b855: pop    r12
    0x219b857: pop    r13
    0x219b859: pop    r14
    0x219b85b: pop    r15
    0x219b85d: pop    rbp
    0x219b85e: ret
    */
    throw "TODO: reconstruct 0x219b040";
}
// XP2 pending 0x2197c00
void GameCore::AI::Tactical::PlotMakeFormationMoves() {
    /* XP2 assembly
    0x2197c00: push   rbp
    0x2197c01: push   r15
    0x2197c03: push   r14
    0x2197c05: push   r13
    0x2197c07: push   r12
    0x2197c09: push   rbx
    0x2197c0a: sub    rsp,0xd8
    0x2197c11: mov    r12,rdi
    0x2197c14: lea    rdi,[r12+0x198]
    0x2197c1c: mov    QWORD PTR [rsp+0x40],rdi
    0x2197c21: call   1edace0 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2197c26: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2197c2b: mov    rcx,QWORD PTR [rax]
    0x2197c2e: mov    esi,0xa5819a7c
    0x2197c33: mov    rdi,rax
    0x2197c36: call   QWORD PTR [rcx+0x48]
    0x2197c39: mov    r14,rax
    0x2197c3c: lea    r13,[r12+0x168]
    0x2197c44: mov    rdi,r13
    0x2197c47: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2197c4c: mov    rbx,rax
    0x2197c4f: mov    rdi,r13
    0x2197c52: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2197c57: cmp    rbx,rax
    0x2197c5a: je     2197ef5
    0x2197c60: mov    QWORD PTR [rsp+0x38],r14
    0x2197c65: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2197c70: mov    rdi,QWORD PTR [r12+0xa0]
    0x2197c78: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x2197c7d: mov    esi,DWORD PTR [rbx]
    0x2197c7f: mov    rdi,rax
    0x2197c82: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x2197c87: mov    rbp,rax
    0x2197c8a: test   rbp,rbp
    0x2197c8d: je     2197ee0
    0x2197c93: mov    rdi,rbp
    0x2197c96: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x2197c9b: test   al,al
    0x2197c9d: jne    2197ee0
    0x2197ca3: mov    rdi,rbp
    0x2197ca6: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x2197cab: test   rax,rax
    0x2197cae: je     2197ee0
    0x2197cb4: mov    rdi,rbp
    0x2197cb7: call   1e094b0 <GameCore::Unit::Instance::IsCombat() const@plt>
    0x2197cbc: test   al,al
    0x2197cbe: je     2197ee0
    0x2197cc4: mov    rdi,rbp
    0x2197cc7: call   1f7c000 <GameCore::Unit::Instance::GetMilitaryFormation() const@plt>
    0x2197ccc: cmp    eax,0x2
    0x2197ccf: je     2197ee0
    0x2197cd5: mov    rdi,rbp
    0x2197cd8: call   1f7c000 <GameCore::Unit::Instance::GetMilitaryFormation() const@plt>
    0x2197cdd: cmp    eax,0x1
    0x2197ce0: mov    r15d,0x2
    0x2197ce6: sbb    r15d,0x0
    0x2197cea: call   1ebda40 <GameCore::Rules::Units::Get()@plt>
    0x2197cef: mov    QWORD PTR [rsp+0x28],rax
    0x2197cf4: mov    rdi,QWORD PTR [r12+0xa0]
    0x2197cfc: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2197d01: mov    r14d,eax
    0x2197d04: mov    rdi,rbp
    0x2197d07: call   1f59500 <GameCore::Unit::CInstance::GetDomain() const@plt>
    0x2197d0c: xor    r8d,r8d
    0x2197d0f: mov    rdi,QWORD PTR [rsp+0x28]
    0x2197d14: mov    esi,r14d
    0x2197d17: mov    edx,eax
    0x2197d19: mov    ecx,r15d
    0x2197d1c: call   1e002d0 <GameCore::Rules::Units::Instance::CanFormMilitaryFormation(GameCore::PlayerTypes, GameCore::DomainTypes, GameCore::MilitaryFormationTypes, GameCore::Unit::Instance const*)@plt>
    0x2197d21: test   al,al
    0x2197d23: je     2197ee0
    0x2197d29: mov    rdi,rbp
    0x2197d2c: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x2197d31: mov    DWORD PTR [rsp+0x28],eax
    0x2197d35: mov    rdi,rbp
    0x2197d38: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2197d3d: mov    DWORD PTR [rsp+0x20],eax
    0x2197d41: mov    rdi,rbp
    0x2197d44: call   1ebee30 <GameCore::Unit::IInstance::GetLocationLayer() const@plt>
    0x2197d49: mov    DWORD PTR [rsp+0x34],eax
    0x2197d4d: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2197d52: mov    rcx,QWORD PTR [rax]
    0x2197d55: mov    rdi,rax
    0x2197d58: call   QWORD PTR [rcx+0xc0]
    0x2197d5e: mov    r15,rax
    0x2197d61: mov    DWORD PTR [rsp+0x24],0xffffffff
    0x2197d69: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2197d6e: mov    QWORD PTR [rsp+0x48],rax
    0x2197d73: mov    rdi,rbp
    0x2197d76: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x2197d7b: mov    r14,rax
    0x2197d7e: mov    eax,DWORD PTR [rsp+0x28]
    0x2197d82: mov    DWORD PTR [rsp+0x50],eax
    0x2197d86: mov    eax,DWORD PTR [rsp+0x20]
    0x2197d8a: mov    DWORD PTR [rsp+0x54],eax
    0x2197d8e: mov    QWORD PTR [rsp+0x58],r15
    0x2197d93: lea    rax,[rsp+0x24]
    0x2197d98: mov    QWORD PTR [rsp+0x60],rax
    0x2197d9d: mov    eax,DWORD PTR [rsp+0x34]
    0x2197da1: mov    DWORD PTR [rsp+0x68],eax
    0x2197da5: movups xmm0,XMMWORD PTR [rsp+0x50]
    0x2197daa: movups xmm1,XMMWORD PTR [rsp+0x60]
    0x2197daf: movups XMMWORD PTR [rsp+0x10],xmm1
    0x2197db4: movups XMMWORD PTR [rsp],xmm0
    0x2197db8: lea    r15,[rsp+0x70]
    0x2197dbd: mov    rdi,r15
    0x2197dc0: call   219fc70 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::function<GameCore::AI::Tactical::PlotMakeFormationMoves()::$_3, void>(GameCore::AI::Tactical::PlotMakeFormationMoves()::$_3)>
    0x2197dc5: mov    edx,0x1
    0x2197dca: mov    rdi,QWORD PTR [rsp+0x48]
    0x2197dcf: mov    rsi,r14
    0x2197dd2: mov    rcx,r15
    0x2197dd5: call   1e8b0a0 <GameCore::Map::IInstance::IterateRing(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<void (GameCore::Map::Plot::Instance const*)>) const@plt>
    0x2197dda: mov    rdi,r15
    0x2197ddd: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x2197de2: cmp    DWORD PTR [rsp+0x24],0xffffffff
    0x2197de7: mov    r14,QWORD PTR [rsp+0x38]
    0x2197dec: je     2197ee0
    0x2197df2: lea    r15,[rsp+0xa8]
    0x2197dfa: mov    rdi,r15
    0x2197dfd: call   1ef1d60 <GameCore::AI::TacticalUnit::TacticalUnit()@plt>
    0x2197e02: mov    rdi,rbp
    0x2197e05: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x2197e0a: mov    rdi,r15
    0x2197e0d: mov    esi,eax
    0x2197e0f: call   1f11390 <GameCore::AI::TacticalUnit::SetID(int)@plt>
    0x2197e14: mov    rdi,rbp
    0x2197e17: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x2197e1c: mov    rdi,r15
    0x2197e1f: mov    esi,eax
    0x2197e21: call   1e7b280 <GameCore::AI::TacticalUnit::SetUnitType(GameCore::UnitTypes)@plt>
    0x2197e26: mov    esi,DWORD PTR [rsp+0x24]
    0x2197e2a: mov    rdi,r15
    0x2197e2d: call   1fb2bb0 <GameCore::AI::TacticalUnit::SetAuxIntData(int)@plt>
    0x2197e32: mov    rdi,QWORD PTR [rsp+0x40]
    0x2197e37: mov    rsi,r15
    0x2197e3a: call   1f4b590 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::TacticalUnit const&)@plt>
    0x2197e3f: test   r14,r14
    0x2197e42: je     2197ee0
    0x2197e48: mov    rax,QWORD PTR [r14]
    0x2197e4b: mov    rdi,r14
    0x2197e4e: call   QWORD PTR [rax+0x38]
    0x2197e51: test   al,al
    0x2197e53: je     2197ee0
    0x2197e59: mov    rax,QWORD PTR [r14]
    0x2197e5c: mov    r15,QWORD PTR [rax+0x10]
    0x2197e60: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2197e65: mov    rdi,rax
    0x2197e68: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2197e6d: mov    DWORD PTR [rsp+0x28],eax
    0x2197e71: mov    rdi,QWORD PTR [r12+0xa0]
    0x2197e79: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2197e7e: mov    DWORD PTR [rsp+0x20],eax
    0x2197e82: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2197e87: mov    r14,rax
    0x2197e8a: mov    rdi,rbp
    0x2197e8d: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x2197e92: mov    rdi,r14
    0x2197e95: mov    esi,eax
    0x2197e97: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x2197e9c: mov    rdi,rax
    0x2197e9f: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x2197ea4: mov    r14,rax
    0x2197ea7: mov    rdi,rbp
    0x2197eaa: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x2197eaf: mov    DWORD PTR [rsp],eax
    0x2197eb2: xor    eax,eax
    0x2197eb4: mov    rdi,QWORD PTR [rsp+0x38]
    0x2197eb9: lea    rsi,[rip+0xc92657]        # 2e2a517 <typeinfo name for GameCore::Message::Slot<GameCore::AI::GrandStrategic, void, GameCore::City::Instance const*, int>(GameCore::AI::GrandStrategic*, void (GameCore::AI::GrandStrategic::*)(GameCore::City::Instance const*, int))::{lambda(GameCore::City::Instance const*, int)#1}+0x2f7>
    0x2197ec0: mov    edx,DWORD PTR [rsp+0x28]
    0x2197ec4: mov    ecx,DWORD PTR [rsp+0x20]
    0x2197ec8: lea    r8,[rip+0xc62abf]        # 2dfa98e <_fini+0x9ba>
    0x2197ecf: mov    r9,r14
    0x2197ed2: call   r15
    0x2197ed5: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2197ee0: add    rbx,0x4
    0x2197ee4: mov    rdi,r13
    0x2197ee7: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2197eec: cmp    rbx,rax
    0x2197eef: jne    2197c70
    0x2197ef5: mov    rdi,QWORD PTR [rsp+0x40]
    0x2197efa: call   1e77db0 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2197eff: test   eax,eax
    0x2197f01: je     2197f0b
    0x2197f03: mov    rdi,r12
    0x2197f06: call   1fa4870 <GameCore::AI::Tactical::ExecuteMakeFormationMoves()@plt>
    0x2197f0b: add    rsp,0xd8
    0x2197f12: pop    rbx
    0x2197f13: pop    r12
    0x2197f15: pop    r13
    0x2197f17: pop    r14
    0x2197f19: pop    r15
    0x2197f1b: pop    rbp
    0x2197f1c: ret
    0x2197f1d: mov    rbx,rax
    0x2197f20: lea    rdi,[rsp+0x70]
    0x2197f25: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x2197f2a: mov    rdi,rbx
    0x2197f2d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2197c00";
}
// XP2 pending 0x21984a0
void GameCore::AI::Tactical::PlotMoveToSafety() {
    /* XP2 assembly
    0x21984a0: push   rbp
    0x21984a1: push   r15
    0x21984a3: push   r14
    0x21984a5: push   r13
    0x21984a7: push   r12
    0x21984a9: push   rbx
    0x21984aa: sub    rsp,0x58
    0x21984ae: mov    r13,rdi
    0x21984b1: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x21984b6: mov    rcx,QWORD PTR [rax]
    0x21984b9: mov    esi,0xa5819a7c
    0x21984be: mov    rdi,rax
    0x21984c1: call   QWORD PTR [rcx+0x48]
    0x21984c4: mov    rbp,rax
    0x21984c7: lea    rdi,[r13+0x198]
    0x21984ce: mov    QWORD PTR [rsp+0x20],rdi
    0x21984d3: call   1edace0 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x21984d8: lea    r12,[r13+0x168]
    0x21984df: mov    rdi,r12
    0x21984e2: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x21984e7: mov    rbx,rax
    0x21984ea: mov    rdi,r12
    0x21984ed: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x21984f2: cmp    rbx,rax
    0x21984f5: je     2198795
    0x21984fb: mov    QWORD PTR [rsp],rbp
    0x21984ff: jmp    21985d0
    0x2198504: mov    rdi,r15
    0x2198507: call   1ed2cd0 <GameCore::Unit::Instance::GetDamage() const@plt>
    0x219850c: mov    ebp,eax
    0x219850e: mov    rdi,r15
    0x2198511: call   1f58620 <GameCore::Unit::Instance::IsBarbarian() const@plt>
    0x2198516: test   ebp,ebp
    0x2198518: jle    2198580
    0x219851a: test   al,al
    0x219851c: mov    rbp,QWORD PTR [rsp]
    0x2198520: je     2198532
    0x2198522: mov    rdi,r15
    0x2198525: call   1f59500 <GameCore::Unit::CInstance::GetDomain() const@plt>
    0x219852a: test   eax,eax
    0x219852c: je     2198678
    0x2198532: mov    rdi,r15
    0x2198535: call   1ed2cd0 <GameCore::Unit::Instance::GetDamage() const@plt>
    0x219853a: mov    ebp,eax
    0x219853c: add    ebp,ebp
    0x219853e: mov    rdi,r15
    0x2198541: call   1f5a5b0 <GameCore::Unit::Instance::GetMaxDamage() const@plt>
    0x2198546: cmp    ebp,eax
    0x2198548: mov    rbp,QWORD PTR [rsp]
    0x219854c: jl     2198780
    0x2198552: mov    rdi,r15
    0x2198555: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x219855a: test   rax,rax
    0x219855d: je     2198678
    0x2198563: mov    rdi,r15
    0x2198566: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x219856b: mov    rdi,rax
    0x219856e: call   1e35cd0 <GameCore::AI::Planning::Instance::HasPotentialKill() const@plt>
    0x2198573: test   al,al
    0x2198575: je     2198678
    0x219857b: jmp    2198780
    0x2198580: test   al,al
    0x2198582: jne    2198780
    0x2198588: xor    esi,esi
    0x219858a: mov    rdi,r15
    0x219858d: call   1f0cb90 <GameCore::Unit::Instance::GetCombat(bool) const@plt>
    0x2198592: mov    ebp,eax
    0x2198594: mov    rdi,r15
    0x2198597: call   1e0bfc0 <GameCore::Unit::Instance::GetRangedCombat() const@plt>
    0x219859c: cmp    ebp,eax
    0x219859e: jle    21985ac
    0x21985a0: xor    esi,esi
    0x21985a2: mov    rdi,r15
    0x21985a5: call   1f0cb90 <GameCore::Unit::Instance::GetCombat(bool) const@plt>
    0x21985aa: jmp    21985b4
    0x21985ac: mov    rdi,r15
    0x21985af: call   1e0bfc0 <GameCore::Unit::Instance::GetRangedCombat() const@plt>
    0x21985b4: add    eax,0x14
    0x21985b7: cmp    r14d,eax
    0x21985ba: mov    rbp,QWORD PTR [rsp]
    0x21985be: jg     2198678
    0x21985c4: jmp    2198780
    0x21985c9: nop    DWORD PTR [rax+0x0]
    0x21985d0: mov    rdi,QWORD PTR [r13+0xa0]
    0x21985d7: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x21985dc: mov    esi,DWORD PTR [rbx]
    0x21985de: mov    rdi,rax
    0x21985e1: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x21985e6: mov    r15,rax
    0x21985e9: test   r15,r15
    0x21985ec: je     2198780
    0x21985f2: mov    rdi,r15
    0x21985f5: call   1e07700 <GameCore::Unit::IInstance::HasProcessedTurn() const@plt>
    0x21985fa: test   al,al
    0x21985fc: jne    2198780
    0x2198602: mov    rdi,r15
    0x2198605: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x219860a: test   al,al
    0x219860c: jne    2198780
    0x2198612: mov    rdi,r15
    0x2198615: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x219861a: test   rax,rax
    0x219861d: je     2198780
    0x2198623: mov    rdi,QWORD PTR [r13+0xa0]
    0x219862a: call   1ee6be0 <GameCore::Player::Instance::GetInfluenceMap() const@plt>
    0x219862f: mov    rbp,rax
    0x2198632: mov    rdi,r15
    0x2198635: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x219863a: mov    rdi,rax
    0x219863d: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x2198642: mov    rdi,rbp
    0x2198645: mov    rbp,QWORD PTR [rsp]
    0x2198649: mov    esi,eax
    0x219864b: call   1e13e10 <GameCore::AI::InfluenceMap::GetInfluence(int) const@plt>
    0x2198650: mov    r14d,eax
    0x2198653: test   r14d,r14d
    0x2198656: jle    2198780
    0x219865c: mov    rdi,r15
    0x219865f: call   1e094b0 <GameCore::Unit::Instance::IsCombat() const@plt>
    0x2198664: test   al,al
    0x2198666: je     2198678
    0x2198668: mov    rdi,r15
    0x219866b: call   1e0c1a0 <GameCore::Unit::CInstance::IsEmbarked() const@plt>
    0x2198670: test   al,al
    0x2198672: je     2198504
    0x2198678: mov    QWORD PTR [rsp+0x18],r14
    0x219867d: lea    r14,[rsp+0x28]
    0x2198682: mov    rdi,r14
    0x2198685: call   1ef1d60 <GameCore::AI::TacticalUnit::TacticalUnit()@plt>
    0x219868a: mov    rdi,r15
    0x219868d: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x2198692: mov    rdi,r14
    0x2198695: mov    esi,eax
    0x2198697: call   1f11390 <GameCore::AI::TacticalUnit::SetID(int)@plt>
    0x219869c: mov    rdi,r15
    0x219869f: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x21986a4: mov    rdi,r14
    0x21986a7: mov    esi,eax
    0x21986a9: call   1e7b280 <GameCore::AI::TacticalUnit::SetUnitType(GameCore::UnitTypes)@plt>
    0x21986ae: xor    esi,esi
    0x21986b0: mov    rdi,r15
    0x21986b3: call   1f0cb90 <GameCore::Unit::Instance::GetCombat(bool) const@plt>
    0x21986b8: mov    rdi,r14
    0x21986bb: mov    esi,eax
    0x21986bd: call   1fb2bb0 <GameCore::AI::TacticalUnit::SetAuxIntData(int)@plt>
    0x21986c2: mov    rdi,QWORD PTR [rsp+0x20]
    0x21986c7: mov    rsi,r14
    0x21986ca: call   1f4b590 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::TacticalUnit const&)@plt>
    0x21986cf: test   rbp,rbp
    0x21986d2: je     2198780
    0x21986d8: mov    rax,QWORD PTR [rbp+0x0]
    0x21986dc: mov    rdi,rbp
    0x21986df: call   QWORD PTR [rax+0x38]
    0x21986e2: test   al,al
    0x21986e4: je     2198780
    0x21986ea: mov    rax,QWORD PTR [rbp+0x0]
    0x21986ee: mov    r14,QWORD PTR [rax+0x10]
    0x21986f2: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x21986f7: mov    rdi,rax
    0x21986fa: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x21986ff: mov    DWORD PTR [rsp+0xc],eax
    0x2198703: mov    rdi,QWORD PTR [r13+0xa0]
    0x219870a: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x219870f: mov    DWORD PTR [rsp+0x8],eax
    0x2198713: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2198718: mov    rbp,rax
    0x219871b: mov    rdi,r15
    0x219871e: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x2198723: mov    rdi,rbp
    0x2198726: mov    esi,eax
    0x2198728: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x219872d: mov    rdi,rax
    0x2198730: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x2198735: mov    QWORD PTR [rsp+0x10],rax
    0x219873a: mov    rdi,r15
    0x219873d: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x2198742: mov    ebp,eax
    0x2198744: mov    eax,0x0
    0x2198749: mov    rdi,QWORD PTR [rsp]
    0x219874d: lea    rsi,[rip+0xc972f7]        # 2e2fa4b <typeinfo name for GameCore::AI::SiteEvaluationJob+0x19b>
    0x2198754: mov    edx,DWORD PTR [rsp+0xc]
    0x2198758: mov    ecx,DWORD PTR [rsp+0x8]
    0x219875c: lea    r8,[rip+0xc97314]        # 2e2fa77 <typeinfo name for GameCore::AI::SiteEvaluationJob+0x1c7>
    0x2198763: mov    r9,QWORD PTR [rsp+0x10]
    0x2198768: push   QWORD PTR [rsp+0x18]
    0x219876c: push   rbp
    0x219876d: call   r14
    0x2198770: add    rsp,0x10
    0x2198774: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2198780: add    rbx,0x4
    0x2198784: mov    rdi,r12
    0x2198787: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x219878c: cmp    rbx,rax
    0x219878f: jne    21985d0
    0x2198795: mov    rdi,r13
    0x2198798: call   1f8b930 <GameCore::AI::Tactical::ExecuteMovesToSafety()@plt>
    0x219879d: add    rsp,0x58
    0x21987a1: pop    rbx
    0x21987a2: pop    r12
    0x21987a4: pop    r13
    0x21987a6: pop    r14
    0x21987a8: pop    r15
    0x21987aa: pop    rbp
    0x21987ab: ret
    */
    throw "TODO: reconstruct 0x21984a0";
}
// XP2 pending 0x2197f40
void GameCore::AI::Tactical::PlotPillageMoves(GameCore::AI::AiTargetType targetType) {
    /* XP2 assembly
    0x2197f40: push   rbp
    0x2197f41: push   r15
    0x2197f43: push   r14
    0x2197f45: push   r13
    0x2197f47: push   r12
    0x2197f49: push   rbx
    0x2197f4a: sub    rsp,0x38
    0x2197f4e: mov    r13,rdi
    0x2197f51: mov    DWORD PTR [rsp+0xc],esi
    0x2197f55: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2197f5a: mov    r14,rax
    0x2197f5d: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2197f62: mov    rcx,QWORD PTR [rax]
    0x2197f65: mov    esi,0xa5819a7c
    0x2197f6a: mov    rdi,rax
    0x2197f6d: call   QWORD PTR [rcx+0x48]
    0x2197f70: mov    r15,rax
    0x2197f73: lea    rdi,[r13+0x198]
    0x2197f7a: mov    QWORD PTR [rsp+0x18],rdi
    0x2197f7f: call   1edace0 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2197f84: mov    rdi,QWORD PTR [r13+0xa0]
    0x2197f8b: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x2197f90: mov    rdi,rax
    0x2197f93: call   1f0e640 <GameCore::AI::Targets::begin() const@plt>
    0x2197f98: mov    rbx,rax
    0x2197f9b: jmp    2197fa4
    0x2197f9d: nop    DWORD PTR [rax]
    0x2197fa0: add    rbx,0x28
    0x2197fa4: mov    rdi,QWORD PTR [r13+0xa0]
    0x2197fab: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x2197fb0: mov    rdi,rax
    0x2197fb3: call   1e9b5b0 <GameCore::AI::Targets::end() const@plt>
    0x2197fb8: cmp    rbx,rax
    0x2197fbb: je     21980eb
    0x2197fc1: mov    eax,DWORD PTR [rbx]
    0x2197fc3: cmp    eax,DWORD PTR [rsp+0xc]
    0x2197fc7: jne    2197fa0
    0x2197fc9: lea    rsi,[rbx+0x4]
    0x2197fcd: mov    rax,QWORD PTR [r14]
    0x2197fd0: mov    rdi,r14
    0x2197fd3: call   QWORD PTR [rax+0x78]
    0x2197fd6: mov    r9d,DWORD PTR [r13+0x1b0]
    0x2197fdd: mov    edx,0x1
    0x2197fe2: xor    ecx,ecx
    0x2197fe4: xor    r8d,r8d
    0x2197fe7: mov    rdi,r13
    0x2197fea: mov    rsi,rax
    0x2197fed: call   1e9a350 <GameCore::AI::Tactical::FindUnitsInStrikingDistance(GameCore::Map::Plot::Instance const*, int, bool, bool, GameCore::UnitAITypes)@plt>
    0x2197ff2: test   al,al
    0x2197ff4: je     2197fa0
    0x2197ff6: test   r15,r15
    0x2197ff9: je     21980db
    0x2197fff: mov    rax,QWORD PTR [r15]
    0x2198002: mov    rdi,r15
    0x2198005: call   QWORD PTR [rax+0x38]
    0x2198008: test   al,al
    0x219800a: je     21980db
    0x2198010: mov    rax,QWORD PTR [r15]
    0x2198013: mov    rax,QWORD PTR [rax+0x10]
    0x2198017: mov    QWORD PTR [rsp+0x30],rax
    0x219801c: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2198021: mov    rdi,rax
    0x2198024: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2198029: mov    DWORD PTR [rsp+0x14],eax
    0x219802d: mov    rdi,QWORD PTR [r13+0xa0]
    0x2198034: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2198039: mov    DWORD PTR [rsp+0x10],eax
    0x219803d: lea    rdi,[rsp+0xc]
    0x2198042: call   1e02a70 <GameCore::AI::Targets::TargetName(GameCore::AI::AiTargetType const&)@plt>
    0x2198047: mov    QWORD PTR [rsp+0x28],rax
    0x219804c: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2198051: mov    r12,rax
    0x2198054: xor    esi,esi
    0x2198056: mov    rbp,QWORD PTR [rsp+0x18]
    0x219805b: mov    rdi,rbp
    0x219805e: call   1f393b0 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2198063: mov    rdi,rax
    0x2198066: call   1e744d0 <GameCore::AI::TacticalUnit::GetUnitType() const@plt>
    0x219806b: mov    rdi,r12
    0x219806e: mov    esi,eax
    0x2198070: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x2198075: mov    rdi,rax
    0x2198078: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x219807d: mov    QWORD PTR [rsp+0x20],rax
    0x2198082: xor    esi,esi
    0x2198084: mov    rdi,rbp
    0x2198087: call   1f393b0 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x219808c: mov    rdi,rax
    0x219808f: call   1f1d730 <GameCore::AI::TacticalUnit::GetID() const@plt>
    0x2198094: mov    r12d,eax
    0x2198097: mov    rdi,rbp
    0x219809a: call   1e77db0 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x219809f: mov    ebp,eax
    0x21980a1: mov    eax,0x0
    0x21980a6: mov    rdi,r15
    0x21980a9: lea    rsi,[rip+0xc92436]        # 2e2a4e6 <typeinfo name for GameCore::Message::Slot<GameCore::AI::GrandStrategic, void, GameCore::City::Instance const*, int>(GameCore::AI::GrandStrategic*, void (GameCore::AI::GrandStrategic::*)(GameCore::City::Instance const*, int))::{lambda(GameCore::City::Instance const*, int)#1}+0x2c6>
    0x21980b0: mov    edx,DWORD PTR [rsp+0x14]
    0x21980b4: mov    ecx,DWORD PTR [rsp+0x10]
    0x21980b8: lea    r8,[rip+0xc6283f]        # 2dfa8fe <_fini+0x92a>
    0x21980bf: mov    r9,QWORD PTR [rsp+0x28]
    0x21980c4: push   rbp
    0x21980c5: push   r12
    0x21980c7: push   QWORD PTR [rsp+0x30]
    0x21980cb: lea    rbp,[rip+0xdf3885]        # 2f8b957 <typeinfo name for GameCore::WorldBuilder::Map::PlotFeatureHandler+0x407>
    0x21980d2: push   rbp
    0x21980d3: call   QWORD PTR [rsp+0x50]
    0x21980d7: add    rsp,0x20
    0x21980db: mov    rdi,r13
    0x21980de: mov    rsi,rbx
    0x21980e1: call   1dff5d0 <GameCore::AI::Tactical::ExecutePillage(GameCore::AI::AiTarget const&)@plt>
    0x21980e6: jmp    2197fa0
    0x21980eb: add    rsp,0x38
    0x21980ef: pop    rbx
    0x21980f0: pop    r12
    0x21980f2: pop    r13
    0x21980f4: pop    r14
    0x21980f6: pop    r15
    0x21980f8: pop    rbp
    0x21980f9: ret
    */
    throw "TODO: reconstruct 0x2197f40";
}
// XP2 pending 0x2198100
void GameCore::AI::Tactical::PlotPlunderTrader() {
    /* XP2 assembly
    0x2198100: push   rbp
    0x2198101: push   r15
    0x2198103: push   r14
    0x2198105: push   r13
    0x2198107: push   r12
    0x2198109: push   rbx
    0x219810a: sub    rsp,0x28
    0x219810e: mov    r13,rdi
    0x2198111: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2198116: mov    r14,rax
    0x2198119: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x219811e: mov    rcx,QWORD PTR [rax]
    0x2198121: mov    esi,0xa5819a7c
    0x2198126: mov    rdi,rax
    0x2198129: call   QWORD PTR [rcx+0x48]
    0x219812c: mov    r15,rax
    0x219812f: lea    rdi,[r13+0x198]
    0x2198136: mov    QWORD PTR [rsp+0x8],rdi
    0x219813b: call   1edace0 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2198140: mov    rdi,QWORD PTR [r13+0xa0]
    0x2198147: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x219814c: mov    rdi,rax
    0x219814f: call   1f0e640 <GameCore::AI::Targets::begin() const@plt>
    0x2198154: mov    rbx,rax
    0x2198157: mov    rdi,QWORD PTR [r13+0xa0]
    0x219815e: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x2198163: mov    rdi,rax
    0x2198166: call   1e9b5b0 <GameCore::AI::Targets::end() const@plt>
    0x219816b: cmp    rbx,rax
    0x219816e: je     21982d0
    0x2198174: mov    r12,QWORD PTR [rip+0x19760d5]        # 3b0e250 <GameCore::AI::TARGET_TRADER-0xf2664>
    0x219817b: nop    DWORD PTR [rax+rax*1+0x0]
    0x2198180: mov    eax,DWORD PTR [rbx]
    0x2198182: cmp    eax,DWORD PTR [r12]
    0x2198186: jne    21982af
    0x219818c: lea    rsi,[rbx+0x4]
    0x2198190: mov    rax,QWORD PTR [r14]
    0x2198193: mov    rdi,r14
    0x2198196: call   QWORD PTR [rax+0x78]
    0x2198199: mov    edx,0x1
    0x219819e: xor    ecx,ecx
    0x21981a0: xor    r8d,r8d
    0x21981a3: mov    r9d,0xffffffff
    0x21981a9: mov    rdi,r13
    0x21981ac: mov    rsi,rax
    0x21981af: call   1e9a350 <GameCore::AI::Tactical::FindUnitsInStrikingDistance(GameCore::Map::Plot::Instance const*, int, bool, bool, GameCore::UnitAITypes)@plt>
    0x21981b4: test   al,al
    0x21981b6: je     21982af
    0x21981bc: test   r15,r15
    0x21981bf: je     21982a4
    0x21981c5: mov    rax,QWORD PTR [r15]
    0x21981c8: mov    rdi,r15
    0x21981cb: call   QWORD PTR [rax+0x38]
    0x21981ce: test   al,al
    0x21981d0: je     21982a4
    0x21981d6: mov    rax,QWORD PTR [r15]
    0x21981d9: mov    rax,QWORD PTR [rax+0x10]
    0x21981dd: mov    QWORD PTR [rsp+0x20],rax
    0x21981e2: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x21981e7: mov    rdi,rax
    0x21981ea: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x21981ef: mov    DWORD PTR [rsp+0x4],eax
    0x21981f3: mov    rdi,QWORD PTR [r13+0xa0]
    0x21981fa: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21981ff: mov    DWORD PTR [rsp],eax
    0x2198202: mov    rdi,r12
    0x2198205: call   1e02a70 <GameCore::AI::Targets::TargetName(GameCore::AI::AiTargetType const&)@plt>
    0x219820a: mov    QWORD PTR [rsp+0x18],rax
    0x219820f: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2198214: mov    r12,rax
    0x2198217: xor    esi,esi
    0x2198219: mov    rbp,QWORD PTR [rsp+0x8]
    0x219821e: mov    rdi,rbp
    0x2198221: call   1f393b0 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2198226: mov    rdi,rax
    0x2198229: call   1e744d0 <GameCore::AI::TacticalUnit::GetUnitType() const@plt>
    0x219822e: mov    rdi,r12
    0x2198231: mov    esi,eax
    0x2198233: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x2198238: mov    rdi,rax
    0x219823b: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x2198240: mov    QWORD PTR [rsp+0x10],rax
    0x2198245: xor    esi,esi
    0x2198247: mov    rdi,rbp
    0x219824a: call   1f393b0 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x219824f: mov    rdi,rax
    0x2198252: call   1f1d730 <GameCore::AI::TacticalUnit::GetID() const@plt>
    0x2198257: mov    r12d,eax
    0x219825a: mov    rdi,rbp
    0x219825d: call   1e77db0 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2198262: mov    ebp,eax
    0x2198264: mov    eax,0x0
    0x2198269: mov    rdi,r15
    0x219826c: lea    rsi,[rip+0xc92273]        # 2e2a4e6 <typeinfo name for GameCore::Message::Slot<GameCore::AI::GrandStrategic, void, GameCore::City::Instance const*, int>(GameCore::AI::GrandStrategic*, void (GameCore::AI::GrandStrategic::*)(GameCore::City::Instance const*, int))::{lambda(GameCore::City::Instance const*, int)#1}+0x2c6>
    0x2198273: mov    edx,DWORD PTR [rsp+0x4]
    0x2198277: mov    ecx,DWORD PTR [rsp]
    0x219827a: lea    r8,[rip+0xc626a2]        # 2dfa923 <_fini+0x94f>
    0x2198281: mov    r9,QWORD PTR [rsp+0x18]
    0x2198286: push   rbp
    0x2198287: push   r12
    0x2198289: mov    r12,QWORD PTR [rip+0x1975fc0]        # 3b0e250 <GameCore::AI::TARGET_TRADER-0xf2664>
    0x2198290: push   QWORD PTR [rsp+0x20]
    0x2198294: lea    rbp,[rip+0xdf36bc]        # 2f8b957 <typeinfo name for GameCore::WorldBuilder::Map::PlotFeatureHandler+0x407>
    0x219829b: push   rbp
    0x219829c: call   QWORD PTR [rsp+0x40]
    0x21982a0: add    rsp,0x20
    0x21982a4: mov    rdi,r13
    0x21982a7: mov    rsi,rbx
    0x21982aa: call   1e378d0 <GameCore::AI::Tactical::ExecutePlunder(GameCore::AI::AiTarget const&)@plt>
    0x21982af: add    rbx,0x28
    0x21982b3: mov    rdi,QWORD PTR [r13+0xa0]
    0x21982ba: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x21982bf: mov    rdi,rax
    0x21982c2: call   1e9b5b0 <GameCore::AI::Targets::end() const@plt>
    0x21982c7: cmp    rbx,rax
    0x21982ca: jne    2198180
    0x21982d0: add    rsp,0x28
    0x21982d4: pop    rbx
    0x21982d5: pop    r12
    0x21982d7: pop    r13
    0x21982d9: pop    r14
    0x21982db: pop    r15
    0x21982dd: pop    rbp
    0x21982de: ret
    */
    throw "TODO: reconstruct 0x2198100";
}
// XP2 pending 0x21982e0
void GameCore::AI::Tactical::PlotPromotionMoves() {
    /* XP2 assembly
    0x21982e0: push   rbp
    0x21982e1: push   r15
    0x21982e3: push   r14
    0x21982e5: push   r13
    0x21982e7: push   r12
    0x21982e9: push   rbx
    0x21982ea: sub    rsp,0x58
    0x21982ee: mov    r12,rdi
    0x21982f1: lea    rdi,[r12+0x198]
    0x21982f9: mov    QWORD PTR [rsp+0x18],rdi
    0x21982fe: call   1edace0 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2198303: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2198308: mov    rcx,QWORD PTR [rax]
    0x219830b: mov    esi,0xa5819a7c
    0x2198310: mov    rdi,rax
    0x2198313: call   QWORD PTR [rcx+0x48]
    0x2198316: mov    r15,rax
    0x2198319: lea    r13,[r12+0x168]
    0x2198321: mov    rdi,r13
    0x2198324: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2198329: mov    rbx,rax
    0x219832c: jmp    2198334
    0x219832e: xchg   ax,ax
    0x2198330: add    rbx,0x4
    0x2198334: mov    rdi,r13
    0x2198337: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x219833c: cmp    rbx,rax
    0x219833f: je     2198475
    0x2198345: mov    rdi,QWORD PTR [r12+0xa0]
    0x219834d: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x2198352: mov    esi,DWORD PTR [rbx]
    0x2198354: mov    rdi,rax
    0x2198357: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x219835c: mov    r14,rax
    0x219835f: test   r14,r14
    0x2198362: je     2198330
    0x2198364: mov    rdi,r14
    0x2198367: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x219836c: test   al,al
    0x219836e: jne    2198330
    0x2198370: mov    rdi,r14
    0x2198373: call   1f52b00 <GameCore::Unit::Instance::GetExperience() const@plt>
    0x2198378: mov    rdi,rax
    0x219837b: call   1fb9768 <GameCore::Unit::Experience::CanPromote() const@plt>
    0x2198380: test   al,al
    0x2198382: je     2198330
    0x2198384: lea    rbp,[rsp+0x28]
    0x2198389: mov    rdi,rbp
    0x219838c: call   1ef1d60 <GameCore::AI::TacticalUnit::TacticalUnit()@plt>
    0x2198391: mov    rdi,r14
    0x2198394: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x2198399: mov    rdi,rbp
    0x219839c: mov    esi,eax
    0x219839e: call   1f11390 <GameCore::AI::TacticalUnit::SetID(int)@plt>
    0x21983a3: mov    rdi,r14
    0x21983a6: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x21983ab: mov    rdi,rbp
    0x21983ae: mov    esi,eax
    0x21983b0: call   1e7b280 <GameCore::AI::TacticalUnit::SetUnitType(GameCore::UnitTypes)@plt>
    0x21983b5: xor    esi,esi
    0x21983b7: mov    rdi,r14
    0x21983ba: call   1f0cb90 <GameCore::Unit::Instance::GetCombat(bool) const@plt>
    0x21983bf: mov    rdi,rbp
    0x21983c2: mov    esi,eax
    0x21983c4: call   1fb2bb0 <GameCore::AI::TacticalUnit::SetAuxIntData(int)@plt>
    0x21983c9: mov    rdi,QWORD PTR [rsp+0x18]
    0x21983ce: mov    rsi,rbp
    0x21983d1: call   1f4b590 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::TacticalUnit const&)@plt>
    0x21983d6: test   r15,r15
    0x21983d9: je     2198330
    0x21983df: mov    rax,QWORD PTR [r15]
    0x21983e2: mov    rdi,r15
    0x21983e5: call   QWORD PTR [rax+0x38]
    0x21983e8: test   al,al
    0x21983ea: je     2198330
    0x21983f0: mov    rax,QWORD PTR [r15]
    0x21983f3: mov    rax,QWORD PTR [rax+0x10]
    0x21983f7: mov    QWORD PTR [rsp+0x20],rax
    0x21983fc: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2198401: mov    rdi,rax
    0x2198404: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2198409: mov    DWORD PTR [rsp+0x14],eax
    0x219840d: mov    rdi,QWORD PTR [r12+0xa0]
    0x2198415: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x219841a: mov    DWORD PTR [rsp+0x10],eax
    0x219841e: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2198423: mov    rbp,rax
    0x2198426: mov    rdi,r14
    0x2198429: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x219842e: mov    rdi,rbp
    0x2198431: mov    esi,eax
    0x2198433: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x2198438: mov    rdi,rax
    0x219843b: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x2198440: mov    rbp,rax
    0x2198443: mov    rdi,r14
    0x2198446: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x219844b: mov    DWORD PTR [rsp],eax
    0x219844e: xor    eax,eax
    0x2198450: mov    rdi,r15
    0x2198453: lea    rsi,[rip+0xc920bd]        # 2e2a517 <typeinfo name for GameCore::Message::Slot<GameCore::AI::GrandStrategic, void, GameCore::City::Instance const*, int>(GameCore::AI::GrandStrategic*, void (GameCore::AI::GrandStrategic::*)(GameCore::City::Instance const*, int))::{lambda(GameCore::City::Instance const*, int)#1}+0x2f7>
    0x219845a: mov    edx,DWORD PTR [rsp+0x14]
    0x219845e: mov    ecx,DWORD PTR [rsp+0x10]
    0x2198462: lea    r8,[rip+0xd6df73]        # 2f063dc <typeinfo name for GameCore::AI::BehaviorTree::LaunchNukesNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_0+0x2fc>
    0x2198469: mov    r9,rbp
    0x219846c: call   QWORD PTR [rsp+0x20]
    0x2198470: jmp    2198330
    0x2198475: mov    rdi,QWORD PTR [rsp+0x18]
    0x219847a: call   1e77db0 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x219847f: test   eax,eax
    0x2198481: je     219848b
    0x2198483: mov    rdi,r12
    0x2198486: call   1f73cd0 <GameCore::AI::Tactical::ExecutePromotions()@plt>
    0x219848b: add    rsp,0x58
    0x219848f: pop    rbx
    0x2198490: pop    r12
    0x2198492: pop    r13
    0x2198494: pop    r14
    0x2198496: pop    r15
    0x2198498: pop    rbp
    0x2198499: ret
    */
    throw "TODO: reconstruct 0x21982e0";
}
// XP2 pending 0x21987b0
void GameCore::AI::Tactical::PlotWanderMoves() {
    /* XP2 assembly
    0x21987b0: push   rbp
    0x21987b1: push   r15
    0x21987b3: push   r14
    0x21987b5: push   r13
    0x21987b7: push   r12
    0x21987b9: push   rbx
    0x21987ba: sub    rsp,0xb8
    0x21987c1: mov    rbp,rdi
    0x21987c4: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x21987c9: mov    rbx,rax
    0x21987cc: mov    rdi,QWORD PTR [rbp+0xa0]
    0x21987d3: call   1f9dbc0 <GameCore::Player::Instance::EditUnits()@plt>
    0x21987d8: mov    r12,rax
    0x21987db: mov    rdi,rbx
    0x21987de: call   1e61bd0 <GameCore::Map::Instance::GetImprovementBuilder() const@plt>
    0x21987e3: mov    rdi,rax
    0x21987e6: call   1e0c1c0 <GameCore::Map::Improvement::Builder::GetBarbarianCampImprovement() const@plt>
    0x21987eb: mov    rdi,QWORD PTR [rbp+0xa0]
    0x21987f2: call   1ee6be0 <GameCore::Player::Instance::GetInfluenceMap() const@plt>
    0x21987f7: mov    QWORD PTR [rsp+0x40],rax
    0x21987fc: mov    rdi,QWORD PTR [rbp+0xa0]
    0x2198803: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2198808: mov    edi,eax
    0x219880a: call   1e0fe80 <GameCore::Context::Globals::GetPlayerVisibility(GameCore::PlayerTypes)@plt>
    0x219880f: mov    QWORD PTR [rsp+0x38],rax
    0x2198814: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2198819: mov    rdx,QWORD PTR [rip+0x1983e28]        # 3b1c648 <GameCore::Game::Instance::GetRandNum(unsigned short, char const*)+0x1b37408>
    0x2198820: lea    rdi,[rsp+0x80]
    0x2198828: xor    ecx,ecx
    0x219882a: mov    rsi,rax
    0x219882d: call   1f03f80 <fastdelegate::FastDelegate2<unsigned short, char const*, unsigned short> fastdelegate::MakeDelegate<GameCore::Game::Instance, GameCore::Game::Instance, unsigned short, char const*, unsigned short>(GameCore::Game::Instance*, unsigned short (GameCore::Game::Instance::*)(unsigned short, char const*))@plt>
    0x2198832: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2198837: mov    rcx,QWORD PTR [rax]
    0x219883a: mov    esi,0xa5819a7c
    0x219883f: mov    rdi,rax
    0x2198842: call   QWORD PTR [rcx+0x48]
    0x2198845: mov    QWORD PTR [rsp+0x10],rax
    0x219884a: mov    QWORD PTR [rsp+0x30],rbp
    0x219884f: lea    rbp,[rbp+0x168]
    0x2198856: mov    rdi,rbp
    0x2198859: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x219885e: mov    r15,rax
    0x2198861: mov    rdi,rbp
    0x2198864: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2198869: cmp    r15,rax
    0x219886c: je     2198b85
    0x2198872: lea    r14,[rsp+0x48]
    0x2198877: mov    QWORD PTR [rsp+0x28],r12
    0x219887c: mov    QWORD PTR [rsp+0x20],rbp
    0x2198881: jmp    2198980
    0x2198886: mov    edx,DWORD PTR [rsp+0xc]
    0x219888a: jmp    219894f
    0x219888f: nop
    0x2198890: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2198895: mov    rcx,QWORD PTR [rax]
    0x2198898: mov    rdi,rax
    0x219889b: call   QWORD PTR [rcx+0xc0]
    0x21988a1: mov    rdi,rax
    0x21988a4: mov    rsi,r14
    0x21988a7: mov    edx,ebp
    0x21988a9: call   1e3c3f0 <GameCore::Map::UnitContainer::GetUnits(GameCore::PlotCoord const&, unsigned int) const@plt>
    0x21988ae: mov    r12,rax
    0x21988b1: mov    rax,QWORD PTR [rsp+0x30]
    0x21988b6: mov    rdi,QWORD PTR [rax+0xa0]
    0x21988bd: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21988c2: mov    edi,eax
    0x21988c4: mov    rsi,r12
    0x21988c7: call   1ecf1c0 <GameCore::Unit::Placement::HasVisibleEnemyUnit(GameCore::PlayerTypes, GameCore::Map::ComponentIDFixedVector const&)@plt>
    0x21988cc: test   al,al
    0x21988ce: jne    2198960
    0x21988d4: mov    rdi,r13
    0x21988d7: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x21988dc: xor    edx,edx
    0x21988de: mov    rdi,rax
    0x21988e1: mov    rsi,r12
    0x21988e4: call   1f60130 <GameCore::Unit::Placement::GetFriendlyUnitsOfTypeCount(GameCore::Formation::Instance const*, GameCore::Map::ComponentIDFixedVector const&, bool)@plt>
    0x21988e9: test   eax,eax
    0x21988eb: jne    2198960
    0x21988ed: cmp    DWORD PTR [r14+0x8],0x1
    0x21988f2: jne    2198960
    0x21988f4: mov    rdi,QWORD PTR [rsp+0x40]
    0x21988f9: mov    rsi,r14
    0x21988fc: call   1f9ac50 <GameCore::AI::InfluenceMap::GetInfluence(GameCore::PlotCoord const&) const@plt>
    0x2198901: test   eax,eax
    0x2198903: je     2198920
    0x2198905: mov    rdi,r12
    0x2198908: call   1f28b90 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::size() const@plt>
    0x219890d: xor    ecx,ecx
    0x219890f: test   eax,eax
    0x2198911: setne  cl
    0x2198914: lea    eax,[rcx+rcx*2]
    0x2198917: add    eax,0x1
    0x219891a: mov    DWORD PTR [rsp+0xc],eax
    0x219891e: jmp    2198928
    0x2198920: mov    DWORD PTR [rsp+0xc],0x2
    0x2198928: mov    rdi,QWORD PTR [rsp+0x38]
    0x219892d: mov    rsi,r14
    0x2198930: call   1ee5be0 <GameCore::Map::Player::Visibility::Instance::IsRevealed(GameCore::PlotCoord const&) const@plt>
    0x2198935: test   al,al
    0x2198937: je     2198949
    0x2198939: mov    rdi,r12
    0x219893c: call   1f28b90 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::size() const@plt>
    0x2198941: test   eax,eax
    0x2198943: je     2198886
    0x2198949: mov    edx,DWORD PTR [rsp+0xc]
    0x219894d: add    edx,edx
    0x219894f: lea    rdi,[rsp+0x48]
    0x2198954: mov    rsi,r14
    0x2198957: call   1edb3f0 <GameCore::Utilities::WeightedVector<GameCore::PlotCoord, 1>::push_back(GameCore::PlotCoord const&, int)@plt>
    0x219895c: nop    DWORD PTR [rax+0x0]
    0x2198960: add    r14,0x10
    0x2198964: cmp    rbx,r14
    0x2198967: jne    2198890
    0x219896d: jmp    2198a01
    0x2198972: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2198980: mov    esi,DWORD PTR [r15]
    0x2198983: mov    rdi,r12
    0x2198986: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x219898b: mov    r13,rax
    0x219898e: test   r13,r13
    0x2198991: je     2198b70
    0x2198997: mov    rdi,r13
    0x219899a: call   1f73000 <GameCore::Unit::IInstance::GetAIType() const@plt>
    0x219899f: cmp    eax,0x3
    0x21989a2: jl     2198b70
    0x21989a8: mov    rdi,r13
    0x21989ab: call   1e07700 <GameCore::Unit::IInstance::HasProcessedTurn() const@plt>
    0x21989b0: test   al,al
    0x21989b2: jne    2198b70
    0x21989b8: mov    rdi,r14
    0x21989bb: call   1edf780 <GameCore::Utilities::WeightedVector<GameCore::PlotCoord, 1>::WeightedVector()@plt>
    0x21989c0: mov    rdi,r13
    0x21989c3: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x21989c8: mov    rbx,rax
    0x21989cb: test   rbx,rbx
    0x21989ce: je     2198b5b
    0x21989d4: mov    rdi,r13
    0x21989d7: call   1ebee30 <GameCore::Unit::IInstance::GetLocationLayer() const@plt>
    0x21989dc: mov    r12d,eax
    0x21989df: mov    rdi,rbx
    0x21989e2: call   1e47e90 <GameCore::AI::Planning::Instance::begin() const@plt>
    0x21989e7: mov    r14,rax
    0x21989ea: mov    rdi,rbx
    0x21989ed: call   1eb6950 <GameCore::AI::Planning::Instance::end() const@plt>
    0x21989f2: mov    rbx,rax
    0x21989f5: cmp    r14,rbx
    0x21989f8: mov    ebp,r12d
    0x21989fb: jne    2198890
    0x2198a01: lea    r14,[rsp+0x48]
    0x2198a06: mov    rdi,r14
    0x2198a09: call   1fab6c0 <GameCore::Utilities::WeightedVector<GameCore::PlotCoord, 1>::size() const@plt>
    0x2198a0e: mov    r12,QWORD PTR [rsp+0x28]
    0x2198a13: mov    rbp,QWORD PTR [rsp+0x20]
    0x2198a18: test   eax,eax
    0x2198a1a: jle    2198b44
    0x2198a20: lea    rdi,[rsp+0x18]
    0x2198a25: mov    rsi,r14
    0x2198a28: lea    rdx,[rsp+0x80]
    0x2198a30: lea    rcx,[rip+0xc91bdd]        # 2e2a614 <typeinfo name for GameCore::Message::Slot<GameCore::AI::GrandStrategic, void, GameCore::City::Instance const*, int>(GameCore::AI::GrandStrategic*, void (GameCore::AI::GrandStrategic::*)(GameCore::City::Instance const*, int))::{lambda(GameCore::City::Instance const*, int)#1}+0x3f4>
    0x2198a37: call   1ee01b0 <GameCore::Utilities::WeightedVector<GameCore::PlotCoord, 1>::ChooseAtRandom(fastdelegate::FastDelegate2<unsigned short, char const*, unsigned short>*, char const*)@plt>
    0x2198a3c: lea    rbp,[rsp+0x98]
    0x2198a44: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x2198a49: mov    rbx,rax
    0x2198a4c: mov    rax,QWORD PTR [rbx]
    0x2198a4f: mov    r14,QWORD PTR [rax+0x68]
    0x2198a53: mov    esi,DWORD PTR [rsp+0x18]
    0x2198a57: mov    edx,DWORD PTR [rsp+0x1c]
    0x2198a5b: xor    ecx,ecx
    0x2198a5d: mov    rdi,rbp
    0x2198a60: call   1f3e370 <GameCore::Unit::Operations::MoveTo::MakeRequest(int, int, int)@plt>
    0x2198a65: xor    ecx,ecx
    0x2198a67: mov    rdi,rbx
    0x2198a6a: mov    rsi,r13
    0x2198a6d: mov    rdx,rbp
    0x2198a70: call   r14
    0x2198a73: mov    rdi,rbp
    0x2198a76: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x2198a7b: cmp    QWORD PTR [rsp+0x10],0x0
    0x2198a81: je     2198b35
    0x2198a87: mov    rdi,QWORD PTR [rsp+0x10]
    0x2198a8c: mov    rax,QWORD PTR [rdi]
    0x2198a8f: call   QWORD PTR [rax+0x38]
    0x2198a92: test   al,al
    0x2198a94: je     2198b35
    0x2198a9a: mov    rax,QWORD PTR [rsp+0x10]
    0x2198a9f: mov    rax,QWORD PTR [rax]
    0x2198aa2: mov    rbp,QWORD PTR [rax+0x10]
    0x2198aa6: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2198aab: mov    rdi,rax
    0x2198aae: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2198ab3: mov    DWORD PTR [rsp+0xc],eax
    0x2198ab7: mov    rax,QWORD PTR [rsp+0x30]
    0x2198abc: mov    rdi,QWORD PTR [rax+0xa0]
    0x2198ac3: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2198ac8: mov    r12d,eax
    0x2198acb: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2198ad0: mov    rbx,rax
    0x2198ad3: mov    rdi,r13
    0x2198ad6: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x2198adb: mov    rdi,rbx
    0x2198ade: mov    esi,eax
    0x2198ae0: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x2198ae5: mov    rdi,rax
    0x2198ae8: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x2198aed: mov    r14,rax
    0x2198af0: mov    rdi,r13
    0x2198af3: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x2198af8: mov    ebx,eax
    0x2198afa: mov    r10d,DWORD PTR [rsp+0x18]
    0x2198aff: mov    r11d,DWORD PTR [rsp+0x1c]
    0x2198b04: sub    rsp,0x8
    0x2198b08: mov    eax,0x0
    0x2198b0d: mov    rdi,QWORD PTR [rsp+0x18]
    0x2198b12: lea    rsi,[rip+0xc91813]        # 2e2a32c <typeinfo name for GameCore::Message::Slot<GameCore::AI::GrandStrategic, void, GameCore::City::Instance const*, int>(GameCore::AI::GrandStrategic*, void (GameCore::AI::GrandStrategic::*)(GameCore::City::Instance const*, int))::{lambda(GameCore::City::Instance const*, int)#1}+0x10c>
    0x2198b19: mov    edx,DWORD PTR [rsp+0x14]
    0x2198b1d: mov    ecx,r12d
    0x2198b20: lea    r8,[rip+0xc61dd0]        # 2dfa8f7 <_fini+0x923>
    0x2198b27: mov    r9,r14
    0x2198b2a: push   r11
    0x2198b2c: push   r10
    0x2198b2e: push   rbx
    0x2198b2f: call   rbp
    0x2198b31: add    rsp,0x20
    0x2198b35: mov    r12,QWORD PTR [rsp+0x28]
    0x2198b3a: lea    r14,[rsp+0x48]
    0x2198b3f: mov    rbp,QWORD PTR [rsp+0x20]
    0x2198b44: mov    rdi,r13
    0x2198b47: call   1e3c890 <GameCore::Unit::Instance::FinishMoves()@plt>
    0x2198b4c: mov    esi,0x1
    0x2198b51: mov    rdi,r13
    0x2198b54: call   1f0b140 <GameCore::Unit::Instance::SetProcessedTurn(bool)@plt>
    0x2198b59: jmp    2198b5b
    0x2198b5b: mov    rdi,r14
    0x2198b5e: call   1e8e1f0 <GameCore::Utilities::WeightedVector<GameCore::PlotCoord, 1>::~WeightedVector()@plt>
    0x2198b63: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2198b70: add    r15,0x4
    0x2198b74: mov    rdi,rbp
    0x2198b77: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2198b7c: cmp    r15,rax
    0x2198b7f: jne    2198980
    0x2198b85: add    rsp,0xb8
    0x2198b8c: pop    rbx
    0x2198b8d: pop    r12
    0x2198b8f: pop    r13
    0x2198b91: pop    r14
    0x2198b93: pop    r15
    0x2198b95: pop    rbp
    0x2198b96: ret
    0x2198b97: mov    rbx,rax
    0x2198b9a: lea    rdi,[rsp+0x98]
    0x2198ba2: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x2198ba7: jmp    2198bb8
    0x2198ba9: jmp    2198bb5
    0x2198bab: jmp    2198bb5
    0x2198bad: jmp    2198bb5
    0x2198baf: jmp    2198bb5
    0x2198bb1: jmp    2198bb5
    0x2198bb3: jmp    2198bb5
    0x2198bb5: mov    rbx,rax
    0x2198bb8: lea    rdi,[rsp+0x48]
    0x2198bbd: call   1e8e1f0 <GameCore::Utilities::WeightedVector<GameCore::PlotCoord, 1>::~WeightedVector()@plt>
    0x2198bc2: mov    rdi,rbx
    0x2198bc5: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21987b0";
}
// XP2 pending 0x2198bd0
void GameCore::AI::Tactical::PlotWanderNearCampMoves() {
    /* XP2 assembly
    0x2198bd0: push   rbp
    0x2198bd1: push   r15
    0x2198bd3: push   r14
    0x2198bd5: push   r13
    0x2198bd7: push   r12
    0x2198bd9: push   rbx
    0x2198bda: sub    rsp,0xc8
    0x2198be1: mov    rbx,rdi
    0x2198be4: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2198be9: mov    QWORD PTR [rsp+0x38],rax
    0x2198bee: mov    rdi,QWORD PTR [rbx+0xa0]
    0x2198bf5: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x2198bfa: mov    rbp,rax
    0x2198bfd: mov    rdi,QWORD PTR [rbx+0xa0]
    0x2198c04: call   1ee6be0 <GameCore::Player::Instance::GetInfluenceMap() const@plt>
    0x2198c09: mov    QWORD PTR [rsp+0x50],rax
    0x2198c0e: mov    rdi,QWORD PTR [rbx+0xa0]
    0x2198c15: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2198c1a: mov    edi,eax
    0x2198c1c: call   1e0fe80 <GameCore::Context::Globals::GetPlayerVisibility(GameCore::PlayerTypes)@plt>
    0x2198c21: mov    QWORD PTR [rsp+0x48],rax
    0x2198c26: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2198c2b: mov    rdx,QWORD PTR [rip+0x1983a16]        # 3b1c648 <GameCore::Game::Instance::GetRandNum(unsigned short, char const*)+0x1b37408>
    0x2198c32: lea    rdi,[rsp+0xb0]
    0x2198c3a: xor    ecx,ecx
    0x2198c3c: mov    rsi,rax
    0x2198c3f: call   1f03f80 <fastdelegate::FastDelegate2<unsigned short, char const*, unsigned short> fastdelegate::MakeDelegate<GameCore::Game::Instance, GameCore::Game::Instance, unsigned short, char const*, unsigned short>(GameCore::Game::Instance*, unsigned short (GameCore::Game::Instance::*)(unsigned short, char const*))@plt>
    0x2198c44: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2198c49: mov    rcx,QWORD PTR [rax]
    0x2198c4c: mov    esi,0xa5819a7c
    0x2198c51: mov    rdi,rax
    0x2198c54: call   QWORD PTR [rcx+0x48]
    0x2198c57: mov    QWORD PTR [rsp+0x8],rax
    0x2198c5c: mov    QWORD PTR [rsp+0x28],rbx
    0x2198c61: lea    rbx,[rbx+0x168]
    0x2198c68: mov    rdi,rbx
    0x2198c6b: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2198c70: mov    r12,rax
    0x2198c73: mov    rdi,rbx
    0x2198c76: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2198c7b: mov    r13,rax
    0x2198c7e: cmp    r12,r13
    0x2198c81: je     219914d
    0x2198c87: lea    rbx,[rsp+0x20]
    0x2198c8c: mov    QWORD PTR [rsp+0x40],rbp
    0x2198c91: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2198ca0: mov    esi,DWORD PTR [r12]
    0x2198ca4: mov    rdi,rbp
    0x2198ca7: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x2198cac: mov    r14,rax
    0x2198caf: test   r14,r14
    0x2198cb2: je     2199140
    0x2198cb8: mov    rdi,r14
    0x2198cbb: call   1f73000 <GameCore::Unit::IInstance::GetAIType() const@plt>
    0x2198cc0: cmp    eax,0x3
    0x2198cc3: jl     2199140
    0x2198cc9: mov    rdi,r14
    0x2198ccc: call   1f28580 <GameCore::Unit::Instance::GetBarbarianTribeIndex() const@plt>
    0x2198cd1: test   eax,eax
    0x2198cd3: js     2199140
    0x2198cd9: mov    rdi,rbx
    0x2198cdc: mov    rsi,r14
    0x2198cdf: call   1e750e0 <GameCore::Unit::Instance::GetMovesRemaining() const@plt>
    0x2198ce4: xor    esi,esi
    0x2198ce6: mov    r15,r13
    0x2198ce9: lea    r13,[rsp+0x78]
    0x2198cee: mov    rdi,r13
    0x2198cf1: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2198cf6: mov    rdi,rbx
    0x2198cf9: mov    rsi,r13
    0x2198cfc: mov    r13,r15
    0x2198cff: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x2198d04: test   al,al
    0x2198d06: je     2199140
    0x2198d0c: mov    rbp,QWORD PTR [rsp+0x28]
    0x2198d11: mov    rdi,QWORD PTR [rbp+0xa0]
    0x2198d18: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x2198d1d: lea    rbx,[rax+0x1b0]
    0x2198d24: mov    rdi,QWORD PTR [rbp+0xa0]
    0x2198d2b: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2198d30: mov    ebp,eax
    0x2198d32: mov    rdi,r14
    0x2198d35: call   1f28580 <GameCore::Unit::Instance::GetBarbarianTribeIndex() const@plt>
    0x2198d3a: lea    rdi,[rsp+0x18]
    0x2198d3f: mov    rsi,rbx
    0x2198d42: mov    rbx,rdi
    0x2198d45: mov    edx,ebp
    0x2198d47: mov    ecx,eax
    0x2198d49: call   1e41270 <GameCore::Message::SignalBase::ProtoSignal<GameCore::PlotCoord (GameCore::PlayerTypes, int), GameCore::Player::Signals::CollectorFirstValid<GameCore::PlotCoord> >::Dispatch(GameCore::PlayerTypes, int)@plt>
    0x2198d4e: mov    rdi,rbx
    0x2198d51: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x2198d56: test   al,al
    0x2198d58: je     219912c
    0x2198d5e: mov    rdi,QWORD PTR [rsp+0x38]
    0x2198d63: mov    rax,QWORD PTR [rdi]
    0x2198d66: mov    rsi,rbx
    0x2198d69: call   QWORD PTR [rax+0x78]
    0x2198d6c: mov    rcx,QWORD PTR [rax]
    0x2198d6f: mov    rdi,rax
    0x2198d72: call   QWORD PTR [rcx+0x38]
    0x2198d75: lea    rbx,[rsp+0x78]
    0x2198d7a: mov    rdi,rbx
    0x2198d7d: mov    rsi,rax
    0x2198d80: call   1edf4d0 <GameCore::Map::Plot::CityAttributes::GetOwningCity() const@plt>
    0x2198d85: mov    rdi,rbx
    0x2198d88: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x2198d8d: mov    DWORD PTR [rsp+0x4],eax
    0x2198d91: mov    rdi,rbx
    0x2198d94: call   1edf780 <GameCore::Utilities::WeightedVector<GameCore::PlotCoord, 1>::WeightedVector()@plt>
    0x2198d99: mov    rdi,r14
    0x2198d9c: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x2198da1: mov    rbx,rax
    0x2198da4: mov    rdi,r14
    0x2198da7: call   1ebee30 <GameCore::Unit::IInstance::GetLocationLayer() const@plt>
    0x2198dac: mov    DWORD PTR [rsp+0x10],eax
    0x2198db0: mov    rdi,rbx
    0x2198db3: call   1e47e90 <GameCore::AI::Planning::Instance::begin() const@plt>
    0x2198db8: mov    r15,rax
    0x2198dbb: mov    rdi,rbx
    0x2198dbe: call   1eb6950 <GameCore::AI::Planning::Instance::end() const@plt>
    0x2198dc3: mov    rbp,rax
    0x2198dc6: cmp    r15,rbp
    0x2198dc9: je     2198edd
    0x2198dcf: nop
    0x2198dd0: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2198dd5: mov    rcx,QWORD PTR [rax]
    0x2198dd8: mov    rdi,rax
    0x2198ddb: call   QWORD PTR [rcx+0xc0]
    0x2198de1: mov    rdi,rax
    0x2198de4: mov    rsi,r15
    0x2198de7: mov    edx,DWORD PTR [rsp+0x10]
    0x2198deb: call   1e3c3f0 <GameCore::Map::UnitContainer::GetUnits(GameCore::PlotCoord const&, unsigned int) const@plt>
    0x2198df0: mov    rbx,rax
    0x2198df3: mov    rax,QWORD PTR [rsp+0x28]
    0x2198df8: mov    rdi,QWORD PTR [rax+0xa0]
    0x2198dff: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2198e04: mov    edi,eax
    0x2198e06: mov    rsi,rbx
    0x2198e09: call   1ecf1c0 <GameCore::Unit::Placement::HasVisibleEnemyUnit(GameCore::PlayerTypes, GameCore::Map::ComponentIDFixedVector const&)@plt>
    0x2198e0e: test   al,al
    0x2198e10: jne    2198ed0
    0x2198e16: mov    rdi,r14
    0x2198e19: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x2198e1e: xor    edx,edx
    0x2198e20: mov    rdi,rax
    0x2198e23: mov    rsi,rbx
    0x2198e26: call   1f60130 <GameCore::Unit::Placement::GetFriendlyUnitsOfTypeCount(GameCore::Formation::Instance const*, GameCore::Map::ComponentIDFixedVector const&, bool)@plt>
    0x2198e2b: test   eax,eax
    0x2198e2d: jne    2198ed0
    0x2198e33: cmp    DWORD PTR [r15+0x8],0x1
    0x2198e38: jne    2198ed0
    0x2198e3e: mov    rdi,QWORD PTR [rsp+0x38]
    0x2198e43: lea    rsi,[rsp+0x18]
    0x2198e48: mov    rdx,r15
    0x2198e4b: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x2198e50: cmp    eax,0x5
    0x2198e53: jg     2198ed0
    0x2198e55: cmp    DWORD PTR [rsp+0x4],0xffffffff
    0x2198e5a: je     2198e91
    0x2198e5c: mov    rdi,QWORD PTR [rsp+0x38]
    0x2198e61: mov    rax,QWORD PTR [rdi]
    0x2198e64: mov    rsi,r15
    0x2198e67: call   QWORD PTR [rax+0x78]
    0x2198e6a: lea    rbx,[rsp+0x58]
    0x2198e6f: mov    rcx,QWORD PTR [rax]
    0x2198e72: mov    rdi,rax
    0x2198e75: call   QWORD PTR [rcx+0x38]
    0x2198e78: mov    rdi,rbx
    0x2198e7b: mov    rsi,rax
    0x2198e7e: call   1edf4d0 <GameCore::Map::Plot::CityAttributes::GetOwningCity() const@plt>
    0x2198e83: mov    rdi,rbx
    0x2198e86: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x2198e8b: cmp    eax,DWORD PTR [rsp+0x4]
    0x2198e8f: jne    2198ed0
    0x2198e91: mov    rdi,QWORD PTR [rsp+0x50]
    0x2198e96: mov    rsi,r15
    0x2198e99: call   1f9ac50 <GameCore::AI::InfluenceMap::GetInfluence(GameCore::PlotCoord const&) const@plt>
    0x2198e9e: mov    ebx,eax
    0x2198ea0: mov    rdi,QWORD PTR [rsp+0x48]
    0x2198ea5: mov    rsi,r15
    0x2198ea8: call   1ee5be0 <GameCore::Map::Player::Visibility::Instance::IsRevealed(GameCore::PlotCoord const&) const@plt>
    0x2198ead: cmp    ebx,0x1
    0x2198eb0: mov    edx,0x1
    0x2198eb5: adc    edx,0x0
    0x2198eb8: xor    al,0x1
    0x2198eba: mov    ecx,eax
    0x2198ebc: shl    edx,cl
    0x2198ebe: lea    rdi,[rsp+0x78]
    0x2198ec3: mov    rsi,r15
    0x2198ec6: call   1edb3f0 <GameCore::Utilities::WeightedVector<GameCore::PlotCoord, 1>::push_back(GameCore::PlotCoord const&, int)@plt>
    0x2198ecb: nop    DWORD PTR [rax+rax*1+0x0]
    0x2198ed0: add    r15,0x10
    0x2198ed4: cmp    rbp,r15
    0x2198ed7: jne    2198dd0
    0x2198edd: lea    rdi,[rsp+0x78]
    0x2198ee2: call   1fab6c0 <GameCore::Utilities::WeightedVector<GameCore::PlotCoord, 1>::size() const@plt>
    0x2198ee7: test   eax,eax
    0x2198ee9: jle    219900e
    0x2198eef: lea    rdi,[rsp+0x30]
    0x2198ef4: lea    rsi,[rsp+0x78]
    0x2198ef9: lea    rdx,[rsp+0xb0]
    0x2198f01: lea    rcx,[rip+0xc9170c]        # 2e2a614 <typeinfo name for GameCore::Message::Slot<GameCore::AI::GrandStrategic, void, GameCore::City::Instance const*, int>(GameCore::AI::GrandStrategic*, void (GameCore::AI::GrandStrategic::*)(GameCore::City::Instance const*, int))::{lambda(GameCore::City::Instance const*, int)#1}+0x3f4>
    0x2198f08: call   1ee01b0 <GameCore::Utilities::WeightedVector<GameCore::PlotCoord, 1>::ChooseAtRandom(fastdelegate::FastDelegate2<unsigned short, char const*, unsigned short>*, char const*)@plt>
    0x2198f0d: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x2198f12: mov    rbx,rax
    0x2198f15: mov    rax,QWORD PTR [rbx]
    0x2198f18: mov    rbp,QWORD PTR [rax+0x68]
    0x2198f1c: mov    esi,DWORD PTR [rsp+0x30]
    0x2198f20: mov    edx,DWORD PTR [rsp+0x34]
    0x2198f24: xor    ecx,ecx
    0x2198f26: lea    r15,[rsp+0x58]
    0x2198f2b: mov    rdi,r15
    0x2198f2e: call   1f3e370 <GameCore::Unit::Operations::MoveTo::MakeRequest(int, int, int)@plt>
    0x2198f33: xor    ecx,ecx
    0x2198f35: mov    rdi,rbx
    0x2198f38: mov    rsi,r14
    0x2198f3b: mov    rdx,r15
    0x2198f3e: call   rbp
    0x2198f40: mov    rdi,r15
    0x2198f43: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x2198f48: cmp    QWORD PTR [rsp+0x8],0x0
    0x2198f4e: je     219910d
    0x2198f54: mov    rdi,QWORD PTR [rsp+0x8]
    0x2198f59: mov    rax,QWORD PTR [rdi]
    0x2198f5c: call   QWORD PTR [rax+0x38]
    0x2198f5f: test   al,al
    0x2198f61: je     219910d
    0x2198f67: mov    rax,QWORD PTR [rsp+0x8]
    0x2198f6c: mov    rax,QWORD PTR [rax]
    0x2198f6f: mov    rax,QWORD PTR [rax+0x10]
    0x2198f73: mov    QWORD PTR [rsp+0x10],rax
    0x2198f78: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2198f7d: mov    rdi,rax
    0x2198f80: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2198f85: mov    DWORD PTR [rsp+0x4],eax
    0x2198f89: mov    rax,QWORD PTR [rsp+0x28]
    0x2198f8e: mov    rdi,QWORD PTR [rax+0xa0]
    0x2198f95: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2198f9a: mov    r15d,eax
    0x2198f9d: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2198fa2: mov    rbx,rax
    0x2198fa5: mov    rdi,r14
    0x2198fa8: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x2198fad: mov    rdi,rbx
    0x2198fb0: mov    esi,eax
    0x2198fb2: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x2198fb7: mov    rdi,rax
    0x2198fba: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x2198fbf: mov    rbp,rax
    0x2198fc2: mov    rdi,r14
    0x2198fc5: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x2198fca: mov    ebx,eax
    0x2198fcc: mov    r10d,DWORD PTR [rsp+0x30]
    0x2198fd1: mov    r11d,DWORD PTR [rsp+0x34]
    0x2198fd6: sub    rsp,0x8
    0x2198fda: mov    eax,0x0
    0x2198fdf: mov    rdi,QWORD PTR [rsp+0x10]
    0x2198fe4: lea    rsi,[rip+0xc91341]        # 2e2a32c <typeinfo name for GameCore::Message::Slot<GameCore::AI::GrandStrategic, void, GameCore::City::Instance const*, int>(GameCore::AI::GrandStrategic*, void (GameCore::AI::GrandStrategic::*)(GameCore::City::Instance const*, int))::{lambda(GameCore::City::Instance const*, int)#1}+0x10c>
    0x2198feb: mov    edx,DWORD PTR [rsp+0xc]
    0x2198fef: mov    ecx,r15d
    0x2198ff2: lea    r8,[rip+0xc618fe]        # 2dfa8f7 <_fini+0x923>
    0x2198ff9: mov    r9,rbp
    0x2198ffc: push   r11
    0x2198ffe: push   r10
    0x2199000: push   rbx
    0x2199001: call   QWORD PTR [rsp+0x30]
    0x2199005: add    rsp,0x20
    0x2199009: jmp    219910d
    0x219900e: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x2199013: mov    rbx,rax
    0x2199016: mov    rax,QWORD PTR [rbx]
    0x2199019: mov    rbp,QWORD PTR [rax+0x68]
    0x219901d: mov    esi,DWORD PTR [rsp+0x18]
    0x2199021: mov    edx,DWORD PTR [rsp+0x1c]
    0x2199025: mov    ecx,0x1000
    0x219902a: lea    r15,[rsp+0x58]
    0x219902f: mov    rdi,r15
    0x2199032: call   1f3e370 <GameCore::Unit::Operations::MoveTo::MakeRequest(int, int, int)@plt>
    0x2199037: xor    ecx,ecx
    0x2199039: mov    rdi,rbx
    0x219903c: mov    rsi,r14
    0x219903f: mov    rdx,r15
    0x2199042: call   rbp
    0x2199044: mov    rdi,r15
    0x2199047: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x219904c: cmp    QWORD PTR [rsp+0x8],0x0
    0x2199052: je     219910d
    0x2199058: mov    rdi,QWORD PTR [rsp+0x8]
    0x219905d: mov    rax,QWORD PTR [rdi]
    0x2199060: call   QWORD PTR [rax+0x38]
    0x2199063: test   al,al
    0x2199065: je     219910d
    0x219906b: mov    rax,QWORD PTR [rsp+0x8]
    0x2199070: mov    rax,QWORD PTR [rax]
    0x2199073: mov    rax,QWORD PTR [rax+0x10]
    0x2199077: mov    QWORD PTR [rsp+0x10],rax
    0x219907c: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2199081: mov    rdi,rax
    0x2199084: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2199089: mov    DWORD PTR [rsp+0x4],eax
    0x219908d: mov    rax,QWORD PTR [rsp+0x28]
    0x2199092: mov    rdi,QWORD PTR [rax+0xa0]
    0x2199099: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x219909e: mov    r15d,eax
    0x21990a1: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x21990a6: mov    rbx,rax
    0x21990a9: mov    rdi,r14
    0x21990ac: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x21990b1: mov    rdi,rbx
    0x21990b4: mov    esi,eax
    0x21990b6: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x21990bb: mov    rdi,rax
    0x21990be: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x21990c3: mov    rbp,rax
    0x21990c6: mov    rdi,r14
    0x21990c9: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x21990ce: mov    ebx,eax
    0x21990d0: mov    r10d,DWORD PTR [rsp+0x18]
    0x21990d5: mov    r11d,DWORD PTR [rsp+0x1c]
    0x21990da: sub    rsp,0x8
    0x21990de: mov    eax,0x0
    0x21990e3: mov    rdi,QWORD PTR [rsp+0x10]
    0x21990e8: lea    rsi,[rip+0xc9123d]        # 2e2a32c <typeinfo name for GameCore::Message::Slot<GameCore::AI::GrandStrategic, void, GameCore::City::Instance const*, int>(GameCore::AI::GrandStrategic*, void (GameCore::AI::GrandStrategic::*)(GameCore::City::Instance const*, int))::{lambda(GameCore::City::Instance const*, int)#1}+0x10c>
    0x21990ef: mov    edx,DWORD PTR [rsp+0xc]
    0x21990f3: mov    ecx,r15d
    0x21990f6: lea    r8,[rip+0xc96989]        # 2e2fa86 <typeinfo name for GameCore::AI::SiteEvaluationJob+0x1d6>
    0x21990fd: mov    r9,rbp
    0x2199100: push   r11
    0x2199102: push   r10
    0x2199104: push   rbx
    0x2199105: call   QWORD PTR [rsp+0x30]
    0x2199109: add    rsp,0x20
    0x219910d: mov    rdi,r14
    0x2199110: call   1e3c890 <GameCore::Unit::Instance::FinishMoves()@plt>
    0x2199115: mov    esi,0x1
    0x219911a: mov    rdi,r14
    0x219911d: call   1f0b140 <GameCore::Unit::Instance::SetProcessedTurn(bool)@plt>
    0x2199122: lea    rdi,[rsp+0x78]
    0x2199127: call   1e8e1f0 <GameCore::Utilities::WeightedVector<GameCore::PlotCoord, 1>::~WeightedVector()@plt>
    0x219912c: mov    rbp,QWORD PTR [rsp+0x40]
    0x2199131: lea    rbx,[rsp+0x20]
    0x2199136: cs nop WORD PTR [rax+rax*1+0x0]
    0x2199140: add    r12,0x4
    0x2199144: cmp    r12,r13
    0x2199147: jne    2198ca0
    0x219914d: add    rsp,0xc8
    0x2199154: pop    rbx
    0x2199155: pop    r12
    0x2199157: pop    r13
    0x2199159: pop    r14
    0x219915b: pop    r15
    0x219915d: pop    rbp
    0x219915e: ret
    0x219915f: mov    rbx,rax
    0x2199162: jmp    219916d
    0x2199164: jmp    2199183
    0x2199166: jmp    2199183
    0x2199168: jmp    2199183
    0x219916a: mov    rbx,rax
    0x219916d: lea    rdi,[rsp+0x58]
    0x2199172: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x2199177: jmp    2199186
    0x2199179: jmp    2199183
    0x219917b: jmp    2199183
    0x219917d: jmp    2199183
    0x219917f: jmp    2199183
    0x2199181: jmp    2199183
    0x2199183: mov    rbx,rax
    0x2199186: lea    rdi,[rsp+0x78]
    0x219918b: call   1e8e1f0 <GameCore::Utilities::WeightedVector<GameCore::PlotCoord, 1>::~WeightedVector()@plt>
    0x2199190: mov    rdi,rbx
    0x2199193: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2198bd0";
}
// XP2 pending 0x21991a0
void GameCore::AI::Tactical::PlotWanderNearCityMoves() {
    /* XP2 assembly
    0x21991a0: push   rbp
    0x21991a1: push   r15
    0x21991a3: push   r14
    0x21991a5: push   r13
    0x21991a7: push   r12
    0x21991a9: push   rbx
    0x21991aa: sub    rsp,0x138
    0x21991b1: mov    r14,rdi
    0x21991b4: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x21991b9: mov    QWORD PTR [rsp+0x78],rax
    0x21991be: mov    rdi,QWORD PTR [r14+0xa0]
    0x21991c5: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x21991ca: mov    r15,rax
    0x21991cd: mov    rdi,QWORD PTR [r14+0xa0]
    0x21991d4: call   1ee6be0 <GameCore::Player::Instance::GetInfluenceMap() const@plt>
    0x21991d9: mov    QWORD PTR [rsp+0x68],rax
    0x21991de: mov    rdi,QWORD PTR [r14+0xa0]
    0x21991e5: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21991ea: mov    edi,eax
    0x21991ec: call   1e0fe80 <GameCore::Context::Globals::GetPlayerVisibility(GameCore::PlayerTypes)@plt>
    0x21991f1: mov    QWORD PTR [rsp+0x60],rax
    0x21991f6: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x21991fb: mov    rdx,QWORD PTR [rip+0x1983446]        # 3b1c648 <GameCore::Game::Instance::GetRandNum(unsigned short, char const*)+0x1b37408>
    0x2199202: lea    rdi,[rsp+0xe8]
    0x219920a: xor    ecx,ecx
    0x219920c: mov    rsi,rax
    0x219920f: call   1f03f80 <fastdelegate::FastDelegate2<unsigned short, char const*, unsigned short> fastdelegate::MakeDelegate<GameCore::Game::Instance, GameCore::Game::Instance, unsigned short, char const*, unsigned short>(GameCore::Game::Instance*, unsigned short (GameCore::Game::Instance::*)(unsigned short, char const*))@plt>
    0x2199214: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2199219: mov    rcx,QWORD PTR [rax]
    0x219921c: mov    esi,0xa5819a7c
    0x2199221: mov    rdi,rax
    0x2199224: call   QWORD PTR [rcx+0x48]
    0x2199227: mov    QWORD PTR [rsp+0x10],rax
    0x219922c: mov    rdi,QWORD PTR [r14+0xa0]
    0x2199233: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x2199238: mov    rdi,rax
    0x219923b: call   1e17130 <GameCore::Player::Cities::GetList() const@plt>
    0x2199240: mov    rdi,rax
    0x2199243: call   1f7e3f0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::Size() const@plt>
    0x2199248: test   eax,eax
    0x219924a: je     2199878
    0x2199250: mov    rdi,QWORD PTR [r14+0xa0]
    0x2199257: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x219925c: mov    BYTE PTR [rsp+0xf],al
    0x2199260: mov    rdi,QWORD PTR [r14+0xa0]
    0x2199267: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x219926c: mov    rdi,rax
    0x219926f: call   1f00c70 <GameCore::Player::Cities::begin() const@plt>
    0x2199274: mov    QWORD PTR [rsp+0x88],rax
    0x219927c: lea    rdi,[rsp+0x88]
    0x2199284: call   1e402a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator->() const@plt>
    0x2199289: mov    rdi,rax
    0x219928c: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x2199291: mov    QWORD PTR [rsp+0x70],rax
    0x2199296: lea    rbx,[r14+0x168]
    0x219929d: mov    rdi,rbx
    0x21992a0: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x21992a5: mov    r13,rax
    0x21992a8: mov    rdi,rbx
    0x21992ab: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x21992b0: mov    rbx,rax
    0x21992b3: cmp    r13,rbx
    0x21992b6: je     2199878
    0x21992bc: mov    DWORD PTR [rsp+0x1c],0x0
    0x21992c4: mov    QWORD PTR [rsp+0x58],r15
    0x21992c9: mov    QWORD PTR [rsp+0x30],r14
    0x21992ce: mov    QWORD PTR [rsp+0x48],rbx
    0x21992d3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21992e0: mov    esi,DWORD PTR [r13+0x0]
    0x21992e4: mov    rdi,r15
    0x21992e7: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x21992ec: mov    r12,rax
    0x21992ef: test   r12,r12
    0x21992f2: je     219986b
    0x21992f8: mov    rdi,r12
    0x21992fb: call   1f73000 <GameCore::Unit::IInstance::GetAIType() const@plt>
    0x2199300: cmp    eax,0x2
    0x2199303: jl     219986b
    0x2199309: mov    rbp,r14
    0x219930c: lea    rbx,[rsp+0x80]
    0x2199314: mov    rdi,rbx
    0x2199317: mov    rsi,r12
    0x219931a: call   1e750e0 <GameCore::Unit::Instance::GetMovesRemaining() const@plt>
    0x219931f: xor    esi,esi
    0x2199321: lea    r14,[rsp+0xb0]
    0x2199329: mov    rdi,r14
    0x219932c: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2199331: mov    rdi,rbx
    0x2199334: mov    rsi,r14
    0x2199337: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x219933c: mov    cl,BYTE PTR [rsp+0xf]
    0x2199340: and    cl,al
    0x2199342: cmp    cl,0x1
    0x2199345: jne    219935c
    0x2199347: mov    rdi,r12
    0x219934a: call   1f73000 <GameCore::Unit::IInstance::GetAIType() const@plt>
    0x219934f: cmp    eax,0x4
    0x2199352: mov    r14,rbp
    0x2199355: je     2199367
    0x2199357: jmp    2199866
    0x219935c: test   al,al
    0x219935e: mov    r14,rbp
    0x2199361: je     2199866
    0x2199367: lea    rdi,[rsp+0xb0]
    0x219936f: call   1edf780 <GameCore::Utilities::WeightedVector<GameCore::PlotCoord, 1>::WeightedVector()@plt>
    0x2199374: mov    rdi,r12
    0x2199377: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x219937c: mov    rbx,rax
    0x219937f: lea    rdi,[rsp+0x20]
    0x2199384: mov    rsi,QWORD PTR [rsp+0x70]
    0x2199389: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x219938e: cmp    BYTE PTR [rsp+0xf],0x0
    0x2199393: je     219941f
    0x2199399: mov    rdi,QWORD PTR [r14+0xa0]
    0x21993a0: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x21993a5: mov    rbp,rax
    0x21993a8: mov    rdi,r12
    0x21993ab: call   1f28580 <GameCore::Unit::Instance::GetBarbarianTribeIndex() const@plt>
    0x21993b0: mov    rdi,rbp
    0x21993b3: mov    esi,eax
    0x21993b5: call   1f68b90 <GameCore::Player::Cities::Find(unsigned int) const@plt>
    0x21993ba: mov    rbp,rax
    0x21993bd: test   rbp,rbp
    0x21993c0: je     2199859
    0x21993c6: mov    rdi,rbp
    0x21993c9: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x21993ce: mov    rax,QWORD PTR [rax]
    0x21993d1: mov    QWORD PTR [rsp+0x20],rax
    0x21993d6: mov    rdi,rbp
    0x21993d9: call   1fb6920 <GameCore::City::Instance::GetCityBuildAI() const@plt>
    0x21993de: mov    rdi,rax
    0x21993e1: mov    rsi,r12
    0x21993e4: call   1f964b0 <GameCore::AI::CityBuild::DesiresGarrison(GameCore::Unit::Instance const*) const@plt>
    0x21993e9: mov    r15d,eax
    0x21993ec: test   r15b,r15b
    0x21993ef: je     2199417
    0x21993f1: mov    edx,0x1
    0x21993f6: lea    rdi,[rsp+0xb0]
    0x21993fe: lea    rsi,[rsp+0x20]
    0x2199403: call   1edb3f0 <GameCore::Utilities::WeightedVector<GameCore::PlotCoord, 1>::push_back(GameCore::PlotCoord const&, int)@plt>
    0x2199408: xor    r15b,0x1
    0x219940c: mov    al,0x1
    0x219940e: mov    DWORD PTR [rsp+0x1c],eax
    0x2199412: jmp    2199572
    0x2199417: mov    DWORD PTR [rsp+0x1c],0x0
    0x219941f: mov    eax,DWORD PTR [rsp+0x1c]
    0x2199423: and    al,0x1
    0x2199425: sete   r15b
    0x2199429: test   rbx,rbx
    0x219942c: je     2199572
    0x2199432: test   al,al
    0x2199434: jne    2199572
    0x219943a: mov    rdi,r12
    0x219943d: call   1ebee30 <GameCore::Unit::IInstance::GetLocationLayer() const@plt>
    0x2199442: mov    DWORD PTR [rsp+0x28],eax
    0x2199446: call   1eef550 <GameCore::Map::GetInstance()@plt>
    0x219944b: mov    rcx,QWORD PTR [rax]
    0x219944e: mov    rdi,rax
    0x2199451: call   QWORD PTR [rcx+0xc0]
    0x2199457: mov    QWORD PTR [rsp+0x40],rax
    0x219945c: mov    rdi,rbx
    0x219945f: call   1e47e90 <GameCore::AI::Planning::Instance::begin() const@plt>
    0x2199464: mov    rbp,rax
    0x2199467: mov    BYTE PTR [rsp+0xe],r15b
    0x219946c: mov    rdi,rbx
    0x219946f: call   1eb6950 <GameCore::AI::Planning::Instance::end() const@plt>
    0x2199474: mov    r15,rax
    0x2199477: cmp    rbp,r15
    0x219947a: je     219956d
    0x2199480: cmp    DWORD PTR [rbp+0x8],0x1
    0x2199484: jne    2199560
    0x219948a: mov    rdi,QWORD PTR [rsp+0x78]
    0x219948f: lea    rsi,[rsp+0x20]
    0x2199494: mov    rdx,rbp
    0x2199497: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x219949c: cmp    eax,0x5
    0x219949f: jg     2199560
    0x21994a5: mov    rdi,QWORD PTR [rsp+0x40]
    0x21994aa: mov    rsi,rbp
    0x21994ad: mov    edx,DWORD PTR [rsp+0x28]
    0x21994b1: call   1e3c3f0 <GameCore::Map::UnitContainer::GetUnits(GameCore::PlotCoord const&, unsigned int) const@plt>
    0x21994b6: mov    rbx,rax
    0x21994b9: mov    rax,QWORD PTR [rsp+0x30]
    0x21994be: mov    rdi,QWORD PTR [rax+0xa0]
    0x21994c5: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21994ca: mov    edi,eax
    0x21994cc: mov    rsi,rbx
    0x21994cf: call   1ecf1c0 <GameCore::Unit::Placement::HasVisibleEnemyUnit(GameCore::PlayerTypes, GameCore::Map::ComponentIDFixedVector const&)@plt>
    0x21994d4: test   al,al
    0x21994d6: jne    2199560
    0x21994dc: mov    rdi,r12
    0x21994df: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x21994e4: xor    edx,edx
    0x21994e6: mov    rdi,rax
    0x21994e9: mov    rsi,rbx
    0x21994ec: call   1f60130 <GameCore::Unit::Placement::GetFriendlyUnitsOfTypeCount(GameCore::Formation::Instance const*, GameCore::Map::ComponentIDFixedVector const&, bool)@plt>
    0x21994f1: test   eax,eax
    0x21994f3: jne    2199560
    0x21994f5: mov    rdi,QWORD PTR [rsp+0x68]
    0x21994fa: mov    rsi,rbp
    0x21994fd: call   1f9ac50 <GameCore::AI::InfluenceMap::GetInfluence(GameCore::PlotCoord const&) const@plt>
    0x2199502: xor    r14d,r14d
    0x2199505: test   eax,eax
    0x2199507: sete   r14b
    0x219950b: lea    eax,[r14+0x1]
    0x219950f: mov    DWORD PTR [rsp+0x54],eax
    0x2199513: mov    rdi,rbx
    0x2199516: call   1f28b90 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::size() const@plt>
    0x219951b: or     r14d,0x4
    0x219951f: test   eax,eax
    0x2199521: cmove  r14d,DWORD PTR [rsp+0x54]
    0x2199527: mov    rdi,QWORD PTR [rsp+0x60]
    0x219952c: mov    rsi,rbp
    0x219952f: call   1ee5be0 <GameCore::Map::Player::Visibility::Instance::IsRevealed(GameCore::PlotCoord const&) const@plt>
    0x2199534: test   al,al
    0x2199536: je     2199544
    0x2199538: mov    rdi,rbx
    0x219953b: call   1f28b90 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::size() const@plt>
    0x2199540: test   eax,eax
    0x2199542: je     2199547
    0x2199544: add    r14d,r14d
    0x2199547: lea    rdi,[rsp+0xb0]
    0x219954f: mov    rsi,rbp
    0x2199552: mov    edx,r14d
    0x2199555: call   1edb3f0 <GameCore::Utilities::WeightedVector<GameCore::PlotCoord, 1>::push_back(GameCore::PlotCoord const&, int)@plt>
    0x219955a: nop    WORD PTR [rax+rax*1+0x0]
    0x2199560: add    rbp,0x10
    0x2199564: cmp    r15,rbp
    0x2199567: jne    2199480
    0x219956d: mov    r15b,BYTE PTR [rsp+0xe]
    0x2199572: lea    rdi,[rsp+0xb0]
    0x219957a: call   1fab6c0 <GameCore::Utilities::WeightedVector<GameCore::PlotCoord, 1>::size() const@plt>
    0x219957f: test   eax,eax
    0x2199581: jle    21996bd
    0x2199587: lea    rdi,[rsp+0x38]
    0x219958c: lea    rsi,[rsp+0xb0]
    0x2199594: lea    rdx,[rsp+0xe8]
    0x219959c: lea    rcx,[rip+0xc91071]        # 2e2a614 <typeinfo name for GameCore::Message::Slot<GameCore::AI::GrandStrategic, void, GameCore::City::Instance const*, int>(GameCore::AI::GrandStrategic*, void (GameCore::AI::GrandStrategic::*)(GameCore::City::Instance const*, int))::{lambda(GameCore::City::Instance const*, int)#1}+0x3f4>
    0x21995a3: call   1ee01b0 <GameCore::Utilities::WeightedVector<GameCore::PlotCoord, 1>::ChooseAtRandom(fastdelegate::FastDelegate2<unsigned short, char const*, unsigned short>*, char const*)@plt>
    0x21995a8: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x21995ad: mov    rbx,rax
    0x21995b0: mov    rax,QWORD PTR [rbx]
    0x21995b3: mov    rbp,QWORD PTR [rax+0x68]
    0x21995b7: mov    esi,DWORD PTR [rsp+0x38]
    0x21995bb: mov    edx,DWORD PTR [rsp+0x3c]
    0x21995bf: xor    ecx,ecx
    0x21995c1: lea    r14,[rsp+0x90]
    0x21995c9: mov    rdi,r14
    0x21995cc: call   1f3e370 <GameCore::Unit::Operations::MoveTo::MakeRequest(int, int, int)@plt>
    0x21995d1: xor    ecx,ecx
    0x21995d3: mov    rdi,rbx
    0x21995d6: mov    rsi,r12
    0x21995d9: mov    rdx,r14
    0x21995dc: call   rbp
    0x21995de: mov    rdi,r14
    0x21995e1: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x21995e6: cmp    QWORD PTR [rsp+0x10],0x0
    0x21995ec: je     219983a
    0x21995f2: mov    rdi,QWORD PTR [rsp+0x10]
    0x21995f7: mov    rax,QWORD PTR [rdi]
    0x21995fa: call   QWORD PTR [rax+0x38]
    0x21995fd: test   al,al
    0x21995ff: je     219983a
    0x2199605: mov    rax,QWORD PTR [rsp+0x10]
    0x219960a: mov    rax,QWORD PTR [rax]
    0x219960d: mov    rax,QWORD PTR [rax+0x10]
    0x2199611: mov    QWORD PTR [rsp+0x28],rax
    0x2199616: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x219961b: mov    rdi,rax
    0x219961e: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2199623: mov    DWORD PTR [rsp+0x40],eax
    0x2199627: mov    rax,QWORD PTR [rsp+0x30]
    0x219962c: mov    rdi,QWORD PTR [rax+0xa0]
    0x2199633: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2199638: mov    r14d,eax
    0x219963b: test   r15b,r15b
    0x219963e: lea    rbx,[rip+0xc96455]        # 2e2fa9a <typeinfo name for GameCore::AI::SiteEvaluationJob+0x1ea>
    0x2199645: lea    rax,[rip+0xc612ab]        # 2dfa8f7 <_fini+0x923>
    0x219964c: cmovne rbx,rax
    0x2199650: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2199655: mov    rbp,rax
    0x2199658: mov    rdi,r12
    0x219965b: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x2199660: mov    rdi,rbp
    0x2199663: mov    esi,eax
    0x2199665: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x219966a: mov    rdi,rax
    0x219966d: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x2199672: mov    r15,rax
    0x2199675: mov    rdi,r12
    0x2199678: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x219967d: mov    ebp,eax
    0x219967f: mov    r10d,DWORD PTR [rsp+0x38]
    0x2199684: mov    r11d,DWORD PTR [rsp+0x3c]
    0x2199689: sub    rsp,0x8
    0x219968d: mov    eax,0x0
    0x2199692: mov    rdi,QWORD PTR [rsp+0x18]
    0x2199697: lea    rsi,[rip+0xc90c8e]        # 2e2a32c <typeinfo name for GameCore::Message::Slot<GameCore::AI::GrandStrategic, void, GameCore::City::Instance const*, int>(GameCore::AI::GrandStrategic*, void (GameCore::AI::GrandStrategic::*)(GameCore::City::Instance const*, int))::{lambda(GameCore::City::Instance const*, int)#1}+0x10c>
    0x219969e: mov    edx,DWORD PTR [rsp+0x48]
    0x21996a2: mov    ecx,r14d
    0x21996a5: mov    r8,rbx
    0x21996a8: mov    r9,r15
    0x21996ab: push   r11
    0x21996ad: push   r10
    0x21996af: push   rbp
    0x21996b0: call   QWORD PTR [rsp+0x48]
    0x21996b4: add    rsp,0x20
    0x21996b8: jmp    219983a
    0x21996bd: mov    QWORD PTR [rsp+0x120],0x0
    0x21996c9: mov    edx,0x3
    0x21996ce: xor    ecx,ecx
    0x21996d0: mov    rdi,r12
    0x21996d3: lea    rsi,[rsp+0x20]
    0x21996d8: lea    rbx,[rsp+0x100]
    0x21996e0: mov    r8,rbx
    0x21996e3: call   1fa2940 <GameCore::Unit::Placement::FindAlternateLocation(GameCore::Unit::Instance const*, GameCore::PlotCoord const&, int, bool, std::__1::function<bool (GameCore::Map::Plot::Instance const*, GameCore::Unit::Instance const*, GameCore::Definition::Unit const*)>)@plt>
    0x21996e8: mov    rbp,rax
    0x21996eb: mov    rdi,rbx
    0x21996ee: call   1f89d70 <std::__1::function<bool (GameCore::Map::Plot::Instance const*, GameCore::Unit::Instance const*, GameCore::Definition::Unit const*)>::~function()@plt>
    0x21996f3: test   rbp,rbp
    0x21996f6: je     2199747
    0x21996f8: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x21996fd: mov    rbx,rax
    0x2199700: mov    rax,QWORD PTR [rbx]
    0x2199703: mov    r15,QWORD PTR [rax+0x68]
    0x2199707: mov    rdi,rbp
    0x219970a: call   1fb8a58 <GameCore::Map::Plot::Instance::GetX() const@plt>
    0x219970f: mov    r14d,eax
    0x2199712: mov    rdi,rbp
    0x2199715: call   1fb8910 <GameCore::Map::Plot::Instance::GetY() const@plt>
    0x219971a: mov    ecx,0x1000
    0x219971f: lea    rbp,[rsp+0x90]
    0x2199727: mov    rdi,rbp
    0x219972a: mov    esi,r14d
    0x219972d: mov    edx,eax
    0x219972f: call   1f3e370 <GameCore::Unit::Operations::MoveTo::MakeRequest(int, int, int)@plt>
    0x2199734: xor    ecx,ecx
    0x2199736: mov    rdi,rbx
    0x2199739: mov    rsi,r12
    0x219973c: mov    rdx,rbp
    0x219973f: call   r15
    0x2199742: mov    rdi,rbp
    0x2199745: jmp    2199776
    0x2199747: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x219974c: mov    rbx,rax
    0x219974f: mov    rax,QWORD PTR [rbx]
    0x2199752: mov    rbp,QWORD PTR [rax+0x68]
    0x2199756: lea    r14,[rsp+0x90]
    0x219975e: mov    rdi,r14
    0x2199761: call   1f2afd0 <GameCore::Unit::Operations::Fortify::MakeRequest()@plt>
    0x2199766: xor    ecx,ecx
    0x2199768: mov    rdi,rbx
    0x219976b: mov    rsi,r12
    0x219976e: mov    rdx,r14
    0x2199771: call   rbp
    0x2199773: mov    rdi,r14
    0x2199776: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x219977b: cmp    QWORD PTR [rsp+0x10],0x0
    0x2199781: je     219983a
    0x2199787: mov    rdi,QWORD PTR [rsp+0x10]
    0x219978c: mov    rax,QWORD PTR [rdi]
    0x219978f: call   QWORD PTR [rax+0x38]
    0x2199792: test   al,al
    0x2199794: je     219983a
    0x219979a: mov    rax,QWORD PTR [rsp+0x10]
    0x219979f: mov    rax,QWORD PTR [rax]
    0x21997a2: mov    rax,QWORD PTR [rax+0x10]
    0x21997a6: mov    QWORD PTR [rsp+0x28],rax
    0x21997ab: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x21997b0: mov    rdi,rax
    0x21997b3: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x21997b8: mov    r14d,eax
    0x21997bb: mov    rax,QWORD PTR [rsp+0x30]
    0x21997c0: mov    rdi,QWORD PTR [rax+0xa0]
    0x21997c7: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21997cc: mov    r15d,eax
    0x21997cf: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x21997d4: mov    rbx,rax
    0x21997d7: mov    rdi,r12
    0x21997da: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x21997df: mov    rdi,rbx
    0x21997e2: mov    esi,eax
    0x21997e4: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x21997e9: mov    rdi,rax
    0x21997ec: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x21997f1: mov    rbx,rax
    0x21997f4: mov    rdi,r12
    0x21997f7: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x21997fc: mov    ebp,eax
    0x21997fe: mov    r10d,DWORD PTR [rsp+0x20]
    0x2199803: mov    r11d,DWORD PTR [rsp+0x24]
    0x2199808: sub    rsp,0x8
    0x219980c: mov    eax,0x0
    0x2199811: mov    rdi,QWORD PTR [rsp+0x18]
    0x2199816: lea    rsi,[rip+0xc90b0f]        # 2e2a32c <typeinfo name for GameCore::Message::Slot<GameCore::AI::GrandStrategic, void, GameCore::City::Instance const*, int>(GameCore::AI::GrandStrategic*, void (GameCore::AI::GrandStrategic::*)(GameCore::City::Instance const*, int))::{lambda(GameCore::City::Instance const*, int)#1}+0x10c>
    0x219981d: mov    edx,r14d
    0x2199820: mov    ecx,r15d
    0x2199823: lea    r8,[rip+0xc96279]        # 2e2faa3 <typeinfo name for GameCore::AI::SiteEvaluationJob+0x1f3>
    0x219982a: mov    r9,rbx
    0x219982d: push   r11
    0x219982f: push   r10
    0x2199831: push   rbp
    0x2199832: call   QWORD PTR [rsp+0x48]
    0x2199836: add    rsp,0x20
    0x219983a: mov    rdi,r12
    0x219983d: call   1e3c890 <GameCore::Unit::Instance::FinishMoves()@plt>
    0x2199842: mov    r14,QWORD PTR [rsp+0x30]
    0x2199847: mov    r15,QWORD PTR [rsp+0x58]
    0x219984c: mov    esi,0x1
    0x2199851: mov    rdi,r12
    0x2199854: call   1f0b140 <GameCore::Unit::Instance::SetProcessedTurn(bool)@plt>
    0x2199859: lea    rdi,[rsp+0xb0]
    0x2199861: call   1e8e1f0 <GameCore::Utilities::WeightedVector<GameCore::PlotCoord, 1>::~WeightedVector()@plt>
    0x2199866: mov    rbx,QWORD PTR [rsp+0x48]
    0x219986b: add    r13,0x4
    0x219986f: cmp    r13,rbx
    0x2199872: jne    21992e0
    0x2199878: add    rsp,0x138
    0x219987f: pop    rbx
    0x2199880: pop    r12
    0x2199882: pop    r13
    0x2199884: pop    r14
    0x2199886: pop    r15
    0x2199888: pop    rbp
    0x2199889: ret
    0x219988a: mov    rbx,rax
    0x219988d: jmp    21998b5
    0x219988f: jmp    21998d2
    0x2199891: mov    rbx,rax
    0x2199894: jmp    21998b5
    0x2199896: jmp    21998d2
    0x2199898: mov    rbx,rax
    0x219989b: lea    rdi,[rsp+0x100]
    0x21998a3: call   1f89d70 <std::__1::function<bool (GameCore::Map::Plot::Instance const*, GameCore::Unit::Instance const*, GameCore::Definition::Unit const*)>::~function()@plt>
    0x21998a8: jmp    21998d5
    0x21998aa: jmp    21998d2
    0x21998ac: jmp    21998d2
    0x21998ae: jmp    21998d2
    0x21998b0: jmp    21998d2
    0x21998b2: mov    rbx,rax
    0x21998b5: lea    rdi,[rsp+0x90]
    0x21998bd: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x21998c2: jmp    21998d5
    0x21998c4: jmp    21998d2
    0x21998c6: jmp    21998d2
    0x21998c8: jmp    21998d2
    0x21998ca: jmp    21998d2
    0x21998cc: jmp    21998d2
    0x21998ce: jmp    21998d2
    0x21998d0: jmp    21998d2
    0x21998d2: mov    rbx,rax
    0x21998d5: lea    rdi,[rsp+0xb0]
    0x21998dd: call   1e8e1f0 <GameCore::Utilities::WeightedVector<GameCore::PlotCoord, 1>::~WeightedVector()@plt>
    0x21998e2: mov    rdi,rbx
    0x21998e5: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21991a0";
}
// XP2 pending 0x219bdc0
void GameCore::AI::Tactical::PlotZombieHordeMoves() {
    /* XP2 assembly
    0x219bdc0: push   rbp
    0x219bdc1: push   r15
    0x219bdc3: push   r14
    0x219bdc5: push   r13
    0x219bdc7: push   r12
    0x219bdc9: push   rbx
    0x219bdca: sub    rsp,0x88
    0x219bdd1: mov    rbp,rdi
    0x219bdd4: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x219bdd9: mov    rcx,QWORD PTR [rax]
    0x219bddc: mov    esi,0xa5819a7c
    0x219bde1: mov    rdi,rax
    0x219bde4: call   QWORD PTR [rcx+0x48]
    0x219bde7: mov    r15,rax
    0x219bdea: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x219bdef: mov    QWORD PTR [rsp+0x8],rax
    0x219bdf4: cmp    DWORD PTR [rbp+0x1b0],0xffffffff
    0x219bdfb: je     219c2b7
    0x219be01: mov    rdi,QWORD PTR [rbp+0xa0]
    0x219be08: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x219be0d: mov    r13,rax
    0x219be10: lea    r14,[rbp+0x168]
    0x219be17: mov    rdi,r14
    0x219be1a: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x219be1f: mov    rdi,r14
    0x219be22: mov    rbx,rax
    0x219be25: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x219be2a: mov    r14,rax
    0x219be2d: cmp    rbx,r14
    0x219be30: je     219c2b7
    0x219be36: lea    rax,[rbp+0x198]
    0x219be3d: mov    QWORD PTR [rsp+0x30],rax
    0x219be42: mov    QWORD PTR [rsp+0x18],rbp
    0x219be47: mov    QWORD PTR [rsp+0x28],r15
    0x219be4c: mov    QWORD PTR [rsp+0x40],r13
    0x219be51: mov    QWORD PTR [rsp+0x38],r14
    0x219be56: cs nop WORD PTR [rax+rax*1+0x0]
    0x219be60: mov    esi,DWORD PTR [rbx]
    0x219be62: mov    rdi,r13
    0x219be65: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x219be6a: mov    r12,rax
    0x219be6d: cmp    DWORD PTR [rbp+0x1b0],0xffffffff
    0x219be74: je     219bea0
    0x219be76: mov    rdi,r12
    0x219be79: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x219be7e: mov    esi,DWORD PTR [rbp+0x1b0]
    0x219be84: mov    edi,eax
    0x219be86: call   1f756d0 <GameCore::AI::UnitProduction::HasUnitAiType(GameCore::UnitTypes, GameCore::UnitAITypes)@plt>
    0x219be8b: test   r12,r12
    0x219be8e: je     219c2aa
    0x219be94: test   al,al
    0x219be96: jne    219bea9
    0x219be98: jmp    219c2aa
    0x219be9d: nop    DWORD PTR [rax]
    0x219bea0: test   r12,r12
    0x219bea3: je     219c2aa
    0x219bea9: mov    rdi,r12
    0x219beac: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x219beb1: test   al,al
    0x219beb3: jne    219c2aa
    0x219beb9: mov    QWORD PTR [rsp+0x48],rbx
    0x219bebe: mov    rdi,QWORD PTR [rbp+0xa0]
    0x219bec5: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x219beca: mov    rbx,rax
    0x219becd: mov    rdi,rbx
    0x219bed0: call   1f0e640 <GameCore::AI::Targets::begin() const@plt>
    0x219bed5: mov    r14,rax
    0x219bed8: mov    rdi,rbx
    0x219bedb: call   1e9b5b0 <GameCore::AI::Targets::end() const@plt>
    0x219bee0: mov    QWORD PTR [rsp+0x20],rax
    0x219bee5: cmp    r14,rax
    0x219bee8: je     219c289
    0x219beee: mov    al,0x1
    0x219bef0: mov    DWORD PTR [rsp+0x4],eax
    0x219bef4: xor    r13d,r13d
    0x219bef7: mov    DWORD PTR [rsp],0x0
    0x219befe: xor    eax,eax
    0x219bf00: mov    QWORD PTR [rsp+0x10],rax
    0x219bf05: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x219bf10: mov    eax,DWORD PTR [r14]
    0x219bf13: mov    rcx,QWORD PTR [rip+0x19781fe]        # 3b14118 <GameCore::AI::TARGET_ENEMY_COMBAT_DISTRICT-0xec784>
    0x219bf1a: cmp    eax,DWORD PTR [rcx]
    0x219bf1c: je     219bf3c
    0x219bf1e: mov    rcx,QWORD PTR [rip+0x196d09b]        # 3b08fc0 <GameCore::AI::TARGET_RELIGIOUS_UNIT-0xf78f0>
    0x219bf25: cmp    eax,DWORD PTR [rcx]
    0x219bf27: jl     219c11d
    0x219bf2d: mov    rcx,QWORD PTR [rip+0x196a414]        # 3b06348 <GameCore::AI::TARGET_HIGH_PRIORITY_UNIT-0xfa57c>
    0x219bf34: cmp    eax,DWORD PTR [rcx]
    0x219bf36: jg     219c11d
    0x219bf3c: test   BYTE PTR [rsp+0x4],0x1
    0x219bf41: jne    219bf6d
    0x219bf43: test   r13,r13
    0x219bf46: je     219bf6d
    0x219bf48: lea    rbx,[r14+0x4]
    0x219bf4c: mov    rdi,r12
    0x219bf4f: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x219bf54: mov    rdi,QWORD PTR [rsp+0x8]
    0x219bf59: mov    rsi,rbx
    0x219bf5c: mov    rdx,rax
    0x219bf5f: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x219bf64: cmp    DWORD PTR [rsp],eax
    0x219bf67: jle    219c11d
    0x219bf6d: mov    r15,r12
    0x219bf70: mov    r12,r13
    0x219bf73: lea    rbx,[r14+0x10]
    0x219bf77: mov    rdi,rbx
    0x219bf7a: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x219bf7f: mov    r13d,eax
    0x219bf82: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x219bf87: mov    rdi,rax
    0x219bf8a: mov    esi,r13d
    0x219bf8d: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x219bf92: mov    rdi,rax
    0x219bf95: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x219bf9a: mov    rbp,rax
    0x219bf9d: mov    rdi,rbx
    0x219bfa0: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x219bfa5: mov    rdi,rbp
    0x219bfa8: mov    esi,eax
    0x219bfaa: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x219bfaf: test   rax,rax
    0x219bfb2: je     219bfe0
    0x219bfb4: mov    rdi,rax
    0x219bfb7: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x219bfbc: mov    rcx,QWORD PTR [rsp+0x18]
    0x219bfc1: cmp    eax,DWORD PTR [rcx+0x1b0]
    0x219bfc7: jne    219bfe0
    0x219bfc9: mov    r13,r12
    0x219bfcc: mov    r12,r15
    0x219bfcf: jmp    219c11d
    0x219bfd4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x219bfe0: mov    rdi,r15
    0x219bfe3: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x219bfe8: mov    rbp,rax
    0x219bfeb: lea    r13,[rsp+0x50]
    0x219bff0: mov    rdi,r13
    0x219bff3: mov    rsi,rbx
    0x219bff6: call   1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    0x219bffb: mov    edx,DWORD PTR [r14]
    0x219bffe: mov    rdi,rbp
    0x219c001: mov    rsi,r13
    0x219c004: call   1f99d80 <GameCore::AI::Planning::Instance::TargetInfo(GameCore::Player::ComponentID, GameCore::AI::AiTargetType) const@plt>
    0x219c009: test   rax,rax
    0x219c00c: je     219c095
    0x219c012: test   BYTE PTR [rsp+0x10],0x1
    0x219c017: mov    r13,r12
    0x219c01a: je     219c0e9
    0x219c020: mov    eax,DWORD PTR [rax+0x18]
    0x219c023: test   eax,eax
    0x219c025: jg     219c0e9
    0x219c02b: test   r13,r13
    0x219c02e: mov    r12,r15
    0x219c031: je     219c06a
    0x219c033: mov    al,0x1
    0x219c035: mov    QWORD PTR [rsp+0x10],rax
    0x219c03a: test   BYTE PTR [rsp+0x4],0x1
    0x219c03f: je     219c11d
    0x219c045: lea    rbx,[r14+0x4]
    0x219c049: mov    rdi,r12
    0x219c04c: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x219c051: mov    rdi,QWORD PTR [rsp+0x8]
    0x219c056: mov    rsi,rbx
    0x219c059: mov    rdx,rax
    0x219c05c: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x219c061: cmp    DWORD PTR [rsp],eax
    0x219c064: jle    219c11d
    0x219c06a: lea    rbx,[r14+0x4]
    0x219c06e: mov    rdi,r12
    0x219c071: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x219c076: mov    rdi,QWORD PTR [rsp+0x8]
    0x219c07b: mov    rsi,rbx
    0x219c07e: mov    rdx,rax
    0x219c081: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x219c086: mov    DWORD PTR [rsp],eax
    0x219c089: mov    al,0x1
    0x219c08b: mov    QWORD PTR [rsp+0x10],rax
    0x219c090: jmp    219c11a
    0x219c095: mov    r13,r12
    0x219c098: test   r13,r13
    0x219c09b: mov    r12,r15
    0x219c09e: je     219c0c8
    0x219c0a0: test   BYTE PTR [rsp+0x10],0x1
    0x219c0a5: jne    219c11d
    0x219c0a7: lea    rbx,[r14+0x4]
    0x219c0ab: mov    rdi,r12
    0x219c0ae: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x219c0b3: mov    rdi,QWORD PTR [rsp+0x8]
    0x219c0b8: mov    rsi,rbx
    0x219c0bb: mov    rdx,rax
    0x219c0be: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x219c0c3: cmp    DWORD PTR [rsp],eax
    0x219c0c6: jle    219c11d
    0x219c0c8: lea    rbx,[r14+0x4]
    0x219c0cc: mov    rdi,r12
    0x219c0cf: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x219c0d4: mov    rdi,QWORD PTR [rsp+0x8]
    0x219c0d9: mov    rsi,rbx
    0x219c0dc: mov    rdx,rax
    0x219c0df: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x219c0e4: mov    DWORD PTR [rsp],eax
    0x219c0e7: jmp    219c11a
    0x219c0e9: lea    rbx,[r14+0x4]
    0x219c0ed: mov    r12,r15
    0x219c0f0: mov    rdi,r12
    0x219c0f3: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x219c0f8: mov    rdi,QWORD PTR [rsp+0x8]
    0x219c0fd: mov    rsi,rbx
    0x219c100: mov    rdx,rax
    0x219c103: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x219c108: mov    DWORD PTR [rsp],eax
    0x219c10b: mov    al,0x1
    0x219c10d: mov    QWORD PTR [rsp+0x10],rax
    0x219c112: mov    DWORD PTR [rsp+0x4],0x0
    0x219c11a: mov    r13,r14
    0x219c11d: add    r14,0x28
    0x219c121: cmp    QWORD PTR [rsp+0x20],r14
    0x219c126: jne    219bf10
    0x219c12c: test   r13,r13
    0x219c12f: je     219c289
    0x219c135: lea    rbx,[rsp+0x58]
    0x219c13a: mov    rdi,rbx
    0x219c13d: call   1ef1d60 <GameCore::AI::TacticalUnit::TacticalUnit()@plt>
    0x219c142: mov    rdi,r12
    0x219c145: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x219c14a: mov    rdi,rbx
    0x219c14d: mov    esi,eax
    0x219c14f: call   1f11390 <GameCore::AI::TacticalUnit::SetID(int)@plt>
    0x219c154: mov    rdi,r12
    0x219c157: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x219c15c: mov    rdi,rbx
    0x219c15f: mov    esi,eax
    0x219c161: call   1e7b280 <GameCore::AI::TacticalUnit::SetUnitType(GameCore::UnitTypes)@plt>
    0x219c166: mov    rdi,QWORD PTR [rsp+0x8]
    0x219c16b: mov    rax,QWORD PTR [rdi]
    0x219c16e: lea    r14,[r13+0x4]
    0x219c172: mov    rsi,r14
    0x219c175: call   QWORD PTR [rax+0x78]
    0x219c178: mov    rdi,rbx
    0x219c17b: mov    rsi,rax
    0x219c17e: call   1e625d0 <GameCore::AI::TacticalUnit::SetTarget(GameCore::Map::Plot::Instance const*)@plt>
    0x219c183: mov    rdi,QWORD PTR [rsp+0x30]
    0x219c188: mov    rsi,rbx
    0x219c18b: call   1f4b590 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::TacticalUnit const&)@plt>
    0x219c190: mov    rbx,QWORD PTR [rsp+0x28]
    0x219c195: test   rbx,rbx
    0x219c198: je     219c266
    0x219c19e: mov    rax,QWORD PTR [rbx]
    0x219c1a1: mov    rdi,rbx
    0x219c1a4: call   QWORD PTR [rax+0x38]
    0x219c1a7: test   al,al
    0x219c1a9: je     219c266
    0x219c1af: mov    rax,QWORD PTR [rbx]
    0x219c1b2: mov    rax,QWORD PTR [rax+0x10]
    0x219c1b6: mov    QWORD PTR [rsp+0x20],rax
    0x219c1bb: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x219c1c0: mov    rdi,rax
    0x219c1c3: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x219c1c8: mov    DWORD PTR [rsp+0x4],eax
    0x219c1cc: mov    rax,QWORD PTR [rsp+0x18]
    0x219c1d1: mov    rdi,QWORD PTR [rax+0xa0]
    0x219c1d8: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x219c1dd: mov    DWORD PTR [rsp],eax
    0x219c1e0: mov    rdi,r13
    0x219c1e3: call   1e02a70 <GameCore::AI::Targets::TargetName(GameCore::AI::AiTargetType const&)@plt>
    0x219c1e8: mov    r15,rax
    0x219c1eb: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x219c1f0: mov    rbp,rax
    0x219c1f3: mov    rdi,r12
    0x219c1f6: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x219c1fb: mov    rdi,rbp
    0x219c1fe: mov    esi,eax
    0x219c200: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x219c205: mov    rdi,rax
    0x219c208: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x219c20d: mov    rbp,r13
    0x219c210: mov    r13,rax
    0x219c213: mov    rdi,r12
    0x219c216: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x219c21b: mov    r10d,eax
    0x219c21e: mov    r11d,DWORD PTR [rbp+0x4]
    0x219c222: mov    ebx,DWORD PTR [rbp+0x8]
    0x219c225: sub    rsp,0x8
    0x219c229: mov    eax,0x0
    0x219c22e: mov    rdi,QWORD PTR [rsp+0x30]
    0x219c233: lea    rsi,[rip+0xc9373c]        # 2e2f976 <typeinfo name for GameCore::AI::SiteEvaluationJob+0xc6>
    0x219c23a: mov    edx,DWORD PTR [rsp+0xc]
    0x219c23e: mov    ecx,DWORD PTR [rsp+0x8]
    0x219c242: lea    r8,[rip+0xc9386e]        # 2e2fab7 <typeinfo name for GameCore::AI::SiteEvaluationJob+0x207>
    0x219c249: mov    r9,r15
    0x219c24c: push   rbx
    0x219c24d: push   r11
    0x219c24f: push   r10
    0x219c251: push   r13
    0x219c253: mov    r13,rbp
    0x219c256: lea    rbp,[rip+0xdef6fa]        # 2f8b957 <typeinfo name for GameCore::WorldBuilder::Map::PlotFeatureHandler+0x407>
    0x219c25d: push   rbp
    0x219c25e: call   QWORD PTR [rsp+0x50]
    0x219c262: add    rsp,0x30
    0x219c266: mov    rdi,QWORD PTR [rsp+0x8]
    0x219c26b: mov    rax,QWORD PTR [rdi]
    0x219c26e: mov    rsi,r14
    0x219c271: call   QWORD PTR [rax+0x78]
    0x219c274: xor    ecx,ecx
    0x219c276: xor    r8d,r8d
    0x219c279: mov    rdi,QWORD PTR [rsp+0x18]
    0x219c27e: mov    rsi,r13
    0x219c281: mov    rdx,rax
    0x219c284: call   1eb1a70 <GameCore::AI::Tactical::ExecuteAttack(GameCore::AI::AiTarget const&, GameCore::Map::Plot::Instance const*, bool, bool)@plt>
    0x219c289: mov    esi,0x1
    0x219c28e: mov    rdi,r12
    0x219c291: call   1f0b140 <GameCore::Unit::Instance::SetProcessedTurn(bool)@plt>
    0x219c296: mov    rbp,QWORD PTR [rsp+0x18]
    0x219c29b: mov    r13,QWORD PTR [rsp+0x40]
    0x219c2a0: mov    rbx,QWORD PTR [rsp+0x48]
    0x219c2a5: mov    r14,QWORD PTR [rsp+0x38]
    0x219c2aa: add    rbx,0x4
    0x219c2ae: cmp    rbx,r14
    0x219c2b1: jne    219be60
    0x219c2b7: add    rsp,0x88
    0x219c2be: pop    rbx
    0x219c2bf: pop    r12
    0x219c2c1: pop    r13
    0x219c2c3: pop    r14
    0x219c2c5: pop    r15
    0x219c2c7: pop    rbp
    0x219c2c8: ret
    */
    throw "TODO: reconstruct 0x219bdc0";
}
// XP2 pending 0x219a1e0
void GameCore::AI::Tactical::PlotAirDeployMoves() {
    /* XP2 assembly
    0x219a1e0: push   rbp
    0x219a1e1: push   r15
    0x219a1e3: push   r14
    0x219a1e5: push   r13
    0x219a1e7: push   r12
    0x219a1e9: push   rbx
    0x219a1ea: sub    rsp,0xa8
    0x219a1f1: mov    rbx,rdi
    0x219a1f4: mov    rdi,QWORD PTR [rbx+0xa0]
    0x219a1fb: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x219a200: mov    r13,rax
    0x219a203: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x219a208: mov    QWORD PTR [rsp+0x40],rax
    0x219a20d: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x219a212: mov    rcx,QWORD PTR [rax]
    0x219a215: mov    esi,0xa5819a7c
    0x219a21a: mov    rdi,rax
    0x219a21d: call   QWORD PTR [rcx+0x48]
    0x219a220: mov    QWORD PTR [rsp+0x20],rax
    0x219a225: mov    QWORD PTR [rsp+0x30],rbx
    0x219a22a: lea    rbp,[rbx+0x168]
    0x219a231: mov    rdi,rbp
    0x219a234: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x219a239: mov    rbx,rax
    0x219a23c: mov    rdi,rbp
    0x219a23f: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x219a244: mov    r12,rax
    0x219a247: cmp    rbx,r12
    0x219a24a: je     219a4fd
    0x219a250: mov    rbp,rsp
    0x219a253: lea    r15,[rsp+0x50]
    0x219a258: nop    DWORD PTR [rax+rax*1+0x0]
    0x219a260: mov    esi,DWORD PTR [rbx]
    0x219a262: mov    rdi,r13
    0x219a265: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x219a26a: mov    r14,rax
    0x219a26d: test   r14,r14
    0x219a270: je     219a4f0
    0x219a276: mov    rdi,r14
    0x219a279: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x219a27e: test   al,al
    0x219a280: jne    219a4f0
    0x219a286: mov    rdi,rbp
    0x219a289: mov    rsi,r14
    0x219a28c: call   1e750e0 <GameCore::Unit::Instance::GetMovesRemaining() const@plt>
    0x219a291: xor    esi,esi
    0x219a293: mov    rdi,r15
    0x219a296: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x219a29b: mov    rdi,rbp
    0x219a29e: mov    rsi,r15
    0x219a2a1: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x219a2a6: test   al,al
    0x219a2a8: je     219a4f0
    0x219a2ae: mov    rdi,r14
    0x219a2b1: call   1ed2cd0 <GameCore::Unit::Instance::GetDamage() const@plt>
    0x219a2b6: test   eax,eax
    0x219a2b8: jne    219a4f0
    0x219a2be: mov    rdi,r14
    0x219a2c1: call   1f59500 <GameCore::Unit::CInstance::GetDomain() const@plt>
    0x219a2c6: cmp    eax,0x1
    0x219a2c9: jne    219a4f0
    0x219a2cf: call   1f1d1a0 <GameCore::ObjectPairing::Manager::GetInstance()@plt>
    0x219a2d4: mov    r15,rax
    0x219a2d7: lea    rdi,[rsp+0x50]
    0x219a2dc: mov    rsi,r14
    0x219a2df: call   1f16bf0 <GameCore::Unit::IInstance::GetComponentID() const@plt>
    0x219a2e4: mov    rdi,r15
    0x219a2e7: lea    r15,[rsp+0x50]
    0x219a2ec: mov    rbp,rsp
    0x219a2ef: mov    rsi,r15
    0x219a2f2: call   1e96e10 <GameCore::ObjectPairing::Manager::GetParent(GameCore::Player::ComponentID const&) const@plt>
    0x219a2f7: mov    rdi,rax
    0x219a2fa: call   1e1d680 <GameCore::Player::ComponentID::IsInvalid() const@plt>
    0x219a2ff: test   al,al
    0x219a301: jne    219a4f0
    0x219a307: mov    rdi,r14
    0x219a30a: call   1f29750 <GameCore::Unit::IInstance::GetDefinition() const@plt>
    0x219a30f: mov    rdi,rax
    0x219a312: call   1f61e90 <GameCore::Definition::Unit::GetPromotionClass() const@plt>
    0x219a317: mov    rdi,rax
    0x219a31a: lea    rsi,[rip+0xc957df]        # 2e2fb00 <typeinfo name for GameCore::AI::SiteEvaluationJob+0x250>
    0x219a321: call   1fb52f0 <strcmp@plt>
    0x219a326: test   eax,eax
    0x219a328: je     219a4f0
    0x219a32e: mov    rax,QWORD PTR [rsp+0x30]
    0x219a333: mov    rdi,QWORD PTR [rax+0xa0]
    0x219a33a: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x219a33f: mov    DWORD PTR [rsp+0x18],eax
    0x219a343: lea    rbp,[rsp+0x8]
    0x219a348: mov    rdi,rbp
    0x219a34b: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x219a350: mov    rdi,r14
    0x219a353: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x219a358: mov    QWORD PTR [rsp+0x10],rax
    0x219a35d: mov    rdi,r14
    0x219a360: call   1ec2d60 <GameCore::Unit::Instance::GetRange() const@plt>
    0x219a365: mov    r15d,eax
    0x219a368: lea    rbp,[rsp+0x70]
    0x219a36d: mov    rdi,rbp
    0x219a370: mov    esi,DWORD PTR [rsp+0x18]
    0x219a374: lea    rdx,[rsp+0x8]
    0x219a379: call   21a0930 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::function<GameCore::AI::Tactical::PlotAirDeployMoves()::$_4, void>(GameCore::AI::Tactical::PlotAirDeployMoves()::$_4)>
    0x219a37e: mov    rdi,QWORD PTR [rsp+0x40]
    0x219a383: mov    rsi,QWORD PTR [rsp+0x10]
    0x219a388: mov    edx,r15d
    0x219a38b: mov    rcx,rbp
    0x219a38e: call   1f7fbd0 <GameCore::Map::IInstance::IterateNeighbors(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<void (GameCore::Map::Plot::Instance const*)>) const@plt>
    0x219a393: mov    rdi,rbp
    0x219a396: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x219a39b: lea    rdi,[rsp+0x8]
    0x219a3a0: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x219a3a5: test   al,al
    0x219a3a7: mov    rbp,rsp
    0x219a3aa: lea    r15,[rsp+0x50]
    0x219a3af: je     219a4f0
    0x219a3b5: cmp    QWORD PTR [rsp+0x20],0x0
    0x219a3bb: je     219a487
    0x219a3c1: mov    rdi,QWORD PTR [rsp+0x20]
    0x219a3c6: mov    rax,QWORD PTR [rdi]
    0x219a3c9: call   QWORD PTR [rax+0x38]
    0x219a3cc: test   al,al
    0x219a3ce: je     219a487
    0x219a3d4: mov    rbp,QWORD PTR [rsp+0x20]
    0x219a3d9: mov    rax,QWORD PTR [rbp+0x0]
    0x219a3dd: mov    rax,QWORD PTR [rax+0x10]
    0x219a3e1: mov    QWORD PTR [rsp+0x18],rax
    0x219a3e6: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x219a3eb: mov    rdi,rax
    0x219a3ee: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x219a3f3: mov    DWORD PTR [rsp+0x10],eax
    0x219a3f7: mov    rax,QWORD PTR [rsp+0x30]
    0x219a3fc: mov    rdi,QWORD PTR [rax+0xa0]
    0x219a403: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x219a408: mov    DWORD PTR [rsp+0x2c],eax
    0x219a40c: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x219a411: mov    r15,rax
    0x219a414: mov    rdi,r14
    0x219a417: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x219a41c: mov    rdi,r15
    0x219a41f: mov    esi,eax
    0x219a421: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x219a426: mov    rdi,rax
    0x219a429: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x219a42e: mov    r15,rax
    0x219a431: mov    rdi,r14
    0x219a434: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x219a439: mov    QWORD PTR [rsp+0x38],rax
    0x219a43e: mov    r11d,DWORD PTR [rsp+0x8]
    0x219a443: mov    r10d,DWORD PTR [rsp+0xc]
    0x219a448: sub    rsp,0x8
    0x219a44c: mov    eax,0x0
    0x219a451: mov    rdi,rbp
    0x219a454: lea    rsi,[rip+0xc8fed1]        # 2e2a32c <typeinfo name for GameCore::Message::Slot<GameCore::AI::GrandStrategic, void, GameCore::City::Instance const*, int>(GameCore::AI::GrandStrategic*, void (GameCore::AI::GrandStrategic::*)(GameCore::City::Instance const*, int))::{lambda(GameCore::City::Instance const*, int)#1}+0x10c>
    0x219a45b: mov    edx,DWORD PTR [rsp+0x18]
    0x219a45f: mov    ecx,DWORD PTR [rsp+0x34]
    0x219a463: lea    r8,[rip+0xc9568a]        # 2e2faf4 <typeinfo name for GameCore::AI::SiteEvaluationJob+0x244>
    0x219a46a: mov    r9,r15
    0x219a46d: lea    r15,[rsp+0x58]
    0x219a472: lea    rbp,[rsp+0x8]
    0x219a477: push   r10
    0x219a479: push   r11
    0x219a47b: push   QWORD PTR [rsp+0x50]
    0x219a47f: call   QWORD PTR [rsp+0x38]
    0x219a483: add    rsp,0x20
    0x219a487: mov    rdi,r15
    0x219a48a: call   1eb4ce0 <GameCore::Unit::Operations::Request::Request()@plt>
    0x219a48f: lea    rax,[rsp+0x48]
    0x219a494: mov    rdi,rax
    0x219a497: lea    rsi,[rsp+0x8]
    0x219a49c: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x219a4a1: lea    rdi,[rsp+0x48]
    0x219a4a6: mov    rsi,r15
    0x219a4a9: call   1e34e50 <GameCore::Unit::Operations::Deploy::MakeRequest(GameCore::PlotCoord, GameCore::Unit::Operations::Request*)@plt>
    0x219a4ae: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x219a4b3: mov    r8,QWORD PTR [rax]
    0x219a4b6: xor    ecx,ecx
    0x219a4b8: mov    rdi,rax
    0x219a4bb: mov    rsi,r14
    0x219a4be: mov    rdx,r15
    0x219a4c1: call   QWORD PTR [r8+0x68]
    0x219a4c5: mov    rdi,r14
    0x219a4c8: call   1e3c890 <GameCore::Unit::Instance::FinishMoves()@plt>
    0x219a4cd: mov    esi,0x1
    0x219a4d2: mov    rdi,r14
    0x219a4d5: call   1f0b140 <GameCore::Unit::Instance::SetProcessedTurn(bool)@plt>
    0x219a4da: mov    rdi,r15
    0x219a4dd: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x219a4e2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x219a4f0: add    rbx,0x4
    0x219a4f4: cmp    r12,rbx
    0x219a4f7: jne    219a260
    0x219a4fd: add    rsp,0xa8
    0x219a504: pop    rbx
    0x219a505: pop    r12
    0x219a507: pop    r13
    0x219a509: pop    r14
    0x219a50b: pop    r15
    0x219a50d: pop    rbp
    0x219a50e: ret
    0x219a50f: mov    rbx,rax
    0x219a512: lea    rdi,[rsp+0x70]
    0x219a517: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x219a51c: jmp    219a52b
    0x219a51e: mov    rbx,rax
    0x219a521: lea    rdi,[rsp+0x50]
    0x219a526: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x219a52b: mov    rdi,rbx
    0x219a52e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x219a1e0";
}
// XP2 pending 0x219a540
void GameCore::AI::Tactical::PlotAirRebaseMoves() {
    /* XP2 assembly
    0x219a540: push   rbp
    0x219a541: push   r15
    0x219a543: push   r14
    0x219a545: push   r13
    0x219a547: push   r12
    0x219a549: push   rbx
    0x219a54a: sub    rsp,0xc8
    0x219a551: mov    rbx,rdi
    0x219a554: mov    rdi,QWORD PTR [rbx+0xa0]
    0x219a55b: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x219a560: mov    r13,rax
    0x219a563: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x219a568: mov    QWORD PTR [rsp+0x48],rax
    0x219a56d: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x219a572: mov    rcx,QWORD PTR [rax]
    0x219a575: mov    esi,0xa5819a7c
    0x219a57a: mov    rdi,rax
    0x219a57d: call   QWORD PTR [rcx+0x48]
    0x219a580: mov    QWORD PTR [rsp+0x20],rax
    0x219a585: mov    QWORD PTR [rsp+0x40],rbx
    0x219a58a: lea    rbp,[rbx+0x168]
    0x219a591: mov    rdi,rbp
    0x219a594: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x219a599: mov    rbx,rax
    0x219a59c: mov    rdi,rbp
    0x219a59f: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x219a5a4: mov    rbp,rax
    0x219a5a7: cmp    rbx,rbp
    0x219a5aa: jne    219a5cd
    0x219a5ac: jmp    219ab42
    0x219a5b1: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x219a5c0: add    rbx,0x4
    0x219a5c4: cmp    rbx,rbp
    0x219a5c7: je     219ab42
    0x219a5cd: mov    esi,DWORD PTR [rbx]
    0x219a5cf: mov    rdi,r13
    0x219a5d2: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x219a5d7: mov    r15,rax
    0x219a5da: test   r15,r15
    0x219a5dd: je     219a5c0
    0x219a5df: mov    rdi,r15
    0x219a5e2: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x219a5e7: test   al,al
    0x219a5e9: jne    219a5c0
    0x219a5eb: mov    rdi,r15
    0x219a5ee: call   1f59500 <GameCore::Unit::CInstance::GetDomain() const@plt>
    0x219a5f3: cmp    eax,0x1
    0x219a5f6: jne    219a5c0
    0x219a5f8: lea    r12,[rsp+0xa0]
    0x219a600: mov    rdi,r12
    0x219a603: mov    rsi,r15
    0x219a606: call   1e750e0 <GameCore::Unit::Instance::GetMovesRemaining() const@plt>
    0x219a60b: xor    esi,esi
    0x219a60d: lea    r14,[rsp+0xa8]
    0x219a615: mov    rdi,r14
    0x219a618: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x219a61d: mov    rdi,r12
    0x219a620: lea    r12,[rsp+0x28]
    0x219a625: mov    rsi,r14
    0x219a628: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x219a62d: test   al,al
    0x219a62f: je     219a5c0
    0x219a631: mov    QWORD PTR [rsp+0x70],rbp
    0x219a636: lea    rdi,[rsp+0x10]
    0x219a63b: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x219a640: mov    rdi,r15
    0x219a643: call   1ed2cd0 <GameCore::Unit::Instance::GetDamage() const@plt>
    0x219a648: mov    r14d,eax
    0x219a64b: mov    rdi,r15
    0x219a64e: call   1f5a5b0 <GameCore::Unit::Instance::GetMaxDamage() const@plt>
    0x219a653: mov    DWORD PTR [rsp+0x54],eax
    0x219a657: lea    rbp,[rsp+0xa8]
    0x219a65f: mov    rdi,rbp
    0x219a662: call   1e1fb00 <eastl::vector<unsigned int, eastl::allocator>::vector()@plt>
    0x219a667: mov    esi,0x40
    0x219a66c: mov    rdi,rbp
    0x219a66f: call   1f03690 <eastl::vector<unsigned int, eastl::allocator>::reserve(unsigned int)@plt>
    0x219a674: call   1ed6780 <GameCore::Rules::Movement::Get()@plt>
    0x219a679: mov    rbp,rax
    0x219a67c: mov    rdi,r15
    0x219a67f: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x219a684: mov    rdi,rbp
    0x219a687: mov    rsi,r15
    0x219a68a: mov    rdx,rax
    0x219a68d: lea    rcx,[rsp+0xa8]
    0x219a695: call   1f1fc70 <GameCore::Rules::Movement::Instance::GetReBaseLocations(GameCore::Unit::Instance const*, GameCore::Map::Plot::Instance const*, eastl::vector<unsigned int, eastl::allocator>&)@plt>
    0x219a69a: mov    DWORD PTR [rsp+0x50],r14d
    0x219a69f: lea    rbp,[rsp+0xa8]
    0x219a6a7: mov    rdi,rbp
    0x219a6aa: call   1e275e0 <eastl::vector<unsigned int, eastl::allocator>::begin()@plt>
    0x219a6af: mov    r14,rax
    0x219a6b2: mov    rdi,rbp
    0x219a6b5: call   1ef15f0 <eastl::vector<unsigned int, eastl::allocator>::end()@plt>
    0x219a6ba: mov    QWORD PTR [rsp+0x38],rax
    0x219a6bf: cmp    r14,rax
    0x219a6c2: lea    rbp,[rsp+0x78]
    0x219a6c7: je     219a9bf
    0x219a6cd: mov    DWORD PTR [rsp+0xc],0xffffffff
    0x219a6d5: mov    rdi,QWORD PTR [rsp+0x48]
    0x219a6da: mov    rax,QWORD PTR [rdi]
    0x219a6dd: mov    esi,DWORD PTR [r14]
    0x219a6e0: call   QWORD PTR [rax+0x48]
    0x219a6e3: mov    rcx,QWORD PTR [rax]
    0x219a6e6: mov    QWORD PTR [rsp+0x18],rax
    0x219a6eb: mov    rdi,rax
    0x219a6ee: call   QWORD PTR [rcx+0x38]
    0x219a6f1: mov    rdi,rbp
    0x219a6f4: mov    rsi,rax
    0x219a6f7: call   1edf4d0 <GameCore::Map::Plot::CityAttributes::GetOwningCity() const@plt>
    0x219a6fc: mov    rdi,rbp
    0x219a6ff: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x219a704: test   al,al
    0x219a706: je     219a9b0
    0x219a70c: mov    rdi,rbp
    0x219a70f: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x219a714: test   rax,rax
    0x219a717: je     219a9b0
    0x219a71d: mov    QWORD PTR [rsp+0x58],rax
    0x219a722: mov    rdi,rax
    0x219a725: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x219a72a: mov    rbp,rax
    0x219a72d: mov    QWORD PTR [rsp+0x30],r13
    0x219a732: mov    rdi,rbp
    0x219a735: call   1eb71e0 <GameCore::City::Districts::begin() const@plt>
    0x219a73a: mov    r13,rax
    0x219a73d: mov    rdi,rbp
    0x219a740: call   1e63320 <GameCore::City::Districts::end() const@plt>
    0x219a745: mov    QWORD PTR [rsp+0x68],r14
    0x219a74a: cmp    r13,rax
    0x219a74d: je     219a807
    0x219a753: mov    DWORD PTR [rsp+0x8],0x0
    0x219a75b: mov    r14,rax
    0x219a75e: call   1f1d1a0 <GameCore::ObjectPairing::Manager::GetInstance()@plt>
    0x219a763: mov    rbp,rax
    0x219a766: mov    rdi,QWORD PTR [rsp+0x58]
    0x219a76b: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x219a770: mov    edx,DWORD PTR [r13+0x0]
    0x219a774: mov    ecx,0x3
    0x219a779: mov    rdi,r12
    0x219a77c: mov    esi,eax
    0x219a77e: call   1ed06e0 <GameCore::Player::ComponentID::ComponentID(GameCore::PlayerTypes, unsigned int, GameCore::Player::ComponentID::Type)@plt>
    0x219a783: mov    rdi,rbp
    0x219a786: mov    rsi,r12
    0x219a789: call   1ef8d50 <GameCore::ObjectPairing::Manager::GetChildren(GameCore::Player::ComponentID const&) const@plt>
    0x219a78e: mov    rbp,rax
    0x219a791: mov    rdi,rbp
    0x219a794: call   1e28ea0 <eastl::vector<GameCore::Player::ComponentID, eastl::allocator>::begin() const@plt>
    0x219a799: mov    r12,rax
    0x219a79c: mov    rdi,rbp
    0x219a79f: call   1fa32c0 <eastl::vector<GameCore::Player::ComponentID, eastl::allocator>::end() const@plt>
    0x219a7a4: mov    rbp,rax
    0x219a7a7: cmp    r12,rbp
    0x219a7aa: je     219a7f0
    0x219a7ac: nop    DWORD PTR [rax+0x0]
    0x219a7b0: mov    rdi,r12
    0x219a7b3: call   1f53740 <GameCore::Player::ComponentID::GetType() const@plt>
    0x219a7b8: cmp    eax,0x1
    0x219a7bb: jne    219a7d7
    0x219a7bd: mov    rdi,r12
    0x219a7c0: call   1e34320 <GameCore::Unit::CManager::GetUnit(GameCore::Player::ComponentID const&)@plt>
    0x219a7c5: test   rax,rax
    0x219a7c8: je     219a7d7
    0x219a7ca: mov    rdi,rax
    0x219a7cd: call   1f59500 <GameCore::Unit::CInstance::GetDomain() const@plt>
    0x219a7d2: cmp    eax,0x1
    0x219a7d5: je     219a7e2
    0x219a7d7: add    r12,0x8
    0x219a7db: cmp    rbp,r12
    0x219a7de: jne    219a7b0
    0x219a7e0: jmp    219a7f0
    0x219a7e2: mov    al,0x1
    0x219a7e4: mov    DWORD PTR [rsp+0x8],eax
    0x219a7e8: nop    DWORD PTR [rax+rax*1+0x0]
    0x219a7f0: add    r13,0x4
    0x219a7f4: mov    rax,r14
    0x219a7f7: cmp    r13,rax
    0x219a7fa: lea    r12,[rsp+0x28]
    0x219a7ff: jne    219a75b
    0x219a805: jmp    219a80f
    0x219a807: mov    DWORD PTR [rsp+0x8],0x0
    0x219a80f: lea    rdi,[rip+0xc95305]        # 2e2fb1b <typeinfo name for GameCore::AI::SiteEvaluationJob+0x26b>
    0x219a816: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x219a81b: mov    edi,eax
    0x219a81d: call   1e04fc0 <GameCore::Types::GetIndex(GameCore::UnitPromotionClassTypes)@plt>
    0x219a822: mov    ebp,eax
    0x219a824: mov    rax,QWORD PTR [rsp+0x40]
    0x219a829: mov    rdi,QWORD PTR [rax+0xa0]
    0x219a830: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x219a835: mov    rdi,rax
    0x219a838: mov    esi,ebp
    0x219a83a: call   1e6a4c0 <GameCore::Player::Stats::GetNumUnitsOfPromotionClass(GameCore::UnitPromotionClassTypes) const@plt>
    0x219a83f: mov    r13d,eax
    0x219a842: mov    r14,QWORD PTR [rsp+0x68]
    0x219a847: mov    rax,QWORD PTR [rsp+0x40]
    0x219a84c: mov    rdi,QWORD PTR [rax+0xa0]
    0x219a853: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x219a858: mov    rbp,rax
    0x219a85b: mov    rdi,rbp
    0x219a85e: call   1f00c70 <GameCore::Player::Cities::begin() const@plt>
    0x219a863: mov    QWORD PTR [rsp+0x28],rax
    0x219a868: mov    rdi,rbp
    0x219a86b: call   1f27f60 <GameCore::Player::Cities::end() const@plt>
    0x219a870: mov    QWORD PTR [rsp+0x60],rax
    0x219a875: mov    rdi,r12
    0x219a878: lea    rsi,[rsp+0x60]
    0x219a87d: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x219a882: xor    ebp,ebp
    0x219a884: test   al,al
    0x219a886: je     219a8c6
    0x219a888: xor    ebp,ebp
    0x219a88a: nop    WORD PTR [rax+rax*1+0x0]
    0x219a890: mov    rdi,r12
    0x219a893: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x219a898: mov    rdi,rax
    0x219a89b: call   1fb6920 <GameCore::City::Instance::GetCityBuildAI() const@plt>
    0x219a8a0: mov    rdi,rax
    0x219a8a3: call   1e066f0 <GameCore::AI::CityBuild::IsUnderThreat() const@plt>
    0x219a8a8: movzx  eax,al
    0x219a8ab: add    ebp,eax
    0x219a8ad: mov    rdi,r12
    0x219a8b0: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x219a8b5: mov    rdi,r12
    0x219a8b8: lea    rsi,[rsp+0x60]
    0x219a8bd: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x219a8c2: test   al,al
    0x219a8c4: jne    219a890
    0x219a8c6: mov    rdi,QWORD PTR [rsp+0x58]
    0x219a8cb: call   1fb6920 <GameCore::City::Instance::GetCityBuildAI() const@plt>
    0x219a8d0: mov    rdi,rax
    0x219a8d3: call   1e066f0 <GameCore::AI::CityBuild::IsUnderThreat() const@plt>
    0x219a8d8: test   BYTE PTR [rsp+0x8],0x1
    0x219a8dd: sete   cl
    0x219a8e0: cmp    r13d,ebp
    0x219a8e3: jl     219a924
    0x219a8e5: and    cl,al
    0x219a8e7: je     219a924
    0x219a8e9: mov    rdi,r15
    0x219a8ec: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x219a8f1: mov    rcx,QWORD PTR [rax]
    0x219a8f4: mov    rdi,rax
    0x219a8f7: call   QWORD PTR [rcx+0x38]
    0x219a8fa: lea    rdi,[rsp+0x98]
    0x219a902: mov    rsi,rax
    0x219a905: call   1edf4d0 <GameCore::Map::Plot::CityAttributes::GetOwningCity() const@plt>
    0x219a90a: lea    rdi,[rsp+0x98]
    0x219a912: lea    rsi,[rsp+0x78]
    0x219a917: call   1fa6cc0 <GameCore::Player::ComponentID::operator!=(GameCore::Player::ComponentID const&) const@plt>
    0x219a91c: test   al,al
    0x219a91e: jne    219ab21
    0x219a924: cmp    DWORD PTR [rsp+0xc],0x0
    0x219a929: js     219a95c
    0x219a92b: mov    ebp,DWORD PTR [r14]
    0x219a92e: mov    rdi,r15
    0x219a931: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x219a936: mov    rdi,rax
    0x219a939: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x219a93e: mov    rdi,QWORD PTR [rsp+0x48]
    0x219a943: mov    esi,ebp
    0x219a945: mov    edx,eax
    0x219a947: call   1f6d170 <GameCore::Map::IInstance::GetPlotDistance(int, int) const@plt>
    0x219a94c: cmp    eax,DWORD PTR [rsp+0xc]
    0x219a950: mov    r13,QWORD PTR [rsp+0x30]
    0x219a955: lea    rbp,[rsp+0x78]
    0x219a95a: jge    219a9b0
    0x219a95c: mov    rdi,r12
    0x219a95f: mov    rsi,QWORD PTR [rsp+0x18]
    0x219a964: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x219a969: mov    rax,QWORD PTR [rsp+0x28]
    0x219a96e: mov    QWORD PTR [rsp+0x10],rax
    0x219a973: mov    ebp,DWORD PTR [r14]
    0x219a976: mov    rdi,r15
    0x219a979: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x219a97e: mov    rdi,rax
    0x219a981: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x219a986: mov    rdi,QWORD PTR [rsp+0x48]
    0x219a98b: mov    esi,ebp
    0x219a98d: mov    edx,eax
    0x219a98f: call   1f6d170 <GameCore::Map::IInstance::GetPlotDistance(int, int) const@plt>
    0x219a994: mov    DWORD PTR [rsp+0xc],eax
    0x219a998: mov    r13,QWORD PTR [rsp+0x30]
    0x219a99d: lea    rbp,[rsp+0x78]
    0x219a9a2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x219a9b0: add    r14,0x4
    0x219a9b4: cmp    r14,QWORD PTR [rsp+0x38]
    0x219a9b9: jne    219a6d5
    0x219a9bf: mov    eax,DWORD PTR [rsp+0x50]
    0x219a9c3: cvtsi2ss xmm0,eax
    0x219a9c7: mov    eax,DWORD PTR [rsp+0x54]
    0x219a9cb: cvtsi2ss xmm1,eax
    0x219a9cf: mulss  xmm1,DWORD PTR [rip+0xc6197d]        # 2dfc354 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xa4>
    0x219a9d7: ucomiss xmm0,xmm1
    0x219a9da: jb     219ab0a
    0x219a9e0: lea    rdi,[rsp+0x10]
    0x219a9e5: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x219a9ea: test   al,al
    0x219a9ec: je     219ab0a
    0x219a9f2: mov    r14,r13
    0x219a9f5: cmp    QWORD PTR [rsp+0x20],0x0
    0x219a9fb: je     219aab6
    0x219aa01: mov    rdi,QWORD PTR [rsp+0x20]
    0x219aa06: mov    rax,QWORD PTR [rdi]
    0x219aa09: call   QWORD PTR [rax+0x38]
    0x219aa0c: test   al,al
    0x219aa0e: je     219aab6
    0x219aa14: mov    rax,QWORD PTR [rsp+0x20]
    0x219aa19: mov    rax,QWORD PTR [rax]
    0x219aa1c: mov    rax,QWORD PTR [rax+0x10]
    0x219aa20: mov    QWORD PTR [rsp+0x38],rax
    0x219aa25: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x219aa2a: mov    rdi,rax
    0x219aa2d: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x219aa32: mov    DWORD PTR [rsp+0x18],eax
    0x219aa36: mov    rax,QWORD PTR [rsp+0x40]
    0x219aa3b: mov    rdi,QWORD PTR [rax+0xa0]
    0x219aa42: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x219aa47: mov    r12d,eax
    0x219aa4a: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x219aa4f: mov    rbp,rax
    0x219aa52: mov    rdi,r15
    0x219aa55: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x219aa5a: mov    rdi,rbp
    0x219aa5d: mov    esi,eax
    0x219aa5f: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x219aa64: mov    rdi,rax
    0x219aa67: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x219aa6c: mov    r13,rax
    0x219aa6f: mov    rdi,r15
    0x219aa72: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x219aa77: mov    ebp,eax
    0x219aa79: mov    r10d,DWORD PTR [rsp+0x10]
    0x219aa7e: mov    r11d,DWORD PTR [rsp+0x14]
    0x219aa83: sub    rsp,0x8
    0x219aa87: mov    eax,0x0
    0x219aa8c: mov    rdi,QWORD PTR [rsp+0x28]
    0x219aa91: lea    rsi,[rip+0xc8f894]        # 2e2a32c <typeinfo name for GameCore::Message::Slot<GameCore::AI::GrandStrategic, void, GameCore::City::Instance const*, int>(GameCore::AI::GrandStrategic*, void (GameCore::AI::GrandStrategic::*)(GameCore::City::Instance const*, int))::{lambda(GameCore::City::Instance const*, int)#1}+0x10c>
    0x219aa98: mov    edx,DWORD PTR [rsp+0x20]
    0x219aa9c: mov    ecx,r12d
    0x219aa9f: lea    r8,[rip+0xc95091]        # 2e2fb37 <typeinfo name for GameCore::AI::SiteEvaluationJob+0x287>
    0x219aaa6: mov    r9,r13
    0x219aaa9: push   r11
    0x219aaab: push   r10
    0x219aaad: push   rbp
    0x219aaae: call   QWORD PTR [rsp+0x58]
    0x219aab2: add    rsp,0x20
    0x219aab6: lea    rbp,[rsp+0x78]
    0x219aabb: mov    rdi,rbp
    0x219aabe: call   1eb4ce0 <GameCore::Unit::Operations::Request::Request()@plt>
    0x219aac3: lea    rdi,[rsp+0x10]
    0x219aac8: mov    rsi,rbp
    0x219aacb: call   1ea7970 <GameCore::Unit::Operations::ReBase::MakeRequest(GameCore::PlotCoord const&, GameCore::Unit::Operations::Request*)@plt>
    0x219aad0: mov    r13,r14
    0x219aad3: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x219aad8: mov    rbp,QWORD PTR [rax]
    0x219aadb: xor    ecx,ecx
    0x219aadd: mov    rdi,rax
    0x219aae0: mov    rsi,r15
    0x219aae3: lea    rdx,[rsp+0x78]
    0x219aae8: call   QWORD PTR [rbp+0x68]
    0x219aaeb: mov    rdi,r15
    0x219aaee: call   1e3c890 <GameCore::Unit::Instance::FinishMoves()@plt>
    0x219aaf3: mov    esi,0x1
    0x219aaf8: mov    rdi,r15
    0x219aafb: call   1f0b140 <GameCore::Unit::Instance::SetProcessedTurn(bool)@plt>
    0x219ab00: lea    rdi,[rsp+0x78]
    0x219ab05: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x219ab0a: lea    rdi,[rsp+0xa8]
    0x219ab12: call   1fb8dd8 <eastl::vector<unsigned int, eastl::allocator>::~vector()@plt>
    0x219ab17: mov    rbp,QWORD PTR [rsp+0x70]
    0x219ab1c: jmp    219a5c0
    0x219ab21: mov    rdi,r12
    0x219ab24: mov    rsi,QWORD PTR [rsp+0x18]
    0x219ab29: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x219ab2e: mov    rax,QWORD PTR [rsp+0x28]
    0x219ab33: mov    QWORD PTR [rsp+0x10],rax
    0x219ab38: mov    r13,QWORD PTR [rsp+0x30]
    0x219ab3d: jmp    219a9e0
    0x219ab42: add    rsp,0xc8
    0x219ab49: pop    rbx
    0x219ab4a: pop    r12
    0x219ab4c: pop    r13
    0x219ab4e: pop    r14
    0x219ab50: pop    r15
    0x219ab52: pop    rbp
    0x219ab53: ret
    0x219ab54: jmp    219ab87
    0x219ab56: jmp    219ab87
    0x219ab58: jmp    219ab87
    0x219ab5a: jmp    219ab87
    0x219ab5c: jmp    219ab87
    0x219ab5e: jmp    219ab87
    0x219ab60: jmp    219ab87
    0x219ab62: mov    rbx,rax
    0x219ab65: lea    rdi,[rsp+0x78]
    0x219ab6a: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x219ab6f: jmp    219ab8a
    0x219ab71: jmp    219ab87
    0x219ab73: jmp    219ab87
    0x219ab75: jmp    219ab87
    0x219ab77: jmp    219ab87
    0x219ab79: jmp    219ab87
    0x219ab7b: jmp    219ab87
    0x219ab7d: jmp    219ab87
    0x219ab7f: jmp    219ab87
    0x219ab81: jmp    219ab87
    0x219ab83: jmp    219ab87
    0x219ab85: jmp    219ab87
    0x219ab87: mov    rbx,rax
    0x219ab8a: lea    rdi,[rsp+0xa8]
    0x219ab92: call   1fb8dd8 <eastl::vector<unsigned int, eastl::allocator>::~vector()@plt>
    0x219ab97: mov    rdi,rbx
    0x219ab9a: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x219a540";
}
// XP2 pending 0x2199cf0
void GameCore::AI::Tactical::PlotAirAssaultMoves() {
    /* XP2 assembly
    0x2199cf0: push   rbp
    0x2199cf1: push   r15
    0x2199cf3: push   r14
    0x2199cf5: push   r13
    0x2199cf7: push   r12
    0x2199cf9: push   rbx
    0x2199cfa: sub    rsp,0x78
    0x2199cfe: mov    rbx,rdi
    0x2199d01: mov    rdi,QWORD PTR [rbx+0xa0]
    0x2199d08: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x2199d0d: mov    r14,rax
    0x2199d10: mov    rdi,QWORD PTR [rbx+0xa0]
    0x2199d17: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x2199d1c: mov    QWORD PTR [rsp+0x48],rax
    0x2199d21: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2199d26: mov    QWORD PTR [rsp+0x50],rax
    0x2199d2b: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2199d30: mov    rcx,QWORD PTR [rax]
    0x2199d33: mov    esi,0xa5819a7c
    0x2199d38: mov    rdi,rax
    0x2199d3b: call   QWORD PTR [rcx+0x48]
    0x2199d3e: mov    QWORD PTR [rsp+0x28],rax
    0x2199d43: mov    QWORD PTR [rsp+0x40],rbx
    0x2199d48: lea    rbx,[rbx+0x168]
    0x2199d4f: mov    rdi,rbx
    0x2199d52: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2199d57: mov    rbp,rax
    0x2199d5a: mov    rdi,rbx
    0x2199d5d: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2199d62: mov    r13,rax
    0x2199d65: cmp    rbp,r13
    0x2199d68: je     219a1ad
    0x2199d6e: lea    r12,[rsp+0x20]
    0x2199d73: lea    rbx,[rsp+0x58]
    0x2199d78: mov    QWORD PTR [rsp+0x38],r14
    0x2199d7d: mov    QWORD PTR [rsp+0x30],r13
    0x2199d82: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2199d90: mov    esi,DWORD PTR [rbp+0x0]
    0x2199d93: mov    rdi,r14
    0x2199d96: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x2199d9b: mov    r15,rax
    0x2199d9e: test   r15,r15
    0x2199da1: je     219a1a0
    0x2199da7: mov    rdi,r15
    0x2199daa: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x2199daf: test   al,al
    0x2199db1: jne    219a1a0
    0x2199db7: mov    rdi,r12
    0x2199dba: mov    rsi,r15
    0x2199dbd: call   1e750e0 <GameCore::Unit::Instance::GetMovesRemaining() const@plt>
    0x2199dc2: xor    esi,esi
    0x2199dc4: mov    rdi,rbx
    0x2199dc7: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2199dcc: mov    rdi,r12
    0x2199dcf: mov    rsi,rbx
    0x2199dd2: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x2199dd7: test   al,al
    0x2199dd9: je     219a1a0
    0x2199ddf: mov    rdi,r15
    0x2199de2: call   1f59500 <GameCore::Unit::CInstance::GetDomain() const@plt>
    0x2199de7: cmp    eax,0x1
    0x2199dea: jne    219a1a0
    0x2199df0: lea    rdi,[rsp+0x18]
    0x2199df5: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2199dfa: mov    rbx,QWORD PTR [rsp+0x48]
    0x2199dff: mov    rdi,rbx
    0x2199e02: call   1f0e640 <GameCore::AI::Targets::begin() const@plt>
    0x2199e07: mov    r14,rax
    0x2199e0a: mov    rdi,rbx
    0x2199e0d: call   1e9b5b0 <GameCore::AI::Targets::end() const@plt>
    0x2199e12: mov    r12,rax
    0x2199e15: cmp    r14,r12
    0x2199e18: je     219a049
    0x2199e1e: mov    DWORD PTR [rsp+0xc],0xffffffff
    0x2199e26: mov    DWORD PTR [rsp+0x10],0x0
    0x2199e2e: jmp    219a010
    0x2199e33: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2199e40: mov    eax,DWORD PTR [r14]
    0x2199e43: mov    rcx,QWORD PTR [rip+0x197a2ce]        # 3b14118 <GameCore::AI::TARGET_ENEMY_COMBAT_DISTRICT-0xec784>
    0x2199e4a: cmp    eax,DWORD PTR [rcx]
    0x2199e4c: je     2199eb0
    0x2199e4e: mov    rcx,QWORD PTR [rip+0x1970f13]        # 3b0ad68 <GameCore::AI::TARGET_ENEMY_PASSIVE_DISTRICT-0xf5b38>
    0x2199e55: cmp    eax,DWORD PTR [rcx]
    0x2199e57: je     2199eb0
    0x2199e59: mov    rcx,QWORD PTR [rip+0x196cb48]        # 3b069a8 <GameCore::AI::TARGET_ENEMY_IMPROVEMENT-0xf9f20>
    0x2199e60: cmp    eax,DWORD PTR [rcx]
    0x2199e62: jne    2199ef2
    0x2199e68: cmp    BYTE PTR [r14+0x22],0x0
    0x2199e6d: je     219a040
    0x2199e73: cmp    DWORD PTR [rsp+0x10],0x3
    0x2199e78: jge    2199fc6
    0x2199e7e: mov    rdi,r15
    0x2199e81: call   1e93350 <GameCore::Unit::Instance::GetBombardCombat() const@plt>
    0x2199e86: mov    ebx,eax
    0x2199e88: mov    rdi,r15
    0x2199e8b: call   1e0bfc0 <GameCore::Unit::Instance::GetRangedCombat() const@plt>
    0x2199e90: cmp    ebx,eax
    0x2199e92: jle    219a040
    0x2199e98: mov    rax,QWORD PTR [r14+0x4]
    0x2199e9c: mov    QWORD PTR [rsp+0x18],rax
    0x2199ea1: mov    DWORD PTR [rsp+0x10],0x3
    0x2199ea9: jmp    2199fbc
    0x2199eae: xchg   ax,ax
    0x2199eb0: cmp    BYTE PTR [r14+0x22],0x0
    0x2199eb5: je     219a040
    0x2199ebb: cmp    DWORD PTR [rsp+0x10],0x4
    0x2199ec0: jge    2199f38
    0x2199ec2: mov    rdi,r15
    0x2199ec5: call   1e93350 <GameCore::Unit::Instance::GetBombardCombat() const@plt>
    0x2199eca: mov    ebx,eax
    0x2199ecc: mov    rdi,r15
    0x2199ecf: call   1e0bfc0 <GameCore::Unit::Instance::GetRangedCombat() const@plt>
    0x2199ed4: cmp    ebx,eax
    0x2199ed6: jle    219a040
    0x2199edc: mov    rax,QWORD PTR [r14+0x4]
    0x2199ee0: mov    QWORD PTR [rsp+0x18],rax
    0x2199ee5: mov    DWORD PTR [rsp+0x10],0x4
    0x2199eed: jmp    2199fbc
    0x2199ef2: mov    rcx,QWORD PTR [rip+0x197a6d7]        # 3b145d0 <GameCore::AI::TARGET_AIR_UNIT-0xec308>
    0x2199ef9: cmp    eax,DWORD PTR [rcx]
    0x2199efb: jne    2199f61
    0x2199efd: cmp    DWORD PTR [rsp+0x10],0x2
    0x2199f02: jge    2199fe8
    0x2199f08: mov    rdi,r15
    0x2199f0b: call   1e93350 <GameCore::Unit::Instance::GetBombardCombat() const@plt>
    0x2199f10: mov    ebx,eax
    0x2199f12: mov    rdi,r15
    0x2199f15: call   1e0bfc0 <GameCore::Unit::Instance::GetRangedCombat() const@plt>
    0x2199f1a: cmp    ebx,eax
    0x2199f1c: jg     219a040
    0x2199f22: mov    rax,QWORD PTR [r14+0x4]
    0x2199f26: mov    QWORD PTR [rsp+0x18],rax
    0x2199f2b: mov    DWORD PTR [rsp+0x10],0x2
    0x2199f33: jmp    2199fbc
    0x2199f38: jne    219a040
    0x2199f3e: cmp    DWORD PTR [rsp+0xc],0x0
    0x2199f43: js     2199ec2
    0x2199f49: cmp    DWORD PTR [rsp+0xc],r13d
    0x2199f4e: jg     2199ec2
    0x2199f54: mov    DWORD PTR [rsp+0x10],0x4
    0x2199f5c: jmp    219a040
    0x2199f61: mov    rcx,QWORD PTR [rip+0x1986110]        # 3b20078 <GameCore::AI::TARGET_LOW_PRIORITY_UNIT-0xe0844>
    0x2199f68: cmp    eax,DWORD PTR [rcx]
    0x2199f6a: jl     219a040
    0x2199f70: mov    rcx,QWORD PTR [rip+0x196c3d1]        # 3b06348 <GameCore::AI::TARGET_HIGH_PRIORITY_UNIT-0xfa57c>
    0x2199f77: cmp    eax,DWORD PTR [rcx]
    0x2199f79: jg     219a040
    0x2199f7f: cmp    DWORD PTR [rsp+0x10],0x0
    0x2199f84: jle    2199fab
    0x2199f86: cmp    DWORD PTR [rsp+0x10],0x1
    0x2199f8b: jne    219a040
    0x2199f91: cmp    DWORD PTR [rsp+0xc],0x0
    0x2199f96: js     2199fab
    0x2199f98: mov    DWORD PTR [rsp+0x10],0x1
    0x2199fa0: cmp    DWORD PTR [rsp+0xc],r13d
    0x2199fa5: jle    219a040
    0x2199fab: mov    rax,QWORD PTR [r14+0x4]
    0x2199faf: mov    QWORD PTR [rsp+0x18],rax
    0x2199fb4: mov    DWORD PTR [rsp+0x10],0x1
    0x2199fbc: mov    DWORD PTR [rsp+0xc],r13d
    0x2199fc1: jmp    219a040
    0x2199fc6: jne    219a040
    0x2199fc8: cmp    DWORD PTR [rsp+0xc],0x0
    0x2199fcd: js     2199e7e
    0x2199fd3: cmp    DWORD PTR [rsp+0xc],r13d
    0x2199fd8: jg     2199e7e
    0x2199fde: mov    DWORD PTR [rsp+0x10],0x3
    0x2199fe6: jmp    219a040
    0x2199fe8: jne    219a040
    0x2199fea: cmp    DWORD PTR [rsp+0xc],0x0
    0x2199fef: js     2199f08
    0x2199ff5: cmp    DWORD PTR [rsp+0xc],r13d
    0x2199ffa: jg     2199f08
    0x219a000: mov    DWORD PTR [rsp+0x10],0x2
    0x219a008: jmp    219a040
    0x219a00a: nop    WORD PTR [rax+rax*1+0x0]
    0x219a010: lea    rbx,[r14+0x4]
    0x219a014: mov    rdi,r15
    0x219a017: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x219a01c: mov    rdi,QWORD PTR [rsp+0x50]
    0x219a021: mov    rsi,rbx
    0x219a024: mov    rdx,rax
    0x219a027: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x219a02c: mov    r13d,eax
    0x219a02f: mov    rdi,r15
    0x219a032: call   1ec2d60 <GameCore::Unit::Instance::GetRange() const@plt>
    0x219a037: cmp    r13d,eax
    0x219a03a: jle    2199e40
    0x219a040: add    r14,0x28
    0x219a044: cmp    r12,r14
    0x219a047: jne    219a010
    0x219a049: lea    rdi,[rsp+0x18]
    0x219a04e: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x219a053: test   al,al
    0x219a055: mov    r14,QWORD PTR [rsp+0x38]
    0x219a05a: mov    r13,QWORD PTR [rsp+0x30]
    0x219a05f: je     219a17b
    0x219a065: mov    r12,QWORD PTR [rsp+0x28]
    0x219a06a: test   r12,r12
    0x219a06d: je     219a12d
    0x219a073: mov    rax,QWORD PTR [r12]
    0x219a077: mov    rdi,r12
    0x219a07a: call   QWORD PTR [rax+0x38]
    0x219a07d: test   al,al
    0x219a07f: je     219a12d
    0x219a085: mov    rax,QWORD PTR [r12]
    0x219a089: mov    rax,QWORD PTR [rax+0x10]
    0x219a08d: mov    QWORD PTR [rsp+0x10],rax
    0x219a092: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x219a097: mov    rdi,rax
    0x219a09a: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x219a09f: mov    r14d,eax
    0x219a0a2: mov    rax,QWORD PTR [rsp+0x40]
    0x219a0a7: mov    rdi,QWORD PTR [rax+0xa0]
    0x219a0ae: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x219a0b3: mov    r13d,eax
    0x219a0b6: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x219a0bb: mov    rbx,rax
    0x219a0be: mov    rdi,r15
    0x219a0c1: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x219a0c6: mov    rdi,rbx
    0x219a0c9: mov    esi,eax
    0x219a0cb: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x219a0d0: mov    rdi,rax
    0x219a0d3: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x219a0d8: mov    rbx,rax
    0x219a0db: mov    rdi,r15
    0x219a0de: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x219a0e3: mov    r10d,eax
    0x219a0e6: mov    r11d,DWORD PTR [rsp+0x18]
    0x219a0eb: mov    r12d,DWORD PTR [rsp+0x1c]
    0x219a0f0: sub    rsp,0x8
    0x219a0f4: mov    eax,0x0
    0x219a0f9: mov    rdi,QWORD PTR [rsp+0x30]
    0x219a0fe: lea    rsi,[rip+0xc959c0]        # 2e2fac5 <typeinfo name for GameCore::AI::SiteEvaluationJob+0x215>
    0x219a105: mov    edx,r14d
    0x219a108: mov    r14,QWORD PTR [rsp+0x40]
    0x219a10d: mov    ecx,r13d
    0x219a110: mov    r13,QWORD PTR [rsp+0x38]
    0x219a115: lea    r8,[rip+0xc959d8]        # 2e2faf4 <typeinfo name for GameCore::AI::SiteEvaluationJob+0x244>
    0x219a11c: mov    r9,rbx
    0x219a11f: push   r12
    0x219a121: push   r11
    0x219a123: push   r10
    0x219a125: call   QWORD PTR [rsp+0x30]
    0x219a129: add    rsp,0x20
    0x219a12d: lea    rbx,[rsp+0x58]
    0x219a132: mov    rdi,rbx
    0x219a135: call   1eb4ce0 <GameCore::Unit::Operations::Request::Request()@plt>
    0x219a13a: lea    rdi,[rsp+0x18]
    0x219a13f: mov    rsi,rbx
    0x219a142: call   1e48210 <GameCore::Unit::Operations::AirAttack::MakeRequest(GameCore::PlotCoord const&, GameCore::Unit::Operations::Request*)@plt>
    0x219a147: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x219a14c: mov    r8,QWORD PTR [rax]
    0x219a14f: xor    ecx,ecx
    0x219a151: mov    rdi,rax
    0x219a154: mov    rsi,r15
    0x219a157: mov    rdx,rbx
    0x219a15a: call   QWORD PTR [r8+0x68]
    0x219a15e: mov    rdi,r15
    0x219a161: call   1e3c890 <GameCore::Unit::Instance::FinishMoves()@plt>
    0x219a166: mov    esi,0x1
    0x219a16b: mov    rdi,r15
    0x219a16e: call   1f0b140 <GameCore::Unit::Instance::SetProcessedTurn(bool)@plt>
    0x219a173: mov    rdi,rbx
    0x219a176: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x219a17b: mov    rdi,r15
    0x219a17e: call   1e3c890 <GameCore::Unit::Instance::FinishMoves()@plt>
    0x219a183: mov    esi,0x1
    0x219a188: mov    rdi,r15
    0x219a18b: call   1f0b140 <GameCore::Unit::Instance::SetProcessedTurn(bool)@plt>
    0x219a190: lea    r12,[rsp+0x20]
    0x219a195: lea    rbx,[rsp+0x58]
    0x219a19a: nop    WORD PTR [rax+rax*1+0x0]
    0x219a1a0: add    rbp,0x4
    0x219a1a4: cmp    rbp,r13
    0x219a1a7: jne    2199d90
    0x219a1ad: add    rsp,0x78
    0x219a1b1: pop    rbx
    0x219a1b2: pop    r12
    0x219a1b4: pop    r13
    0x219a1b6: pop    r14
    0x219a1b8: pop    r15
    0x219a1ba: pop    rbp
    0x219a1bb: ret
    0x219a1bc: mov    rbx,rax
    0x219a1bf: lea    rdi,[rsp+0x58]
    0x219a1c4: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x219a1c9: mov    rdi,rbx
    0x219a1cc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2199cf0";
}
// XP2 pending 0x219ca30
void GameCore::AI::Tactical::ExecuteAttack(const GameCore::AI::AiTarget & target, const GameCore::Map::Plot::Instance * plot, bool mustBeEqualAttack, bool mustSurvive) {
    /* XP2 assembly
    0x219ca30: push   rbp
    0x219ca31: push   r15
    0x219ca33: push   r14
    0x219ca35: push   r13
    0x219ca37: push   r12
    0x219ca39: push   rbx
    0x219ca3a: sub    rsp,0xb8
    0x219ca41: mov    DWORD PTR [rsp+0x3c],r8d
    0x219ca46: mov    DWORD PTR [rsp+0x38],ecx
    0x219ca4a: mov    rbp,rdx
    0x219ca4d: mov    r14,rsi
    0x219ca50: mov    rbx,rdi
    0x219ca53: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x219ca58: mov    QWORD PTR [rsp+0x28],rax
    0x219ca5d: mov    rdi,QWORD PTR [rbx+0xa0]
    0x219ca64: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x219ca69: mov    QWORD PTR [rsp+0x8],rax
    0x219ca6e: lea    r15,[rsp+0x40]
    0x219ca73: mov    rdi,r15
    0x219ca76: mov    QWORD PTR [rsp+0x18],rbp
    0x219ca7b: mov    rsi,rbp
    0x219ca7e: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x219ca83: mov    rdi,QWORD PTR [rbx+0xa0]
    0x219ca8a: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x219ca8f: mov    esi,0xffffffff
    0x219ca94: xor    ecx,ecx
    0x219ca96: xor    r8d,r8d
    0x219ca99: mov    rdi,r15
    0x219ca9c: mov    edx,eax
    0x219ca9e: call   1ee2ad0 <GameCore::Combat::Manager::GetBestDefender(GameCore::PlotCoord const&, GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Unit::Instance const*, unsigned int)@plt>
    0x219caa3: mov    BYTE PTR [rsp+0x7],0x1
    0x219caa8: test   rax,rax
    0x219caab: jne    219cabe
    0x219caad: mov    eax,DWORD PTR [r14]
    0x219cab0: mov    rcx,QWORD PTR [rip+0x1977661]        # 3b14118 <GameCore::AI::TARGET_ENEMY_COMBAT_DISTRICT-0xec784>
    0x219cab7: cmp    eax,DWORD PTR [rcx]
    0x219cab9: sete   BYTE PTR [rsp+0x7]
    0x219cabe: mov    QWORD PTR [rsp+0x68],rbx
    0x219cac3: lea    rbp,[rbx+0x198]
    0x219caca: mov    rdi,rbp
    0x219cacd: call   1f0fe40 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x219cad2: mov    rbx,rax
    0x219cad5: mov    QWORD PTR [rsp+0x30],rbp
    0x219cada: mov    rdi,rbp
    0x219cadd: call   1f3f0a0 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x219cae2: cmp    rbx,rax
    0x219cae5: mov    rbp,QWORD PTR [rsp+0x8]
    0x219caea: je     219cc77
    0x219caf0: lea    r15,[r14+0x4]
    0x219caf4: lea    r13,[rsp+0x40]
    0x219caf9: nop    DWORD PTR [rax+0x0]
    0x219cb00: mov    rdi,rbx
    0x219cb03: call   1f1d730 <GameCore::AI::TacticalUnit::GetID() const@plt>
    0x219cb08: mov    rdi,rbp
    0x219cb0b: mov    esi,eax
    0x219cb0d: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x219cb12: mov    r12,rax
    0x219cb15: test   r12,r12
    0x219cb18: je     219cc60
    0x219cb1e: mov    rdi,r12
    0x219cb21: call   1f16830 <GameCore::Unit::Instance::CanMove() const@plt>
    0x219cb26: test   al,al
    0x219cb28: je     219cc60
    0x219cb2e: mov    eax,DWORD PTR [r14]
    0x219cb31: mov    rcx,QWORD PTR [rip+0x197f0c8]        # 3b1bc00 <GameCore::AI::TARGET_CIVILIAN-0xe4cb8>
    0x219cb38: cmp    eax,DWORD PTR [rcx]
    0x219cb3a: je     219cb52
    0x219cb3c: mov    rcx,QWORD PTR [rip+0x197170d]        # 3b0e250 <GameCore::AI::TARGET_TRADER-0xf2664>
    0x219cb43: cmp    eax,DWORD PTR [rcx]
    0x219cb45: je     219cb52
    0x219cb47: mov    rcx,QWORD PTR [rip+0x196c472]        # 3b08fc0 <GameCore::AI::TARGET_RELIGIOUS_UNIT-0xf78f0>
    0x219cb4e: cmp    eax,DWORD PTR [rcx]
    0x219cb50: jne    219cba2
    0x219cb52: mov    rdi,r12
    0x219cb55: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x219cb5a: mov    rdi,rax
    0x219cb5d: mov    rsi,r15
    0x219cb60: call   1fac980 <GameCore::TPlotCoord2<int>::operator!=(GameCore::TPlotCoord2<int> const&) const@plt>
    0x219cb65: test   al,al
    0x219cb67: je     219cba2
    0x219cb69: mov    rbp,r13
    0x219cb6c: mov    rdi,rbp
    0x219cb6f: call   1eb4ce0 <GameCore::Unit::Operations::Request::Request()@plt>
    0x219cb74: mov    rdi,r15
    0x219cb77: mov    rsi,rbp
    0x219cb7a: call   1e574e0 <GameCore::Unit::Operations::MoveTo::MakeRequest(GameCore::PlotCoord const&, GameCore::Unit::Operations::Request*)@plt>
    0x219cb7f: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x219cb84: mov    rbp,QWORD PTR [rax]
    0x219cb87: xor    ecx,ecx
    0x219cb89: mov    rdi,rax
    0x219cb8c: mov    rsi,r12
    0x219cb8f: mov    rdx,r13
    0x219cb92: call   QWORD PTR [rbp+0x68]
    0x219cb95: mov    rbp,QWORD PTR [rsp+0x8]
    0x219cb9a: mov    rdi,r13
    0x219cb9d: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x219cba2: mov    rdi,r12
    0x219cba5: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x219cbaa: mov    rdi,rax
    0x219cbad: mov    rsi,r15
    0x219cbb0: call   1f71b90 <GameCore::TPlotCoord2<int>::operator==(GameCore::TPlotCoord2<int> const&) const@plt>
    0x219cbb5: test   al,al
    0x219cbb7: je     219cc60
    0x219cbbd: mov    eax,DWORD PTR [r14]
    0x219cbc0: mov    rcx,QWORD PTR [rip+0x1971689]        # 3b0e250 <GameCore::AI::TARGET_TRADER-0xf2664>
    0x219cbc7: cmp    eax,DWORD PTR [rcx]
    0x219cbc9: jne    219cc06
    0x219cbcb: mov    rdi,r13
    0x219cbce: call   1e1c280 <GameCore::Unit::Commands::PlunderTradeRoute::MakeRequest()@plt>
    0x219cbd3: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x219cbd8: mov    rbp,QWORD PTR [rax]
    0x219cbdb: xor    ecx,ecx
    0x219cbdd: xor    r8d,r8d
    0x219cbe0: mov    rdi,rax
    0x219cbe3: mov    rsi,r12
    0x219cbe6: mov    rdx,r13
    0x219cbe9: call   QWORD PTR [rbp+0x50]
    0x219cbec: test   al,al
    0x219cbee: je     219cc4a
    0x219cbf0: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x219cbf5: mov    rcx,QWORD PTR [rax]
    0x219cbf8: mov    rdi,rax
    0x219cbfb: mov    rsi,r12
    0x219cbfe: mov    rdx,r13
    0x219cc01: call   QWORD PTR [rcx+0x60]
    0x219cc04: jmp    219cc4a
    0x219cc06: mov    rcx,QWORD PTR [rip+0x196c3b3]        # 3b08fc0 <GameCore::AI::TARGET_RELIGIOUS_UNIT-0xf78f0>
    0x219cc0d: cmp    eax,DWORD PTR [rcx]
    0x219cc0f: jne    219cc60
    0x219cc11: mov    rdi,r13
    0x219cc14: call   1f58ea0 <GameCore::Unit::Commands::CondemnHeretic::MakeRequest()@plt>
    0x219cc19: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x219cc1e: mov    rbp,QWORD PTR [rax]
    0x219cc21: xor    ecx,ecx
    0x219cc23: xor    r8d,r8d
    0x219cc26: mov    rdi,rax
    0x219cc29: mov    rsi,r12
    0x219cc2c: mov    rdx,r13
    0x219cc2f: call   QWORD PTR [rbp+0x50]
    0x219cc32: test   al,al
    0x219cc34: je     219cc4a
    0x219cc36: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x219cc3b: mov    rcx,QWORD PTR [rax]
    0x219cc3e: mov    rdi,rax
    0x219cc41: mov    rsi,r12
    0x219cc44: mov    rdx,r13
    0x219cc47: call   QWORD PTR [rcx+0x60]
    0x219cc4a: mov    rdi,r13
    0x219cc4d: call   1f27520 <GameCore::Unit::Commands::Command::~Command()@plt>
    0x219cc52: mov    rbp,QWORD PTR [rsp+0x8]
    0x219cc57: nop    WORD PTR [rax+rax*1+0x0]
    0x219cc60: add    rbx,0x30
    0x219cc64: mov    rdi,QWORD PTR [rsp+0x30]
    0x219cc69: call   1f3f0a0 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x219cc6e: cmp    rbx,rax
    0x219cc71: jne    219cb00
    0x219cc77: cmp    BYTE PTR [rsp+0x7],0x0
    0x219cc7c: mov    r13,QWORD PTR [rsp+0x28]
    0x219cc81: je     219d075
    0x219cc87: mov    rbx,QWORD PTR [rsp+0x30]
    0x219cc8c: mov    rdi,rbx
    0x219cc8f: call   1f0fe40 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x219cc94: mov    r14,rax
    0x219cc97: mov    rdi,rbx
    0x219cc9a: jmp    219cca9
    0x219cc9c: nop    DWORD PTR [rax+0x0]
    0x219cca0: add    r14,0x30
    0x219cca4: mov    rdi,QWORD PTR [rsp+0x30]
    0x219cca9: call   1f3f0a0 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x219ccae: cmp    r14,rax
    0x219ccb1: je     219d075
    0x219ccb7: mov    rdi,r14
    0x219ccba: call   1f1d730 <GameCore::AI::TacticalUnit::GetID() const@plt>
    0x219ccbf: mov    rdi,rbp
    0x219ccc2: mov    esi,eax
    0x219ccc4: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x219ccc9: mov    r12,rax
    0x219cccc: test   r12,r12
    0x219cccf: je     219cca0
    0x219ccd1: mov    rdi,r12
    0x219ccd4: call   1f16830 <GameCore::Unit::Instance::CanMove() const@plt>
    0x219ccd9: test   al,al
    0x219ccdb: je     219cca0
    0x219ccdd: cmp    BYTE PTR [rsp+0x3c],0x0
    0x219cce2: je     219cd05
    0x219cce4: mov    rdi,r14
    0x219cce7: call   1e6b1f0 <GameCore::AI::TacticalUnit::GetExpectedSelfDamage() const@plt>
    0x219ccec: mov    ebx,eax
    0x219ccee: mov    rdi,r12
    0x219ccf1: call   1ed2cd0 <GameCore::Unit::Instance::GetDamage() const@plt>
    0x219ccf6: lea    ebx,[rax+rbx*2]
    0x219ccf9: mov    rdi,r12
    0x219ccfc: call   1f5a5b0 <GameCore::Unit::Instance::GetMaxDamage() const@plt>
    0x219cd01: cmp    ebx,eax
    0x219cd03: jge    219cca0
    0x219cd05: cmp    BYTE PTR [rsp+0x38],0x0
    0x219cd0a: je     219cd26
    0x219cd0c: mov    rdi,r14
    0x219cd0f: call   1e6b1f0 <GameCore::AI::TacticalUnit::GetExpectedSelfDamage() const@plt>
    0x219cd14: mov    ebx,eax
    0x219cd16: mov    rdi,r14
    0x219cd19: call   1ea2090 <GameCore::AI::TacticalUnit::GetExpectedTargetDamage() const@plt>
    0x219cd1e: cmp    ebx,eax
    0x219cd20: jg     219cca0
    0x219cd26: mov    rdi,r12
    0x219cd29: call   1e0bfc0 <GameCore::Unit::Instance::GetRangedCombat() const@plt>
    0x219cd2e: test   eax,eax
    0x219cd30: jg     219cd42
    0x219cd32: mov    rdi,r12
    0x219cd35: call   1e93350 <GameCore::Unit::Instance::GetBombardCombat() const@plt>
    0x219cd3a: test   eax,eax
    0x219cd3c: jle    219cca0
    0x219cd42: mov    rdi,r12
    0x219cd45: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x219cd4a: mov    QWORD PTR [rsp+0x10],rax
    0x219cd4f: lea    r15,[rsp+0x40]
    0x219cd54: mov    rdi,r15
    0x219cd57: mov    rbx,r13
    0x219cd5a: mov    r13,QWORD PTR [rsp+0x18]
    0x219cd5f: mov    rsi,r13
    0x219cd62: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x219cd67: mov    rdi,rbx
    0x219cd6a: mov    rsi,QWORD PTR [rsp+0x10]
    0x219cd6f: mov    rdx,r15
    0x219cd72: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x219cd77: mov    DWORD PTR [rsp+0x10],eax
    0x219cd7b: mov    rdi,r12
    0x219cd7e: call   1ec2d60 <GameCore::Unit::Instance::GetRange() const@plt>
    0x219cd83: cmp    DWORD PTR [rsp+0x10],eax
    0x219cd87: jle    219cfaa
    0x219cd8d: mov    rdi,r12
    0x219cd90: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x219cd95: mov    r15,rax
    0x219cd98: call   1eef550 <GameCore::Map::GetInstance()@plt>
    0x219cd9d: mov    rcx,QWORD PTR [rax]
    0x219cda0: mov    rdi,rax
    0x219cda3: call   QWORD PTR [rcx+0xc0]
    0x219cda9: mov    QWORD PTR [rsp+0x78],rax
    0x219cdae: mov    rdi,r12
    0x219cdb1: call   1ebee30 <GameCore::Unit::IInstance::GetLocationLayer() const@plt>
    0x219cdb6: mov    DWORD PTR [rsp+0x64],eax
    0x219cdba: lea    rdi,[rsp+0x20]
    0x219cdbf: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x219cdc4: test   r15,r15
    0x219cdc7: je     219cf9b
    0x219cdcd: mov    rdi,r15
    0x219cdd0: call   1e47e90 <GameCore::AI::Planning::Instance::begin() const@plt>
    0x219cdd5: mov    rbx,rax
    0x219cdd8: mov    rdi,r15
    0x219cddb: call   1eb6950 <GameCore::AI::Planning::Instance::end() const@plt>
    0x219cde0: mov    rbp,rax
    0x219cde3: cmp    rbx,rbp
    0x219cde6: mov    r13,QWORD PTR [rsp+0x28]
    0x219cdeb: je     219ced7
    0x219cdf1: mov    QWORD PTR [rsp+0x10],rbp
    0x219cdf6: cs nop WORD PTR [rax+rax*1+0x0]
    0x219ce00: cmp    DWORD PTR [rbx+0x8],0x1
    0x219ce04: jne    219ceca
    0x219ce0a: lea    r13,[rbx+0xc]
    0x219ce0e: xor    esi,esi
    0x219ce10: lea    r15,[rsp+0x70]
    0x219ce15: mov    rdi,r15
    0x219ce18: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x219ce1d: mov    rdi,r13
    0x219ce20: mov    rsi,r15
    0x219ce23: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x219ce28: test   al,al
    0x219ce2a: je     219cec0
    0x219ce30: lea    rbp,[rsp+0x40]
    0x219ce35: mov    rdi,rbp
    0x219ce38: mov    rsi,QWORD PTR [rsp+0x18]
    0x219ce3d: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x219ce42: mov    r13,QWORD PTR [rsp+0x28]
    0x219ce47: mov    rdi,r13
    0x219ce4a: mov    rsi,rbx
    0x219ce4d: mov    rdx,rbp
    0x219ce50: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x219ce55: mov    ebp,eax
    0x219ce57: mov    rdi,r12
    0x219ce5a: call   1ec2d60 <GameCore::Unit::Instance::GetRange() const@plt>
    0x219ce5f: cmp    ebp,eax
    0x219ce61: mov    rbp,QWORD PTR [rsp+0x10]
    0x219ce66: jg     219ceca
    0x219ce68: mov    rdi,QWORD PTR [rsp+0x78]
    0x219ce6d: mov    rsi,rbx
    0x219ce70: mov    edx,DWORD PTR [rsp+0x64]
    0x219ce74: call   1e3c3f0 <GameCore::Map::UnitContainer::GetUnits(GameCore::PlotCoord const&, unsigned int) const@plt>
    0x219ce79: mov    r15,rax
    0x219ce7c: mov    rdi,r12
    0x219ce7f: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x219ce84: xor    edx,edx
    0x219ce86: mov    rdi,rax
    0x219ce89: mov    rsi,r15
    0x219ce8c: call   1f60130 <GameCore::Unit::Placement::GetFriendlyUnitsOfTypeCount(GameCore::Formation::Instance const*, GameCore::Map::ComponentIDFixedVector const&, bool)@plt>
    0x219ce91: mov    r15d,eax
    0x219ce94: mov    rdi,r12
    0x219ce97: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x219ce9c: mov    rdi,rbx
    0x219ce9f: mov    rsi,rax
    0x219cea2: call   1f71b90 <GameCore::TPlotCoord2<int>::operator==(GameCore::TPlotCoord2<int> const&) const@plt>
    0x219cea7: movzx  eax,al
    0x219ceaa: cmp    r15d,eax
    0x219cead: jne    219ceca
    0x219ceaf: jmp    219d068
    0x219ceb4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x219cec0: mov    r13,QWORD PTR [rsp+0x28]
    0x219cec5: mov    rbp,QWORD PTR [rsp+0x10]
    0x219ceca: add    rbx,0x10
    0x219cece: cmp    rbp,rbx
    0x219ced1: jne    219ce00
    0x219ced7: lea    rbx,[rsp+0x20]
    0x219cedc: mov    rdi,rbx
    0x219cedf: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x219cee4: test   al,al
    0x219cee6: mov    rbp,QWORD PTR [rsp+0x8]
    0x219ceeb: jne    219cf41
    0x219ceed: mov    rdi,r12
    0x219cef0: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x219cef5: mov    r15,rax
    0x219cef8: mov    rdi,r12
    0x219cefb: call   1ec2d60 <GameCore::Unit::Instance::GetRange() const@plt>
    0x219cf00: mov    ebp,eax
    0x219cf02: test   ebp,ebp
    0x219cf04: mov    eax,0x1
    0x219cf09: cmovle ebp,eax
    0x219cf0c: lea    rdi,[rsp+0x80]
    0x219cf14: mov    rsi,rbx
    0x219cf17: mov    rdx,r15
    0x219cf1a: mov    r15,rdi
    0x219cf1d: call   21a0950 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::function<GameCore::AI::Tactical::ExecuteAttack(GameCore::AI::AiTarget const&, GameCore::Map::Plot::Instance const*, bool, bool)::$_5, void>(GameCore::AI::Tactical::ExecuteAttack(GameCore::AI::AiTarget const&, GameCore::Map::Plot::Instance const*, bool, bool)::$_5)>
    0x219cf22: mov    rdi,r13
    0x219cf25: mov    rsi,QWORD PTR [rsp+0x18]
    0x219cf2a: mov    edx,ebp
    0x219cf2c: mov    rcx,r15
    0x219cf2f: call   1e8b0a0 <GameCore::Map::IInstance::IterateRing(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<void (GameCore::Map::Plot::Instance const*)>) const@plt>
    0x219cf34: mov    rdi,r15
    0x219cf37: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x219cf3c: mov    rbp,QWORD PTR [rsp+0x8]
    0x219cf41: mov    rdi,rbx
    0x219cf44: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x219cf49: test   al,al
    0x219cf4b: je     219cf9b
    0x219cf4d: lea    rbx,[rsp+0x40]
    0x219cf52: mov    rdi,rbx
    0x219cf55: call   1eb4ce0 <GameCore::Unit::Operations::Request::Request()@plt>
    0x219cf5a: lea    rdi,[rsp+0x20]
    0x219cf5f: mov    rsi,rbx
    0x219cf62: call   1e574e0 <GameCore::Unit::Operations::MoveTo::MakeRequest(GameCore::PlotCoord const&, GameCore::Unit::Operations::Request*)@plt>
    0x219cf67: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x219cf6c: mov    rbp,QWORD PTR [rax]
    0x219cf6f: xor    ecx,ecx
    0x219cf71: mov    rdi,rax
    0x219cf74: mov    rsi,r12
    0x219cf77: lea    rdx,[rsp+0x40]
    0x219cf7c: call   QWORD PTR [rbp+0x68]
    0x219cf7f: mov    rbp,QWORD PTR [rsp+0x8]
    0x219cf84: mov    esi,0x1
    0x219cf89: mov    rdi,r12
    0x219cf8c: call   1f0b140 <GameCore::Unit::Instance::SetProcessedTurn(bool)@plt>
    0x219cf91: lea    rdi,[rsp+0x40]
    0x219cf96: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x219cf9b: mov    r13,QWORD PTR [rsp+0x18]
    0x219cfa0: lea    r15,[rsp+0x40]
    0x219cfa5: mov    rbx,QWORD PTR [rsp+0x28]
    0x219cfaa: mov    rdi,r12
    0x219cfad: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x219cfb2: mov    QWORD PTR [rsp+0x10],rax
    0x219cfb7: mov    rdi,r15
    0x219cfba: mov    rsi,r13
    0x219cfbd: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x219cfc2: mov    rdi,rbx
    0x219cfc5: mov    rsi,QWORD PTR [rsp+0x10]
    0x219cfca: mov    rdx,r15
    0x219cfcd: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x219cfd2: mov    r15d,eax
    0x219cfd5: mov    rdi,r12
    0x219cfd8: call   1ec2d60 <GameCore::Unit::Instance::GetRange() const@plt>
    0x219cfdd: cmp    r15d,eax
    0x219cfe0: lea    r15,[rsp+0x20]
    0x219cfe5: mov    r13,rbx
    0x219cfe8: jg     219cca0
    0x219cfee: lea    rbx,[rsp+0x40]
    0x219cff3: mov    rdi,rbx
    0x219cff6: call   1eb4ce0 <GameCore::Unit::Operations::Request::Request()@plt>
    0x219cffb: mov    rdi,r15
    0x219cffe: mov    rsi,QWORD PTR [rsp+0x18]
    0x219d003: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x219d008: mov    rdi,r15
    0x219d00b: mov    rsi,rbx
    0x219d00e: call   1ed63a0 <GameCore::Unit::Operations::RangeAttack::MakeRequest(GameCore::PlotCoord const&, GameCore::Unit::Operations::Request*)@plt>
    0x219d013: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x219d018: mov    rbp,QWORD PTR [rax]
    0x219d01b: xor    ecx,ecx
    0x219d01d: mov    rdi,rax
    0x219d020: mov    rsi,r12
    0x219d023: lea    rdx,[rsp+0x40]
    0x219d028: call   QWORD PTR [rbp+0x68]
    0x219d02b: mov    rdi,r12
    0x219d02e: call   1e3c890 <GameCore::Unit::Instance::FinishMoves()@plt>
    0x219d033: mov    esi,0x1
    0x219d038: mov    rdi,r12
    0x219d03b: call   1f0b140 <GameCore::Unit::Instance::SetProcessedTurn(bool)@plt>
    0x219d040: mov    rdi,r12
    0x219d043: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x219d048: mov    rdi,QWORD PTR [rsp+0x68]
    0x219d04d: mov    esi,eax
    0x219d04f: call   1faca40 <GameCore::AI::Tactical::RemoveUnitFromTurnList(unsigned int)@plt>
    0x219d054: lea    rdi,[rsp+0x40]
    0x219d059: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x219d05e: mov    rbp,QWORD PTR [rsp+0x8]
    0x219d063: jmp    219cca0
    0x219d068: mov    rax,QWORD PTR [rbx]
    0x219d06b: mov    QWORD PTR [rsp+0x20],rax
    0x219d070: jmp    219ced7
    0x219d075: mov    r14,QWORD PTR [rsp+0x30]
    0x219d07a: mov    rdi,r14
    0x219d07d: call   1f0fe40 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x219d082: mov    rbx,rax
    0x219d085: mov    rdi,r14
    0x219d088: call   1f3f0a0 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x219d08d: cmp    rbx,rax
    0x219d090: je     219d1f7
    0x219d096: lea    r15,[rsp+0x70]
    0x219d09b: lea    r12,[rsp+0x40]
    0x219d0a0: mov    rdi,rbx
    0x219d0a3: call   1f1d730 <GameCore::AI::TacticalUnit::GetID() const@plt>
    0x219d0a8: mov    rdi,rbp
    0x219d0ab: mov    esi,eax
    0x219d0ad: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x219d0b2: mov    r14,rax
    0x219d0b5: test   r14,r14
    0x219d0b8: je     219d1e0
    0x219d0be: mov    rdi,r14
    0x219d0c1: call   1f16830 <GameCore::Unit::Instance::CanMove() const@plt>
    0x219d0c6: test   al,al
    0x219d0c8: je     219d1e0
    0x219d0ce: cmp    BYTE PTR [rsp+0x3c],0x0
    0x219d0d3: je     219d102
    0x219d0d5: mov    rdi,rbx
    0x219d0d8: call   1e6b1f0 <GameCore::AI::TacticalUnit::GetExpectedSelfDamage() const@plt>
    0x219d0dd: mov    r13d,eax
    0x219d0e0: mov    rdi,r14
    0x219d0e3: call   1ed2cd0 <GameCore::Unit::Instance::GetDamage() const@plt>
    0x219d0e8: mov    ebp,eax
    0x219d0ea: add    ebp,r13d
    0x219d0ed: mov    rdi,r14
    0x219d0f0: call   1f5a5b0 <GameCore::Unit::Instance::GetMaxDamage() const@plt>
    0x219d0f5: cmp    ebp,eax
    0x219d0f7: mov    rbp,QWORD PTR [rsp+0x8]
    0x219d0fc: jge    219d1e0
    0x219d102: cmp    BYTE PTR [rsp+0x38],0x0
    0x219d107: je     219d128
    0x219d109: mov    rdi,rbx
    0x219d10c: call   1e6b1f0 <GameCore::AI::TacticalUnit::GetExpectedSelfDamage() const@plt>
    0x219d111: mov    ebp,eax
    0x219d113: mov    rdi,rbx
    0x219d116: call   1ea2090 <GameCore::AI::TacticalUnit::GetExpectedTargetDamage() const@plt>
    0x219d11b: cmp    ebp,eax
    0x219d11d: mov    rbp,QWORD PTR [rsp+0x8]
    0x219d122: jg     219d1e0
    0x219d128: cmp    BYTE PTR [rsp+0x7],0x0
    0x219d12d: je     219d14f
    0x219d12f: mov    rdi,r14
    0x219d132: call   1e0bfc0 <GameCore::Unit::Instance::GetRangedCombat() const@plt>
    0x219d137: test   eax,eax
    0x219d139: jne    219d1e0
    0x219d13f: mov    rdi,r14
    0x219d142: call   1e93350 <GameCore::Unit::Instance::GetBombardCombat() const@plt>
    0x219d147: test   eax,eax
    0x219d149: jne    219d1e0
    0x219d14f: lea    rdi,[rsp+0x20]
    0x219d154: mov    rbp,QWORD PTR [rsp+0x18]
    0x219d159: mov    rsi,rbp
    0x219d15c: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x219d161: mov    r13d,DWORD PTR [rsp+0x20]
    0x219d166: mov    rdi,r15
    0x219d169: mov    rsi,rbp
    0x219d16c: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x219d171: mov    edx,DWORD PTR [rsp+0x74]
    0x219d175: xor    ecx,ecx
    0x219d177: mov    rdi,r12
    0x219d17a: mov    esi,r13d
    0x219d17d: call   1f3e370 <GameCore::Unit::Operations::MoveTo::MakeRequest(int, int, int)@plt>
    0x219d182: mov    rdi,QWORD PTR [rsp+0x48]
    0x219d187: mov    esi,0x10
    0x219d18c: call   1dfea20 <GameCore::SharedParameters::Instance::SetModifiers(unsigned int)@plt>
    0x219d191: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x219d196: mov    rbp,QWORD PTR [rax]
    0x219d199: xor    ecx,ecx
    0x219d19b: mov    rdi,rax
    0x219d19e: mov    rsi,r14
    0x219d1a1: mov    rdx,r12
    0x219d1a4: call   QWORD PTR [rbp+0x68]
    0x219d1a7: mov    rdi,r14
    0x219d1aa: call   1e3c890 <GameCore::Unit::Instance::FinishMoves()@plt>
    0x219d1af: mov    esi,0x1
    0x219d1b4: mov    rdi,r14
    0x219d1b7: call   1f0b140 <GameCore::Unit::Instance::SetProcessedTurn(bool)@plt>
    0x219d1bc: mov    rdi,r14
    0x219d1bf: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x219d1c4: mov    rdi,QWORD PTR [rsp+0x68]
    0x219d1c9: mov    esi,eax
    0x219d1cb: call   1faca40 <GameCore::AI::Tactical::RemoveUnitFromTurnList(unsigned int)@plt>
    0x219d1d0: mov    rdi,r12
    0x219d1d3: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x219d1d8: mov    rbp,QWORD PTR [rsp+0x8]
    0x219d1dd: nop    DWORD PTR [rax]
    0x219d1e0: add    rbx,0x30
    0x219d1e4: mov    rdi,QWORD PTR [rsp+0x30]
    0x219d1e9: call   1f3f0a0 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x219d1ee: cmp    rbx,rax
    0x219d1f1: jne    219d0a0
    0x219d1f7: add    rsp,0xb8
    0x219d1fe: pop    rbx
    0x219d1ff: pop    r12
    0x219d201: pop    r13
    0x219d203: pop    r14
    0x219d205: pop    r15
    0x219d207: pop    rbp
    0x219d208: ret
    0x219d209: mov    rbx,rax
    0x219d20c: lea    rdi,[rsp+0x80]
    0x219d214: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x219d219: mov    rdi,rbx
    0x219d21c: call   1f76d40 <_Unwind_Resume@plt>
    0x219d221: jmp    219d240
    0x219d223: jmp    219d240
    0x219d225: jmp    219d229
    0x219d227: jmp    219d240
    0x219d229: mov    rbx,rax
    0x219d22c: lea    rdi,[rsp+0x40]
    0x219d231: call   1f27520 <GameCore::Unit::Commands::Command::~Command()@plt>
    0x219d236: mov    rdi,rbx
    0x219d239: call   1f76d40 <_Unwind_Resume@plt>
    0x219d23e: jmp    219d240
    0x219d240: mov    rbx,rax
    0x219d243: lea    rdi,[rsp+0x40]
    0x219d248: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x219d24d: mov    rdi,rbx
    0x219d250: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x219ca30";
}
// XP2 pending 0x219d470
void GameCore::AI::Tactical::ExecuteCampDefense(const GameCore::PlotCoord & campLocation) {
    /* XP2 assembly
    0x219d470: push   rbp
    0x219d471: push   r15
    0x219d473: push   r14
    0x219d475: push   r13
    0x219d477: push   r12
    0x219d479: push   rbx
    0x219d47a: sub    rsp,0xd8
    0x219d481: mov    QWORD PTR [rsp+0x40],rsi
    0x219d486: mov    rbx,rdi
    0x219d489: mov    rdi,QWORD PTR [rbx+0xa0]
    0x219d490: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x219d495: mov    rbp,rax
    0x219d498: mov    QWORD PTR [rsp+0x78],rbx
    0x219d49d: lea    rbx,[rbx+0x198]
    0x219d4a4: mov    rdi,rbx
    0x219d4a7: call   1f0fe40 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x219d4ac: mov    r14,rax
    0x219d4af: mov    rdi,rbx
    0x219d4b2: call   1f3f0a0 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x219d4b7: mov    rbx,rax
    0x219d4ba: cmp    r14,rbx
    0x219d4bd: je     219dab4
    0x219d4c3: lea    r15,[rsp+0xa8]
    0x219d4cb: mov    QWORD PTR [rsp+0x30],rbp
    0x219d4d0: mov    QWORD PTR [rsp+0x28],rbx
    0x219d4d5: jmp    219d540
    0x219d4d7: lea    rbx,[rsp+0x58]
    0x219d4dc: mov    rdi,rbx
    0x219d4df: call   1eb4ce0 <GameCore::Unit::Operations::Request::Request()@plt>
    0x219d4e4: mov    rdi,QWORD PTR [rsp+0x18]
    0x219d4e9: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x219d4ee: mov    rbp,QWORD PTR [rsp+0x30]
    0x219d4f3: mov    r14,QWORD PTR [rsp+0x38]
    0x219d4f8: mov    rdi,rax
    0x219d4fb: mov    rsi,rbx
    0x219d4fe: call   1e574e0 <GameCore::Unit::Operations::MoveTo::MakeRequest(GameCore::PlotCoord const&, GameCore::Unit::Operations::Request*)@plt>
    0x219d503: mov    rdi,QWORD PTR [rsp+0x60]
    0x219d508: mov    esi,0x10
    0x219d50d: call   1dfea20 <GameCore::SharedParameters::Instance::SetModifiers(unsigned int)@plt>
    0x219d512: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x219d517: mov    rbx,QWORD PTR [rax]
    0x219d51a: xor    ecx,ecx
    0x219d51c: mov    rdi,rax
    0x219d51f: mov    rsi,QWORD PTR [rsp+0x10]
    0x219d524: lea    rdx,[rsp+0x58]
    0x219d529: call   QWORD PTR [rbx+0x68]
    0x219d52c: lea    rdi,[rsp+0x58]
    0x219d531: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x219d536: jmp    219daa2
    0x219d53b: nop    DWORD PTR [rax+rax*1+0x0]
    0x219d540: mov    rdi,r15
    0x219d543: mov    rsi,r14
    0x219d546: call   1e864a0 <GameCore::AI::TacticalUnit::TacticalUnit(GameCore::AI::TacticalUnit const&)@plt>
    0x219d54b: mov    rdi,r15
    0x219d54e: call   1f1d730 <GameCore::AI::TacticalUnit::GetID() const@plt>
    0x219d553: mov    rdi,rbp
    0x219d556: mov    esi,eax
    0x219d558: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x219d55d: mov    r12,rax
    0x219d560: mov    rdi,r12
    0x219d563: call   1ec2d60 <GameCore::Unit::Instance::GetRange() const@plt>
    0x219d568: mov    DWORD PTR [rsp+0x48],eax
    0x219d56c: test   r12,r12
    0x219d56f: je     219daa7
    0x219d575: mov    rdi,r12
    0x219d578: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x219d57d: test   al,al
    0x219d57f: jne    219daa7
    0x219d585: lea    rdi,[rsp+0x50]
    0x219d58a: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x219d58f: mov    rdi,r12
    0x219d592: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x219d597: mov    r13,rax
    0x219d59a: mov    rdi,r13
    0x219d59d: call   1e9f320 <GameCore::AI::Planning::Instance::GetPotentialTargets() const@plt>
    0x219d5a2: mov    rdi,rax
    0x219d5a5: call   1e06d60 <Types::Vector<GameCore::AI::Planning::Instance::TargetInformation, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x219d5aa: mov    rbx,rax
    0x219d5ad: mov    rdi,r13
    0x219d5b0: call   1e9f320 <GameCore::AI::Planning::Instance::GetPotentialTargets() const@plt>
    0x219d5b5: mov    rdi,rax
    0x219d5b8: call   1e0aba0 <Types::Vector<GameCore::AI::Planning::Instance::TargetInformation, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x219d5bd: mov    r15,rax
    0x219d5c0: xor    ebp,ebp
    0x219d5c2: cmp    rbx,r15
    0x219d5c5: je     219d5ea
    0x219d5c7: nop    WORD PTR [rax+rax*1+0x0]
    0x219d5d0: mov    rdi,rbx
    0x219d5d3: call   21a1730 <GameCore::AI::Tactical::ExecuteCampDefense(GameCore::PlotCoord const&)::$_6::operator()(GameCore::AI::Planning::Instance::TargetInformation const&) const>
    0x219d5d8: movzx  eax,al
    0x219d5db: add    rbp,rax
    0x219d5de: add    rbx,0xd0
    0x219d5e5: cmp    r15,rbx
    0x219d5e8: jne    219d5d0
    0x219d5ea: mov    rdi,r13
    0x219d5ed: call   1e9f320 <GameCore::AI::Planning::Instance::GetPotentialTargets() const@plt>
    0x219d5f2: mov    rdi,rax
    0x219d5f5: call   1e06d60 <Types::Vector<GameCore::AI::Planning::Instance::TargetInformation, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x219d5fa: mov    rbx,rax
    0x219d5fd: mov    rdi,r13
    0x219d600: call   1e9f320 <GameCore::AI::Planning::Instance::GetPotentialTargets() const@plt>
    0x219d605: mov    rdi,rax
    0x219d608: call   1e0aba0 <Types::Vector<GameCore::AI::Planning::Instance::TargetInformation, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x219d60d: mov    r15,rax
    0x219d610: cmp    rbx,r15
    0x219d613: mov    QWORD PTR [rsp+0x38],r14
    0x219d618: mov    QWORD PTR [rsp+0x10],r12
    0x219d61d: je     219d638
    0x219d61f: nop
    0x219d620: mov    rdi,rbx
    0x219d623: call   21a1750 <GameCore::AI::Tactical::ExecuteCampDefense(GameCore::PlotCoord const&)::$_7::operator()(GameCore::AI::Planning::Instance::TargetInformation const&) const>
    0x219d628: test   al,al
    0x219d62a: jne    219d638
    0x219d62c: add    rbx,0xd0
    0x219d633: cmp    r15,rbx
    0x219d636: jne    219d620
    0x219d638: mov    QWORD PTR [rsp+0x80],rbp
    0x219d640: mov    rdi,r13
    0x219d643: call   1e9f320 <GameCore::AI::Planning::Instance::GetPotentialTargets() const@plt>
    0x219d648: mov    rdi,rax
    0x219d64b: call   1e0aba0 <Types::Vector<GameCore::AI::Planning::Instance::TargetInformation, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x219d650: mov    r12,rax
    0x219d653: mov    rdi,r13
    0x219d656: call   1e9f320 <GameCore::AI::Planning::Instance::GetPotentialTargets() const@plt>
    0x219d65b: mov    r13,rax
    0x219d65e: mov    rdi,r13
    0x219d661: call   1e06d60 <Types::Vector<GameCore::AI::Planning::Instance::TargetInformation, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x219d666: mov    r15,rax
    0x219d669: mov    rdi,r13
    0x219d66c: call   1e0aba0 <Types::Vector<GameCore::AI::Planning::Instance::TargetInformation, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x219d671: mov    QWORD PTR [rsp+0x88],rax
    0x219d679: cmp    r15,rax
    0x219d67c: je     219d9cd
    0x219d682: cmp    rbx,r12
    0x219d685: setne  BYTE PTR [rsp+0xf]
    0x219d68a: xor    eax,eax
    0x219d68c: mov    QWORD PTR [rsp+0x18],rax
    0x219d691: mov    DWORD PTR [rsp+0x4c],0x0
    0x219d699: mov    DWORD PTR [rsp+0x24],0x0
    0x219d6a1: mov    DWORD PTR [rsp+0x20],0x0
    0x219d6a9: nop    DWORD PTR [rax+0x0]
    0x219d6b0: cmp    QWORD PTR [rsp+0x80],0x0
    0x219d6b9: je     219d6c3
    0x219d6bb: cmp    QWORD PTR [rsp+0x18],0x0
    0x219d6c1: jne    219d740
    0x219d6c3: mov    eax,DWORD PTR [r15]
    0x219d6c6: mov    rcx,QWORD PTR [rip+0x1970b83]        # 3b0e250 <GameCore::AI::TARGET_TRADER-0xf2664>
    0x219d6cd: cmp    eax,DWORD PTR [rcx]
    0x219d6cf: je     219d6dc
    0x219d6d1: mov    rcx,QWORD PTR [rip+0x196b8e8]        # 3b08fc0 <GameCore::AI::TARGET_RELIGIOUS_UNIT-0xf78f0>
    0x219d6d8: cmp    eax,DWORD PTR [rcx]
    0x219d6da: jne    219d740
    0x219d6dc: mov    rdi,QWORD PTR [rsp+0x10]
    0x219d6e1: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x219d6e6: lea    rsi,[r15+0x10]
    0x219d6ea: mov    rdi,rax
    0x219d6ed: call   1f71b90 <GameCore::TPlotCoord2<int>::operator==(GameCore::TPlotCoord2<int> const&) const@plt>
    0x219d6f2: test   al,al
    0x219d6f4: je     219d740
    0x219d6f6: lea    rdi,[r15+0x8]
    0x219d6fa: call   1ee48d0 <GameCore::Unit::CManager::EditUnit(GameCore::Player::ComponentID const&)@plt>
    0x219d6ff: mov    QWORD PTR [rsp+0x18],rax
    0x219d704: mov    rdi,QWORD PTR [rsp+0x10]
    0x219d709: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x219d70e: mov    rax,QWORD PTR [rax]
    0x219d711: mov    QWORD PTR [rsp+0x50],rax
    0x219d716: mov    eax,DWORD PTR [r15]
    0x219d719: mov    rcx,QWORD PTR [rip+0x1970b30]        # 3b0e250 <GameCore::AI::TARGET_TRADER-0xf2664>
    0x219d720: cmp    eax,DWORD PTR [rcx]
    0x219d722: sete   cl
    0x219d725: mov    DWORD PTR [rsp+0x24],ecx
    0x219d729: mov    rcx,QWORD PTR [rip+0x196b890]        # 3b08fc0 <GameCore::AI::TARGET_RELIGIOUS_UNIT-0xf78f0>
    0x219d730: cmp    eax,DWORD PTR [rcx]
    0x219d732: sete   al
    0x219d735: mov    DWORD PTR [rsp+0x20],eax
    0x219d739: jmp    219d8e5
    0x219d73e: xchg   ax,ax
    0x219d740: mov    eax,DWORD PTR [r15]
    0x219d743: mov    rcx,QWORD PTR [rip+0x1968bfe]        # 3b06348 <GameCore::AI::TARGET_HIGH_PRIORITY_UNIT-0xfa57c>
    0x219d74a: cmp    eax,DWORD PTR [rcx]
    0x219d74c: jne    219d8e5
    0x219d752: cmp    DWORD PTR [r15+0x18],0x0
    0x219d757: jle    219d8e5
    0x219d75d: lea    rax,[r15+0x8]
    0x219d761: mov    QWORD PTR [rsp+0x90],rax
    0x219d769: mov    r13d,0x1c
    0x219d76f: xor    r14d,r14d
    0x219d772: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x219d780: cmp    DWORD PTR [r15+r14*4+0x4c],0x2
    0x219d786: jg     219d8d0
    0x219d78c: mov    r12d,DWORD PTR [r15+r14*4+0x94]
    0x219d794: add    r12d,DWORD PTR [r15+r14*4+0x7c]
    0x219d799: mov    rbp,QWORD PTR [rsp+0x10]
    0x219d79e: mov    rdi,rbp
    0x219d7a1: call   1f5a5b0 <GameCore::Unit::Instance::GetMaxDamage() const@plt>
    0x219d7a6: mov    ebx,eax
    0x219d7a8: mov    rdi,rbp
    0x219d7ab: call   1ed2cd0 <GameCore::Unit::Instance::GetDamage() const@plt>
    0x219d7b0: sub    ebx,eax
    0x219d7b2: cmp    r12d,ebx
    0x219d7b5: jge    219d8d0
    0x219d7bb: cmp    QWORD PTR [rsp+0x18],0x0
    0x219d7c1: je     219d7ce
    0x219d7c3: mov    eax,DWORD PTR [rsp+0x4c]
    0x219d7c7: cmp    DWORD PTR [r15+r14*4+0x64],eax
    0x219d7cc: jle    219d80a
    0x219d7ce: cmp    QWORD PTR [rsp+0x80],0x1
    0x219d7d7: jne    219d7ec
    0x219d7d9: cmp    BYTE PTR [r15+r14*1+0xc4],0x0
    0x219d7e2: je     219d7ec
    0x219d7e4: cmp    DWORD PTR [r15+r14*4+0x4c],0x1
    0x219d7ea: je     219d863
    0x219d7ec: cmp    DWORD PTR [rsp+0x48],0x0
    0x219d7f1: jle    219d82c
    0x219d7f3: lea    rdi,[r15+r13*1]
    0x219d7f7: mov    rsi,QWORD PTR [rsp+0x40]
    0x219d7fc: call   1f71b90 <GameCore::TPlotCoord2<int>::operator==(GameCore::TPlotCoord2<int> const&) const@plt>
    0x219d801: test   al,al
    0x219d803: jne    219d863
    0x219d805: jmp    219d8d0
    0x219d80a: test   BYTE PTR [rsp+0xf],0x1
    0x219d80f: je     219d8d0
    0x219d815: lea    rdi,[r15+r13*1]
    0x219d819: mov    rsi,QWORD PTR [rsp+0x40]
    0x219d81e: call   1f71b90 <GameCore::TPlotCoord2<int>::operator==(GameCore::TPlotCoord2<int> const&) const@plt>
    0x219d823: test   al,al
    0x219d825: jne    219d7ce
    0x219d827: jmp    219d8d0
    0x219d82c: test   BYTE PTR [rsp+0xf],0x1
    0x219d831: jne    219d849
    0x219d833: lea    rdi,[r15+r13*1]
    0x219d837: mov    rsi,QWORD PTR [rsp+0x40]
    0x219d83c: call   1f71b90 <GameCore::TPlotCoord2<int>::operator==(GameCore::TPlotCoord2<int> const&) const@plt>
    0x219d841: test   al,al
    0x219d843: je     219d8d0
    0x219d849: cmp    DWORD PTR [r15+r14*4+0xac],0x0
    0x219d852: je     219d863
    0x219d854: mov    eax,DWORD PTR [r15+r14*4+0x7c]
    0x219d859: cmp    eax,DWORD PTR [r15+r14*4+0x94]
    0x219d861: jg     219d8d0
    0x219d863: mov    rdi,QWORD PTR [rsp+0x90]
    0x219d86b: call   1ee48d0 <GameCore::Unit::CManager::EditUnit(GameCore::Player::ComponentID const&)@plt>
    0x219d870: mov    r12,rax
    0x219d873: mov    rdi,r12
    0x219d876: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x219d87b: test   al,al
    0x219d87d: jne    219d8d0
    0x219d87f: mov    rdi,r12
    0x219d882: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x219d887: mov    rdi,rax
    0x219d88a: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x219d88f: test   al,al
    0x219d891: je     219d8d0
    0x219d893: lea    rdi,[r15+r13*1]
    0x219d897: mov    rsi,QWORD PTR [rsp+0x40]
    0x219d89c: call   1fac980 <GameCore::TPlotCoord2<int>::operator!=(GameCore::TPlotCoord2<int> const&) const@plt>
    0x219d8a1: mov    BYTE PTR [rsp+0xf],al
    0x219d8a5: mov    eax,DWORD PTR [r15+r14*4+0x64]
    0x219d8aa: mov    DWORD PTR [rsp+0x4c],eax
    0x219d8ae: mov    rax,QWORD PTR [r15+r13*1]
    0x219d8b2: mov    QWORD PTR [rsp+0x50],rax
    0x219d8b7: mov    DWORD PTR [rsp+0x20],0x0
    0x219d8bf: mov    DWORD PTR [rsp+0x24],0x0
    0x219d8c7: mov    QWORD PTR [rsp+0x18],r12
    0x219d8cc: nop    DWORD PTR [rax+0x0]
    0x219d8d0: add    r14,0x1
    0x219d8d4: movsxd rax,DWORD PTR [r15+0x18]
    0x219d8d8: add    r13,0x8
    0x219d8dc: cmp    r14,rax
    0x219d8df: jl     219d780
    0x219d8e5: add    r15,0xd0
    0x219d8ec: cmp    r15,QWORD PTR [rsp+0x88]
    0x219d8f4: jne    219d6b0
    0x219d8fa: cmp    QWORD PTR [rsp+0x18],0x0
    0x219d900: je     219d9cd
    0x219d906: mov    rdi,QWORD PTR [rsp+0x10]
    0x219d90b: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x219d910: mov    rdi,rax
    0x219d913: lea    rsi,[rsp+0x50]
    0x219d918: call   1fac980 <GameCore::TPlotCoord2<int>::operator!=(GameCore::TPlotCoord2<int> const&) const@plt>
    0x219d91d: test   al,al
    0x219d91f: lea    r15,[rsp+0xa8]
    0x219d927: je     219d95c
    0x219d929: mov    rdi,r15
    0x219d92c: call   1f1d730 <GameCore::AI::TacticalUnit::GetID() const@plt>
    0x219d931: mov    ebx,eax
    0x219d933: lea    rbp,[rsp+0x98]
    0x219d93b: mov    rdi,rbp
    0x219d93e: lea    rsi,[rsp+0x50]
    0x219d943: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x219d948: mov    ecx,0x1
    0x219d94d: mov    rdi,QWORD PTR [rsp+0x78]
    0x219d952: mov    esi,ebx
    0x219d954: mov    rdx,rbp
    0x219d957: call   1e9c180 <GameCore::AI::Tactical::ExecuteMoveToPlot(unsigned int, GameCore::PlotCoord, bool)@plt>
    0x219d95c: test   BYTE PTR [rsp+0x24],0x1
    0x219d961: jne    219da0a
    0x219d967: test   BYTE PTR [rsp+0x20],0x1
    0x219d96c: jne    219da4e
    0x219d972: cmp    DWORD PTR [rsp+0x48],0x0
    0x219d977: jle    219d4d7
    0x219d97d: lea    rbx,[rsp+0x58]
    0x219d982: mov    rdi,rbx
    0x219d985: call   1eb4ce0 <GameCore::Unit::Operations::Request::Request()@plt>
    0x219d98a: mov    rdi,QWORD PTR [rsp+0x18]
    0x219d98f: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x219d994: mov    rbp,QWORD PTR [rsp+0x30]
    0x219d999: mov    r14,QWORD PTR [rsp+0x38]
    0x219d99e: mov    rdi,rax
    0x219d9a1: mov    rsi,rbx
    0x219d9a4: call   1ed63a0 <GameCore::Unit::Operations::RangeAttack::MakeRequest(GameCore::PlotCoord const&, GameCore::Unit::Operations::Request*)@plt>
    0x219d9a9: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x219d9ae: mov    rbx,QWORD PTR [rax]
    0x219d9b1: xor    ecx,ecx
    0x219d9b3: mov    rdi,rax
    0x219d9b6: mov    rsi,QWORD PTR [rsp+0x10]
    0x219d9bb: lea    rdx,[rsp+0x58]
    0x219d9c0: call   QWORD PTR [rbx+0x68]
    0x219d9c3: lea    rdi,[rsp+0x58]
    0x219d9c8: jmp    219d531
    0x219d9cd: lea    r15,[rsp+0xa8]
    0x219d9d5: mov    rdi,r15
    0x219d9d8: call   1f1d730 <GameCore::AI::TacticalUnit::GetID() const@plt>
    0x219d9dd: mov    ebx,eax
    0x219d9df: lea    rbp,[rsp+0xa0]
    0x219d9e7: mov    rdi,rbp
    0x219d9ea: mov    rsi,QWORD PTR [rsp+0x40]
    0x219d9ef: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x219d9f4: xor    ecx,ecx
    0x219d9f6: mov    rdi,QWORD PTR [rsp+0x78]
    0x219d9fb: mov    esi,ebx
    0x219d9fd: mov    rdx,rbp
    0x219da00: call   1e9c180 <GameCore::AI::Tactical::ExecuteMoveToPlot(unsigned int, GameCore::PlotCoord, bool)@plt>
    0x219da05: jmp    219da98
    0x219da0a: lea    rbx,[rsp+0x58]
    0x219da0f: mov    rdi,rbx
    0x219da12: call   1e1c280 <GameCore::Unit::Commands::PlunderTradeRoute::MakeRequest()@plt>
    0x219da17: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x219da1c: mov    rbp,QWORD PTR [rax]
    0x219da1f: xor    ecx,ecx
    0x219da21: xor    r8d,r8d
    0x219da24: mov    rdi,rax
    0x219da27: mov    rsi,QWORD PTR [rsp+0x10]
    0x219da2c: mov    rdx,rbx
    0x219da2f: call   QWORD PTR [rbp+0x50]
    0x219da32: test   al,al
    0x219da34: je     219da90
    0x219da36: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x219da3b: mov    rcx,QWORD PTR [rax]
    0x219da3e: mov    rdi,rax
    0x219da41: mov    rsi,QWORD PTR [rsp+0x10]
    0x219da46: mov    rdx,rbx
    0x219da49: call   QWORD PTR [rcx+0x60]
    0x219da4c: jmp    219da90
    0x219da4e: lea    rbx,[rsp+0x58]
    0x219da53: mov    rdi,rbx
    0x219da56: call   1f58ea0 <GameCore::Unit::Commands::CondemnHeretic::MakeRequest()@plt>
    0x219da5b: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x219da60: mov    rbp,QWORD PTR [rax]
    0x219da63: xor    ecx,ecx
    0x219da65: xor    r8d,r8d
    0x219da68: mov    rdi,rax
    0x219da6b: mov    rsi,QWORD PTR [rsp+0x10]
    0x219da70: mov    rdx,rbx
    0x219da73: call   QWORD PTR [rbp+0x50]
    0x219da76: test   al,al
    0x219da78: je     219da90
    0x219da7a: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x219da7f: mov    rcx,QWORD PTR [rax]
    0x219da82: mov    rdi,rax
    0x219da85: mov    rsi,QWORD PTR [rsp+0x10]
    0x219da8a: mov    rdx,rbx
    0x219da8d: call   QWORD PTR [rcx+0x60]
    0x219da90: mov    rdi,rbx
    0x219da93: call   1f27520 <GameCore::Unit::Commands::Command::~Command()@plt>
    0x219da98: mov    rbp,QWORD PTR [rsp+0x30]
    0x219da9d: mov    r14,QWORD PTR [rsp+0x38]
    0x219daa2: mov    rbx,QWORD PTR [rsp+0x28]
    0x219daa7: add    r14,0x30
    0x219daab: cmp    r14,rbx
    0x219daae: jne    219d540
    0x219dab4: add    rsp,0xd8
    0x219dabb: pop    rbx
    0x219dabc: pop    r12
    0x219dabe: pop    r13
    0x219dac0: pop    r14
    0x219dac2: pop    r15
    0x219dac4: pop    rbp
    0x219dac5: ret
    0x219dac6: jmp    219dac8
    0x219dac8: mov    rbx,rax
    0x219dacb: lea    rdi,[rsp+0x58]
    0x219dad0: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x219dad5: mov    rdi,rbx
    0x219dad8: call   1f76d40 <_Unwind_Resume@plt>
    0x219dadd: jmp    219dadf
    0x219dadf: mov    rbx,rax
    0x219dae2: lea    rdi,[rsp+0x58]
    0x219dae7: call   1f27520 <GameCore::Unit::Commands::Command::~Command()@plt>
    0x219daec: mov    rdi,rbx
    0x219daef: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x219d470";
}
// XP2 pending 0x219f0f0
void GameCore::AI::Tactical::ExecuteChaseTargetMoves() {
    /* XP2 assembly
    0x219f0f0: push   rbp
    0x219f0f1: push   r15
    0x219f0f3: push   r14
    0x219f0f5: push   r13
    0x219f0f7: push   r12
    0x219f0f9: push   rbx
    0x219f0fa: sub    rsp,0x48
    0x219f0fe: mov    r12,rdi
    0x219f101: lea    rdi,[rsp+0x10]
    0x219f106: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x219f10b: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x219f110: mov    rcx,QWORD PTR [rax]
    0x219f113: mov    esi,0xa5819a7c
    0x219f118: mov    rdi,rax
    0x219f11b: call   QWORD PTR [rcx+0x48]
    0x219f11e: mov    QWORD PTR [rsp+0x8],rax
    0x219f123: lea    r15,[r12+0x198]
    0x219f12b: mov    rdi,r15
    0x219f12e: call   1f0fe40 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x219f133: mov    rbx,rax
    0x219f136: mov    rdi,r15
    0x219f139: call   1f3f0a0 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x219f13e: cmp    rbx,rax
    0x219f141: je     219f305
    0x219f147: lea    r14,[rsp+0x10]
    0x219f14c: nop    DWORD PTR [rax+0x0]
    0x219f150: mov    rdi,QWORD PTR [r12+0xa0]
    0x219f158: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x219f15d: mov    rbp,rax
    0x219f160: mov    rdi,rbx
    0x219f163: call   1f1d730 <GameCore::AI::TacticalUnit::GetID() const@plt>
    0x219f168: mov    rdi,rbp
    0x219f16b: mov    esi,eax
    0x219f16d: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x219f172: mov    r13,rax
    0x219f175: test   r13,r13
    0x219f178: je     219f2f0
    0x219f17e: mov    rdi,r13
    0x219f181: call   1f59500 <GameCore::Unit::CInstance::GetDomain() const@plt>
    0x219f186: cmp    eax,0x2
    0x219f189: jne    219f2f0
    0x219f18f: mov    rax,QWORD PTR [rip+0x1980ee2]        # 3b20078 <GameCore::AI::TARGET_LOW_PRIORITY_UNIT-0xe0844>
    0x219f196: mov    r8d,DWORD PTR [rax]
    0x219f199: mov    ecx,0x8
    0x219f19e: lea    rdi,[rsp+0x38]
    0x219f1a3: mov    rsi,r12
    0x219f1a6: mov    rdx,r13
    0x219f1a9: call   1e367b0 <GameCore::AI::Tactical::FindNearbyTarget(GameCore::Unit::Instance*, int, GameCore::AI::AiTargetType)@plt>
    0x219f1ae: mov    rax,QWORD PTR [rsp+0x38]
    0x219f1b3: mov    QWORD PTR [rsp+0x10],rax
    0x219f1b8: mov    rdi,r14
    0x219f1bb: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x219f1c0: test   al,al
    0x219f1c2: je     219f2f0
    0x219f1c8: lea    rbp,[rsp+0x40]
    0x219f1cd: mov    rdi,rbp
    0x219f1d0: mov    rsi,r14
    0x219f1d3: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x219f1d8: xor    ecx,ecx
    0x219f1da: mov    rdi,r12
    0x219f1dd: mov    rsi,r13
    0x219f1e0: mov    rdx,rbp
    0x219f1e3: call   1e34f90 <GameCore::AI::Tactical::MoveToEmptySpaceNearTarget(GameCore::Unit::Instance*, GameCore::PlotCoord, bool)@plt>
    0x219f1e8: test   al,al
    0x219f1ea: je     219f2f0
    0x219f1f0: cmp    QWORD PTR [rsp+0x8],0x0
    0x219f1f6: je     219f2c4
    0x219f1fc: mov    rdi,QWORD PTR [rsp+0x8]
    0x219f201: mov    rax,QWORD PTR [rdi]
    0x219f204: call   QWORD PTR [rax+0x38]
    0x219f207: test   al,al
    0x219f209: je     219f2c4
    0x219f20f: mov    rax,QWORD PTR [rsp+0x8]
    0x219f214: mov    rax,QWORD PTR [rax]
    0x219f217: mov    rax,QWORD PTR [rax+0x10]
    0x219f21b: mov    QWORD PTR [rsp+0x30],rax
    0x219f220: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x219f225: mov    rdi,rax
    0x219f228: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x219f22d: mov    DWORD PTR [rsp+0x1c],eax
    0x219f231: mov    rdi,QWORD PTR [r12+0xa0]
    0x219f239: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x219f23e: mov    DWORD PTR [rsp+0x18],eax
    0x219f242: mov    rdi,QWORD PTR [rip+0x1980e2f]        # 3b20078 <GameCore::AI::TARGET_LOW_PRIORITY_UNIT-0xe0844>
    0x219f249: call   1e02a70 <GameCore::AI::Targets::TargetName(GameCore::AI::AiTargetType const&)@plt>
    0x219f24e: mov    QWORD PTR [rsp+0x28],rax
    0x219f253: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x219f258: mov    rbp,rax
    0x219f25b: mov    rdi,r13
    0x219f25e: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x219f263: mov    rdi,rbp
    0x219f266: mov    esi,eax
    0x219f268: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x219f26d: mov    rdi,rax
    0x219f270: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x219f275: mov    QWORD PTR [rsp+0x20],rax
    0x219f27a: mov    rdi,r13
    0x219f27d: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x219f282: mov    r10d,eax
    0x219f285: mov    r11d,DWORD PTR [rsp+0x10]
    0x219f28a: mov    ebp,DWORD PTR [rsp+0x14]
    0x219f28e: mov    eax,0x0
    0x219f293: mov    rdi,QWORD PTR [rsp+0x8]
    0x219f298: lea    rsi,[rip+0xc908a4]        # 2e2fb43 <typeinfo name for GameCore::AI::SiteEvaluationJob+0x293>
    0x219f29f: mov    edx,DWORD PTR [rsp+0x1c]
    0x219f2a3: mov    ecx,DWORD PTR [rsp+0x18]
    0x219f2a7: lea    r8,[rip+0xc5b63c]        # 2dfa8ea <_fini+0x916>
    0x219f2ae: mov    r9,QWORD PTR [rsp+0x28]
    0x219f2b3: push   rbp
    0x219f2b4: push   r11
    0x219f2b6: push   r10
    0x219f2b8: push   QWORD PTR [rsp+0x38]
    0x219f2bc: call   QWORD PTR [rsp+0x50]
    0x219f2c0: add    rsp,0x20
    0x219f2c4: mov    rdi,r13
    0x219f2c7: call   1e3c890 <GameCore::Unit::Instance::FinishMoves()@plt>
    0x219f2cc: mov    esi,0x1
    0x219f2d1: mov    rdi,r13
    0x219f2d4: call   1f0b140 <GameCore::Unit::Instance::SetProcessedTurn(bool)@plt>
    0x219f2d9: mov    rdi,r13
    0x219f2dc: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x219f2e1: mov    rdi,r12
    0x219f2e4: mov    esi,eax
    0x219f2e6: call   1faca40 <GameCore::AI::Tactical::RemoveUnitFromTurnList(unsigned int)@plt>
    0x219f2eb: nop    DWORD PTR [rax+rax*1+0x0]
    0x219f2f0: add    rbx,0x30
    0x219f2f4: mov    rdi,r15
    0x219f2f7: call   1f3f0a0 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x219f2fc: cmp    rbx,rax
    0x219f2ff: jne    219f150
    0x219f305: add    rsp,0x48
    0x219f309: pop    rbx
    0x219f30a: pop    r12
    0x219f30c: pop    r13
    0x219f30e: pop    r14
    0x219f310: pop    r15
    0x219f312: pop    rbp
    0x219f313: ret
    */
    throw "TODO: reconstruct 0x219f0f0";
}
// XP2 pending 0x219f320
void GameCore::AI::Tactical::ExecuteCivilianAttack(const GameCore::AI::AiTarget & target) {
    /* XP2 assembly
    0x219f320: push   rbp
    0x219f321: push   r15
    0x219f323: push   r14
    0x219f325: push   r13
    0x219f327: push   r12
    0x219f329: push   rbx
    0x219f32a: sub    rsp,0x48
    0x219f32e: mov    r12,rsi
    0x219f331: mov    rbx,rdi
    0x219f334: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x219f339: mov    QWORD PTR [rsp+0x20],rax
    0x219f33e: mov    rdi,QWORD PTR [rbx+0xa0]
    0x219f345: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x219f34a: mov    r13,rax
    0x219f34d: mov    QWORD PTR [rsp+0x8],rbx
    0x219f352: lea    r15,[rbx+0x198]
    0x219f359: mov    rdi,r15
    0x219f35c: call   1f0fe40 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x219f361: mov    rbp,rax
    0x219f364: mov    rdi,r15
    0x219f367: call   1f3f0a0 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x219f36c: cmp    rbp,rax
    0x219f36f: je     219f486
    0x219f375: lea    rax,[r12+0x4]
    0x219f37a: mov    QWORD PTR [rsp+0x18],rax
    0x219f37f: lea    rax,[r12+0x10]
    0x219f384: mov    QWORD PTR [rsp+0x10],rax
    0x219f389: lea    r14,[rsp+0x28]
    0x219f38e: xchg   ax,ax
    0x219f390: mov    rdi,rbp
    0x219f393: call   1f1d730 <GameCore::AI::TacticalUnit::GetID() const@plt>
    0x219f398: mov    rdi,r13
    0x219f39b: mov    esi,eax
    0x219f39d: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x219f3a2: mov    rbx,rax
    0x219f3a5: test   rbx,rbx
    0x219f3a8: je     219f471
    0x219f3ae: mov    rdi,rbx
    0x219f3b1: call   1f16830 <GameCore::Unit::Instance::CanMove() const@plt>
    0x219f3b6: test   al,al
    0x219f3b8: je     219f471
    0x219f3be: mov    rdi,r14
    0x219f3c1: call   1eb4ce0 <GameCore::Unit::Operations::Request::Request()@plt>
    0x219f3c6: mov    rdi,QWORD PTR [rsp+0x18]
    0x219f3cb: mov    rsi,r14
    0x219f3ce: call   1e574e0 <GameCore::Unit::Operations::MoveTo::MakeRequest(GameCore::PlotCoord const&, GameCore::Unit::Operations::Request*)@plt>
    0x219f3d3: mov    rdi,QWORD PTR [rsp+0x30]
    0x219f3d8: mov    esi,0x10
    0x219f3dd: call   1dfea20 <GameCore::SharedParameters::Instance::SetModifiers(unsigned int)@plt>
    0x219f3e2: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x219f3e7: mov    r8,QWORD PTR [rax]
    0x219f3ea: xor    ecx,ecx
    0x219f3ec: mov    rdi,rax
    0x219f3ef: mov    rsi,rbx
    0x219f3f2: mov    rdx,r14
    0x219f3f5: call   QWORD PTR [r8+0x68]
    0x219f3f9: mov    rdi,rbx
    0x219f3fc: call   1e0bfc0 <GameCore::Unit::Instance::GetRangedCombat() const@plt>
    0x219f401: test   eax,eax
    0x219f403: jne    219f440
    0x219f405: mov    rdi,rbx
    0x219f408: call   1e93350 <GameCore::Unit::Instance::GetBombardCombat() const@plt>
    0x219f40d: test   eax,eax
    0x219f40f: jne    219f440
    0x219f411: mov    rdi,rbx
    0x219f414: call   1e3c890 <GameCore::Unit::Instance::FinishMoves()@plt>
    0x219f419: mov    esi,0x1
    0x219f41e: mov    rdi,rbx
    0x219f421: call   1f0b140 <GameCore::Unit::Instance::SetProcessedTurn(bool)@plt>
    0x219f426: mov    rdi,rbx
    0x219f429: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x219f42e: mov    rdi,QWORD PTR [rsp+0x8]
    0x219f433: mov    esi,eax
    0x219f435: call   1faca40 <GameCore::AI::Tactical::RemoveUnitFromTurnList(unsigned int)@plt>
    0x219f43a: nop    WORD PTR [rax+rax*1+0x0]
    0x219f440: mov    rdi,QWORD PTR [rsp+0x10]
    0x219f445: call   1e34320 <GameCore::Unit::CManager::GetUnit(GameCore::Player::ComponentID const&)@plt>
    0x219f44a: test   rax,rax
    0x219f44d: je     219f45c
    0x219f44f: mov    rdi,rax
    0x219f452: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x219f457: movzx  ebx,al
    0x219f45a: jmp    219f461
    0x219f45c: mov    ebx,0x1
    0x219f461: mov    rdi,r14
    0x219f464: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x219f469: test   ebx,ebx
    0x219f46b: jne    219f5a5
    0x219f471: add    rbp,0x30
    0x219f475: mov    rdi,r15
    0x219f478: call   1f3f0a0 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x219f47d: cmp    rbp,rax
    0x219f480: jne    219f390
    0x219f486: mov    rdi,r15
    0x219f489: call   1f0fe40 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x219f48e: mov    rbp,rax
    0x219f491: mov    rdi,r15
    0x219f494: call   1f3f0a0 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x219f499: cmp    rbp,rax
    0x219f49c: je     219f5a5
    0x219f4a2: add    r12,0x4
    0x219f4a6: cs nop WORD PTR [rax+rax*1+0x0]
    0x219f4b0: mov    rdi,rbp
    0x219f4b3: call   1f1d730 <GameCore::AI::TacticalUnit::GetID() const@plt>
    0x219f4b8: mov    rdi,r13
    0x219f4bb: mov    esi,eax
    0x219f4bd: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x219f4c2: mov    rbx,rax
    0x219f4c5: test   rbx,rbx
    0x219f4c8: je     219f590
    0x219f4ce: mov    rdi,rbx
    0x219f4d1: call   1f16830 <GameCore::Unit::Instance::CanMove() const@plt>
    0x219f4d6: test   al,al
    0x219f4d8: je     219f590
    0x219f4de: mov    rdi,rbx
    0x219f4e1: call   1e0bfc0 <GameCore::Unit::Instance::GetRangedCombat() const@plt>
    0x219f4e6: test   eax,eax
    0x219f4e8: jg     219f4fa
    0x219f4ea: mov    rdi,rbx
    0x219f4ed: call   1e93350 <GameCore::Unit::Instance::GetBombardCombat() const@plt>
    0x219f4f2: test   eax,eax
    0x219f4f4: jle    219f590
    0x219f4fa: mov    rdi,rbx
    0x219f4fd: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x219f502: mov    rdi,QWORD PTR [rsp+0x20]
    0x219f507: mov    rsi,rax
    0x219f50a: mov    rdx,r12
    0x219f50d: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x219f512: mov    r14d,eax
    0x219f515: mov    rdi,rbx
    0x219f518: call   1ec2d60 <GameCore::Unit::Instance::GetRange() const@plt>
    0x219f51d: cmp    r14d,eax
    0x219f520: jg     219f590
    0x219f522: lea    r14,[rsp+0x28]
    0x219f527: mov    rdi,r14
    0x219f52a: call   1eb4ce0 <GameCore::Unit::Operations::Request::Request()@plt>
    0x219f52f: mov    rdi,r12
    0x219f532: mov    rsi,r14
    0x219f535: call   1ed63a0 <GameCore::Unit::Operations::RangeAttack::MakeRequest(GameCore::PlotCoord const&, GameCore::Unit::Operations::Request*)@plt>
    0x219f53a: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x219f53f: mov    r8,QWORD PTR [rax]
    0x219f542: xor    ecx,ecx
    0x219f544: mov    rdi,rax
    0x219f547: mov    rsi,rbx
    0x219f54a: lea    rdx,[rsp+0x28]
    0x219f54f: call   QWORD PTR [r8+0x68]
    0x219f553: mov    rdi,rbx
    0x219f556: call   1e3c890 <GameCore::Unit::Instance::FinishMoves()@plt>
    0x219f55b: mov    esi,0x1
    0x219f560: mov    rdi,rbx
    0x219f563: call   1f0b140 <GameCore::Unit::Instance::SetProcessedTurn(bool)@plt>
    0x219f568: mov    rdi,rbx
    0x219f56b: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x219f570: mov    rdi,QWORD PTR [rsp+0x8]
    0x219f575: mov    esi,eax
    0x219f577: call   1faca40 <GameCore::AI::Tactical::RemoveUnitFromTurnList(unsigned int)@plt>
    0x219f57c: lea    rdi,[rsp+0x28]
    0x219f581: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x219f586: cs nop WORD PTR [rax+rax*1+0x0]
    0x219f590: add    rbp,0x30
    0x219f594: mov    rdi,r15
    0x219f597: call   1f3f0a0 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x219f59c: cmp    rbp,rax
    0x219f59f: jne    219f4b0
    0x219f5a5: add    rsp,0x48
    0x219f5a9: pop    rbx
    0x219f5aa: pop    r12
    0x219f5ac: pop    r13
    0x219f5ae: pop    r14
    0x219f5b0: pop    r15
    0x219f5b2: pop    rbp
    0x219f5b3: ret
    0x219f5b4: jmp    219f5b8
    0x219f5b6: jmp    219f5b8
    0x219f5b8: mov    rbx,rax
    0x219f5bb: lea    rdi,[rsp+0x28]
    0x219f5c0: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x219f5c5: mov    rdi,rbx
    0x219f5c8: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x219f320";
}
// XP2 pending 0x219f5d0
void GameCore::AI::Tactical::ExecuteCoastalRaids() {
    /* XP2 assembly
    0x219f5d0: push   rbp
    0x219f5d1: push   r15
    0x219f5d3: push   r14
    0x219f5d5: push   r13
    0x219f5d7: push   r12
    0x219f5d9: push   rbx
    0x219f5da: sub    rsp,0x28
    0x219f5de: mov    rbp,rdi
    0x219f5e1: mov    rdi,QWORD PTR [rbp+0xa0]
    0x219f5e8: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x219f5ed: mov    r14,rax
    0x219f5f0: add    rbp,0x198
    0x219f5f7: mov    rdi,rbp
    0x219f5fa: call   1f0fe40 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x219f5ff: mov    rbx,rax
    0x219f602: mov    rdi,rbp
    0x219f605: call   1f3f0a0 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x219f60a: mov    r15,rax
    0x219f60d: cmp    rbx,r15
    0x219f610: je     219f71d
    0x219f616: lea    r12,[rsp+0x8]
    0x219f61b: mov    r13,rsp
    0x219f61e: xchg   ax,ax
    0x219f620: mov    rdi,rbx
    0x219f623: call   1f1d730 <GameCore::AI::TacticalUnit::GetID() const@plt>
    0x219f628: mov    rdi,r14
    0x219f62b: mov    esi,eax
    0x219f62d: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x219f632: mov    rbp,rax
    0x219f635: test   rbp,rbp
    0x219f638: je     219f710
    0x219f63e: mov    rdi,rbp
    0x219f641: call   1f16830 <GameCore::Unit::Instance::CanMove() const@plt>
    0x219f646: test   al,al
    0x219f648: je     219f710
    0x219f64e: mov    rdi,rbx
    0x219f651: call   1f002c0 <GameCore::AI::TacticalUnit::GetIntermediateLocation() const@plt>
    0x219f656: mov    rdi,rax
    0x219f659: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x219f65e: test   al,al
    0x219f660: je     219f6ab
    0x219f662: mov    rdi,r12
    0x219f665: call   1eb4ce0 <GameCore::Unit::Operations::Request::Request()@plt>
    0x219f66a: mov    rdi,rbx
    0x219f66d: call   1f002c0 <GameCore::AI::TacticalUnit::GetIntermediateLocation() const@plt>
    0x219f672: mov    rdi,rax
    0x219f675: mov    rsi,r12
    0x219f678: call   1e574e0 <GameCore::Unit::Operations::MoveTo::MakeRequest(GameCore::PlotCoord const&, GameCore::Unit::Operations::Request*)@plt>
    0x219f67d: mov    rdi,QWORD PTR [rsp+0x10]
    0x219f682: mov    esi,0x10
    0x219f687: call   1dfea20 <GameCore::SharedParameters::Instance::SetModifiers(unsigned int)@plt>
    0x219f68c: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x219f691: mov    r8,QWORD PTR [rax]
    0x219f694: xor    ecx,ecx
    0x219f696: mov    rdi,rax
    0x219f699: mov    rsi,rbp
    0x219f69c: mov    rdx,r12
    0x219f69f: call   QWORD PTR [r8+0x68]
    0x219f6a3: mov    rdi,r12
    0x219f6a6: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x219f6ab: mov    rdi,rbx
    0x219f6ae: call   1fabc20 <GameCore::AI::TacticalUnit::GetTarget() const@plt>
    0x219f6b3: mov    rdi,rbp
    0x219f6b6: mov    rsi,rax
    0x219f6b9: call   1e65560 <GameCore::Unit::Operations::CoastalRaid::CanRaidPlot(GameCore::Unit::Instance const*, GameCore::Map::Plot::Instance const*)@plt>
    0x219f6be: test   al,al
    0x219f6c0: je     219f710
    0x219f6c2: mov    rdi,r12
    0x219f6c5: call   1eb4ce0 <GameCore::Unit::Operations::Request::Request()@plt>
    0x219f6ca: mov    rdi,rbx
    0x219f6cd: call   1fabc20 <GameCore::AI::TacticalUnit::GetTarget() const@plt>
    0x219f6d2: mov    rdi,r13
    0x219f6d5: mov    rsi,rax
    0x219f6d8: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x219f6dd: mov    rdi,r13
    0x219f6e0: mov    rsi,r12
    0x219f6e3: call   1ecf700 <GameCore::Unit::Operations::CoastalRaid::MakeRequest(GameCore::PlotCoord, GameCore::Unit::Operations::Request*)@plt>
    0x219f6e8: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x219f6ed: mov    r8,QWORD PTR [rax]
    0x219f6f0: xor    ecx,ecx
    0x219f6f2: mov    rdi,rax
    0x219f6f5: mov    rsi,rbp
    0x219f6f8: mov    rdx,r12
    0x219f6fb: call   QWORD PTR [r8+0x68]
    0x219f6ff: mov    rdi,r12
    0x219f702: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x219f707: nop    WORD PTR [rax+rax*1+0x0]
    0x219f710: add    rbx,0x30
    0x219f714: cmp    r15,rbx
    0x219f717: jne    219f620
    0x219f71d: add    rsp,0x28
    0x219f721: pop    rbx
    0x219f722: pop    r12
    0x219f724: pop    r13
    0x219f726: pop    r14
    0x219f728: pop    r15
    0x219f72a: pop    rbp
    0x219f72b: ret
    0x219f72c: jmp    219f72e
    0x219f72e: mov    rbx,rax
    0x219f731: lea    rdi,[rsp+0x8]
    0x219f736: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x219f73b: mov    rdi,rbx
    0x219f73e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x219f5d0";
}
// XP2 pending 0x219f750
void GameCore::AI::Tactical::ExecuteHealMoves() {
    /* XP2 assembly
    0x219f750: push   rbp
    0x219f751: push   r15
    0x219f753: push   r14
    0x219f755: push   r13
    0x219f757: push   r12
    0x219f759: push   rbx
    0x219f75a: sub    rsp,0xa8
    0x219f761: mov    r15,rdi
    0x219f764: lea    r14,[r15+0x198]
    0x219f76b: mov    rdi,r14
    0x219f76e: call   1f0fe40 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x219f773: mov    rbx,rax
    0x219f776: mov    rdi,r14
    0x219f779: call   1f3f0a0 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x219f77e: cmp    rbx,rax
    0x219f781: je     219fa00
    0x219f787: lea    r12,[rsp+0x50]
    0x219f78c: mov    rdi,QWORD PTR [r15+0xa0]
    0x219f793: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x219f798: mov    rbp,rax
    0x219f79b: mov    rdi,rbx
    0x219f79e: call   1f1d730 <GameCore::AI::TacticalUnit::GetID() const@plt>
    0x219f7a3: mov    rdi,rbp
    0x219f7a6: mov    esi,eax
    0x219f7a8: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x219f7ad: mov    r13,rax
    0x219f7b0: test   r13,r13
    0x219f7b3: je     219f86d
    0x219f7b9: mov    rdi,r12
    0x219f7bc: call   1eb4ce0 <GameCore::Unit::Operations::Request::Request()@plt>
    0x219f7c1: mov    rdi,r13
    0x219f7c4: call   1f59500 <GameCore::Unit::CInstance::GetDomain() const@plt>
    0x219f7c9: test   eax,eax
    0x219f7cb: jne    219f7ef
    0x219f7cd: mov    rdi,r13
    0x219f7d0: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x219f7d5: mov    rdi,rax
    0x219f7d8: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x219f7dd: mov    ebp,eax
    0x219f7df: mov    rdi,r13
    0x219f7e2: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x219f7e7: cmp    ebp,eax
    0x219f7e9: jne    219f887
    0x219f7ef: mov    rdi,r13
    0x219f7f2: call   1e4a660 <GameCore::Unit::Instance::IsFortifyable() const@plt>
    0x219f7f7: test   al,al
    0x219f7f9: je     219f810
    0x219f7fb: lea    rbp,[rsp+0x30]
    0x219f800: mov    rdi,rbp
    0x219f803: call   1f2afd0 <GameCore::Unit::Operations::Fortify::MakeRequest()@plt>
    0x219f808: jmp    219f81d
    0x219f80a: nop    WORD PTR [rax+rax*1+0x0]
    0x219f810: lea    rbp,[rsp+0x30]
    0x219f815: mov    rdi,rbp
    0x219f818: call   1e0b5b0 <GameCore::Unit::Operations::SkipTurn::MakeRequest()@plt>
    0x219f81d: mov    rdi,r12
    0x219f820: mov    rsi,rbp
    0x219f823: call   1fa1a90 <GameCore::Unit::Operations::Request::operator=(GameCore::Unit::Operations::Request&&)@plt>
    0x219f828: mov    rdi,rbp
    0x219f82b: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x219f830: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x219f835: mov    rbp,QWORD PTR [rax]
    0x219f838: xor    ecx,ecx
    0x219f83a: mov    rdi,rax
    0x219f83d: mov    rsi,r13
    0x219f840: mov    rdx,r12
    0x219f843: call   QWORD PTR [rbp+0x68]
    0x219f846: mov    esi,0x1
    0x219f84b: mov    rdi,r13
    0x219f84e: call   1f0b140 <GameCore::Unit::Instance::SetProcessedTurn(bool)@plt>
    0x219f853: mov    rdi,r13
    0x219f856: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x219f85b: mov    rdi,r15
    0x219f85e: mov    esi,eax
    0x219f860: call   1faca40 <GameCore::AI::Tactical::RemoveUnitFromTurnList(unsigned int)@plt>
    0x219f865: mov    rdi,r12
    0x219f868: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x219f86d: add    rbx,0x30
    0x219f871: mov    rdi,r14
    0x219f874: call   1f3f0a0 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x219f879: cmp    rbx,rax
    0x219f87c: jne    219f78c
    0x219f882: jmp    219fa00
    0x219f887: lea    rdi,[rsp+0x8]
    0x219f88c: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x219f891: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x219f896: mov    QWORD PTR [rsp+0x10],rax
    0x219f89b: mov    rdi,QWORD PTR [r15+0xa0]
    0x219f8a2: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x219f8a7: mov    rbp,rax
    0x219f8aa: mov    rdi,rbp
    0x219f8ad: call   1f00c70 <GameCore::Player::Cities::begin() const@plt>
    0x219f8b2: mov    QWORD PTR [rsp+0x30],rax
    0x219f8b7: mov    rdi,rbp
    0x219f8ba: call   1f27f60 <GameCore::Player::Cities::end() const@plt>
    0x219f8bf: mov    QWORD PTR [rsp+0x20],r15
    0x219f8c4: mov    QWORD PTR [rsp+0x28],r14
    0x219f8c9: mov    QWORD PTR [rsp+0x18],rax
    0x219f8ce: lea    rbp,[rsp+0x30]
    0x219f8d3: mov    rdi,rbp
    0x219f8d6: lea    rsi,[rsp+0x18]
    0x219f8db: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x219f8e0: test   al,al
    0x219f8e2: je     219f980
    0x219f8e8: mov    r15d,0xffffffff
    0x219f8ee: xchg   ax,ax
    0x219f8f0: mov    rdi,rbp
    0x219f8f3: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x219f8f8: mov    r12,rax
    0x219f8fb: mov    rdi,r13
    0x219f8fe: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x219f903: mov    r14,rax
    0x219f906: mov    rdi,r12
    0x219f909: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x219f90e: mov    rdi,QWORD PTR [rsp+0x10]
    0x219f913: mov    rsi,r14
    0x219f916: mov    rdx,rax
    0x219f919: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x219f91e: test   r15d,r15d
    0x219f921: js     219f928
    0x219f923: cmp    eax,r15d
    0x219f926: jge    219f95e
    0x219f928: mov    rdi,r12
    0x219f92b: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x219f930: mov    rax,QWORD PTR [rax]
    0x219f933: mov    QWORD PTR [rsp+0x8],rax
    0x219f938: mov    rdi,r13
    0x219f93b: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x219f940: mov    rbp,rax
    0x219f943: mov    rdi,r12
    0x219f946: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x219f94b: mov    rdi,QWORD PTR [rsp+0x10]
    0x219f950: mov    rsi,rbp
    0x219f953: mov    rdx,rax
    0x219f956: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x219f95b: mov    r15d,eax
    0x219f95e: lea    rbp,[rsp+0x30]
    0x219f963: mov    rdi,rbp
    0x219f966: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x219f96b: mov    rdi,rbp
    0x219f96e: lea    rsi,[rsp+0x18]
    0x219f973: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x219f978: test   al,al
    0x219f97a: jne    219f8f0
    0x219f980: lea    rdi,[rsp+0x8]
    0x219f985: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x219f98a: test   al,al
    0x219f98c: mov    r14,QWORD PTR [rsp+0x28]
    0x219f991: lea    r12,[rsp+0x50]
    0x219f996: mov    r15,QWORD PTR [rsp+0x20]
    0x219f99b: je     219f830
    0x219f9a1: mov    QWORD PTR [rsp+0x90],0x0
    0x219f9ad: mov    edx,0x10
    0x219f9b2: mov    r8d,0x7fffffff
    0x219f9b8: mov    rdi,r13
    0x219f9bb: lea    rsi,[rsp+0x8]
    0x219f9c0: mov    rcx,rsi
    0x219f9c3: lea    rax,[rsp+0x70]
    0x219f9c8: mov    r9,rax
    0x219f9cb: call   1edde60 <GameCore::Unit::Placement::IsValidLocation(GameCore::Unit::Instance const*, GameCore::PlotCoord const&, unsigned int, GameCore::PlotCoord*, int, std::__1::function<bool (GameCore::Map::Plot::Instance const*, GameCore::Unit::Instance const*, GameCore::Definition::Unit const*)>)@plt>
    0x219f9d0: mov    ebp,eax
    0x219f9d2: lea    rdi,[rsp+0x70]
    0x219f9d7: call   1f89d70 <std::__1::function<bool (GameCore::Map::Plot::Instance const*, GameCore::Unit::Instance const*, GameCore::Definition::Unit const*)>::~function()@plt>
    0x219f9dc: test   ebp,ebp
    0x219f9de: jne    219f830
    0x219f9e4: mov    esi,DWORD PTR [rsp+0x8]
    0x219f9e8: mov    edx,DWORD PTR [rsp+0xc]
    0x219f9ec: xor    ecx,ecx
    0x219f9ee: lea    rbp,[rsp+0x30]
    0x219f9f3: mov    rdi,rbp
    0x219f9f6: call   1f3e370 <GameCore::Unit::Operations::MoveTo::MakeRequest(int, int, int)@plt>
    0x219f9fb: jmp    219f81d
    0x219fa00: add    rsp,0xa8
    0x219fa07: pop    rbx
    0x219fa08: pop    r12
    0x219fa0a: pop    r13
    0x219fa0c: pop    r14
    0x219fa0e: pop    r15
    0x219fa10: pop    rbp
    0x219fa11: ret
    0x219fa12: jmp    219fa2f
    0x219fa14: mov    rbx,rax
    0x219fa17: lea    rdi,[rsp+0x70]
    0x219fa1c: call   1f89d70 <std::__1::function<bool (GameCore::Map::Plot::Instance const*, GameCore::Unit::Instance const*, GameCore::Definition::Unit const*)>::~function()@plt>
    0x219fa21: jmp    219fa32
    0x219fa23: jmp    219fa2f
    0x219fa25: jmp    219fa2f
    0x219fa27: jmp    219fa2f
    0x219fa29: jmp    219fa2f
    0x219fa2b: jmp    219fa2f
    0x219fa2d: jmp    219fa2f
    0x219fa2f: mov    rbx,rax
    0x219fa32: lea    rdi,[rsp+0x50]
    0x219fa37: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x219fa3c: mov    rdi,rbx
    0x219fa3f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x219f750";
}
// XP2 pending 0x219fa50
void GameCore::AI::Tactical::ExecuteLeaderFormationMoves() {
    /* XP2 assembly
    0x219fa50: push   rbp
    0x219fa51: push   r15
    0x219fa53: push   r14
    0x219fa55: push   r13
    0x219fa57: push   r12
    0x219fa59: push   rbx
    0x219fa5a: sub    rsp,0x48
    0x219fa5e: mov    r15,rdi
    0x219fa61: lea    rbp,[r15+0x198]
    0x219fa68: mov    rdi,rbp
    0x219fa6b: call   1f0fe40 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x219fa70: mov    rbx,rax
    0x219fa73: mov    QWORD PTR [rsp+0x10],rbp
    0x219fa78: mov    rdi,rbp
    0x219fa7b: call   1f3f0a0 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x219fa80: cmp    rbx,rax
    0x219fa83: je     219fc2b
    0x219fa89: lea    r12,[rsp+0x28]
    0x219fa8e: xchg   ax,ax
    0x219fa90: mov    rdi,QWORD PTR [r15+0xa0]
    0x219fa97: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x219fa9c: mov    rbp,rax
    0x219fa9f: mov    rdi,rbx
    0x219faa2: call   1f1d730 <GameCore::AI::TacticalUnit::GetID() const@plt>
    0x219faa7: mov    rdi,rbp
    0x219faaa: mov    esi,eax
    0x219faac: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x219fab1: mov    r13,rax
    0x219fab4: test   r13,r13
    0x219fab7: je     219fc14
    0x219fabd: mov    r14,r15
    0x219fac0: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x219fac5: mov    r15,r12
    0x219fac8: mov    r12,rax
    0x219facb: mov    rax,QWORD PTR [r12]
    0x219facf: mov    rax,QWORD PTR [rax+0x68]
    0x219fad3: mov    QWORD PTR [rsp+0x18],rax
    0x219fad8: mov    rdi,rbx
    0x219fadb: call   1fabc20 <GameCore::AI::TacticalUnit::GetTarget() const@plt>
    0x219fae0: lea    rdi,[rsp+0x8]
    0x219fae5: mov    rsi,rax
    0x219fae8: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x219faed: mov    ebp,DWORD PTR [rsp+0x8]
    0x219faf1: mov    rdi,rbx
    0x219faf4: call   1fabc20 <GameCore::AI::TacticalUnit::GetTarget() const@plt>
    0x219faf9: lea    rdi,[rsp+0x20]
    0x219fafe: mov    rsi,rax
    0x219fb01: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x219fb06: mov    edx,DWORD PTR [rsp+0x24]
    0x219fb0a: xor    ecx,ecx
    0x219fb0c: mov    rdi,r15
    0x219fb0f: mov    esi,ebp
    0x219fb11: call   1f3e370 <GameCore::Unit::Operations::MoveTo::MakeRequest(int, int, int)@plt>
    0x219fb16: xor    ecx,ecx
    0x219fb18: mov    rdi,r12
    0x219fb1b: mov    r12,r15
    0x219fb1e: mov    rsi,r13
    0x219fb21: mov    rdx,r12
    0x219fb24: call   QWORD PTR [rsp+0x18]
    0x219fb28: mov    rdi,r12
    0x219fb2b: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x219fb30: mov    rdi,r13
    0x219fb33: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x219fb38: mov    rbp,rax
    0x219fb3b: mov    rdi,rbx
    0x219fb3e: call   1fabc20 <GameCore::AI::TacticalUnit::GetTarget() const@plt>
    0x219fb43: cmp    rbp,rax
    0x219fb46: mov    r15,r14
    0x219fb49: jne    219fbf5
    0x219fb4f: mov    rdi,r12
    0x219fb52: call   1f840e0 <GameCore::Unit::Commands::Request::Request()@plt>
    0x219fb57: mov    rdi,QWORD PTR [r15+0xa0]
    0x219fb5e: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x219fb63: mov    ebp,eax
    0x219fb65: mov    rdi,rbx
    0x219fb68: call   1f20e60 <GameCore::AI::TacticalUnit::GetAuxIntData() const@plt>
    0x219fb6d: lea    r14,[rsp+0x8]
    0x219fb72: mov    rdi,r14
    0x219fb75: mov    esi,ebp
    0x219fb77: mov    edx,eax
    0x219fb79: call   1fb3c20 <GameCore::Player::UnitID::UnitID(GameCore::PlayerTypes, unsigned int)@plt>
    0x219fb7e: mov    rdi,r14
    0x219fb81: mov    rsi,r12
    0x219fb84: call   1f52960 <GameCore::Unit::Commands::EnterFormation::MakeRequests(GameCore::Player::UnitID const&, GameCore::Unit::Commands::Request*)@plt>
    0x219fb89: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x219fb8e: mov    rbp,QWORD PTR [rax]
    0x219fb91: xor    ecx,ecx
    0x219fb93: xor    r8d,r8d
    0x219fb96: mov    rdi,rax
    0x219fb99: mov    rsi,r13
    0x219fb9c: mov    rdx,r12
    0x219fb9f: call   QWORD PTR [rbp+0x50]
    0x219fba2: test   al,al
    0x219fba4: je     219fbed
    0x219fba6: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x219fbab: mov    rcx,QWORD PTR [rax]
    0x219fbae: mov    rdi,rax
    0x219fbb1: mov    rsi,r13
    0x219fbb4: mov    rdx,r12
    0x219fbb7: call   QWORD PTR [rcx+0x60]
    0x219fbba: mov    rdi,QWORD PTR [r15+0xa0]
    0x219fbc1: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x219fbc6: mov    rbp,rax
    0x219fbc9: mov    rdi,rbx
    0x219fbcc: call   1f20e60 <GameCore::AI::TacticalUnit::GetAuxIntData() const@plt>
    0x219fbd1: mov    rdi,rbp
    0x219fbd4: mov    esi,eax
    0x219fbd6: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x219fbdb: test   rax,rax
    0x219fbde: je     219fbed
    0x219fbe0: mov    esi,0x1
    0x219fbe5: mov    rdi,rax
    0x219fbe8: call   1f0b140 <GameCore::Unit::Instance::SetProcessedTurn(bool)@plt>
    0x219fbed: mov    rdi,r12
    0x219fbf0: call   1f27520 <GameCore::Unit::Commands::Command::~Command()@plt>
    0x219fbf5: mov    esi,0x1
    0x219fbfa: mov    rdi,r13
    0x219fbfd: call   1f0b140 <GameCore::Unit::Instance::SetProcessedTurn(bool)@plt>
    0x219fc02: mov    rdi,r13
    0x219fc05: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x219fc0a: mov    rdi,r15
    0x219fc0d: mov    esi,eax
    0x219fc0f: call   1faca40 <GameCore::AI::Tactical::RemoveUnitFromTurnList(unsigned int)@plt>
    0x219fc14: add    rbx,0x30
    0x219fc18: mov    rdi,QWORD PTR [rsp+0x10]
    0x219fc1d: call   1f3f0a0 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x219fc22: cmp    rbx,rax
    0x219fc25: jne    219fa90
    0x219fc2b: add    rsp,0x48
    0x219fc2f: pop    rbx
    0x219fc30: pop    r12
    0x219fc32: pop    r13
    0x219fc34: pop    r14
    0x219fc36: pop    r15
    0x219fc38: pop    rbp
    0x219fc39: ret
    0x219fc3a: jmp    219fc3e
    0x219fc3c: jmp    219fc3e
    0x219fc3e: mov    rbx,rax
    0x219fc41: lea    rdi,[rsp+0x28]
    0x219fc46: call   1f27520 <GameCore::Unit::Commands::Command::~Command()@plt>
    0x219fc4b: mov    rdi,rbx
    0x219fc4e: call   1f76d40 <_Unwind_Resume@plt>
    0x219fc53: mov    rbx,rax
    0x219fc56: lea    rdi,[rsp+0x28]
    0x219fc5b: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x219fc60: mov    rdi,rbx
    0x219fc63: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x219fa50";
}
// XP2 pending 0x219fcb0
void GameCore::AI::Tactical::ExecuteMakeFormationMoves() {
    /* XP2 assembly
    0x219fcb0: push   rbp
    0x219fcb1: push   r15
    0x219fcb3: push   r14
    0x219fcb5: push   r13
    0x219fcb7: push   r12
    0x219fcb9: push   rbx
    0x219fcba: sub    rsp,0x28
    0x219fcbe: mov    r14,rdi
    0x219fcc1: lea    rbp,[r14+0x198]
    0x219fcc8: mov    rdi,rbp
    0x219fccb: call   1f0fe40 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x219fcd0: mov    rbx,rax
    0x219fcd3: mov    rdi,rbp
    0x219fcd6: call   1f3f0a0 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x219fcdb: mov    r15,rax
    0x219fcde: cmp    rbx,r15
    0x219fce1: je     219fe2d
    0x219fce7: lea    r12,[rsp+0x8]
    0x219fcec: nop    DWORD PTR [rax+0x0]
    0x219fcf0: mov    rdi,QWORD PTR [r14+0xa0]
    0x219fcf7: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x219fcfc: mov    rbp,rax
    0x219fcff: mov    rdi,rbx
    0x219fd02: call   1f1d730 <GameCore::AI::TacticalUnit::GetID() const@plt>
    0x219fd07: mov    rdi,rbp
    0x219fd0a: mov    esi,eax
    0x219fd0c: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x219fd11: mov    r13,rax
    0x219fd14: mov    rdi,QWORD PTR [r14+0xa0]
    0x219fd1b: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x219fd20: mov    rbp,rax
    0x219fd23: mov    rdi,rbx
    0x219fd26: call   1f20e60 <GameCore::AI::TacticalUnit::GetAuxIntData() const@plt>
    0x219fd2b: mov    rdi,rbp
    0x219fd2e: mov    esi,eax
    0x219fd30: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x219fd35: mov    rbp,rax
    0x219fd38: test   r13,r13
    0x219fd3b: je     219fe20
    0x219fd41: test   rbp,rbp
    0x219fd44: je     219fe20
    0x219fd4a: mov    rdi,r13
    0x219fd4d: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x219fd52: test   al,al
    0x219fd54: jne    219fe20
    0x219fd5a: mov    rdi,rbp
    0x219fd5d: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x219fd62: test   al,al
    0x219fd64: jne    219fe20
    0x219fd6a: mov    rdi,r12
    0x219fd6d: call   1f840e0 <GameCore::Unit::Commands::Request::Request()@plt>
    0x219fd72: mov    rdi,r13
    0x219fd75: call   1f7c000 <GameCore::Unit::Instance::GetMilitaryFormation() const@plt>
    0x219fd7a: mov    rdi,QWORD PTR [r14+0xa0]
    0x219fd81: test   eax,eax
    0x219fd83: je     219fda2
    0x219fd85: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x219fd8a: mov    ebp,eax
    0x219fd8c: mov    rdi,rbx
    0x219fd8f: call   1f20e60 <GameCore::AI::TacticalUnit::GetAuxIntData() const@plt>
    0x219fd94: mov    edi,ebp
    0x219fd96: mov    esi,eax
    0x219fd98: mov    rdx,r12
    0x219fd9b: call   1f757e0 <GameCore::Unit::Commands::FormArmy::MakeRequests(GameCore::PlayerTypes, unsigned int, GameCore::Unit::Commands::Request*)@plt>
    0x219fda0: jmp    219fdbd
    0x219fda2: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x219fda7: mov    ebp,eax
    0x219fda9: mov    rdi,rbx
    0x219fdac: call   1f20e60 <GameCore::AI::TacticalUnit::GetAuxIntData() const@plt>
    0x219fdb1: mov    edi,ebp
    0x219fdb3: mov    esi,eax
    0x219fdb5: mov    rdx,r12
    0x219fdb8: call   1e657f0 <GameCore::Unit::Commands::FormCorps::MakeRequests(GameCore::PlayerTypes, unsigned int, GameCore::Unit::Commands::Request*)@plt>
    0x219fdbd: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x219fdc2: mov    rbp,QWORD PTR [rax]
    0x219fdc5: xor    ecx,ecx
    0x219fdc7: xor    r8d,r8d
    0x219fdca: mov    rdi,rax
    0x219fdcd: mov    rsi,r13
    0x219fdd0: mov    rdx,r12
    0x219fdd3: call   QWORD PTR [rbp+0x50]
    0x219fdd6: test   al,al
    0x219fdd8: je     219fe0d
    0x219fdda: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x219fddf: mov    rcx,QWORD PTR [rax]
    0x219fde2: mov    rdi,rax
    0x219fde5: mov    rsi,r13
    0x219fde8: mov    rdx,r12
    0x219fdeb: call   QWORD PTR [rcx+0x60]
    0x219fdee: mov    esi,0x1
    0x219fdf3: mov    rdi,r13
    0x219fdf6: call   1f0b140 <GameCore::Unit::Instance::SetProcessedTurn(bool)@plt>
    0x219fdfb: mov    rdi,r13
    0x219fdfe: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x219fe03: mov    rdi,r14
    0x219fe06: mov    esi,eax
    0x219fe08: call   1faca40 <GameCore::AI::Tactical::RemoveUnitFromTurnList(unsigned int)@plt>
    0x219fe0d: mov    rdi,r12
    0x219fe10: call   1f27520 <GameCore::Unit::Commands::Command::~Command()@plt>
    0x219fe15: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x219fe20: add    rbx,0x30
    0x219fe24: cmp    r15,rbx
    0x219fe27: jne    219fcf0
    0x219fe2d: add    rsp,0x28
    0x219fe31: pop    rbx
    0x219fe32: pop    r12
    0x219fe34: pop    r13
    0x219fe36: pop    r14
    0x219fe38: pop    r15
    0x219fe3a: pop    rbp
    0x219fe3b: ret
    0x219fe3c: mov    rbx,rax
    0x219fe3f: lea    rdi,[rsp+0x8]
    0x219fe44: call   1f27520 <GameCore::Unit::Commands::Command::~Command()@plt>
    0x219fe49: mov    rdi,rbx
    0x219fe4c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x219fcb0";
}
// XP2 pending 0x219fff0
void GameCore::AI::Tactical::ExecutePillage(const GameCore::AI::AiTarget & target) {
    /* XP2 assembly
    0x219fff0: push   rbp
    0x219fff1: push   r15
    0x219fff3: push   r14
    0x219fff5: push   r13
    0x219fff7: push   r12
    0x219fff9: push   rbx
    0x219fffa: sub    rsp,0x88
    0x21a0001: mov    r15,rsi
    0x21a0004: mov    rbx,rdi
    0x21a0007: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x21a000c: mov    rdi,QWORD PTR [rbx+0xa0]
    0x21a0013: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x21a0018: mov    r12,rax
    0x21a001b: mov    QWORD PTR [rsp+0x20],rbx
    0x21a0020: lea    r13,[rbx+0x198]
    0x21a0027: mov    rdi,r13
    0x21a002a: call   1f0fe40 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x21a002f: mov    rbx,rax
    0x21a0032: mov    rdi,r13
    0x21a0035: call   1f3f0a0 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x21a003a: cmp    rbx,rax
    0x21a003d: je     21a02b5
    0x21a0043: lea    rax,[r15+0x4]
    0x21a0047: mov    QWORD PTR [rsp+0x8],rax
    0x21a004c: nop    DWORD PTR [rax+0x0]
    0x21a0050: mov    rdi,rbx
    0x21a0053: call   1f1d730 <GameCore::AI::TacticalUnit::GetID() const@plt>
    0x21a0058: mov    rdi,r12
    0x21a005b: mov    esi,eax
    0x21a005d: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x21a0062: mov    r14,rax
    0x21a0065: test   r14,r14
    0x21a0068: je     21a02a0
    0x21a006e: mov    rdi,r14
    0x21a0071: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x21a0076: test   al,al
    0x21a0078: jne    21a02a0
    0x21a007e: mov    rdi,r14
    0x21a0081: call   1f7c490 <GameCore::Unit::Instance::IsDead() const@plt>
    0x21a0086: test   al,al
    0x21a0088: jne    21a02a0
    0x21a008e: mov    rdi,r14
    0x21a0091: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x21a0096: mov    rdi,rax
    0x21a0099: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x21a009e: test   al,al
    0x21a00a0: je     21a02a0
    0x21a00a6: mov    rdi,r14
    0x21a00a9: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x21a00ae: mov    rdi,rax
    0x21a00b1: mov    rsi,QWORD PTR [rsp+0x8]
    0x21a00b6: call   1fac980 <GameCore::TPlotCoord2<int>::operator!=(GameCore::TPlotCoord2<int> const&) const@plt>
    0x21a00bb: test   al,al
    0x21a00bd: je     21a0116
    0x21a00bf: mov    rdi,r14
    0x21a00c2: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x21a00c7: mov    rdi,rax
    0x21a00ca: call   1fb8ff8 <GameCore::Map::Plot::Instance::GetImprovementType() const@plt>
    0x21a00cf: cmp    eax,0xffffffff
    0x21a00d2: je     21a00e6
    0x21a00d4: mov    eax,DWORD PTR [r15]
    0x21a00d7: mov    rcx,QWORD PTR [rip+0x19668ca]        # 3b069a8 <GameCore::AI::TARGET_ENEMY_IMPROVEMENT-0xf9f20>
    0x21a00de: cmp    eax,DWORD PTR [rcx]
    0x21a00e0: je     21a02a0
    0x21a00e6: mov    rdi,r14
    0x21a00e9: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x21a00ee: mov    rcx,QWORD PTR [rax]
    0x21a00f1: mov    rdi,rax
    0x21a00f4: call   QWORD PTR [rcx+0x38]
    0x21a00f7: mov    rdi,rax
    0x21a00fa: call   1f985f0 <GameCore::Map::Plot::CityAttributes::GetDistrictType() const@plt>
    0x21a00ff: cmp    eax,0xffffffff
    0x21a0102: je     21a0116
    0x21a0104: mov    eax,DWORD PTR [r15]
    0x21a0107: mov    rcx,QWORD PTR [rip+0x196ac5a]        # 3b0ad68 <GameCore::AI::TARGET_ENEMY_PASSIVE_DISTRICT-0xf5b38>
    0x21a010e: cmp    eax,DWORD PTR [rcx]
    0x21a0110: je     21a02a0
    0x21a0116: mov    rdi,r14
    0x21a0119: call   1f16830 <GameCore::Unit::Instance::CanMove() const@plt>
    0x21a011e: test   al,al
    0x21a0120: je     21a0280
    0x21a0126: mov    QWORD PTR [rsp+0x18],r15
    0x21a012b: mov    rdi,r14
    0x21a012e: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x21a0133: mov    QWORD PTR [rsp+0x70],0x0
    0x21a013c: xor    edx,edx
    0x21a013e: xor    ecx,ecx
    0x21a0140: mov    r8d,0x7fffffff
    0x21a0146: mov    rdi,rax
    0x21a0149: mov    rsi,QWORD PTR [rsp+0x8]
    0x21a014e: lea    rbp,[rsp+0x50]
    0x21a0153: mov    r9,rbp
    0x21a0156: call   1e26660 <GameCore::Unit::Placement::IsValidLocation(GameCore::Formation::Instance const*, GameCore::PlotCoord const&, unsigned int, GameCore::PlotCoord*, int, std::__1::function<bool (GameCore::Map::Plot::Instance const*, GameCore::Unit::Instance const*, GameCore::Definition::Unit const*)>)@plt>
    0x21a015b: mov    r15d,eax
    0x21a015e: mov    rdi,rbp
    0x21a0161: call   1f89d70 <std::__1::function<bool (GameCore::Map::Plot::Instance const*, GameCore::Unit::Instance const*, GameCore::Definition::Unit const*)>::~function()@plt>
    0x21a0166: test   r15d,r15d
    0x21a0169: mov    r15,QWORD PTR [rsp+0x18]
    0x21a016e: je     21a0280
    0x21a0174: mov    rdi,r14
    0x21a0177: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x21a017c: mov    rdi,rax
    0x21a017f: mov    rsi,QWORD PTR [rsp+0x8]
    0x21a0184: call   1fac980 <GameCore::TPlotCoord2<int>::operator!=(GameCore::TPlotCoord2<int> const&) const@plt>
    0x21a0189: test   al,al
    0x21a018b: je     21a01c4
    0x21a018d: mov    rdi,rbx
    0x21a0190: call   1f1d730 <GameCore::AI::TacticalUnit::GetID() const@plt>
    0x21a0195: mov    r15d,eax
    0x21a0198: lea    rbp,[rsp+0x48]
    0x21a019d: mov    rdi,rbp
    0x21a01a0: mov    rsi,QWORD PTR [rsp+0x8]
    0x21a01a5: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x21a01aa: mov    ecx,0x1
    0x21a01af: mov    rdi,QWORD PTR [rsp+0x20]
    0x21a01b4: mov    esi,r15d
    0x21a01b7: mov    r15,QWORD PTR [rsp+0x18]
    0x21a01bc: mov    rdx,rbp
    0x21a01bf: call   1e9c180 <GameCore::AI::Tactical::ExecuteMoveToPlot(unsigned int, GameCore::PlotCoord, bool)@plt>
    0x21a01c4: mov    rdi,r14
    0x21a01c7: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x21a01cc: mov    rdi,rax
    0x21a01cf: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x21a01d4: test   al,al
    0x21a01d6: je     21a025f
    0x21a01dc: mov    rdi,r14
    0x21a01df: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x21a01e4: test   al,al
    0x21a01e6: jne    21a025f
    0x21a01e8: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x21a01ed: mov    r15,rax
    0x21a01f0: mov    rax,QWORD PTR [r15]
    0x21a01f3: mov    rax,QWORD PTR [rax+0x68]
    0x21a01f7: mov    QWORD PTR [rsp+0x10],rax
    0x21a01fc: lea    rbp,[rsp+0x28]
    0x21a0201: mov    rdi,rbp
    0x21a0204: call   1eae9c0 <GameCore::Unit::Operations::Pillage::MakeRequest()@plt>
    0x21a0209: xor    ecx,ecx
    0x21a020b: mov    rdi,r15
    0x21a020e: mov    rsi,r14
    0x21a0211: mov    rdx,rbp
    0x21a0214: call   QWORD PTR [rsp+0x10]
    0x21a0218: mov    rdi,rbp
    0x21a021b: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x21a0220: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x21a0225: mov    r15,rax
    0x21a0228: mov    rax,QWORD PTR [r15]
    0x21a022b: mov    rax,QWORD PTR [rax+0x68]
    0x21a022f: mov    QWORD PTR [rsp+0x10],rax
    0x21a0234: lea    rdi,[rsp+0x28]
    0x21a0239: call   1e0b5b0 <GameCore::Unit::Operations::SkipTurn::MakeRequest()@plt>
    0x21a023e: xor    ecx,ecx
    0x21a0240: mov    rdi,r15
    0x21a0243: lea    rbp,[rsp+0x28]
    0x21a0248: mov    rsi,r14
    0x21a024b: mov    rdx,rbp
    0x21a024e: call   QWORD PTR [rsp+0x10]
    0x21a0252: mov    rdi,rbp
    0x21a0255: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x21a025a: mov    r15,QWORD PTR [rsp+0x18]
    0x21a025f: mov    rdi,r14
    0x21a0262: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x21a0267: mov    rdi,QWORD PTR [rsp+0x20]
    0x21a026c: mov    esi,eax
    0x21a026e: call   1faca40 <GameCore::AI::Tactical::RemoveUnitFromTurnList(unsigned int)@plt>
    0x21a0273: mov    esi,0x1
    0x21a0278: mov    rdi,r14
    0x21a027b: call   1f0b140 <GameCore::Unit::Instance::SetProcessedTurn(bool)@plt>
    0x21a0280: mov    rdi,r14
    0x21a0283: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x21a0288: mov    rdi,rax
    0x21a028b: mov    rsi,QWORD PTR [rsp+0x8]
    0x21a0290: call   1f71b90 <GameCore::TPlotCoord2<int>::operator==(GameCore::TPlotCoord2<int> const&) const@plt>
    0x21a0295: test   al,al
    0x21a0297: jne    21a02b5
    0x21a0299: nop    DWORD PTR [rax+0x0]
    0x21a02a0: add    rbx,0x30
    0x21a02a4: mov    rdi,r13
    0x21a02a7: call   1f3f0a0 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x21a02ac: cmp    rbx,rax
    0x21a02af: jne    21a0050
    0x21a02b5: add    rsp,0x88
    0x21a02bc: pop    rbx
    0x21a02bd: pop    r12
    0x21a02bf: pop    r13
    0x21a02c1: pop    r14
    0x21a02c3: pop    r15
    0x21a02c5: pop    rbp
    0x21a02c6: ret
    0x21a02c7: jmp    21a02c9
    0x21a02c9: mov    rbx,rax
    0x21a02cc: lea    rdi,[rsp+0x28]
    0x21a02d1: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x21a02d6: mov    rdi,rbx
    0x21a02d9: call   1f76d40 <_Unwind_Resume@plt>
    0x21a02de: mov    rbx,rax
    0x21a02e1: lea    rdi,[rsp+0x50]
    0x21a02e6: call   1f89d70 <std::__1::function<bool (GameCore::Map::Plot::Instance const*, GameCore::Unit::Instance const*, GameCore::Definition::Unit const*)>::~function()@plt>
    0x21a02eb: mov    rdi,rbx
    0x21a02ee: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x219fff0";
}
// XP2 pending 0x21a0300
void GameCore::AI::Tactical::ExecutePlunder(const GameCore::AI::AiTarget & target) {
    /* XP2 assembly
    0x21a0300: push   rbp
    0x21a0301: push   r15
    0x21a0303: push   r14
    0x21a0305: push   r13
    0x21a0307: push   r12
    0x21a0309: push   rbx
    0x21a030a: sub    rsp,0x78
    0x21a030e: mov    r15,rsi
    0x21a0311: mov    rbx,rdi
    0x21a0314: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x21a0319: mov    rdi,QWORD PTR [rbx+0xa0]
    0x21a0320: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x21a0325: mov    r12,rax
    0x21a0328: mov    QWORD PTR [rsp+0x10],rbx
    0x21a032d: lea    r13,[rbx+0x198]
    0x21a0334: mov    rdi,r13
    0x21a0337: call   1f0fe40 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x21a033c: mov    rbx,rax
    0x21a033f: mov    rdi,r13
    0x21a0342: call   1f3f0a0 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x21a0347: cmp    rbx,rax
    0x21a034a: je     21a0555
    0x21a0350: add    r15,0x4
    0x21a0354: lea    r14,[rsp+0x40]
    0x21a0359: mov    QWORD PTR [rsp+0x8],r15
    0x21a035e: xchg   ax,ax
    0x21a0360: mov    rdi,rbx
    0x21a0363: call   1f1d730 <GameCore::AI::TacticalUnit::GetID() const@plt>
    0x21a0368: mov    rdi,r12
    0x21a036b: mov    esi,eax
    0x21a036d: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x21a0372: mov    rbp,rax
    0x21a0375: test   rbp,rbp
    0x21a0378: je     21a0540
    0x21a037e: mov    rdi,rbp
    0x21a0381: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x21a0386: test   al,al
    0x21a0388: jne    21a0540
    0x21a038e: mov    rdi,rbp
    0x21a0391: call   1f7c490 <GameCore::Unit::Instance::IsDead() const@plt>
    0x21a0396: test   al,al
    0x21a0398: jne    21a0540
    0x21a039e: mov    rdi,rbp
    0x21a03a1: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x21a03a6: mov    rdi,rax
    0x21a03a9: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x21a03ae: test   al,al
    0x21a03b0: je     21a0540
    0x21a03b6: mov    rdi,rbp
    0x21a03b9: call   1f16830 <GameCore::Unit::Instance::CanMove() const@plt>
    0x21a03be: test   al,al
    0x21a03c0: je     21a0528
    0x21a03c6: mov    rdi,rbp
    0x21a03c9: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x21a03ce: mov    QWORD PTR [rsp+0x60],0x0
    0x21a03d7: xor    edx,edx
    0x21a03d9: xor    ecx,ecx
    0x21a03db: mov    r8d,0x7fffffff
    0x21a03e1: mov    rdi,rax
    0x21a03e4: mov    rsi,r15
    0x21a03e7: mov    r9,r14
    0x21a03ea: call   1e26660 <GameCore::Unit::Placement::IsValidLocation(GameCore::Formation::Instance const*, GameCore::PlotCoord const&, unsigned int, GameCore::PlotCoord*, int, std::__1::function<bool (GameCore::Map::Plot::Instance const*, GameCore::Unit::Instance const*, GameCore::Definition::Unit const*)>)@plt>
    0x21a03ef: mov    r15,r14
    0x21a03f2: mov    r14d,eax
    0x21a03f5: mov    rdi,r15
    0x21a03f8: call   1f89d70 <std::__1::function<bool (GameCore::Map::Plot::Instance const*, GameCore::Unit::Instance const*, GameCore::Definition::Unit const*)>::~function()@plt>
    0x21a03fd: test   r14d,r14d
    0x21a0400: mov    r14,r15
    0x21a0403: mov    r15,QWORD PTR [rsp+0x8]
    0x21a0408: je     21a0528
    0x21a040e: mov    rdi,rbp
    0x21a0411: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x21a0416: mov    rdi,rax
    0x21a0419: mov    rsi,r15
    0x21a041c: call   1fac980 <GameCore::TPlotCoord2<int>::operator!=(GameCore::TPlotCoord2<int> const&) const@plt>
    0x21a0421: test   al,al
    0x21a0423: je     21a045f
    0x21a0425: mov    rdi,rbx
    0x21a0428: call   1f1d730 <GameCore::AI::TacticalUnit::GetID() const@plt>
    0x21a042d: mov    r15,r14
    0x21a0430: mov    r14d,eax
    0x21a0433: lea    rax,[rsp+0x18]
    0x21a0438: mov    rdi,rax
    0x21a043b: mov    rsi,QWORD PTR [rsp+0x8]
    0x21a0440: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x21a0445: mov    ecx,0x1
    0x21a044a: mov    rdi,QWORD PTR [rsp+0x10]
    0x21a044f: mov    esi,r14d
    0x21a0452: mov    r14,r15
    0x21a0455: lea    rdx,[rsp+0x18]
    0x21a045a: call   1e9c180 <GameCore::AI::Tactical::ExecuteMoveToPlot(unsigned int, GameCore::PlotCoord, bool)@plt>
    0x21a045f: mov    rdi,rbp
    0x21a0462: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x21a0467: mov    rdi,rax
    0x21a046a: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x21a046f: test   al,al
    0x21a0471: je     21a0502
    0x21a0477: mov    rdi,rbp
    0x21a047a: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x21a047f: test   al,al
    0x21a0481: jne    21a0502
    0x21a0483: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x21a0488: mov    r14,rax
    0x21a048b: mov    rax,QWORD PTR [r14]
    0x21a048e: mov    rax,QWORD PTR [rax+0x50]
    0x21a0492: mov    QWORD PTR [rsp],rax
    0x21a0496: lea    r15,[rsp+0x20]
    0x21a049b: mov    rdi,r15
    0x21a049e: call   1e1c280 <GameCore::Unit::Commands::PlunderTradeRoute::MakeRequest()@plt>
    0x21a04a3: xor    ecx,ecx
    0x21a04a5: xor    r8d,r8d
    0x21a04a8: mov    rdi,r14
    0x21a04ab: mov    rsi,rbp
    0x21a04ae: mov    rdx,r15
    0x21a04b1: call   QWORD PTR [rsp]
    0x21a04b4: mov    r14d,eax
    0x21a04b7: mov    rdi,r15
    0x21a04ba: call   1f27520 <GameCore::Unit::Commands::Command::~Command()@plt>
    0x21a04bf: test   r14b,r14b
    0x21a04c2: lea    r14,[rsp+0x40]
    0x21a04c7: je     21a0502
    0x21a04c9: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x21a04ce: mov    r14,rax
    0x21a04d1: mov    rax,QWORD PTR [r14]
    0x21a04d4: mov    rax,QWORD PTR [rax+0x60]
    0x21a04d8: mov    QWORD PTR [rsp],rax
    0x21a04dc: lea    r15,[rsp+0x20]
    0x21a04e1: mov    rdi,r15
    0x21a04e4: call   1e1c280 <GameCore::Unit::Commands::PlunderTradeRoute::MakeRequest()@plt>
    0x21a04e9: mov    rdi,r14
    0x21a04ec: mov    rsi,rbp
    0x21a04ef: mov    rdx,r15
    0x21a04f2: call   QWORD PTR [rsp]
    0x21a04f5: mov    rdi,r15
    0x21a04f8: call   1f27520 <GameCore::Unit::Commands::Command::~Command()@plt>
    0x21a04fd: lea    r14,[rsp+0x40]
    0x21a0502: mov    rdi,rbp
    0x21a0505: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x21a050a: mov    rdi,QWORD PTR [rsp+0x10]
    0x21a050f: mov    esi,eax
    0x21a0511: call   1faca40 <GameCore::AI::Tactical::RemoveUnitFromTurnList(unsigned int)@plt>
    0x21a0516: mov    esi,0x1
    0x21a051b: mov    rdi,rbp
    0x21a051e: call   1f0b140 <GameCore::Unit::Instance::SetProcessedTurn(bool)@plt>
    0x21a0523: mov    r15,QWORD PTR [rsp+0x8]
    0x21a0528: mov    rdi,rbp
    0x21a052b: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x21a0530: mov    rdi,rax
    0x21a0533: mov    rsi,r15
    0x21a0536: call   1f71b90 <GameCore::TPlotCoord2<int>::operator==(GameCore::TPlotCoord2<int> const&) const@plt>
    0x21a053b: test   al,al
    0x21a053d: jne    21a0555
    0x21a053f: nop
    0x21a0540: add    rbx,0x30
    0x21a0544: mov    rdi,r13
    0x21a0547: call   1f3f0a0 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x21a054c: cmp    rbx,rax
    0x21a054f: jne    21a0360
    0x21a0555: add    rsp,0x78
    0x21a0559: pop    rbx
    0x21a055a: pop    r12
    0x21a055c: pop    r13
    0x21a055e: pop    r14
    0x21a0560: pop    r15
    0x21a0562: pop    rbp
    0x21a0563: ret
    0x21a0564: jmp    21a0566
    0x21a0566: mov    rbx,rax
    0x21a0569: lea    rdi,[rsp+0x20]
    0x21a056e: call   1f27520 <GameCore::Unit::Commands::Command::~Command()@plt>
    0x21a0573: mov    rdi,rbx
    0x21a0576: call   1f76d40 <_Unwind_Resume@plt>
    0x21a057b: mov    rbx,rax
    0x21a057e: lea    rdi,[rsp+0x40]
    0x21a0583: call   1f89d70 <std::__1::function<bool (GameCore::Map::Plot::Instance const*, GameCore::Unit::Instance const*, GameCore::Definition::Unit const*)>::~function()@plt>
    0x21a0588: mov    rdi,rbx
    0x21a058b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21a0300";
}
// XP2 pending 0x21a0590
void GameCore::AI::Tactical::ExecutePromotions() {
    /* XP2 assembly
    0x21a0590: push   rbp
    0x21a0591: push   r15
    0x21a0593: push   r14
    0x21a0595: push   r13
    0x21a0597: push   r12
    0x21a0599: push   rbx
    0x21a059a: sub    rsp,0xa8
    0x21a05a1: mov    r14,rdi
    0x21a05a4: lea    rbx,[r14+0x198]
    0x21a05ab: mov    rdi,rbx
    0x21a05ae: call   1f0fe40 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x21a05b3: mov    r15,rax
    0x21a05b6: mov    rdi,rbx
    0x21a05b9: call   1f3f0a0 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x21a05be: cmp    r15,rax
    0x21a05c1: je     21a08cf
    0x21a05c7: lea    r12,[rsp+0x28]
    0x21a05cc: lea    r13,[rsp+0x20]
    0x21a05d1: mov    QWORD PTR [rsp+0x30],r14
    0x21a05d6: mov    QWORD PTR [rsp+0x58],rbx
    0x21a05db: mov    rdi,QWORD PTR [r14+0xa0]
    0x21a05e2: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x21a05e7: mov    rbp,rax
    0x21a05ea: mov    rdi,r15
    0x21a05ed: call   1f1d730 <GameCore::AI::TacticalUnit::GetID() const@plt>
    0x21a05f2: mov    rdi,rbp
    0x21a05f5: mov    esi,eax
    0x21a05f7: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x21a05fc: mov    rbp,rax
    0x21a05ff: test   rbp,rbp
    0x21a0602: je     21a08ba
    0x21a0608: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x21a060d: mov    rdi,rax
    0x21a0610: call   1e51650 <GameCore::Game::Instance::GetGameEffects()@plt>
    0x21a0615: mov    rdi,rax
    0x21a0618: call   1e02540 <GameEffects::Instance::GetDatabaseUtility()@plt>
    0x21a061d: mov    rbx,rax
    0x21a0620: call   1ef89c0 <GameEffects::DatabaseUtility::GetUnitPromotionModifiersSql()@plt>
    0x21a0625: mov    QWORD PTR [rsp+0x70],rax
    0x21a062a: mov    QWORD PTR [rsp+0x18],rbp
    0x21a062f: mov    rdi,rbp
    0x21a0632: call   1f52b00 <GameCore::Unit::Instance::GetExperience() const@plt>
    0x21a0637: mov    QWORD PTR [rsp+0x80],rax
    0x21a063f: xor    esi,esi
    0x21a0641: mov    rdi,r12
    0x21a0644: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21a0649: mov    rdi,QWORD PTR [r14+0xa0]
    0x21a0650: call   1f267a0 <GameCore::Player::Instance::GetGrandStrategicAI()@plt>
    0x21a0655: mov    rdi,r13
    0x21a0658: mov    rsi,rax
    0x21a065b: call   1f8b0a0 <GameCore::AI::GrandStrategic::GetPlayerDiscount() const@plt>
    0x21a0660: call   1e0f950 <GameCore::Definitions::GetUnitPromotionDefinitions()@plt>
    0x21a0665: mov    rbp,rax
    0x21a0668: mov    rdi,rbp
    0x21a066b: call   1f851e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion>::begin() const@plt>
    0x21a0670: mov    r14,rax
    0x21a0673: mov    rdi,rbp
    0x21a0676: call   1ea5950 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion>::end() const@plt>
    0x21a067b: mov    QWORD PTR [rsp+0x78],rax
    0x21a0680: cmp    r14,rax
    0x21a0683: je     21a08b0
    0x21a0689: mov    DWORD PTR [rsp+0x14],0xffffffff
    0x21a0691: mov    QWORD PTR [rsp+0x68],r15
    0x21a0696: mov    QWORD PTR [rsp+0x60],rbx
    0x21a069b: mov    rdi,QWORD PTR [r14]
    0x21a069e: call   1efdff0 <GameCore::Definition::UnitPromotion::GetCollectionIndex() const@plt>
    0x21a06a3: mov    ebp,eax
    0x21a06a5: xor    edx,edx
    0x21a06a7: mov    rdi,QWORD PTR [rsp+0x80]
    0x21a06af: mov    esi,ebp
    0x21a06b1: call   1e0ec10 <GameCore::Unit::Experience::CanEarnPromotion(GameCore::UnitPromotionTypes, bool) const@plt>
    0x21a06b6: test   al,al
    0x21a06b8: je     21a07f3
    0x21a06be: mov    rdi,QWORD PTR [r14]
    0x21a06c1: call   1fa20c0 <GameCore::Definition::UnitPromotion::GetUnitPromotionType() const@plt>
    0x21a06c6: lea    rdi,[rsp+0x38]
    0x21a06cb: mov    rsi,rbx
    0x21a06ce: mov    rdx,QWORD PTR [rsp+0x70]
    0x21a06d3: mov    rcx,rax
    0x21a06d6: call   1f18110 <GameEffects::DatabaseUtility::GetModifierDefinitions(char const*, char const*) const@plt>
    0x21a06db: lea    rbx,[rsp+0x90]
    0x21a06e3: mov    rdi,rbx
    0x21a06e6: call   1f8eb50 <Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x21a06eb: mov    rax,QWORD PTR [rsp+0x40]
    0x21a06f0: sub    rax,QWORD PTR [rsp+0x38]
    0x21a06f5: shr    rax,0x4
    0x21a06f9: mov    esi,eax
    0x21a06fb: mov    rdi,rbx
    0x21a06fe: call   1e45170 <Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x21a0703: mov    r13,QWORD PTR [rsp+0x38]
    0x21a0708: mov    r15,QWORD PTR [rsp+0x40]
    0x21a070d: cmp    r13,r15
    0x21a0710: je     21a075f
    0x21a0712: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21a0720: mov    rdi,rbx
    0x21a0723: call   1ec7930 <Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >::emplace_back()@plt>
    0x21a0728: mov    r12,rax
    0x21a072b: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x21a0730: mov    rdi,rax
    0x21a0733: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x21a0738: mov    rdi,rax
    0x21a073b: call   1f8b130 <GameCore::AI::GlobalAi::GetEffectAnalyzer()@plt>
    0x21a0740: mov    rdi,rax
    0x21a0743: mov    rsi,r13
    0x21a0746: mov    rdx,r12
    0x21a0749: call   1ed4e70 <GameCore::AI::GameEffectAnalyzer::InitializeModifierAnalysis(std::__1::shared_ptr<GameEffects::IModifierDefinition> const&, GameCore::AI::ModifierAnalyzer&)@plt>
    0x21a074e: add    r13,0x10
    0x21a0752: cmp    r15,r13
    0x21a0755: lea    rbx,[rsp+0x90]
    0x21a075d: jne    21a0720
    0x21a075f: lea    r15,[rsp+0x88]
    0x21a0767: mov    rdi,r15
    0x21a076a: lea    r13,[rsp+0x20]
    0x21a076f: mov    rsi,r13
    0x21a0772: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21a0777: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x21a077c: mov    rdi,rax
    0x21a077f: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x21a0784: xor    esi,esi
    0x21a0786: mov    rdi,rax
    0x21a0789: call   1fa8750 <GameCore::AI::GlobalAi::GetHorizon(GameCore::AI::ValueHorizon) const@plt>
    0x21a078e: mov    QWORD PTR [rsp],rbx
    0x21a0792: xor    ecx,ecx
    0x21a0794: lea    rdi,[rsp+0x10]
    0x21a0799: mov    esi,ebp
    0x21a079b: mov    rdx,r15
    0x21a079e: mov    r8d,eax
    0x21a07a1: mov    r9,QWORD PTR [rsp+0x18]
    0x21a07a6: call   1e176d0 <GameCore::AI::ValueManager::Value(GameCore::UnitPromotionTypes, FixedPointT<8u>, int, int, GameCore::Unit::Instance const&, Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> > const*)@plt>
    0x21a07ab: lea    rdi,[rsp+0x10]
    0x21a07b0: lea    r12,[rsp+0x28]
    0x21a07b5: mov    rsi,r12
    0x21a07b8: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x21a07bd: test   al,al
    0x21a07bf: je     21a07d2
    0x21a07c1: mov    rdi,r12
    0x21a07c4: lea    rsi,[rsp+0x10]
    0x21a07c9: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x21a07ce: mov    DWORD PTR [rsp+0x14],ebp
    0x21a07d2: lea    rdi,[rsp+0x90]
    0x21a07da: call   1e20e20 <Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21a07df: lea    rdi,[rsp+0x38]
    0x21a07e4: call   1fb3e20 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifierDefinition>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierDefinition> > >::~__vector_base()@plt>
    0x21a07e9: mov    r15,QWORD PTR [rsp+0x68]
    0x21a07ee: mov    rbx,QWORD PTR [rsp+0x60]
    0x21a07f3: add    r14,0x8
    0x21a07f7: cmp    r14,QWORD PTR [rsp+0x78]
    0x21a07fc: jne    21a069b
    0x21a0802: mov    ebp,DWORD PTR [rsp+0x14]
    0x21a0806: cmp    ebp,0xffffffff
    0x21a0809: je     21a08b0
    0x21a080f: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x21a0814: mov    rcx,QWORD PTR [rax]
    0x21a0817: mov    rdi,rax
    0x21a081a: mov    rsi,QWORD PTR [rsp+0x18]
    0x21a081f: call   QWORD PTR [rcx+0xf0]
    0x21a0825: mov    rdi,rax
    0x21a0828: call   1f91af0 <GameCore::Utilities::Queue<GameCore::Unit::Operations::Node, 4>::Clear()@plt>
    0x21a082d: lea    rbx,[rsp+0x38]
    0x21a0832: mov    rdi,rbx
    0x21a0835: call   1f840e0 <GameCore::Unit::Commands::Request::Request()@plt>
    0x21a083a: mov    edi,ebp
    0x21a083c: mov    rsi,rbx
    0x21a083f: call   1f98f40 <GameCore::Unit::Commands::Promote::MakeRequests(GameCore::UnitPromotionTypes, GameCore::Unit::Commands::Request*)@plt>
    0x21a0844: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x21a0849: mov    rbp,QWORD PTR [rax]
    0x21a084c: xor    ecx,ecx
    0x21a084e: xor    r8d,r8d
    0x21a0851: mov    rdi,rax
    0x21a0854: mov    rsi,QWORD PTR [rsp+0x18]
    0x21a0859: lea    rdx,[rsp+0x38]
    0x21a085e: call   QWORD PTR [rbp+0x50]
    0x21a0861: mov    rbx,QWORD PTR [rsp+0x18]
    0x21a0866: test   al,al
    0x21a0868: je     21a0880
    0x21a086a: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x21a086f: mov    rcx,QWORD PTR [rax]
    0x21a0872: mov    rdi,rax
    0x21a0875: mov    rsi,rbx
    0x21a0878: lea    rdx,[rsp+0x38]
    0x21a087d: call   QWORD PTR [rcx+0x60]
    0x21a0880: mov    esi,0x1
    0x21a0885: mov    rdi,rbx
    0x21a0888: call   1f0b140 <GameCore::Unit::Instance::SetProcessedTurn(bool)@plt>
    0x21a088d: mov    rdi,rbx
    0x21a0890: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x21a0895: mov    rdi,QWORD PTR [rsp+0x30]
    0x21a089a: mov    esi,eax
    0x21a089c: call   1faca40 <GameCore::AI::Tactical::RemoveUnitFromTurnList(unsigned int)@plt>
    0x21a08a1: lea    rdi,[rsp+0x38]
    0x21a08a6: call   1f27520 <GameCore::Unit::Commands::Command::~Command()@plt>
    0x21a08ab: nop    DWORD PTR [rax+rax*1+0x0]
    0x21a08b0: mov    r14,QWORD PTR [rsp+0x30]
    0x21a08b5: mov    rbx,QWORD PTR [rsp+0x58]
    0x21a08ba: add    r15,0x30
    0x21a08be: mov    rdi,rbx
    0x21a08c1: call   1f3f0a0 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x21a08c6: cmp    r15,rax
    0x21a08c9: jne    21a05db
    0x21a08cf: add    rsp,0xa8
    0x21a08d6: pop    rbx
    0x21a08d7: pop    r12
    0x21a08d9: pop    r13
    0x21a08db: pop    r14
    0x21a08dd: pop    r15
    0x21a08df: pop    rbp
    0x21a08e0: ret
    0x21a08e1: mov    rbx,rax
    0x21a08e4: lea    rdi,[rsp+0x38]
    0x21a08e9: call   1f27520 <GameCore::Unit::Commands::Command::~Command()@plt>
    0x21a08ee: mov    rdi,rbx
    0x21a08f1: call   1f76d40 <_Unwind_Resume@plt>
    0x21a08f6: jmp    21a08ff
    0x21a08f8: mov    rbx,rax
    0x21a08fb: jmp    21a090f
    0x21a08fd: jmp    21a08ff
    0x21a08ff: mov    rbx,rax
    0x21a0902: lea    rdi,[rsp+0x90]
    0x21a090a: call   1e20e20 <Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21a090f: lea    rdi,[rsp+0x38]
    0x21a0914: call   1fb3e20 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifierDefinition>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierDefinition> > >::~__vector_base()@plt>
    0x21a0919: mov    rdi,rbx
    0x21a091c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21a0590";
}
// XP2 pending 0x219c9d0
void GameCore::AI::Tactical::ExecuteMoveToPlot(GameCore::PlotCoord kLocation, bool bSaveMoves) {
    /* XP2 assembly
    0x219c9d0: push   rbp
    0x219c9d1: push   r15
    0x219c9d3: push   r14
    0x219c9d5: push   r12
    0x219c9d7: push   rbx
    0x219c9d8: sub    rsp,0x10
    0x219c9dc: mov    r14d,edx
    0x219c9df: mov    r15,rsi
    0x219c9e2: mov    rbp,rdi
    0x219c9e5: lea    rdi,[rbp+0x198]
    0x219c9ec: xor    esi,esi
    0x219c9ee: call   1f393b0 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x219c9f3: mov    rdi,rax
    0x219c9f6: call   1f1d730 <GameCore::AI::TacticalUnit::GetID() const@plt>
    0x219c9fb: mov    ebx,eax
    0x219c9fd: lea    r12,[rsp+0x8]
    0x219ca02: mov    rdi,r12
    0x219ca05: mov    rsi,r15
    0x219ca08: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x219ca0d: mov    rdi,rbp
    0x219ca10: mov    esi,ebx
    0x219ca12: mov    rdx,r12
    0x219ca15: mov    ecx,r14d
    0x219ca18: call   1e9c180 <GameCore::AI::Tactical::ExecuteMoveToPlot(unsigned int, GameCore::PlotCoord, bool)@plt>
    0x219ca1d: add    rsp,0x10
    0x219ca21: pop    rbx
    0x219ca22: pop    r12
    0x219ca24: pop    r14
    0x219ca26: pop    r15
    0x219ca28: pop    rbp
    0x219ca29: ret
    */
    throw "TODO: reconstruct 0x219c9d0";
}
// XP2 pending 0x21a09f0
void GameCore::AI::Tactical::ExecuteMoveToPlot(GameCore::IDType id, GameCore::PlotCoord kLocation, bool bSaveMoves) {
    /* XP2 assembly
    0x21a09f0: push   rbp
    0x21a09f1: push   r15
    0x21a09f3: push   r14
    0x21a09f5: push   r13
    0x21a09f7: push   r12
    0x21a09f9: push   rbx
    0x21a09fa: sub    rsp,0x28
    0x21a09fe: mov    r15d,ecx
    0x21a0a01: mov    rbp,rdx
    0x21a0a04: mov    ebx,esi
    0x21a0a06: mov    r14,rdi
    0x21a0a09: mov    rdi,QWORD PTR [r14+0xa0]
    0x21a0a10: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x21a0a15: mov    rdi,rax
    0x21a0a18: mov    esi,ebx
    0x21a0a1a: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x21a0a1f: mov    rbx,rax
    0x21a0a22: test   rbx,rbx
    0x21a0a25: je     21a0b13
    0x21a0a2b: mov    rdi,rbx
    0x21a0a2e: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x21a0a33: mov    rdi,rbp
    0x21a0a36: mov    rsi,rax
    0x21a0a39: call   1f71b90 <GameCore::TPlotCoord2<int>::operator==(GameCore::TPlotCoord2<int> const&) const@plt>
    0x21a0a3e: test   al,al
    0x21a0a40: je     21a0a7b
    0x21a0a42: mov    rdi,rbx
    0x21a0a45: call   1e4a660 <GameCore::Unit::Instance::IsFortifyable() const@plt>
    0x21a0a4a: test   al,al
    0x21a0a4c: je     21a0abb
    0x21a0a4e: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x21a0a53: mov    rbp,rax
    0x21a0a56: mov    rax,QWORD PTR [rbp+0x0]
    0x21a0a5a: mov    r13,QWORD PTR [rax+0x68]
    0x21a0a5e: lea    r12,[rsp+0x8]
    0x21a0a63: mov    rdi,r12
    0x21a0a66: call   1f2afd0 <GameCore::Unit::Operations::Fortify::MakeRequest()@plt>
    0x21a0a6b: xor    ecx,ecx
    0x21a0a6d: mov    rdi,rbp
    0x21a0a70: mov    rsi,rbx
    0x21a0a73: mov    rdx,r12
    0x21a0a76: call   r13
    0x21a0a79: jmp    21a0ab1
    0x21a0a7b: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x21a0a80: mov    r12,rax
    0x21a0a83: mov    rax,QWORD PTR [r12]
    0x21a0a87: mov    r13,QWORD PTR [rax+0x68]
    0x21a0a8b: mov    esi,DWORD PTR [rbp+0x0]
    0x21a0a8e: mov    edx,DWORD PTR [rbp+0x4]
    0x21a0a91: lea    rbp,[rsp+0x8]
    0x21a0a96: mov    ecx,0x10
    0x21a0a9b: mov    rdi,rbp
    0x21a0a9e: call   1f3e370 <GameCore::Unit::Operations::MoveTo::MakeRequest(int, int, int)@plt>
    0x21a0aa3: xor    ecx,ecx
    0x21a0aa5: mov    rdi,r12
    0x21a0aa8: mov    rsi,rbx
    0x21a0aab: mov    rdx,rbp
    0x21a0aae: call   r13
    0x21a0ab1: lea    rdi,[rsp+0x8]
    0x21a0ab6: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x21a0abb: test   r15b,r15b
    0x21a0abe: jne    21a0ac8
    0x21a0ac0: mov    rdi,rbx
    0x21a0ac3: call   1e3c890 <GameCore::Unit::Instance::FinishMoves()@plt>
    0x21a0ac8: mov    r15,rsp
    0x21a0acb: mov    rdi,r15
    0x21a0ace: mov    rsi,rbx
    0x21a0ad1: call   1e750e0 <GameCore::Unit::Instance::GetMovesRemaining() const@plt>
    0x21a0ad6: lea    rbp,[rsp+0x8]
    0x21a0adb: xor    esi,esi
    0x21a0add: mov    rdi,rbp
    0x21a0ae0: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21a0ae5: mov    rdi,r15
    0x21a0ae8: mov    rsi,rbp
    0x21a0aeb: call   1f24c70 <FixedPointT<8u>::operator==(FixedPointT<8u> const&) const@plt>
    0x21a0af0: test   al,al
    0x21a0af2: je     21a0b06
    0x21a0af4: mov    rdi,rbx
    0x21a0af7: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x21a0afc: mov    rdi,r14
    0x21a0aff: mov    esi,eax
    0x21a0b01: call   1faca40 <GameCore::AI::Tactical::RemoveUnitFromTurnList(unsigned int)@plt>
    0x21a0b06: mov    esi,0x1
    0x21a0b0b: mov    rdi,rbx
    0x21a0b0e: call   1f0b140 <GameCore::Unit::Instance::SetProcessedTurn(bool)@plt>
    0x21a0b13: add    rsp,0x28
    0x21a0b17: pop    rbx
    0x21a0b18: pop    r12
    0x21a0b1a: pop    r13
    0x21a0b1c: pop    r14
    0x21a0b1e: pop    r15
    0x21a0b20: pop    rbp
    0x21a0b21: ret
    0x21a0b22: jmp    21a0b24
    0x21a0b24: mov    rbx,rax
    0x21a0b27: lea    rdi,[rsp+0x8]
    0x21a0b2c: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x21a0b31: mov    rdi,rbx
    0x21a0b34: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21a09f0";
}
// XP2 pending 0x219fe60
void GameCore::AI::Tactical::ExecuteMovesToSafety() {
    /* XP2 assembly
    0x219fe60: push   rbp
    0x219fe61: push   r15
    0x219fe63: push   r14
    0x219fe65: push   r13
    0x219fe67: push   r12
    0x219fe69: push   rbx
    0x219fe6a: sub    rsp,0x58
    0x219fe6e: mov    r12,rdi
    0x219fe71: mov    rdi,QWORD PTR [r12+0xa0]
    0x219fe79: call   1ee6be0 <GameCore::Player::Instance::GetInfluenceMap() const@plt>
    0x219fe7e: mov    QWORD PTR [rsp+0x18],rax
    0x219fe83: lea    rbx,[rsp+0x30]
    0x219fe88: mov    rdi,rbx
    0x219fe8b: call   1f42af0 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x219fe90: lea    r15,[r12+0x198]
    0x219fe98: mov    rdi,r15
    0x219fe9b: call   1e77db0 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x219fea0: mov    esi,eax
    0x219fea2: mov    rdi,rbx
    0x219fea5: call   1f616d0 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x219feaa: mov    rdi,r15
    0x219fead: call   1f0fe40 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x219feb2: mov    rbx,rax
    0x219feb5: mov    rdi,r15
    0x219feb8: call   1f3f0a0 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x219febd: cmp    rbx,rax
    0x219fec0: je     219ffb5
    0x219fec6: lea    r13,[rsp+0x28]
    0x219fecb: mov    QWORD PTR [rsp+0x10],r12
    0x219fed0: mov    rdi,QWORD PTR [r12+0xa0]
    0x219fed8: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x219fedd: mov    rbp,rax
    0x219fee0: mov    rdi,rbx
    0x219fee3: call   1f1d730 <GameCore::AI::TacticalUnit::GetID() const@plt>
    0x219fee8: mov    rdi,rbp
    0x219feeb: mov    esi,eax
    0x219feed: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x219fef2: mov    r14,rax
    0x219fef5: test   r14,r14
    0x219fef8: je     219ffa0
    0x219fefe: mov    rdi,r14
    0x219ff01: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x219ff06: mov    rdi,r13
    0x219ff09: mov    rsi,rax
    0x219ff0c: call   1f0cea0 <GameCore::Formation::Instance::GetMovesRemaining() const@plt>
    0x219ff11: lea    rbp,[rsp+0x50]
    0x219ff16: mov    rdi,rbp
    0x219ff19: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x219ff1e: mov    DWORD PTR [rsp],0x0
    0x219ff25: xor    r8d,r8d
    0x219ff28: mov    rdi,QWORD PTR [rsp+0x18]
    0x219ff2d: mov    rsi,r14
    0x219ff30: mov    rdx,r13
    0x219ff33: lea    rcx,[rsp+0x30]
    0x219ff38: mov    r9,rbp
    0x219ff3b: call   1ee6760 <GameCore::AI::InfluenceMap::GetSafestMovePlotFor(GameCore::Unit::Instance*, FixedPointT<8u>, Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> > const*, bool, GameCore::PlotCoord, int) const@plt>
    0x219ff40: mov    rbp,rax
    0x219ff43: test   rbp,rbp
    0x219ff46: je     219ffa0
    0x219ff48: mov    r12,r15
    0x219ff4b: mov    r15,r13
    0x219ff4e: lea    r13,[rsp+0x48]
    0x219ff53: mov    rdi,r13
    0x219ff56: mov    rsi,rbp
    0x219ff59: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x219ff5e: lea    rdi,[rsp+0x30]
    0x219ff63: mov    rsi,r13
    0x219ff66: call   1e480e0 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::PlotCoord&&)@plt>
    0x219ff6b: mov    rdi,r14
    0x219ff6e: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x219ff73: mov    r14d,eax
    0x219ff76: mov    r13,r15
    0x219ff79: mov    r15,r12
    0x219ff7c: mov    r12,QWORD PTR [rsp+0x10]
    0x219ff81: lea    rdi,[rsp+0x20]
    0x219ff86: mov    rsi,rbp
    0x219ff89: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x219ff8e: xor    ecx,ecx
    0x219ff90: mov    rdi,r12
    0x219ff93: mov    esi,r14d
    0x219ff96: lea    rdx,[rsp+0x20]
    0x219ff9b: call   1e9c180 <GameCore::AI::Tactical::ExecuteMoveToPlot(unsigned int, GameCore::PlotCoord, bool)@plt>
    0x219ffa0: add    rbx,0x30
    0x219ffa4: mov    rdi,r15
    0x219ffa7: call   1f3f0a0 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x219ffac: cmp    rbx,rax
    0x219ffaf: jne    219fed0
    0x219ffb5: lea    rdi,[rsp+0x30]
    0x219ffba: call   1f47f30 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x219ffbf: add    rsp,0x58
    0x219ffc3: pop    rbx
    0x219ffc4: pop    r12
    0x219ffc6: pop    r13
    0x219ffc8: pop    r14
    0x219ffca: pop    r15
    0x219ffcc: pop    rbp
    0x219ffcd: ret
    0x219ffce: jmp    219ffd4
    0x219ffd0: jmp    219ffd4
    0x219ffd2: jmp    219ffd4
    0x219ffd4: mov    rbx,rax
    0x219ffd7: lea    rdi,[rsp+0x30]
    0x219ffdc: call   1f47f30 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x219ffe1: mov    rdi,rbx
    0x219ffe4: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x219fe60";
}
// XP2 pending 0x219c720
bool GameCore::AI::Tactical::FindClosestUnit(const GameCore::Map::Plot::Instance * pPlot, int iNumTurnsAway, GameCore::UnitAITypes requiredType) {
    /* XP2 assembly
    0x219c720: push   rbp
    0x219c721: push   r15
    0x219c723: push   r14
    0x219c725: push   r13
    0x219c727: push   r12
    0x219c729: push   rbx
    0x219c72a: sub    rsp,0x68
    0x219c72e: mov    ebp,ecx
    0x219c730: mov    DWORD PTR [rsp+0x4],edx
    0x219c734: mov    QWORD PTR [rsp+0x10],rsi
    0x219c739: mov    r13,rdi
    0x219c73c: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x219c741: mov    QWORD PTR [rsp+0x20],rax
    0x219c746: lea    rdi,[r13+0x198]
    0x219c74d: mov    QWORD PTR [rsp+0x8],rdi
    0x219c752: call   1edace0 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x219c757: lea    rbx,[r13+0x168]
    0x219c75e: mov    rdi,rbx
    0x219c761: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x219c766: mov    r14,rax
    0x219c769: mov    rdi,rbx
    0x219c76c: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x219c771: cmp    r14,rax
    0x219c774: je     219c925
    0x219c77a: mov    QWORD PTR [rsp+0x28],rbx
    0x219c77f: mov    DWORD PTR [rsp+0x1c],ebp
    0x219c783: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x219c790: mov    rdi,QWORD PTR [r13+0xa0]
    0x219c797: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x219c79c: mov    esi,DWORD PTR [r14]
    0x219c79f: mov    rdi,rax
    0x219c7a2: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x219c7a7: mov    r12,rax
    0x219c7aa: test   r12,r12
    0x219c7ad: je     219c910
    0x219c7b3: mov    rdi,r12
    0x219c7b6: call   1e07700 <GameCore::Unit::IInstance::HasProcessedTurn() const@plt>
    0x219c7bb: test   al,al
    0x219c7bd: jne    219c910
    0x219c7c3: cmp    ebp,0xffffffff
    0x219c7c6: je     219c7f0
    0x219c7c8: mov    rdi,r12
    0x219c7cb: call   1f73000 <GameCore::Unit::IInstance::GetAIType() const@plt>
    0x219c7d0: cmp    eax,ebp
    0x219c7d2: je     219c7f0
    0x219c7d4: mov    rdi,r12
    0x219c7d7: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x219c7dc: mov    edi,eax
    0x219c7de: mov    esi,ebp
    0x219c7e0: call   1f756d0 <GameCore::AI::UnitProduction::HasUnitAiType(GameCore::UnitTypes, GameCore::UnitAITypes)@plt>
    0x219c7e5: test   al,al
    0x219c7e7: je     219c910
    0x219c7ed: nop    DWORD PTR [rax]
    0x219c7f0: mov    rdi,r12
    0x219c7f3: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x219c7f8: mov    rdi,r12
    0x219c7fb: test   rax,rax
    0x219c7fe: je     219c843
    0x219c800: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x219c805: mov    r15,rax
    0x219c808: lea    rbx,[rsp+0x38]
    0x219c80d: mov    rdi,rbx
    0x219c810: mov    rsi,QWORD PTR [rsp+0x10]
    0x219c815: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x219c81a: xor    ecx,ecx
    0x219c81c: xor    r8d,r8d
    0x219c81f: xor    r9d,r9d
    0x219c822: mov    rdi,r15
    0x219c825: mov    rsi,rbx
    0x219c828: mov    rbx,QWORD PTR [rsp+0x28]
    0x219c82d: mov    edx,DWORD PTR [rsp+0x4]
    0x219c831: call   1f246d0 <GameCore::AI::Planning::Instance::CanReach(GameCore::PlotCoord const&, unsigned int, bool, unsigned int, GameCore::PlotCoord*) const@plt>
    0x219c836: test   al,al
    0x219c838: je     219c910
    0x219c83e: jmp    219c964
    0x219c843: call   1f7d820 <GameCore::Unit::Instance::EditFormation()@plt>
    0x219c848: mov    edx,0x1
    0x219c84d: mov    rdi,rax
    0x219c850: mov    rsi,QWORD PTR [rsp+0x10]
    0x219c855: call   1fa69b0 <GameCore::Formation::Movement::TestMoveTo(GameCore::Formation::Instance*, GameCore::Map::Plot::Instance const*, unsigned int)@plt>
    0x219c85a: test   eax,eax
    0x219c85c: je     219c910
    0x219c862: cmp    eax,DWORD PTR [rsp+0x4]
    0x219c866: jg     219c910
    0x219c86c: cmp    ebp,0xffffffff
    0x219c86f: je     219c87b
    0x219c871: mov    rdi,r12
    0x219c874: mov    esi,ebp
    0x219c876: call   1e5f180 <GameCore::Unit::Instance::SetAIType(GameCore::UnitAITypes)@plt>
    0x219c87b: lea    r15,[rsp+0x38]
    0x219c880: mov    rdi,r15
    0x219c883: call   1ef1d60 <GameCore::AI::TacticalUnit::TacticalUnit()@plt>
    0x219c888: mov    rdi,r12
    0x219c88b: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x219c890: mov    rdi,r15
    0x219c893: mov    esi,eax
    0x219c895: call   1f11390 <GameCore::AI::TacticalUnit::SetID(int)@plt>
    0x219c89a: mov    rdi,r12
    0x219c89d: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x219c8a2: mov    rdi,r15
    0x219c8a5: mov    esi,eax
    0x219c8a7: call   1e7b280 <GameCore::AI::TacticalUnit::SetUnitType(GameCore::UnitTypes)@plt>
    0x219c8ac: mov    rdi,r12
    0x219c8af: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x219c8b4: mov    rbp,rax
    0x219c8b7: lea    r15,[rsp+0x30]
    0x219c8bc: mov    rdi,r15
    0x219c8bf: mov    rsi,QWORD PTR [rsp+0x10]
    0x219c8c4: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x219c8c9: mov    rdi,QWORD PTR [rsp+0x20]
    0x219c8ce: mov    rsi,rbp
    0x219c8d1: mov    rdx,r15
    0x219c8d4: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x219c8d9: lea    rbp,[rsp+0x38]
    0x219c8de: mov    rdi,rbp
    0x219c8e1: mov    esi,eax
    0x219c8e3: call   1f5a040 <GameCore::AI::TacticalUnit::SetMovesToTarget(int)@plt>
    0x219c8e8: xor    esi,esi
    0x219c8ea: mov    rdi,r12
    0x219c8ed: call   1f0cb90 <GameCore::Unit::Instance::GetCombat(bool) const@plt>
    0x219c8f2: mov    rdi,rbp
    0x219c8f5: mov    esi,eax
    0x219c8f7: call   1fb2bb0 <GameCore::AI::TacticalUnit::SetAuxIntData(int)@plt>
    0x219c8fc: mov    rdi,QWORD PTR [rsp+0x8]
    0x219c901: mov    rsi,rbp
    0x219c904: call   1f4b590 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::TacticalUnit const&)@plt>
    0x219c909: mov    ebp,DWORD PTR [rsp+0x1c]
    0x219c90d: nop    DWORD PTR [rax]
    0x219c910: add    r14,0x4
    0x219c914: mov    rdi,rbx
    0x219c917: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x219c91c: cmp    r14,rax
    0x219c91f: jne    219c790
    0x219c925: mov    rbp,QWORD PTR [rsp+0x8]
    0x219c92a: mov    rdi,rbp
    0x219c92d: call   1f0fe40 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x219c932: mov    rbx,rax
    0x219c935: mov    rdi,rbp
    0x219c938: call   1f3f0a0 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x219c93d: mov    rdi,rbx
    0x219c940: mov    rsi,rax
    0x219c943: call   1fa5310 <void eastl::stable_sort<GameCore::AI::TacticalUnit*>(GameCore::AI::TacticalUnit*, GameCore::AI::TacticalUnit*)@plt>
    0x219c948: mov    rdi,rbp
    0x219c94b: call   1e77db0 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x219c950: test   eax,eax
    0x219c952: setne  al
    0x219c955: add    rsp,0x68
    0x219c959: pop    rbx
    0x219c95a: pop    r12
    0x219c95c: pop    r13
    0x219c95e: pop    r14
    0x219c960: pop    r15
    0x219c962: pop    rbp
    0x219c963: ret
    0x219c964: mov    rbp,QWORD PTR [rsp+0x8]
    0x219c969: mov    rdi,rbp
    0x219c96c: call   1edace0 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x219c971: lea    rbx,[rsp+0x38]
    0x219c976: mov    rdi,rbx
    0x219c979: call   1ef1d60 <GameCore::AI::TacticalUnit::TacticalUnit()@plt>
    0x219c97e: mov    rdi,r12
    0x219c981: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x219c986: mov    rdi,rbx
    0x219c989: mov    esi,eax
    0x219c98b: call   1f11390 <GameCore::AI::TacticalUnit::SetID(int)@plt>
    0x219c990: mov    rdi,r12
    0x219c993: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x219c998: mov    rdi,rbx
    0x219c99b: mov    esi,eax
    0x219c99d: call   1e7b280 <GameCore::AI::TacticalUnit::SetUnitType(GameCore::UnitTypes)@plt>
    0x219c9a2: xor    esi,esi
    0x219c9a4: mov    rdi,rbx
    0x219c9a7: call   1f5a040 <GameCore::AI::TacticalUnit::SetMovesToTarget(int)@plt>
    0x219c9ac: xor    esi,esi
    0x219c9ae: mov    rdi,r12
    0x219c9b1: call   1f0cb90 <GameCore::Unit::Instance::GetCombat(bool) const@plt>
    0x219c9b6: mov    rdi,rbx
    0x219c9b9: mov    esi,eax
    0x219c9bb: call   1fb2bb0 <GameCore::AI::TacticalUnit::SetAuxIntData(int)@plt>
    0x219c9c0: mov    rdi,rbp
    0x219c9c3: mov    rsi,rbx
    0x219c9c6: call   1f4b590 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::TacticalUnit const&)@plt>
    0x219c9cb: mov    al,0x1
    0x219c9cd: jmp    219c955
    */
    throw "TODO: reconstruct 0x219c720";
}
// XP2 pending 0x21a0b40
GameCore::PlotCoord GameCore::AI::Tactical::FindNearbyTarget(GameCore::Unit::Instance * pUnit, int iRange, GameCore::AI::AiTargetType eType) {
    /* XP2 assembly
    0x21a0b40: push   rbp
    0x21a0b41: push   r15
    0x21a0b43: push   r14
    0x21a0b45: push   r13
    0x21a0b47: push   r12
    0x21a0b49: push   rbx
    0x21a0b4a: sub    rsp,0x28
    0x21a0b4e: mov    ebp,r8d
    0x21a0b51: mov    DWORD PTR [rsp+0x14],ecx
    0x21a0b55: mov    r15,rdx
    0x21a0b58: mov    r12,rsi
    0x21a0b5b: mov    rbx,rdi
    0x21a0b5e: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x21a0b63: mov    QWORD PTR [rsp+0x20],rax
    0x21a0b68: lea    rdi,[rsp+0x8]
    0x21a0b6d: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x21a0b72: mov    rdi,r15
    0x21a0b75: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x21a0b7a: mov    QWORD PTR [rsp+0x18],rax
    0x21a0b7f: mov    rdi,QWORD PTR [r12+0xa0]
    0x21a0b87: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x21a0b8c: mov    rdi,rax
    0x21a0b8f: call   1f0e640 <GameCore::AI::Targets::begin() const@plt>
    0x21a0b94: mov    r14,rax
    0x21a0b97: mov    rdi,QWORD PTR [r12+0xa0]
    0x21a0b9f: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x21a0ba4: mov    rdi,rax
    0x21a0ba7: call   1e9b5b0 <GameCore::AI::Targets::end() const@plt>
    0x21a0bac: cmp    r14,rax
    0x21a0baf: je     21a0cd2
    0x21a0bb5: mov    r13d,0x7fffffff
    0x21a0bbb: nop    DWORD PTR [rax+rax*1+0x0]
    0x21a0bc0: mov    eax,DWORD PTR [r14]
    0x21a0bc3: cmp    ebp,0xffffffff
    0x21a0bc6: je     21a0be0
    0x21a0bc8: cmp    eax,ebp
    0x21a0bca: je     21a0c10
    0x21a0bcc: jmp    21a0cb0
    0x21a0bd1: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21a0be0: mov    rcx,QWORD PTR [rip+0x1965761]        # 3b06348 <GameCore::AI::TARGET_HIGH_PRIORITY_UNIT-0xfa57c>
    0x21a0be7: cmp    eax,DWORD PTR [rcx]
    0x21a0be9: je     21a0c10
    0x21a0beb: mov    rcx,QWORD PTR [rip+0x197bb2e]        # 3b1c720 <GameCore::AI::TARGET_MEDIUM_PRIORITY_UNIT-0xe41a0>
    0x21a0bf2: cmp    eax,DWORD PTR [rcx]
    0x21a0bf4: je     21a0c10
    0x21a0bf6: mov    rcx,QWORD PTR [rip+0x197f47b]        # 3b20078 <GameCore::AI::TARGET_LOW_PRIORITY_UNIT-0xe0844>
    0x21a0bfd: cmp    eax,DWORD PTR [rcx]
    0x21a0bff: jne    21a0cb0
    0x21a0c05: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21a0c10: lea    rsi,[r14+0x4]
    0x21a0c14: mov    rdi,rbx
    0x21a0c17: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x21a0c1c: mov    rdi,r15
    0x21a0c1f: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x21a0c24: mov    rdi,QWORD PTR [rsp+0x20]
    0x21a0c29: mov    rsi,rax
    0x21a0c2c: mov    rdx,rbx
    0x21a0c2f: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x21a0c34: test   eax,eax
    0x21a0c36: je     21a0cdf
    0x21a0c3c: cmp    eax,DWORD PTR [rsp+0x14]
    0x21a0c40: jge    21a0cb0
    0x21a0c42: cmp    r13d,0x2
    0x21a0c46: jl     21a0c76
    0x21a0c48: mov    edx,0x2
    0x21a0c4d: xor    ecx,ecx
    0x21a0c4f: xor    r8d,r8d
    0x21a0c52: xor    r9d,r9d
    0x21a0c55: mov    rdi,QWORD PTR [rsp+0x18]
    0x21a0c5a: mov    rsi,rbx
    0x21a0c5d: call   1f246d0 <GameCore::AI::Planning::Instance::CanReach(GameCore::PlotCoord const&, unsigned int, bool, unsigned int, GameCore::PlotCoord*) const@plt>
    0x21a0c62: test   al,al
    0x21a0c64: je     21a0cb0
    0x21a0c66: mov    rax,QWORD PTR [rbx]
    0x21a0c69: mov    QWORD PTR [rsp+0x8],rax
    0x21a0c6e: mov    r13d,0x2
    0x21a0c74: jmp    21a0cb0
    0x21a0c76: cmp    r13d,0x1
    0x21a0c7a: jne    21a0cb0
    0x21a0c7c: mov    r13d,0x1
    0x21a0c82: mov    edx,0x1
    0x21a0c87: xor    ecx,ecx
    0x21a0c89: xor    r8d,r8d
    0x21a0c8c: xor    r9d,r9d
    0x21a0c8f: mov    rdi,QWORD PTR [rsp+0x18]
    0x21a0c94: mov    rsi,rbx
    0x21a0c97: call   1f246d0 <GameCore::AI::Planning::Instance::CanReach(GameCore::PlotCoord const&, unsigned int, bool, unsigned int, GameCore::PlotCoord*) const@plt>
    0x21a0c9c: test   al,al
    0x21a0c9e: je     21a0cb0
    0x21a0ca0: mov    rax,QWORD PTR [rbx]
    0x21a0ca3: mov    QWORD PTR [rsp+0x8],rax
    0x21a0ca8: nop    DWORD PTR [rax+rax*1+0x0]
    0x21a0cb0: add    r14,0x28
    0x21a0cb4: mov    rdi,QWORD PTR [r12+0xa0]
    0x21a0cbc: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x21a0cc1: mov    rdi,rax
    0x21a0cc4: call   1e9b5b0 <GameCore::AI::Targets::end() const@plt>
    0x21a0cc9: cmp    r14,rax
    0x21a0ccc: jne    21a0bc0
    0x21a0cd2: lea    rsi,[rsp+0x8]
    0x21a0cd7: mov    rdi,rbx
    0x21a0cda: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x21a0cdf: mov    rax,rbx
    0x21a0ce2: add    rsp,0x28
    0x21a0ce6: pop    rbx
    0x21a0ce7: pop    r12
    0x21a0ce9: pop    r13
    0x21a0ceb: pop    r14
    0x21a0ced: pop    r15
    0x21a0cef: pop    rbp
    0x21a0cf0: ret
    */
    throw "TODO: reconstruct 0x21a0b40";
}
// XP2 pending 0x219d260
bool GameCore::AI::Tactical::MoveToEmptySpaceNearTarget(GameCore::Unit::Instance * pUnit, GameCore::PlotCoord kTarget, bool bLand) {
    /* XP2 assembly
    0x219d260: push   rbp
    0x219d261: push   r15
    0x219d263: push   r14
    0x219d265: push   r13
    0x219d267: push   r12
    0x219d269: push   rbx
    0x219d26a: sub    rsp,0x48
    0x219d26e: mov    rbx,rdx
    0x219d271: mov    QWORD PTR [rsp+0x8],rsi
    0x219d276: mov    QWORD PTR [rsp+0x18],rdi
    0x219d27b: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x219d280: mov    rbp,rax
    0x219d283: mov    rdi,rsp
    0x219d286: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x219d28b: mov    rax,QWORD PTR [rbp+0x0]
    0x219d28f: mov    rdi,rbp
    0x219d292: mov    QWORD PTR [rsp+0x20],rbx
    0x219d297: mov    rsi,rbx
    0x219d29a: call   QWORD PTR [rax+0x78]
    0x219d29d: mov    QWORD PTR [rsp+0x30],rax
    0x219d2a2: test   rax,rax
    0x219d2a5: je     219d3ca
    0x219d2ab: mov    r14,QWORD PTR [rsp+0x8]
    0x219d2b0: mov    rdi,r14
    0x219d2b3: call   1ec2d60 <GameCore::Unit::Instance::GetRange() const@plt>
    0x219d2b8: mov    r12d,0x1
    0x219d2be: cmp    eax,0x2
    0x219d2c1: jl     219d2ce
    0x219d2c3: mov    rdi,r14
    0x219d2c6: call   1ec2d60 <GameCore::Unit::Instance::GetRange() const@plt>
    0x219d2cb: mov    r12d,eax
    0x219d2ce: mov    rdi,r14
    0x219d2d1: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x219d2d6: mov    r14,rax
    0x219d2d9: test   r14,r14
    0x219d2dc: je     219d3ca
    0x219d2e2: mov    rdi,QWORD PTR [rsp+0x8]
    0x219d2e7: call   1ebee30 <GameCore::Unit::IInstance::GetLocationLayer() const@plt>
    0x219d2ec: mov    DWORD PTR [rsp+0x14],eax
    0x219d2f0: mov    rax,QWORD PTR [rbp+0x0]
    0x219d2f4: mov    rdi,rbp
    0x219d2f7: call   QWORD PTR [rax+0xc0]
    0x219d2fd: mov    QWORD PTR [rsp+0x28],rax
    0x219d302: mov    rdi,r14
    0x219d305: call   1e47e90 <GameCore::AI::Planning::Instance::begin() const@plt>
    0x219d30a: mov    r15,rax
    0x219d30d: mov    rdi,r14
    0x219d310: call   1eb6950 <GameCore::AI::Planning::Instance::end() const@plt>
    0x219d315: mov    r14,rax
    0x219d318: cmp    r15,r14
    0x219d31b: je     219d3ca
    0x219d321: lea    rbx,[rsp+0x38]
    0x219d326: cs nop WORD PTR [rax+rax*1+0x0]
    0x219d330: cmp    DWORD PTR [r15+0x8],0x1
    0x219d335: jne    219d3b4
    0x219d337: mov    rdi,rbx
    0x219d33a: mov    rsi,QWORD PTR [rsp+0x30]
    0x219d33f: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x219d344: mov    rdi,rbp
    0x219d347: mov    rsi,rbx
    0x219d34a: mov    rdx,r15
    0x219d34d: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x219d352: cmp    eax,r12d
    0x219d355: jg     219d3b4
    0x219d357: mov    rdi,QWORD PTR [rsp+0x28]
    0x219d35c: mov    rsi,r15
    0x219d35f: mov    edx,DWORD PTR [rsp+0x14]
    0x219d363: call   1e3c3f0 <GameCore::Map::UnitContainer::GetUnits(GameCore::PlotCoord const&, unsigned int) const@plt>
    0x219d368: mov    r13,rax
    0x219d36b: mov    rbx,r14
    0x219d36e: mov    r14d,r12d
    0x219d371: mov    r12,QWORD PTR [rsp+0x8]
    0x219d376: mov    rdi,r12
    0x219d379: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x219d37e: xor    edx,edx
    0x219d380: mov    rdi,rax
    0x219d383: mov    rsi,r13
    0x219d386: call   1f60130 <GameCore::Unit::Placement::GetFriendlyUnitsOfTypeCount(GameCore::Formation::Instance const*, GameCore::Map::ComponentIDFixedVector const&, bool)@plt>
    0x219d38b: mov    r13d,eax
    0x219d38e: mov    rdi,r12
    0x219d391: mov    r12d,r14d
    0x219d394: mov    r14,rbx
    0x219d397: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x219d39c: mov    rdi,r15
    0x219d39f: mov    rsi,rax
    0x219d3a2: call   1f71b90 <GameCore::TPlotCoord2<int>::operator==(GameCore::TPlotCoord2<int> const&) const@plt>
    0x219d3a7: movzx  eax,al
    0x219d3aa: cmp    r13d,eax
    0x219d3ad: lea    rbx,[rsp+0x38]
    0x219d3b2: je     219d3c3
    0x219d3b4: add    r15,0x10
    0x219d3b8: cmp    r14,r15
    0x219d3bb: jne    219d330
    0x219d3c1: jmp    219d3ca
    0x219d3c3: mov    rax,QWORD PTR [r15]
    0x219d3c6: mov    QWORD PTR [rsp],rax
    0x219d3ca: mov    rdi,rsp
    0x219d3cd: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x219d3d2: test   al,al
    0x219d3d4: je     219d45d
    0x219d3da: mov    rbp,QWORD PTR [rsp+0x8]
    0x219d3df: mov    rdi,rbp
    0x219d3e2: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x219d3e7: mov    ebx,eax
    0x219d3e9: lea    r14,[rsp+0x40]
    0x219d3ee: mov    rsi,rsp
    0x219d3f1: mov    rdi,r14
    0x219d3f4: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x219d3f9: xor    ecx,ecx
    0x219d3fb: mov    rdi,QWORD PTR [rsp+0x18]
    0x219d400: mov    esi,ebx
    0x219d402: mov    rdx,r14
    0x219d405: call   1e9c180 <GameCore::AI::Tactical::ExecuteMoveToPlot(unsigned int, GameCore::PlotCoord, bool)@plt>
    0x219d40a: mov    rax,QWORD PTR [rip+0x19788f7]        # 3b15d08 <stdout>
    0x219d411: mov    r14,QWORD PTR [rax]
    0x219d414: mov    rax,QWORD PTR [rsp+0x20]
    0x219d419: mov    r15d,DWORD PTR [rax]
    0x219d41c: mov    r12d,DWORD PTR [rax+0x4]
    0x219d420: mov    rdi,rbp
    0x219d423: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x219d428: mov    ebp,eax
    0x219d42a: mov    r9d,DWORD PTR [rsp]
    0x219d42e: mov    ebx,DWORD PTR [rsp+0x4]
    0x219d432: lea    rsi,[rip+0xc92734]        # 2e2fb6d <typeinfo name for GameCore::AI::SiteEvaluationJob+0x2bd>
    0x219d439: mov    eax,0x0
    0x219d43e: mov    rdi,r14
    0x219d441: mov    edx,r15d
    0x219d444: mov    ecx,r12d
    0x219d447: mov    r8d,ebp
    0x219d44a: push   0x7fffffff
    0x219d44f: push   rbx
    0x219d450: call   1ebde00 <fprintf@plt>
    0x219d455: add    rsp,0x10
    0x219d459: mov    al,0x1
    0x219d45b: jmp    219d45f
    0x219d45d: xor    eax,eax
    0x219d45f: add    rsp,0x48
    0x219d463: pop    rbx
    0x219d464: pop    r12
    0x219d466: pop    r13
    0x219d468: pop    r14
    0x219d46a: pop    r15
    0x219d46c: pop    rbp
    0x219d46d: ret
    */
    throw "TODO: reconstruct 0x219d260";
}
// XP2 pending 0x21a0970
void GameCore::AI::Tactical::RemoveUnitFromTurnList(GameCore::IDType unit) {
    /* XP2 assembly
    0x21a0970: push   r15
    0x21a0972: push   r14
    0x21a0974: push   rbx
    0x21a0975: sub    rsp,0x10
    0x21a0979: mov    r14,rdi
    0x21a097c: mov    DWORD PTR [rsp+0xc],esi
    0x21a0980: lea    r15,[r14+0x168]
    0x21a0987: mov    rdi,r15
    0x21a098a: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x21a098f: mov    rbx,rax
    0x21a0992: mov    rdi,r15
    0x21a0995: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x21a099a: cmp    rbx,rax
    0x21a099d: je     21a09bd
    0x21a099f: mov    ecx,DWORD PTR [rsp+0xc]
    0x21a09a3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21a09b0: cmp    DWORD PTR [rbx],ecx
    0x21a09b2: je     21a09bd
    0x21a09b4: add    rbx,0x4
    0x21a09b8: cmp    rax,rbx
    0x21a09bb: jne    21a09b0
    0x21a09bd: mov    rdi,r15
    0x21a09c0: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x21a09c5: cmp    rbx,rax
    0x21a09c8: je     21a09de
    0x21a09ca: add    r14,0x180
    0x21a09d1: lea    rsi,[rsp+0xc]
    0x21a09d6: mov    rdi,r14
    0x21a09d9: call   1edbc90 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::push_back(unsigned int const&)@plt>
    0x21a09de: add    rsp,0x10
    0x21a09e2: pop    rbx
    0x21a09e3: pop    r14
    0x21a09e5: pop    r15
    0x21a09e7: ret
    */
    throw "TODO: reconstruct 0x21a0970";
}
// XP2 pending 0x21a1020
int GameCore::AI::Tactical::EstimateDamageToTarget(const GameCore::AI::AiTarget & target, const GameCore::Map::Plot::Instance * plot) {
    /* XP2 assembly
    0x21a1020: push   rbp
    0x21a1021: push   r15
    0x21a1023: push   r14
    0x21a1025: push   r13
    0x21a1027: push   r12
    0x21a1029: push   rbx
    0x21a102a: sub    rsp,0xfc8
    0x21a1031: mov    r14,rsi
    0x21a1034: mov    r13,rdi
    0x21a1037: lea    rbx,[rsp+0x20]
    0x21a103c: mov    rdi,rbx
    0x21a103f: mov    rsi,rdx
    0x21a1042: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x21a1047: mov    rdi,QWORD PTR [r13+0xa0]
    0x21a104e: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21a1053: xor    ecx,ecx
    0x21a1055: mov    QWORD PTR [rsp+0x10],rcx
    0x21a105a: mov    esi,0xffffffff
    0x21a105f: xor    ecx,ecx
    0x21a1061: mov    r8d,0x1
    0x21a1067: mov    rdi,rbx
    0x21a106a: mov    edx,eax
    0x21a106c: call   1ee2ad0 <GameCore::Combat::Manager::GetBestDefender(GameCore::PlotCoord const&, GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Unit::Instance const*, unsigned int)@plt>
    0x21a1071: mov    QWORD PTR [rsp+0x18],rax
    0x21a1076: lea    r12,[r13+0x198]
    0x21a107d: mov    rdi,r12
    0x21a1080: call   1e77db0 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x21a1085: test   eax,eax
    0x21a1087: je     21a125d
    0x21a108d: xor    ebp,ebp
    0x21a108f: xor    eax,eax
    0x21a1091: mov    QWORD PTR [rsp+0x10],rax
    0x21a1096: mov    DWORD PTR [rsp+0xc],0x0
    0x21a109e: mov    DWORD PTR [rsp+0x8],0x0
    0x21a10a6: cs nop WORD PTR [rax+rax*1+0x0]
    0x21a10b0: mov    rdi,QWORD PTR [r13+0xa0]
    0x21a10b7: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x21a10bc: mov    rbx,rax
    0x21a10bf: mov    rdi,r12
    0x21a10c2: mov    rsi,rbp
    0x21a10c5: call   1f393b0 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x21a10ca: mov    rdi,rax
    0x21a10cd: call   1f1d730 <GameCore::AI::TacticalUnit::GetID() const@plt>
    0x21a10d2: mov    rdi,rbx
    0x21a10d5: mov    esi,eax
    0x21a10d7: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x21a10dc: mov    r15,rax
    0x21a10df: mov    eax,DWORD PTR [r14]
    0x21a10e2: mov    rcx,QWORD PTR [rip+0x197ef8f]        # 3b20078 <GameCore::AI::TARGET_LOW_PRIORITY_UNIT-0xe0844>
    0x21a10e9: cmp    eax,DWORD PTR [rcx]
    0x21a10eb: jl     21a1246
    0x21a10f1: cmp    QWORD PTR [rsp+0x18],0x0
    0x21a10f7: je     21a1246
    0x21a10fd: mov    rcx,QWORD PTR [rip+0x1965244]        # 3b06348 <GameCore::AI::TARGET_HIGH_PRIORITY_UNIT-0xfa57c>
    0x21a1104: cmp    eax,DWORD PTR [rcx]
    0x21a1106: jg     21a1246
    0x21a110c: lea    rdi,[rsp+0x20]
    0x21a1111: call   1f47560 <GameCore::Combat::Results::Results()@plt>
    0x21a1116: mov    rdi,r15
    0x21a1119: call   1f59500 <GameCore::Unit::CInstance::GetDomain() const@plt>
    0x21a111e: cmp    eax,0x1
    0x21a1121: jne    21a1170
    0x21a1123: mov    edi,0x46a0d8c5
    0x21a1128: mov    r8d,0x40
    0x21a112e: mov    rsi,r15
    0x21a1131: mov    rdx,QWORD PTR [rsp+0x18]
    0x21a1136: lea    rcx,[rsp+0x20]
    0x21a113b: call   1e9f770 <GameCore::Combat::Manager::GenerateCombatResults(GameCore::CombatTypes, GameCore::Unit::Instance*, GameCore::Unit::Instance*, GameCore::Combat::Results*, unsigned int)@plt>
    0x21a1140: test   al,al
    0x21a1142: je     21a1200
    0x21a1148: mov    esi,0x1
    0x21a114d: lea    rdi,[rsp+0x20]
    0x21a1152: call   1f16c50 <GameCore::Combat::Results::GetDamageTo(GameCore::Combat::CombatMemberTypes) const@plt>
    0x21a1157: mov    DWORD PTR [rsp+0xc],eax
    0x21a115b: xor    esi,esi
    0x21a115d: lea    rdi,[rsp+0x20]
    0x21a1162: call   1f16c50 <GameCore::Combat::Results::GetDamageTo(GameCore::Combat::CombatMemberTypes) const@plt>
    0x21a1167: mov    DWORD PTR [rsp+0x8],eax
    0x21a116b: jmp    21a1200
    0x21a1170: mov    rdi,r15
    0x21a1173: call   1ec2d60 <GameCore::Unit::Instance::GetRange() const@plt>
    0x21a1178: test   eax,eax
    0x21a117a: jle    21a11ba
    0x21a117c: mov    edi,0x2ec4ce4d
    0x21a1181: mov    r8d,0x40
    0x21a1187: mov    rsi,r15
    0x21a118a: mov    rdx,QWORD PTR [rsp+0x18]
    0x21a118f: lea    rcx,[rsp+0x20]
    0x21a1194: call   1e9f770 <GameCore::Combat::Manager::GenerateCombatResults(GameCore::CombatTypes, GameCore::Unit::Instance*, GameCore::Unit::Instance*, GameCore::Combat::Results*, unsigned int)@plt>
    0x21a1199: test   al,al
    0x21a119b: je     21a1200
    0x21a119d: mov    esi,0x1
    0x21a11a2: lea    rdi,[rsp+0x20]
    0x21a11a7: call   1f16c50 <GameCore::Combat::Results::GetDamageTo(GameCore::Combat::CombatMemberTypes) const@plt>
    0x21a11ac: mov    DWORD PTR [rsp+0xc],eax
    0x21a11b0: mov    DWORD PTR [rsp+0x8],0x0
    0x21a11b8: jmp    21a1200
    0x21a11ba: mov    edi,0x2ca3edd1
    0x21a11bf: mov    r8d,0x40
    0x21a11c5: mov    rsi,r15
    0x21a11c8: mov    rdx,QWORD PTR [rsp+0x18]
    0x21a11cd: lea    rcx,[rsp+0x20]
    0x21a11d2: call   1e9f770 <GameCore::Combat::Manager::GenerateCombatResults(GameCore::CombatTypes, GameCore::Unit::Instance*, GameCore::Unit::Instance*, GameCore::Combat::Results*, unsigned int)@plt>
    0x21a11d7: test   al,al
    0x21a11d9: je     21a1200
    0x21a11db: mov    esi,0x1
    0x21a11e0: lea    rdi,[rsp+0x20]
    0x21a11e5: call   1f16c50 <GameCore::Combat::Results::GetDamageTo(GameCore::Combat::CombatMemberTypes) const@plt>
    0x21a11ea: mov    DWORD PTR [rsp+0xc],eax
    0x21a11ee: xor    esi,esi
    0x21a11f0: lea    rdi,[rsp+0x20]
    0x21a11f5: call   1f16c50 <GameCore::Combat::Results::GetDamageTo(GameCore::Combat::CombatMemberTypes) const@plt>
    0x21a11fa: mov    DWORD PTR [rsp+0x8],eax
    0x21a11fe: xchg   ax,ax
    0x21a1200: mov    rdi,r12
    0x21a1203: mov    rsi,rbp
    0x21a1206: call   1f393b0 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x21a120b: mov    rdi,rax
    0x21a120e: mov    ebx,DWORD PTR [rsp+0xc]
    0x21a1212: mov    esi,ebx
    0x21a1214: call   1f42da0 <GameCore::AI::TacticalUnit::SetExpectedTargetDamage(int)@plt>
    0x21a1219: mov    rdi,r12
    0x21a121c: mov    rsi,rbp
    0x21a121f: call   1f393b0 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x21a1224: mov    rdi,rax
    0x21a1227: mov    esi,DWORD PTR [rsp+0x8]
    0x21a122b: call   1e7d890 <GameCore::AI::TacticalUnit::SetExpectedSelfDamage(int)@plt>
    0x21a1230: mov    rax,QWORD PTR [rsp+0x10]
    0x21a1235: add    eax,ebx
    0x21a1237: mov    QWORD PTR [rsp+0x10],rax
    0x21a123c: lea    rdi,[rsp+0x20]
    0x21a1241: call   1f904e0 <GameCore::Combat::Results::~Results()@plt>
    0x21a1246: add    rbp,0x1
    0x21a124a: mov    rdi,r12
    0x21a124d: call   1e77db0 <Types::Vector<GameCore::AI::TacticalUnit, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x21a1252: mov    eax,eax
    0x21a1254: cmp    rbp,rax
    0x21a1257: jb     21a10b0
    0x21a125d: mov    rax,QWORD PTR [rsp+0x10]
    0x21a1262: add    rsp,0xfc8
    0x21a1269: pop    rbx
    0x21a126a: pop    r12
    0x21a126c: pop    r13
    0x21a126e: pop    r14
    0x21a1270: pop    r15
    0x21a1272: pop    rbp
    0x21a1273: ret
    0x21a1274: mov    rbx,rax
    0x21a1277: lea    rdi,[rsp+0x20]
    0x21a127c: call   1f904e0 <GameCore::Combat::Results::~Results()@plt>
    0x21a1281: mov    rdi,rbx
    0x21a1284: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21a1020";
}
// XP2 pending 0x2196060
void GameCore::AI::Tactical::OnTurnDeactivate(GameCore::AI::Control::ControlPriority) {
    /* XP2 assembly
    0x2196060: push   rbp
    0x2196061: push   r15
    0x2196063: push   r14
    0x2196065: push   r13
    0x2196067: push   r12
    0x2196069: push   rbx
    0x219606a: sub    rsp,0x88
    0x2196071: mov    rbx,rdi
    0x2196074: mov    rdi,QWORD PTR [rbx+0xa0]
    0x219607b: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x2196080: test   al,al
    0x2196082: jne    21962b0
    0x2196088: lea    rdi,[rsp+0x18]
    0x219608d: call   1e5a050 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2196092: mov    rdi,QWORD PTR [rbx+0xa0]
    0x2196099: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x219609e: mov    rdi,rax
    0x21960a1: call   1f135f0 <GameCore::Player::Units::GetCount() const@plt>
    0x21960a6: mov    esi,eax
    0x21960a8: lea    rdi,[rsp+0x18]
    0x21960ad: call   1ef7080 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x21960b2: mov    rdi,QWORD PTR [rbx+0xa0]
    0x21960b9: call   1f9dbc0 <GameCore::Player::Instance::EditUnits()@plt>
    0x21960be: mov    rbx,rax
    0x21960c1: mov    rdi,rbx
    0x21960c4: call   1f21ba0 <GameCore::Player::Units::begin()@plt>
    0x21960c9: mov    QWORD PTR [rsp+0x10],rax
    0x21960ce: mov    rdi,rbx
    0x21960d1: call   1fb4c90 <GameCore::Player::Units::end()@plt>
    0x21960d6: mov    QWORD PTR [rsp+0x8],rax
    0x21960db: lea    rdi,[rsp+0x10]
    0x21960e0: lea    rsi,[rsp+0x8]
    0x21960e5: call   1ecf280 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator const&)@plt>
    0x21960ea: test   al,al
    0x21960ec: je     219624b
    0x21960f2: lea    r12,[rsp+0x10]
    0x21960f7: lea    r14,[rsp+0x8]
    0x21960fc: lea    r15,[rsp+0x30]
    0x2196101: lea    r13,[rsp+0x50]
    0x2196106: cs nop WORD PTR [rax+rax*1+0x0]
    0x2196110: mov    rdi,r12
    0x2196113: call   1e522b0 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator*()@plt>
    0x2196118: mov    rbp,rax
    0x219611b: mov    rdi,rbp
    0x219611e: call   1f29750 <GameCore::Unit::IInstance::GetDefinition() const@plt>
    0x2196123: mov    rdi,rax
    0x2196126: call   1eb1900 <GameCore::Definition::Unit::IsSpy() const@plt>
    0x219612b: test   al,al
    0x219612d: jne    2196230
    0x2196133: mov    rdi,rbp
    0x2196136: call   1f29750 <GameCore::Unit::IInstance::GetDefinition() const@plt>
    0x219613b: mov    rdi,rax
    0x219613e: call   1e45f30 <GameCore::Definition::Unit::IsMakeTradeRoute() const@plt>
    0x2196143: test   al,al
    0x2196145: jne    2196230
    0x219614b: mov    rdi,rbp
    0x219614e: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x2196153: test   al,al
    0x2196155: jne    2196230
    0x219615b: mov    rdi,rbp
    0x219615e: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x2196163: test   rax,rax
    0x2196166: je     2196230
    0x219616c: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2196171: mov    rcx,QWORD PTR [rax]
    0x2196174: mov    rdi,rax
    0x2196177: call   QWORD PTR [rcx+0xc0]
    0x219617d: mov    rbx,rax
    0x2196180: mov    rdi,r15
    0x2196183: mov    rsi,rbp
    0x2196186: call   1fa2900 <GameCore::Unit::IInstance::GetLayeredLocation() const@plt>
    0x219618b: mov    rdi,rbx
    0x219618e: mov    rsi,r15
    0x2196191: call   1ec0b70 <GameCore::Map::UnitContainer::GetUnits(GameCore::LayeredPlotCoord const&) const@plt>
    0x2196196: xor    edx,edx
    0x2196198: mov    rdi,rbp
    0x219619b: mov    rsi,rax
    0x219619e: call   1e35a90 <GameCore::Unit::Placement::GetFriendlyUnitsOfTypeCount(GameCore::Unit::Instance const*, GameCore::Map::ComponentIDFixedVector const&, bool)@plt>
    0x21961a3: cmp    eax,0x2
    0x21961a6: jb     2196230
    0x21961ac: mov    rdi,rbp
    0x21961af: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x21961b4: mov    QWORD PTR [rsp+0x70],0x0
    0x21961bd: mov    edx,0xa
    0x21961c2: mov    ecx,0x1
    0x21961c7: mov    rdi,rbp
    0x21961ca: mov    rsi,rax
    0x21961cd: mov    r8,r13
    0x21961d0: call   1fa2940 <GameCore::Unit::Placement::FindAlternateLocation(GameCore::Unit::Instance const*, GameCore::PlotCoord const&, int, bool, std::__1::function<bool (GameCore::Map::Plot::Instance const*, GameCore::Unit::Instance const*, GameCore::Definition::Unit const*)>)@plt>
    0x21961d5: mov    rdi,r13
    0x21961d8: mov    r13,rax
    0x21961db: mov    rbx,rdi
    0x21961de: call   1f89d70 <std::__1::function<bool (GameCore::Map::Plot::Instance const*, GameCore::Unit::Instance const*, GameCore::Definition::Unit const*)>::~function()@plt>
    0x21961e3: test   r13,r13
    0x21961e6: je     2196212
    0x21961e8: mov    rdi,rbp
    0x21961eb: call   1f7d820 <GameCore::Unit::Instance::EditFormation()@plt>
    0x21961f0: mov    rbp,rax
    0x21961f3: mov    rdi,r15
    0x21961f6: mov    rsi,r13
    0x21961f9: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x21961fe: mov    edx,0x1
    0x2196203: xor    ecx,ecx
    0x2196205: mov    rdi,rbp
    0x2196208: mov    rsi,r15
    0x219620b: call   1f06230 <GameCore::Unit::Placement::Set(GameCore::Formation::Instance*, GameCore::PlotCoord const&, unsigned int, unsigned int)@plt>
    0x2196210: jmp    2196224
    0x2196212: mov    QWORD PTR [rsp+0x30],rbp
    0x2196217: lea    rdi,[rsp+0x18]
    0x219621c: mov    rsi,r15
    0x219621f: call   1f56bb0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::Unit::Instance*&&)@plt>
    0x2196224: mov    r13,rbx
    0x2196227: nop    WORD PTR [rax+rax*1+0x0]
    0x2196230: mov    rdi,r12
    0x2196233: call   1e055c0 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator++()@plt>
    0x2196238: mov    rdi,r12
    0x219623b: mov    rsi,r14
    0x219623e: call   1ecf280 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator const&)@plt>
    0x2196243: test   al,al
    0x2196245: jne    2196110
    0x219624b: lea    rbp,[rsp+0x18]
    0x2196250: mov    rdi,rbp
    0x2196253: call   1ed5b60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2196258: mov    rbx,rax
    0x219625b: mov    rdi,rbp
    0x219625e: call   1fa7de0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2196263: mov    r14,rax
    0x2196266: cmp    rbx,r14
    0x2196269: je     21962a6
    0x219626b: lea    rbp,[rsp+0x30]
    0x2196270: mov    rdi,rbp
    0x2196273: call   1f840e0 <GameCore::Unit::Commands::Request::Request()@plt>
    0x2196278: call   1ecaff0 <GameCore::Unit::Commands::Delete::GetCommandType()@plt>
    0x219627d: mov    DWORD PTR [rsp+0x30],eax
    0x2196281: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x2196286: mov    rcx,QWORD PTR [rax]
    0x2196289: mov    rsi,QWORD PTR [rbx]
    0x219628c: mov    rdi,rax
    0x219628f: mov    rdx,rbp
    0x2196292: call   QWORD PTR [rcx+0x60]
    0x2196295: mov    rdi,rbp
    0x2196298: call   1f27520 <GameCore::Unit::Commands::Command::~Command()@plt>
    0x219629d: add    rbx,0x8
    0x21962a1: cmp    r14,rbx
    0x21962a4: jne    2196270
    0x21962a6: lea    rdi,[rsp+0x18]
    0x21962ab: call   1f35550 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21962b0: add    rsp,0x88
    0x21962b7: pop    rbx
    0x21962b8: pop    r12
    0x21962ba: pop    r13
    0x21962bc: pop    r14
    0x21962be: pop    r15
    0x21962c0: pop    rbp
    0x21962c1: ret
    0x21962c2: jmp    21962e3
    0x21962c4: jmp    21962e3
    0x21962c6: jmp    21962e3
    0x21962c8: jmp    21962e3
    0x21962ca: mov    rbx,rax
    0x21962cd: lea    rdi,[rsp+0x50]
    0x21962d2: call   1f89d70 <std::__1::function<bool (GameCore::Map::Plot::Instance const*, GameCore::Unit::Instance const*, GameCore::Definition::Unit const*)>::~function()@plt>
    0x21962d7: jmp    21962f5
    0x21962d9: jmp    21962e3
    0x21962db: jmp    21962e3
    0x21962dd: jmp    21962e3
    0x21962df: jmp    21962e3
    0x21962e1: jmp    21962e3
    0x21962e3: mov    rbx,rax
    0x21962e6: jmp    21962f5
    0x21962e8: mov    rbx,rax
    0x21962eb: lea    rdi,[rsp+0x30]
    0x21962f0: call   1f27520 <GameCore::Unit::Commands::Command::~Command()@plt>
    0x21962f5: lea    rdi,[rsp+0x18]
    0x21962fa: call   1f35550 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21962ff: mov    rdi,rbx
    0x2196302: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2196060";
}
// XP2 pending 0x2195e90
void GameCore::AI::Tactical::InitArchive() {
    /* XP2 assembly
    0x2195e90: push   r14
    0x2195e92: push   rbx
    0x2195e93: push   rax
    0x2195e94: mov    rbx,rdi
    0x2195e97: mov    rdi,QWORD PTR [rbx+0xa0]
    0x2195e9e: call   1f76070 <GameCore::Player::Instance::IsParticipant() const@plt>
    0x2195ea3: test   al,al
    0x2195ea5: je     2195ed7
    0x2195ea7: mov    rdi,QWORD PTR [rbx+0xa0]
    0x2195eae: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2195eb3: mov    r14,rsp
    0x2195eb6: xor    edx,edx
    0x2195eb8: mov    ecx,0x3b
    0x2195ebd: mov    rdi,r14
    0x2195ec0: mov    esi,eax
    0x2195ec2: call   1ed06e0 <GameCore::Player::ComponentID::ComponentID(GameCore::PlayerTypes, unsigned int, GameCore::Player::ComponentID::Type)@plt>
    0x2195ec7: mov    rdi,r14
    0x2195eca: call   1ef35d0 <GameCore::Player::ComponentID::GetBits() const@plt>
    0x2195ecf: mov    rdi,rbx
    0x2195ed2: mov    rsi,rax
    0x2195ed5: jmp    2195edf
    0x2195ed7: mov    esi,0xffffffff
    0x2195edc: mov    rdi,rbx
    0x2195edf: call   1ece0b0 <FAutoArchive::SetID(unsigned long)@plt>
    0x2195ee4: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2195ee9: mov    rbx,QWORD PTR [rax]
    0x2195eec: lea    rdx,[rip+0xc9a96d]        # 2e30860 <typeinfo name for GameCore::AI::Tactical::PlanCombatMoves(Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> > const&, GameCore::AI::TargetList const&, Types::Vector<GameCore::AI::CombatOrders, Types::LinearAlloc::Default<1u, 0u> >&, bool, bool)::$_13+0xb0>
    0x2195ef3: lea    r8,[rip+0xc999fd]        # 2e2f8f7 <typeinfo name for GameCore::AI::SiteEvaluationJob+0x47>
    0x2195efa: mov    esi,0xa5819a7c
    0x2195eff: xor    ecx,ecx
    0x2195f01: mov    rdi,rax
    0x2195f04: call   QWORD PTR [rbx+0x40]
    0x2195f07: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2195f0c: mov    rbx,rax
    0x2195f0f: mov    rax,QWORD PTR [rbx]
    0x2195f12: mov    r14,QWORD PTR [rax+0x28]
    0x2195f16: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2195f1b: mov    rcx,QWORD PTR [rax]
    0x2195f1e: mov    esi,0x10b39140
    0x2195f23: mov    rdi,rax
    0x2195f26: call   QWORD PTR [rcx+0x20]
    0x2195f29: movzx  edx,al
    0x2195f2c: mov    esi,0xa5819a7c
    0x2195f31: mov    rdi,rbx
    0x2195f34: call   r14
    0x2195f37: add    rsp,0x8
    0x2195f3b: pop    rbx
    0x2195f3c: pop    r14
    0x2195f3e: ret
    */
    throw "TODO: reconstruct 0x2195e90";
}
// XP2 pending 0x2195510
void GameCore::AI::Tactical::Read(Serialization::IStream & stream) {
    /* XP2 assembly
    0x2195510: push   r15
    0x2195512: push   r14
    0x2195514: push   r12
    0x2195516: push   rbx
    0x2195517: sub    rsp,0xe8
    0x219551e: mov    r14,rsi
    0x2195521: mov    r15,rdi
    0x2195524: lea    rsi,[rsp+0x1c]
    0x2195529: mov    rdi,r14
    0x219552c: call   1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    0x2195531: lea    rsi,[rsp+0x18]
    0x2195536: mov    rdi,r14
    0x2195539: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x219553e: mov    edi,DWORD PTR [rsp+0x18]
    0x2195542: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2195547: mov    QWORD PTR [r15+0xa0],rax
    0x219554e: lea    rbx,[r15+0xe8]
    0x2195555: mov    rdi,r14
    0x2195558: mov    rsi,rbx
    0x219555b: call   1fb0f70 <Serialization::IStream& operator>><unsigned int, GameCore::AI::Tactical>(Serialization::IStream&, FAutoVariable<unsigned int, GameCore::AI::Tactical>&)@plt>
    0x2195560: lea    rsi,[rip+0xc9a669]        # 2e2fbd0 <GameCore::INVALID_ID>
    0x2195567: mov    rdi,rbx
    0x219556a: call   1eb10a0 <FAutoVariable<unsigned int, GameCore::AI::Tactical>::operator!=(unsigned int const&) const@plt>
    0x219556f: test   al,al
    0x2195571: je     21955a4
    0x2195573: mov    rdi,QWORD PTR [r15+0xa0]
    0x219557a: call   1f0aff0 <GameCore::Player::Instance::GetAiControlManager()@plt>
    0x219557f: mov    esi,DWORD PTR [r15+0xf8]
    0x2195586: mov    rdi,rax
    0x2195589: call   1e870d0 <GameCore::AI::Control::Manager::Find(unsigned int)@plt>
    0x219558e: mov    esi,DWORD PTR [r15+0xf8]
    0x2195595: lea    rdx,[r15+0x100]
    0x219559c: mov    rdi,rax
    0x219559f: call   1e8be50 <GameCore::AI::Control::Instance::Initialize(unsigned int, GameCore::AI::Control::Callbacks*)@plt>
    0x21955a4: mov    rdi,QWORD PTR [r15+0xa0]
    0x21955ab: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x21955b0: lea    rbx,[rax+0x210]
    0x21955b7: mov    rdx,QWORD PTR [rip+0x198a6ba]        # 3b1fc78 <GameCore::AI::Tactical::DoTurn(GameCore::AI::Control::ControlPriority)+0x1989d18>
    0x21955be: lea    r12,[rsp+0xb0]
    0x21955c6: xor    ecx,ecx
    0x21955c8: mov    rdi,r12
    0x21955cb: mov    rsi,r15
    0x21955ce: call   1eaf400 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)> GameCore::Message::Slot<GameCore::AI::Tactical, bool, GameCore::AI::Control::ControlPriority>(GameCore::AI::Tactical*, bool (GameCore::AI::Tactical::*)(GameCore::AI::Control::ControlPriority))@plt>
    0x21955d3: mov    rdi,rsp
    0x21955d6: mov    rsi,rbx
    0x21955d9: mov    rdx,r12
    0x21955dc: call   1e335a0 <GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorAnd<bool> >::Subscribe(std::__1::function<bool (GameCore::AI::Control::ControlPriority)>)@plt>
    0x21955e1: lea    rdi,[r15+0x138]
    0x21955e8: mov    rsi,rsp
    0x21955eb: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x21955f0: mov    rdi,rsp
    0x21955f3: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21955f8: lea    rdi,[rsp+0xb0]
    0x2195600: call   1fb6860 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)>::~function()@plt>
    0x2195605: mov    rdi,QWORD PTR [r15+0xa0]
    0x219560c: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x2195611: lea    rbx,[rax+0x240]
    0x2195618: mov    rdx,QWORD PTR [rip+0x1982fe9]        # 3b18608 <GameCore::AI::Tactical::DoTurnEnd(GameCore::AI::Control::ControlPriority)+0x1982678>
    0x219561f: lea    r12,[rsp+0x80]
    0x2195627: xor    ecx,ecx
    0x2195629: mov    rdi,r12
    0x219562c: mov    rsi,r15
    0x219562f: call   1e55a40 <std::__1::function<void (GameCore::AI::Control::ControlPriority)> GameCore::Message::Slot<GameCore::AI::Tactical, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::Tactical*, void (GameCore::AI::Tactical::*)(GameCore::AI::Control::ControlPriority))@plt>
    0x2195634: mov    rdi,rsp
    0x2195637: mov    rsi,rbx
    0x219563a: mov    rdx,r12
    0x219563d: call   1e65d60 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::AI::Control::ControlPriority)>)@plt>
    0x2195642: lea    rdi,[r15+0x148]
    0x2195649: mov    rsi,rsp
    0x219564c: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2195651: mov    rdi,rsp
    0x2195654: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2195659: lea    rdi,[rsp+0x80]
    0x2195661: call   1f40550 <std::__1::function<void (GameCore::AI::Control::ControlPriority)>::~function()@plt>
    0x2195666: mov    rdi,QWORD PTR [r15+0xa0]
    0x219566d: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x2195672: lea    rbx,[rax+0x228]
    0x2195679: mov    rdx,QWORD PTR [rip+0x1985ef0]        # 3b1b570 <GameCore::AI::Tactical::OnTurnDeactivate(GameCore::AI::Control::ControlPriority)+0x1985510>
    0x2195680: lea    r12,[rsp+0x50]
    0x2195685: xor    ecx,ecx
    0x2195687: mov    rdi,r12
    0x219568a: mov    rsi,r15
    0x219568d: call   1e55a40 <std::__1::function<void (GameCore::AI::Control::ControlPriority)> GameCore::Message::Slot<GameCore::AI::Tactical, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::Tactical*, void (GameCore::AI::Tactical::*)(GameCore::AI::Control::ControlPriority))@plt>
    0x2195692: mov    rdi,rsp
    0x2195695: mov    rsi,rbx
    0x2195698: mov    rdx,r12
    0x219569b: call   1e65d60 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::AI::Control::ControlPriority)>)@plt>
    0x21956a0: lea    rdi,[r15+0x158]
    0x21956a7: mov    rsi,rsp
    0x21956aa: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x21956af: mov    rdi,rsp
    0x21956b2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21956b7: lea    rdi,[rsp+0x50]
    0x21956bc: call   1f40550 <std::__1::function<void (GameCore::AI::Control::ControlPriority)>::~function()@plt>
    0x21956c1: mov    rdi,QWORD PTR [r15+0xa0]
    0x21956c8: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x21956cd: lea    rbx,[rax+0x1f8]
    0x21956d4: mov    rdx,QWORD PTR [rip+0x198412d]        # 3b19808 <GameCore::AI::Tactical::DoTurnActivate(GameCore::AI::Control::ControlPriority, bool)+0x19838c8>
    0x21956db: lea    r12,[rsp+0x20]
    0x21956e0: xor    ecx,ecx
    0x21956e2: mov    rdi,r12
    0x21956e5: mov    rsi,r15
    0x21956e8: call   1e08270 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)> GameCore::Message::Slot<GameCore::AI::Tactical, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::Tactical*, void (GameCore::AI::Tactical::*)(GameCore::AI::Control::ControlPriority, bool))@plt>
    0x21956ed: mov    rdi,rsp
    0x21956f0: mov    rsi,rbx
    0x21956f3: mov    rdx,r12
    0x21956f6: call   1e24950 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>)@plt>
    0x21956fb: lea    rdi,[r15+0x128]
    0x2195702: mov    rsi,rsp
    0x2195705: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x219570a: mov    rdi,rsp
    0x219570d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2195712: lea    rdi,[rsp+0x20]
    0x2195717: call   1ea0ea0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::~function()@plt>
    0x219571c: lea    rsi,[r15+0xa8]
    0x2195723: mov    rdi,r14
    0x2195726: call   1ed8390 <Serialization::IStream& operator>><GameCore::AI::MoveList, GameCore::AI::Tactical>(Serialization::IStream&, FAutoVariable<GameCore::AI::MoveList, GameCore::AI::Tactical>&)@plt>
    0x219572b: lea    rsi,[r15+0x1b0]
    0x2195732: mov    edx,DWORD PTR [rsp+0x1c]
    0x2195736: mov    DWORD PTR [rsp],0x2
    0x219573d: mov    DWORD PTR [rsp+0x14],0xffffffff
    0x2195745: mov    rcx,rsp
    0x2195748: lea    r8,[rsp+0x14]
    0x219574d: mov    rdi,r14
    0x2195750: call   1f644c0 <Serialization::IStream& Serialization::ReadVersioned<GameCore::UnitAITypes, GameCore::UnitAITypes>(Serialization::IStream&, GameCore::UnitAITypes&, int, int&&, GameCore::UnitAITypes&&)@plt>
    0x2195755: call   1ebab60 <GameCore::Definitions::GetUnitAiTypeDefinitions()@plt>
    0x219575a: mov    esi,0x1b7a9571
    0x219575f: mov    rdi,rax
    0x2195762: call   1f6fa40 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType>::FindIndex(unsigned int) const@plt>
    0x2195767: mov    DWORD PTR [r15+0x1b0],eax
    0x219576e: mov    rdi,r15
    0x2195771: call   1f63e40 <GameCore::AI::Tactical::InitArchive()@plt>
    0x2195776: add    rsp,0xe8
    0x219577d: pop    rbx
    0x219577e: pop    r12
    0x2195780: pop    r14
    0x2195782: pop    r15
    0x2195784: ret
    0x2195785: mov    rbx,rax
    0x2195788: mov    rdi,rsp
    0x219578b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2195790: jmp    2195795
    0x2195792: mov    rbx,rax
    0x2195795: lea    rdi,[rsp+0x20]
    0x219579a: call   1ea0ea0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::~function()@plt>
    0x219579f: mov    rdi,rbx
    0x21957a2: call   1f76d40 <_Unwind_Resume@plt>
    0x21957a7: mov    rbx,rax
    0x21957aa: mov    rdi,rsp
    0x21957ad: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21957b2: jmp    21957b7
    0x21957b4: mov    rbx,rax
    0x21957b7: lea    rdi,[rsp+0x50]
    0x21957bc: call   1f40550 <std::__1::function<void (GameCore::AI::Control::ControlPriority)>::~function()@plt>
    0x21957c1: mov    rdi,rbx
    0x21957c4: call   1f76d40 <_Unwind_Resume@plt>
    0x21957c9: mov    rbx,rax
    0x21957cc: mov    rdi,rsp
    0x21957cf: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21957d4: jmp    21957d9
    0x21957d6: mov    rbx,rax
    0x21957d9: lea    rdi,[rsp+0x80]
    0x21957e1: call   1f40550 <std::__1::function<void (GameCore::AI::Control::ControlPriority)>::~function()@plt>
    0x21957e6: mov    rdi,rbx
    0x21957e9: call   1f76d40 <_Unwind_Resume@plt>
    0x21957ee: mov    rbx,rax
    0x21957f1: mov    rdi,rsp
    0x21957f4: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21957f9: jmp    21957fe
    0x21957fb: mov    rbx,rax
    0x21957fe: lea    rdi,[rsp+0xb0]
    0x2195806: call   1fb6860 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)>::~function()@plt>
    0x219580b: mov    rdi,rbx
    0x219580e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2195510";
}
// XP2 pending 0x2195480
void GameCore::AI::Tactical::Write(Serialization::OStream & stream) const {
    /* XP2 assembly
    0x2195480: push   r14
    0x2195482: push   rbx
    0x2195483: push   rax
    0x2195484: mov    rbx,rsi
    0x2195487: mov    r14,rdi
    0x219548a: mov    DWORD PTR [rsp+0x4],0x2
    0x2195492: lea    rsi,[rsp+0x4]
    0x2195497: mov    rdi,rbx
    0x219549a: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x219549f: mov    rdi,QWORD PTR [r14+0xa0]
    0x21954a6: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21954ab: mov    DWORD PTR [rsp],eax
    0x21954ae: mov    rsi,rsp
    0x21954b1: mov    rdi,rbx
    0x21954b4: call   1e8d360 <Serialization::operator<<(Serialization::OStream&, GameCore::PlayerTypes const&)@plt>
    0x21954b9: lea    rsi,[r14+0xe8]
    0x21954c0: mov    rdi,rbx
    0x21954c3: call   1e5e900 <Serialization::OStream& operator<< <unsigned int, GameCore::AI::Tactical>(Serialization::OStream&, FAutoVariable<unsigned int, GameCore::AI::Tactical> const&)@plt>
    0x21954c8: lea    rsi,[r14+0xa8]
    0x21954cf: mov    rdi,rbx
    0x21954d2: call   1fad7b0 <Serialization::OStream& operator<< <GameCore::AI::MoveList, GameCore::AI::Tactical>(Serialization::OStream&, FAutoVariable<GameCore::AI::MoveList, GameCore::AI::Tactical> const&)@plt>
    0x21954d7: lea    rsi,[r14+0x1b0]
    0x21954de: mov    rdi,rbx
    0x21954e1: call   1f2edd0 <Serialization::operator<<(Serialization::OStream&, GameCore::UnitAITypes const&)@plt>
    0x21954e6: add    rsp,0x8
    0x21954ea: pop    rbx
    0x21954eb: pop    r14
    0x21954ed: ret
    */
    throw "TODO: reconstruct 0x2195480";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::TacticalAiControlCallbacks
// XP2 pending 0x2195b40
GameCore::AI::TacticalAiControlCallbacks::TacticalAiControlCallbacks(GameCore::AI::Tactical * ai) {
    /* XP2 assembly
    0x2195b40: push   r14
    0x2195b42: push   rbx
    0x2195b43: push   rax
    0x2195b44: mov    r14,rsi
    0x2195b47: mov    rbx,rdi
    0x2195b4a: call   1e42e50 <GameCore::AI::Control::Callbacks::Callbacks()@plt>
    0x2195b4f: mov    rax,QWORD PTR [rip+0x1989602]        # 3b1f158 <vtable for GameCore::AI::TacticalAiControlCallbacks+0xfe850>
    0x2195b56: add    rax,0x10
    0x2195b5a: mov    QWORD PTR [rbx],rax
    0x2195b5d: mov    QWORD PTR [rbx+0x8],r14
    0x2195b61: add    rsp,0x8
    0x2195b65: pop    rbx
    0x2195b66: pop    r14
    0x2195b68: ret
    */
    throw "TODO: reconstruct 0x2195b40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::TacticalAiRecruiter
// XP2 pending 0x21a34e0
GameCore::AI::TacticalAiRecruiter::TacticalAiRecruiter() {
    /* XP2 assembly
    0x21a34e0: push   rbx
    0x21a34e1: mov    rbx,rdi
    0x21a34e4: call   1dfe380 <GameCore::AI::Control::UnitEvaluator::UnitEvaluator()@plt>
    0x21a34e9: mov    rax,QWORD PTR [rip+0x196ee20]        # 3b12310 <vtable for GameCore::AI::TacticalAiRecruiter+0xf19d8>
    0x21a34f0: add    rax,0x10
    0x21a34f4: mov    QWORD PTR [rbx],rax
    0x21a34f7: pop    rbx
    0x21a34f8: ret
    */
    throw "TODO: reconstruct 0x21a34e0";
}
// XP2 pending 0x21a3d10
bool GameCore::AI::TacticalAiRecruiter::ChooseUnitsFrom(Types::Vector<GameCore::Unit::Instance *, Types::LinearAlloc::Default<1, 0> > & availableUnits) {
    /* XP2 assembly
    0x21a3d10: push   r15
    0x21a3d12: push   r14
    0x21a3d14: push   r13
    0x21a3d16: push   r12
    0x21a3d18: push   rbx
    0x21a3d19: mov    r14,rsi
    0x21a3d1c: mov    rdi,r14
    0x21a3d1f: call   1ed5b60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x21a3d24: mov    r13,rax
    0x21a3d27: mov    rdi,r14
    0x21a3d2a: call   1fa7de0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x21a3d2f: cmp    r13,rax
    0x21a3d32: je     21a3ec7
    0x21a3d38: mov    r12,QWORD PTR [rip+0x196e411]        # 3b12150 <GameCore::PSEUDOYIELD_UNIT_EXPLORER-0xee5cc>
    0x21a3d3f: jmp    21a3e30
    0x21a3d44: mov    rdi,QWORD PTR [r13+0x0]
    0x21a3d48: call   1f73000 <GameCore::Unit::IInstance::GetAIType() const@plt>
    0x21a3d4d: cmp    eax,0x2
    0x21a3d50: jne    21a3dbe
    0x21a3d52: mov    rdi,QWORD PTR [r13+0x0]
    0x21a3d56: call   1f29750 <GameCore::Unit::IInstance::GetDefinition() const@plt>
    0x21a3d5b: mov    rdi,rax
    0x21a3d5e: call   1f31340 <GameCore::Definition::Unit::GetPseudoYieldReference() const@plt>
    0x21a3d63: test   rax,rax
    0x21a3d66: je     21a3dbe
    0x21a3d68: mov    rdi,QWORD PTR [r13+0x0]
    0x21a3d6c: call   1f29750 <GameCore::Unit::IInstance::GetDefinition() const@plt>
    0x21a3d71: mov    rdi,rax
    0x21a3d74: call   1f31340 <GameCore::Definition::Unit::GetPseudoYieldReference() const@plt>
    0x21a3d79: mov    rdi,rax
    0x21a3d7c: call   1f413b0 <GameCore::Definition::PseudoYield::GetCollectionIndex() const@plt>
    0x21a3d81: cmp    eax,DWORD PTR [r12]
    0x21a3d85: jne    21a3dbe
    0x21a3d87: mov    rdi,QWORD PTR [r13+0x0]
    0x21a3d8b: call   1f28580 <GameCore::Unit::Instance::GetBarbarianTribeIndex() const@plt>
    0x21a3d90: test   eax,eax
    0x21a3d92: js     21a3e1c
    0x21a3d98: call   1f58d00 <GameCore::Barbarian::Manager::Get()@plt>
    0x21a3d9d: mov    r15,rax
    0x21a3da0: mov    rdi,QWORD PTR [r13+0x0]
    0x21a3da4: call   1f28580 <GameCore::Unit::Instance::GetBarbarianTribeIndex() const@plt>
    0x21a3da9: mov    rdi,r15
    0x21a3dac: mov    esi,eax
    0x21a3dae: call   1f14790 <GameCore::Barbarian::Manager::GetRampageTarget(int) const@plt>
    0x21a3db3: cmp    eax,0xffffffff
    0x21a3db6: jne    21a3eb2
    0x21a3dbc: jmp    21a3e1c
    0x21a3dbe: mov    rdi,QWORD PTR [r13+0x0]
    0x21a3dc2: call   1fb4090 <GameCore::Unit::Instance::GetParkCharges() const@plt>
    0x21a3dc7: test   eax,eax
    0x21a3dc9: jle    21a3e03
    0x21a3dcb: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x21a3dd0: mov    r15,rax
    0x21a3dd3: mov    rdi,QWORD PTR [r13+0x0]
    0x21a3dd7: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x21a3ddc: mov    rdi,r15
    0x21a3ddf: mov    esi,eax
    0x21a3de1: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x21a3de6: mov    rdi,rax
    0x21a3de9: call   1f6e770 <GameCore::Player::Instance::GetCultureAI() const@plt>
    0x21a3dee: mov    rdi,rax
    0x21a3df1: call   1e179e0 <GameCore::AI::CultureAi::GetBestParkSpot() const@plt>
    0x21a3df6: test   eax,eax
    0x21a3df8: jns    21a3ea0
    0x21a3dfe: jmp    21a3eb2
    0x21a3e03: mov    rdi,QWORD PTR [r13+0x0]
    0x21a3e07: call   1f29750 <GameCore::Unit::IInstance::GetDefinition() const@plt>
    0x21a3e0c: mov    rdi,rax
    0x21a3e0f: call   1eb1900 <GameCore::Definition::Unit::IsSpy() const@plt>
    0x21a3e14: test   al,al
    0x21a3e16: je     21a3eb2
    0x21a3e1c: mov    rsi,r13
    0x21a3e1f: lea    r13,[r13-0x8]
    0x21a3e23: mov    rdi,r14
    0x21a3e26: call   1e394e0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::erase(GameCore::Unit::Instance**)@plt>
    0x21a3e2b: jmp    21a3eb2
    0x21a3e30: mov    rdi,QWORD PTR [r13+0x0]
    0x21a3e34: call   1ef9b20 <GameCore::Unit::Instance::GetGreatPerson() const@plt>
    0x21a3e39: mov    rdi,rax
    0x21a3e3c: call   1e934a0 <GameCore::Unit::GreatPerson::IsGreatPerson() const@plt>
    0x21a3e41: test   al,al
    0x21a3e43: je     21a3e52
    0x21a3e45: mov    rdi,QWORD PTR [r13+0x0]
    0x21a3e49: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x21a3e4e: test   al,al
    0x21a3e50: je     21a3eb2
    0x21a3e52: mov    rdi,QWORD PTR [r13+0x0]
    0x21a3e56: call   1f73000 <GameCore::Unit::IInstance::GetAIType() const@plt>
    0x21a3e5b: cmp    eax,0x2
    0x21a3e5e: jl     21a3ea0
    0x21a3e60: mov    rdi,QWORD PTR [r13+0x0]
    0x21a3e64: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x21a3e69: test   al,al
    0x21a3e6b: jne    21a3ea0
    0x21a3e6d: mov    rdi,QWORD PTR [r13+0x0]
    0x21a3e71: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x21a3e76: mov    rdi,rax
    0x21a3e79: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x21a3e7e: test   al,al
    0x21a3e80: je     21a3ea0
    0x21a3e82: mov    rdi,QWORD PTR [r13+0x0]
    0x21a3e86: call   1f2d4d0 <GameCore::Unit::Instance::GetActionCharges() const@plt>
    0x21a3e8b: test   eax,eax
    0x21a3e8d: jle    21a3d44
    0x21a3e93: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21a3ea0: lea    rbx,[r13-0x8]
    0x21a3ea4: mov    rdi,r14
    0x21a3ea7: mov    rsi,r13
    0x21a3eaa: call   1e394e0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::erase(GameCore::Unit::Instance**)@plt>
    0x21a3eaf: mov    r13,rbx
    0x21a3eb2: add    r13,0x8
    0x21a3eb6: mov    rdi,r14
    0x21a3eb9: call   1fa7de0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x21a3ebe: cmp    r13,rax
    0x21a3ec1: jne    21a3e30
    0x21a3ec7: mov    rdi,r14
    0x21a3eca: call   1eaaaf0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x21a3ecf: test   eax,eax
    0x21a3ed1: setne  al
    0x21a3ed4: pop    rbx
    0x21a3ed5: pop    r12
    0x21a3ed7: pop    r13
    0x21a3ed9: pop    r14
    0x21a3edb: pop    r15
    0x21a3edd: ret
    */
    throw "TODO: reconstruct 0x21a3d10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::TacticalUnit
// XP2 pending 0x21a3990
GameCore::AI::TacticalUnit::TacticalUnit(const GameCore::AI::TacticalUnit &) {
    /* XP2 assembly
    0x21a3990: push   r14
    0x21a3992: push   rbx
    0x21a3993: push   rax
    0x21a3994: mov    rbx,rsi
    0x21a3997: mov    r14,rdi
    0x21a399a: mov    eax,DWORD PTR [rbx+0x8]
    0x21a399d: mov    DWORD PTR [r14+0x8],eax
    0x21a39a1: mov    rax,QWORD PTR [rbx]
    0x21a39a4: mov    QWORD PTR [r14],rax
    0x21a39a7: lea    rdi,[r14+0xc]
    0x21a39ab: lea    rsi,[rbx+0xc]
    0x21a39af: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x21a39b4: mov    eax,DWORD PTR [rbx+0x28]
    0x21a39b7: mov    DWORD PTR [r14+0x28],eax
    0x21a39bb: movups xmm0,XMMWORD PTR [rbx+0x18]
    0x21a39bf: movups XMMWORD PTR [r14+0x18],xmm0
    0x21a39c4: add    rsp,0x8
    0x21a39c8: pop    rbx
    0x21a39c9: pop    r14
    0x21a39cb: ret
    */
    throw "TODO: reconstruct 0x21a3990";
}
// XP2 pending 0x21a68d0
GameCore::AI::TacticalUnit::TacticalUnit(GameCore::AI::TacticalUnit &&) {
    /* XP2 assembly
    0x21a68d0: push   r14
    0x21a68d2: push   rbx
    0x21a68d3: push   rax
    0x21a68d4: mov    rbx,rsi
    0x21a68d7: mov    r14,rdi
    0x21a68da: mov    eax,DWORD PTR [rbx+0x8]
    0x21a68dd: mov    DWORD PTR [r14+0x8],eax
    0x21a68e1: mov    rax,QWORD PTR [rbx]
    0x21a68e4: mov    QWORD PTR [r14],rax
    0x21a68e7: lea    rdi,[r14+0xc]
    0x21a68eb: lea    rsi,[rbx+0xc]
    0x21a68ef: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x21a68f4: mov    eax,DWORD PTR [rbx+0x28]
    0x21a68f7: mov    DWORD PTR [r14+0x28],eax
    0x21a68fb: movups xmm0,XMMWORD PTR [rbx+0x18]
    0x21a68ff: movups XMMWORD PTR [r14+0x18],xmm0
    0x21a6904: add    rsp,0x8
    0x21a6908: pop    rbx
    0x21a6909: pop    r14
    0x21a690b: ret
    */
    throw "TODO: reconstruct 0x21a68d0";
}
// XP2 pending 0x21a3520
GameCore::AI::TacticalUnit::TacticalUnit() {
    /* XP2 assembly
    0x21a3520: push   rbx
    0x21a3521: mov    rbx,rdi
    0x21a3524: lea    rdi,[rbx+0xc]
    0x21a3528: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x21a352d: mov    QWORD PTR [rbx],0x0
    0x21a3534: mov    DWORD PTR [rbx+0x8],0xffffffff
    0x21a353b: mov    QWORD PTR [rbx+0x18],0x0
    0x21a3543: mov    eax,0xffffffff
    0x21a3548: mov    QWORD PTR [rbx+0x20],rax
    0x21a354c: mov    DWORD PTR [rbx+0x28],0x0
    0x21a3553: pop    rbx
    0x21a3554: ret
    */
    throw "TODO: reconstruct 0x21a3520";
}
// XP2 pending 0x21a6d10
bool GameCore::AI::TacticalUnit::operator<(const GameCore::AI::TacticalUnit & unit) const {
    /* XP2 assembly
    0x21a6d10: push   rbp
    0x21a6d11: push   rbx
    0x21a6d12: push   rax
    0x21a6d13: mov    rbx,rsi
    0x21a6d16: call   1eed130 <GameCore::AI::TacticalUnit::GetMovesToTarget() const@plt>
    0x21a6d1b: mov    ebp,eax
    0x21a6d1d: mov    rdi,rbx
    0x21a6d20: call   1eed130 <GameCore::AI::TacticalUnit::GetMovesToTarget() const@plt>
    0x21a6d25: cmp    ebp,eax
    0x21a6d27: setl   al
    0x21a6d2a: add    rsp,0x8
    0x21a6d2e: pop    rbx
    0x21a6d2f: pop    rbp
    0x21a6d30: ret
    */
    throw "TODO: reconstruct 0x21a6d10";
}
// XP2 pending 0x21a3560
void GameCore::AI::TacticalUnit::SetID(int iID) {
    /* XP2 assembly
    0x21a3560: mov    DWORD PTR [rdi],esi
    0x21a3562: ret
    */
    throw "TODO: reconstruct 0x21a3560";
}
// XP2 pending 0x21a36a0
int GameCore::AI::TacticalUnit::GetID() const {
    /* XP2 assembly
    0x21a36a0: mov    eax,DWORD PTR [rdi]
    0x21a36a2: ret
    */
    throw "TODO: reconstruct 0x21a36a0";
}
// XP2 pending 0x21a3bb0
void GameCore::AI::TacticalUnit::SetMovesToTarget(int iMoves) {
    /* XP2 assembly
    0x21a3bb0: mov    DWORD PTR [rdi+0x8],esi
    0x21a3bb3: ret
    */
    throw "TODO: reconstruct 0x21a3bb0";
}
// XP2 pending 0x21a6d40
int GameCore::AI::TacticalUnit::GetMovesToTarget() const {
    /* XP2 assembly
    0x21a6d40: mov    eax,DWORD PTR [rdi+0x8]
    0x21a6d43: ret
    */
    throw "TODO: reconstruct 0x21a6d40";
}
// XP2 pending 0x21a3600
void GameCore::AI::TacticalUnit::SetTarget(const GameCore::Map::Plot::Instance * pPlot) {
    /* XP2 assembly
    0x21a3600: mov    QWORD PTR [rdi+0x18],rsi
    0x21a3604: ret
    */
    throw "TODO: reconstruct 0x21a3600";
}
// XP2 pending 0x21a3a20
const GameCore::Map::Plot::Instance * GameCore::AI::TacticalUnit::GetTarget() const {
    /* XP2 assembly
    0x21a3a20: mov    rax,QWORD PTR [rdi+0x18]
    0x21a3a24: ret
    */
    throw "TODO: reconstruct 0x21a3a20";
}
// XP2 pending 0x21a3a60
int GameCore::AI::TacticalUnit::GetAuxIntData() const {
    /* XP2 assembly
    0x21a3a60: mov    eax,DWORD PTR [rdi+0x4]
    0x21a3a63: ret
    */
    throw "TODO: reconstruct 0x21a3a60";
}
// XP2 pending 0x21a3580
void GameCore::AI::TacticalUnit::SetAuxIntData(int iAuxData) {
    /* XP2 assembly
    0x21a3580: mov    DWORD PTR [rdi+0x4],esi
    0x21a3583: ret
    */
    throw "TODO: reconstruct 0x21a3580";
}
// XP2 pending 0x21a36d0
void GameCore::AI::TacticalUnit::SetIntermediateLocation(const GameCore::PlotCoord & loc) {
    /* XP2 assembly
    0x21a36d0: mov    rax,QWORD PTR [rsi]
    0x21a36d3: mov    QWORD PTR [rdi+0xc],rax
    0x21a36d7: ret
    */
    throw "TODO: reconstruct 0x21a36d0";
}
// XP2 pending 0x21a3a10
const GameCore::PlotCoord & GameCore::AI::TacticalUnit::GetIntermediateLocation() const {
    /* XP2 assembly
    0x21a3a10: lea    rax,[rdi+0xc]
    0x21a3a14: ret
    */
    throw "TODO: reconstruct 0x21a3a10";
}
// XP2 pending 0x21a3570
void GameCore::AI::TacticalUnit::SetUnitType(GameCore::UnitTypes type) {
    /* XP2 assembly
    0x21a3570: mov    DWORD PTR [rdi+0x20],esi
    0x21a3573: ret
    */
    throw "TODO: reconstruct 0x21a3570";
}
// XP2 pending 0x21a3690
GameCore::UnitTypes GameCore::AI::TacticalUnit::GetUnitType() const {
    /* XP2 assembly
    0x21a3690: mov    eax,DWORD PTR [rdi+0x20]
    0x21a3693: ret
    */
    throw "TODO: reconstruct 0x21a3690";
}
// XP2 pending 0x21a3c10
void GameCore::AI::TacticalUnit::SetExpectedTargetDamage(int damage) {
    /* XP2 assembly
    0x21a3c10: mov    DWORD PTR [rdi+0x24],esi
    0x21a3c13: ret
    */
    throw "TODO: reconstruct 0x21a3c10";
}
// XP2 pending 0x21a3940
int GameCore::AI::TacticalUnit::GetExpectedTargetDamage() const {
    /* XP2 assembly
    0x21a3940: mov    eax,DWORD PTR [rdi+0x24]
    0x21a3943: ret
    */
    throw "TODO: reconstruct 0x21a3940";
}
// XP2 pending 0x21a3c20
void GameCore::AI::TacticalUnit::SetExpectedSelfDamage(int damage) {
    /* XP2 assembly
    0x21a3c20: mov    DWORD PTR [rdi+0x28],esi
    0x21a3c23: ret
    */
    throw "TODO: reconstruct 0x21a3c20";
}
// XP2 pending 0x21a3930
int GameCore::AI::TacticalUnit::GetExpectedSelfDamage() const {
    /* XP2 assembly
    0x21a3930: mov    eax,DWORD PTR [rdi+0x28]
    0x21a3933: ret
    */
    throw "TODO: reconstruct 0x21a3930";
}
#endif // XP2 scaffold
