
#if 0 // XP2 scaffold
// GameCore::Analysis::Manager
// XP2 pending 0x26622c0
GameCore::Analysis::Manager::~Manager() {
    /* XP2 assembly
    0x26622c0: push   rbx
    0x26622c1: mov    rbx,rdi
    0x26622c4: lea    rdi,[rbx+0x48]
    0x26622c8: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x26622cd: lea    rdi,[rbx+0x20]
    0x26622d1: call   1e2bb60 <GameCore::Analysis::Civic::~Civic()@plt>
    0x26622d6: mov    rdi,rbx
    0x26622d9: pop    rbx
    0x26622da: jmp    1e0d650 <GameCore::Analysis::Technology::~Technology()@plt>
    */
    throw "TODO: reconstruct 0x26622c0";
}
// XP2 pending 0x21e18a0
GameCore::Analysis::Manager::Manager() {
    /* XP2 assembly
    0x21e18a0: push   r15
    0x21e18a2: push   r14
    0x21e18a4: push   rbx
    0x21e18a5: mov    rbx,rdi
    0x21e18a8: call   1f901d0 <GameCore::Analysis::Technology::Technology()@plt>
    0x21e18ad: lea    r14,[rbx+0x20]
    0x21e18b1: mov    rdi,r14
    0x21e18b4: call   1f004b0 <GameCore::Analysis::Civic::Civic()@plt>
    0x21e18b9: lea    rdi,[rbx+0x40]
    0x21e18bd: call   1ed2220 <GameCore::Analysis::Economy::Economy()@plt>
    0x21e18c2: lea    rdi,[rbx+0x48]
    0x21e18c6: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x21e18cb: pop    rbx
    0x21e18cc: pop    r14
    0x21e18ce: pop    r15
    0x21e18d0: ret
    0x21e18d1: mov    r15,rax
    0x21e18d4: jmp    21e18e1
    0x21e18d6: mov    r15,rax
    0x21e18d9: mov    rdi,r14
    0x21e18dc: call   1e2bb60 <GameCore::Analysis::Civic::~Civic()@plt>
    0x21e18e1: mov    rdi,rbx
    0x21e18e4: call   1e0d650 <GameCore::Analysis::Technology::~Technology()@plt>
    0x21e18e9: mov    rdi,r15
    0x21e18ec: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21e18a0";
}
// XP2 pending 0x21e1900
void GameCore::Analysis::Manager::Initialize() {
    /* XP2 assembly
    0x21e1900: push   rbx
    0x21e1901: mov    rbx,rdi
    0x21e1904: call   1f0aa50 <GameCore::Analysis::Manager::InitializeLogging()@plt>
    0x21e1909: mov    rdi,rbx
    0x21e190c: call   1eb5780 <GameCore::Analysis::Technology::Initialize()@plt>
    0x21e1911: lea    rdi,[rbx+0x20]
    0x21e1915: call   1e60710 <GameCore::Analysis::Civic::Initialize()@plt>
    0x21e191a: mov    rdi,rbx
    0x21e191d: pop    rbx
    0x21e191e: jmp    1f68b20 <GameCore::Analysis::Manager::SubscribeToSignals()@plt>
    */
    throw "TODO: reconstruct 0x21e1900";
}
// XP2 pending 0x21e1a90
void GameCore::Analysis::Manager::InitializePostLoad() {
    /* XP2 assembly
    0x21e1a90: push   rbx
    0x21e1a91: mov    rbx,rdi
    0x21e1a94: call   1eb5780 <GameCore::Analysis::Technology::Initialize()@plt>
    0x21e1a99: add    rbx,0x20
    0x21e1a9d: mov    rdi,rbx
    0x21e1aa0: pop    rbx
    0x21e1aa1: jmp    1e60710 <GameCore::Analysis::Civic::Initialize()@plt>
    */
    throw "TODO: reconstruct 0x21e1a90";
}
// XP2 pending 0x21e1ab0
void GameCore::Analysis::Manager::Uninitialize() {
    /* XP2 assembly
    0x21e1ab0: jmp    1f5fa50 <GameCore::Analysis::Manager::UnsubscribeFromSignals()@plt>
    */
    throw "TODO: reconstruct 0x21e1ab0";
}
// XP2 pending 0x21e39e0
const GameCore::Analysis::Technology & GameCore::Analysis::Manager::GetTechnology() const {
    /* XP2 assembly
    0x21e39e0: mov    rax,rdi
    0x21e39e3: ret
    */
    throw "TODO: reconstruct 0x21e39e0";
}
// XP2 pending 0x21e3a40
const GameCore::Analysis::Civic & GameCore::Analysis::Manager::GetCivic() const {
    /* XP2 assembly
    0x21e3a40: lea    rax,[rdi+0x20]
    0x21e3a44: ret
    */
    throw "TODO: reconstruct 0x21e3a40";
}
// XP2 pending 0x21e3a70
const GameCore::Analysis::Economy & GameCore::Analysis::Manager::GetEconomy() const {
    /* XP2 assembly
    0x21e3a70: lea    rax,[rdi+0x40]
    0x21e3a74: ret
    */
    throw "TODO: reconstruct 0x21e3a70";
}
// XP2 pending 0x21e1af0
void GameCore::Analysis::Manager::RunTechnologyAnalysis() {
    /* XP2 assembly
    0x21e1af0: push   rbp
    0x21e1af1: push   r15
    0x21e1af3: push   r14
    0x21e1af5: push   r13
    0x21e1af7: push   r12
    0x21e1af9: push   rbx
    0x21e1afa: sub    rsp,0x48
    0x21e1afe: mov    r15,rdi
    0x21e1b01: lea    rsi,[rip+0xc535a9]        # 2e350b1 <typeinfo name for GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))::{lambda(GameCore::Player::Instance const&, int, char const*)#1}+0x91>
    0x21e1b08: call   1ed7340 <GameCore::Analysis::Manager::LogEntry(char const*)@plt>
    0x21e1b0d: lea    rsi,[rip+0xc535b0]        # 2e350c4 <typeinfo name for GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))::{lambda(GameCore::Player::Instance const&, int, char const*)#1}+0xa4>
    0x21e1b14: call   1ed7340 <GameCore::Analysis::Manager::LogEntry(char const*)@plt>
    0x21e1b19: lea    rdi,[rsp+0x28]
    0x21e1b1e: call   1f2dfa0 <eastl::vector<GameCore::TechTypes, eastl::allocator>::vector()@plt>
    0x21e1b23: call   1f5c360 <GameCore::Game::Techs::Get()@plt>
    0x21e1b28: mov    QWORD PTR [rsp+0x20],rax
    0x21e1b2d: call   1f7b1f0 <GameCore::Definitions::GetTechnologyDefinitions()@plt>
    0x21e1b32: mov    rbp,rax
    0x21e1b35: mov    rdi,rbp
    0x21e1b38: call   1f3e7b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::begin() const@plt>
    0x21e1b3d: mov    rbx,rax
    0x21e1b40: mov    rdi,rbp
    0x21e1b43: call   1ebbef0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::end() const@plt>
    0x21e1b48: mov    r12,rax
    0x21e1b4b: cmp    rbx,r12
    0x21e1b4e: je     21e1c4c
    0x21e1b54: lea    r13,[rsp+0x28]
    0x21e1b59: mov    QWORD PTR [rsp+0x18],r15
    0x21e1b5e: mov    QWORD PTR [rsp+0x10],r12
    0x21e1b63: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21e1b70: mov    rbp,QWORD PTR [rbx]
    0x21e1b73: test   rbp,rbp
    0x21e1b76: je     21e1c3f
    0x21e1b7c: mov    rdi,rbp
    0x21e1b7f: call   1e61780 <GameCore::Definition::Technology::GetCollectionIndex() const@plt>
    0x21e1b84: mov    r14d,eax
    0x21e1b87: mov    rdi,r15
    0x21e1b8a: call   1eede40 <GameCore::Analysis::Manager::GetTechnology() const@plt>
    0x21e1b8f: mov    rdi,rax
    0x21e1b92: mov    esi,r14d
    0x21e1b95: mov    rdx,r13
    0x21e1b98: call   1f99940 <GameCore::Analysis::Technology::FindFullResearchPath(GameCore::TechTypes, eastl::vector<GameCore::TechTypes, eastl::allocator>&) const@plt>
    0x21e1b9d: mov    rdi,r15
    0x21e1ba0: call   1eede40 <GameCore::Analysis::Manager::GetTechnology() const@plt>
    0x21e1ba5: mov    rdi,rax
    0x21e1ba8: mov    rsi,r13
    0x21e1bab: call   1ed7730 <GameCore::Analysis::Technology::ComputeScienceCost(eastl::vector<GameCore::TechTypes, eastl::allocator> const&) const@plt>
    0x21e1bb0: mov    r13d,eax
    0x21e1bb3: lea    rdi,[rsp+0x8]
    0x21e1bb8: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x21e1bbd: mov    rdi,rbp
    0x21e1bc0: call   1f8af50 <GameCore::Definition::Technology::GetName() const@plt>
    0x21e1bc5: mov    r15,rax
    0x21e1bc8: mov    rdi,rbp
    0x21e1bcb: call   1e30970 <GameCore::Definition::Technology::GetEraType() const@plt>
    0x21e1bd0: mov    rbp,rax
    0x21e1bd3: lea    rdi,[rsp+0x28]
    0x21e1bd8: call   1e9c8b0 <eastl::vector<GameCore::TechTypes, eastl::allocator>::size() const@plt>
    0x21e1bdd: mov    r12d,eax
    0x21e1be0: mov    edx,0x1
    0x21e1be5: mov    rdi,QWORD PTR [rsp+0x20]
    0x21e1bea: mov    esi,r14d
    0x21e1bed: call   1f4cff0 <GameCore::Game::Techs::GetTechCost(GameCore::TechTypes, bool) const@plt>
    0x21e1bf2: mov    DWORD PTR [rsp],eax
    0x21e1bf5: xor    eax,eax
    0x21e1bf7: lea    rdi,[rsp+0x8]
    0x21e1bfc: mov    r8d,r12d
    0x21e1bff: lea    rsi,[rip+0xc534f9]        # 2e350ff <typeinfo name for GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))::{lambda(GameCore::Player::Instance const&, int, char const*)#1}+0xdf>
    0x21e1c06: mov    rdx,r15
    0x21e1c09: mov    rcx,rbp
    0x21e1c0c: mov    r9d,r13d
    0x21e1c0f: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x21e1c14: lea    rdi,[rsp+0x8]
    0x21e1c19: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x21e1c1e: mov    rsi,rax
    0x21e1c21: call   1ed7340 <GameCore::Analysis::Manager::LogEntry(char const*)@plt>
    0x21e1c26: lea    rdi,[rsp+0x8]
    0x21e1c2b: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21e1c30: mov    r15,QWORD PTR [rsp+0x18]
    0x21e1c35: mov    r12,QWORD PTR [rsp+0x10]
    0x21e1c3a: lea    r13,[rsp+0x28]
    0x21e1c3f: add    rbx,0x8
    0x21e1c43: cmp    r12,rbx
    0x21e1c46: jne    21e1b70
    0x21e1c4c: lea    rdi,[rsp+0x28]
    0x21e1c51: call   1f88920 <eastl::vector<GameCore::TechTypes, eastl::allocator>::~vector()@plt>
    0x21e1c56: add    rsp,0x48
    0x21e1c5a: pop    rbx
    0x21e1c5b: pop    r12
    0x21e1c5d: pop    r13
    0x21e1c5f: pop    r14
    0x21e1c61: pop    r15
    0x21e1c63: pop    rbp
    0x21e1c64: ret
    0x21e1c65: mov    rbx,rax
    0x21e1c68: jmp    21e1c8b
    0x21e1c6a: mov    rbx,rax
    0x21e1c6d: jmp    21e1c8b
    0x21e1c6f: mov    rbx,rax
    0x21e1c72: jmp    21e1c8b
    0x21e1c74: mov    rbx,rax
    0x21e1c77: jmp    21e1c8b
    0x21e1c79: mov    rbx,rax
    0x21e1c7c: jmp    21e1c8b
    0x21e1c7e: mov    rbx,rax
    0x21e1c81: lea    rdi,[rsp+0x8]
    0x21e1c86: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21e1c8b: lea    rdi,[rsp+0x28]
    0x21e1c90: call   1f88920 <eastl::vector<GameCore::TechTypes, eastl::allocator>::~vector()@plt>
    0x21e1c95: mov    rdi,rbx
    0x21e1c98: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21e1af0";
}
// XP2 pending 0x21e1cf0
void GameCore::Analysis::Manager::RunCivicAnalysis() {
    /* XP2 assembly
    0x21e1cf0: push   rbp
    0x21e1cf1: push   r15
    0x21e1cf3: push   r14
    0x21e1cf5: push   r13
    0x21e1cf7: push   r12
    0x21e1cf9: push   rbx
    0x21e1cfa: sub    rsp,0x48
    0x21e1cfe: mov    r15,rdi
    0x21e1d01: lea    rsi,[rip+0xc53407]        # 2e3510f <typeinfo name for GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))::{lambda(GameCore::Player::Instance const&, int, char const*)#1}+0xef>
    0x21e1d08: call   1ed7340 <GameCore::Analysis::Manager::LogEntry(char const*)@plt>
    0x21e1d0d: lea    rsi,[rip+0xc53408]        # 2e3511c <typeinfo name for GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))::{lambda(GameCore::Player::Instance const&, int, char const*)#1}+0xfc>
    0x21e1d14: call   1ed7340 <GameCore::Analysis::Manager::LogEntry(char const*)@plt>
    0x21e1d19: lea    rdi,[rsp+0x28]
    0x21e1d1e: call   1f3afd0 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::vector()@plt>
    0x21e1d23: call   1f532a0 <GameCore::Game::Culture::Get()@plt>
    0x21e1d28: mov    QWORD PTR [rsp+0x20],rax
    0x21e1d2d: call   1f22c90 <GameCore::Definitions::GetCivicDefinitions()@plt>
    0x21e1d32: mov    rbp,rax
    0x21e1d35: mov    rdi,rbp
    0x21e1d38: call   1f847e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::begin() const@plt>
    0x21e1d3d: mov    rbx,rax
    0x21e1d40: mov    rdi,rbp
    0x21e1d43: call   1e6b380 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::end() const@plt>
    0x21e1d48: mov    r12,rax
    0x21e1d4b: cmp    rbx,r12
    0x21e1d4e: je     21e1e4c
    0x21e1d54: lea    r13,[rsp+0x28]
    0x21e1d59: mov    QWORD PTR [rsp+0x18],r15
    0x21e1d5e: mov    QWORD PTR [rsp+0x10],r12
    0x21e1d63: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21e1d70: mov    rbp,QWORD PTR [rbx]
    0x21e1d73: test   rbp,rbp
    0x21e1d76: je     21e1e3f
    0x21e1d7c: mov    rdi,rbp
    0x21e1d7f: call   1f80820 <GameCore::Definition::Civic::GetCollectionIndex() const@plt>
    0x21e1d84: mov    r14d,eax
    0x21e1d87: mov    rdi,r15
    0x21e1d8a: call   1f83ac0 <GameCore::Analysis::Manager::GetCivic() const@plt>
    0x21e1d8f: mov    rdi,rax
    0x21e1d92: mov    esi,r14d
    0x21e1d95: mov    rdx,r13
    0x21e1d98: call   1f4eb20 <GameCore::Analysis::Civic::FindFullCulturePath(GameCore::CivicTypes, eastl::vector<GameCore::CivicTypes, eastl::allocator>&) const@plt>
    0x21e1d9d: mov    rdi,r15
    0x21e1da0: call   1f83ac0 <GameCore::Analysis::Manager::GetCivic() const@plt>
    0x21e1da5: mov    rdi,rax
    0x21e1da8: mov    rsi,r13
    0x21e1dab: call   1f24d00 <GameCore::Analysis::Civic::ComputeCultureCost(eastl::vector<GameCore::CivicTypes, eastl::allocator> const&) const@plt>
    0x21e1db0: mov    r13d,eax
    0x21e1db3: lea    rdi,[rsp+0x8]
    0x21e1db8: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x21e1dbd: mov    rdi,rbp
    0x21e1dc0: call   1e33710 <GameCore::Definition::Civic::GetName() const@plt>
    0x21e1dc5: mov    r15,rax
    0x21e1dc8: mov    rdi,rbp
    0x21e1dcb: call   1f8e7f0 <GameCore::Definition::Civic::GetEraType() const@plt>
    0x21e1dd0: mov    rbp,rax
    0x21e1dd3: lea    rdi,[rsp+0x28]
    0x21e1dd8: call   1ed7cd0 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::size() const@plt>
    0x21e1ddd: mov    r12d,eax
    0x21e1de0: mov    edx,0x1
    0x21e1de5: mov    rdi,QWORD PTR [rsp+0x20]
    0x21e1dea: mov    esi,r14d
    0x21e1ded: call   1ed4bd0 <GameCore::Game::Culture::GetCivicCost(GameCore::CivicTypes, bool) const@plt>
    0x21e1df2: mov    DWORD PTR [rsp],eax
    0x21e1df5: xor    eax,eax
    0x21e1df7: lea    rdi,[rsp+0x8]
    0x21e1dfc: mov    r8d,r12d
    0x21e1dff: lea    rsi,[rip+0xc532f9]        # 2e350ff <typeinfo name for GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))::{lambda(GameCore::Player::Instance const&, int, char const*)#1}+0xdf>
    0x21e1e06: mov    rdx,r15
    0x21e1e09: mov    rcx,rbp
    0x21e1e0c: mov    r9d,r13d
    0x21e1e0f: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x21e1e14: lea    rdi,[rsp+0x8]
    0x21e1e19: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x21e1e1e: mov    rsi,rax
    0x21e1e21: call   1ed7340 <GameCore::Analysis::Manager::LogEntry(char const*)@plt>
    0x21e1e26: lea    rdi,[rsp+0x8]
    0x21e1e2b: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21e1e30: mov    r15,QWORD PTR [rsp+0x18]
    0x21e1e35: mov    r12,QWORD PTR [rsp+0x10]
    0x21e1e3a: lea    r13,[rsp+0x28]
    0x21e1e3f: add    rbx,0x8
    0x21e1e43: cmp    r12,rbx
    0x21e1e46: jne    21e1d70
    0x21e1e4c: lea    rdi,[rsp+0x28]
    0x21e1e51: call   1f954c0 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::~vector()@plt>
    0x21e1e56: add    rsp,0x48
    0x21e1e5a: pop    rbx
    0x21e1e5b: pop    r12
    0x21e1e5d: pop    r13
    0x21e1e5f: pop    r14
    0x21e1e61: pop    r15
    0x21e1e63: pop    rbp
    0x21e1e64: ret
    0x21e1e65: mov    rbx,rax
    0x21e1e68: jmp    21e1e8b
    0x21e1e6a: mov    rbx,rax
    0x21e1e6d: jmp    21e1e8b
    0x21e1e6f: mov    rbx,rax
    0x21e1e72: jmp    21e1e8b
    0x21e1e74: mov    rbx,rax
    0x21e1e77: jmp    21e1e8b
    0x21e1e79: mov    rbx,rax
    0x21e1e7c: jmp    21e1e8b
    0x21e1e7e: mov    rbx,rax
    0x21e1e81: lea    rdi,[rsp+0x8]
    0x21e1e86: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21e1e8b: lea    rdi,[rsp+0x28]
    0x21e1e90: call   1f954c0 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::~vector()@plt>
    0x21e1e95: mov    rdi,rbx
    0x21e1e98: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21e1cf0";
}
// XP2 pending 0x21e1ea0
void GameCore::Analysis::Manager::RunBuildingAnalysis() {
    /* XP2 assembly
    0x21e1ea0: push   rbp
    0x21e1ea1: push   r15
    0x21e1ea3: push   r14
    0x21e1ea5: push   r13
    0x21e1ea7: push   r12
    0x21e1ea9: push   rbx
    0x21e1eaa: sub    rsp,0x48
    0x21e1eae: mov    r12,rdi
    0x21e1eb1: lea    rsi,[rip+0xc532a2]        # 2e3515a <typeinfo name for GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))::{lambda(GameCore::Player::Instance const&, int, char const*)#1}+0x13a>
    0x21e1eb8: call   1ed7340 <GameCore::Analysis::Manager::LogEntry(char const*)@plt>
    0x21e1ebd: lea    rsi,[rip+0xc532a6]        # 2e3516a <typeinfo name for GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))::{lambda(GameCore::Player::Instance const&, int, char const*)#1}+0x14a>
    0x21e1ec4: call   1ed7340 <GameCore::Analysis::Manager::LogEntry(char const*)@plt>
    0x21e1ec9: lea    rdi,[rsp+0x28]
    0x21e1ece: call   1f2dfa0 <eastl::vector<GameCore::TechTypes, eastl::allocator>::vector()@plt>
    0x21e1ed3: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x21e1ed8: mov    rbp,rax
    0x21e1edb: mov    rdi,rbp
    0x21e1ede: call   1eceb00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::begin() const@plt>
    0x21e1ee3: mov    rbx,rax
    0x21e1ee6: mov    rdi,rbp
    0x21e1ee9: call   1e09660 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::end() const@plt>
    0x21e1eee: mov    r15,rax
    0x21e1ef1: cmp    rbx,r15
    0x21e1ef4: je     21e20ad
    0x21e1efa: lea    r13,[rsp+0x8]
    0x21e1eff: nop
    0x21e1f00: mov    r14,QWORD PTR [rbx]
    0x21e1f03: test   r14,r14
    0x21e1f06: je     21e20a0
    0x21e1f0c: mov    rdi,r14
    0x21e1f0f: call   1e58e50 <GameCore::Definition::Building::GetCollectionIndex() const@plt>
    0x21e1f14: mov    ebp,eax
    0x21e1f16: mov    rdi,r12
    0x21e1f19: call   1ec4250 <GameCore::Analysis::Manager::GetEconomy() const@plt>
    0x21e1f1e: mov    rdi,r13
    0x21e1f21: mov    rsi,rax
    0x21e1f24: mov    edx,ebp
    0x21e1f26: call   1ed5280 <GameCore::Analysis::Economy::CalculateBuildingValue(GameCore::BuildingTypes) const@plt>
    0x21e1f2b: mov    rdi,r14
    0x21e1f2e: call   1e7dea0 <GameCore::Definition::Building::IsEnabledByReligion() const@plt>
    0x21e1f33: test   al,al
    0x21e1f35: jne    21e20a0
    0x21e1f3b: mov    rdi,r14
    0x21e1f3e: call   1ea0f80 <GameCore::Definition::Building::IsIsWonder() const@plt>
    0x21e1f43: test   al,al
    0x21e1f45: jne    21e20a0
    0x21e1f4b: mov    rdi,r14
    0x21e1f4e: call   1eaa870 <GameCore::Definition::Building::GetPrereqCivicReference() const@plt>
    0x21e1f53: test   rax,rax
    0x21e1f56: jne    21e20a0
    0x21e1f5c: lea    rdi,[rsp+0x18]
    0x21e1f61: lea    rsi,[rip+0xc53259]        # 2e351c1 <typeinfo name for GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))::{lambda(GameCore::Player::Instance const&, int, char const*)#1}+0x1a1>
    0x21e1f68: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21e1f6d: mov    QWORD PTR [rsp+0x20],r12
    0x21e1f72: mov    rdi,r14
    0x21e1f75: call   1e02420 <GameCore::Definition::Building::GetPrereqTechReference() const@plt>
    0x21e1f7a: mov    r13,rax
    0x21e1f7d: test   r13,r13
    0x21e1f80: je     21e2007
    0x21e1f86: mov    rdi,r13
    0x21e1f89: call   1e61780 <GameCore::Definition::Technology::GetCollectionIndex() const@plt>
    0x21e1f8e: mov    r12d,eax
    0x21e1f91: mov    rbp,QWORD PTR [rsp+0x20]
    0x21e1f96: mov    rdi,rbp
    0x21e1f99: call   1eede40 <GameCore::Analysis::Manager::GetTechnology() const@plt>
    0x21e1f9e: mov    rdi,rax
    0x21e1fa1: mov    esi,r12d
    0x21e1fa4: lea    r12,[rsp+0x28]
    0x21e1fa9: mov    rdx,r12
    0x21e1fac: call   1f99940 <GameCore::Analysis::Technology::FindFullResearchPath(GameCore::TechTypes, eastl::vector<GameCore::TechTypes, eastl::allocator>&) const@plt>
    0x21e1fb1: mov    rdi,rbp
    0x21e1fb4: call   1eede40 <GameCore::Analysis::Manager::GetTechnology() const@plt>
    0x21e1fb9: mov    rdi,rax
    0x21e1fbc: mov    rsi,r12
    0x21e1fbf: call   1ed7730 <GameCore::Analysis::Technology::ComputeScienceCost(eastl::vector<GameCore::TechTypes, eastl::allocator> const&) const@plt>
    0x21e1fc4: mov    ebp,eax
    0x21e1fc6: mov    rdi,r13
    0x21e1fc9: call   1f8af50 <GameCore::Definition::Technology::GetName() const@plt>
    0x21e1fce: mov    r12,rax
    0x21e1fd1: mov    rdi,r13
    0x21e1fd4: call   1e30970 <GameCore::Definition::Technology::GetEraType() const@plt>
    0x21e1fd9: mov    r13,rax
    0x21e1fdc: lea    rdi,[rsp+0x28]
    0x21e1fe1: call   1e9c8b0 <eastl::vector<GameCore::TechTypes, eastl::allocator>::size() const@plt>
    0x21e1fe6: mov    r9d,ebp
    0x21e1fe9: mov    ebp,eax
    0x21e1feb: xor    eax,eax
    0x21e1fed: lea    rdi,[rsp+0x18]
    0x21e1ff2: lea    rsi,[rip+0xc531e0]        # 2e351d9 <typeinfo name for GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))::{lambda(GameCore::Player::Instance const&, int, char const*)#1}+0x1b9>
    0x21e1ff9: mov    rdx,r12
    0x21e1ffc: mov    rcx,r13
    0x21e1fff: mov    r8d,ebp
    0x21e2002: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x21e2007: lea    rbp,[rsp+0x10]
    0x21e200c: mov    rdi,rbp
    0x21e200f: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x21e2014: mov    esi,0x100
    0x21e2019: mov    rdi,rbp
    0x21e201c: call   1f07db0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Reserve(unsigned long)@plt>
    0x21e2021: mov    rdi,r14
    0x21e2024: call   1eb5010 <GameCore::Definition::Building::GetName() const@plt>
    0x21e2029: mov    r12,rax
    0x21e202c: lea    rdi,[rsp+0x18]
    0x21e2031: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x21e2036: mov    r13,rax
    0x21e2039: mov    rdi,r14
    0x21e203c: call   1e94130 <GameCore::Definition::Building::GetCost() const@plt>
    0x21e2041: mov    ebp,eax
    0x21e2043: lea    rdi,[rsp+0x8]
    0x21e2048: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x21e204d: cvtss2sd xmm0,xmm0
    0x21e2051: mov    al,0x1
    0x21e2053: lea    rdi,[rsp+0x10]
    0x21e2058: lea    rsi,[rip+0xc53186]        # 2e351e5 <typeinfo name for GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))::{lambda(GameCore::Player::Instance const&, int, char const*)#1}+0x1c5>
    0x21e205f: mov    rdx,r12
    0x21e2062: mov    rcx,r13
    0x21e2065: mov    r8d,ebp
    0x21e2068: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x21e206d: lea    rdi,[rsp+0x10]
    0x21e2072: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x21e2077: mov    rsi,rax
    0x21e207a: call   1ed7340 <GameCore::Analysis::Manager::LogEntry(char const*)@plt>
    0x21e207f: lea    rdi,[rsp+0x10]
    0x21e2084: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21e2089: lea    rdi,[rsp+0x18]
    0x21e208e: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21e2093: mov    r12,QWORD PTR [rsp+0x20]
    0x21e2098: lea    r13,[rsp+0x8]
    0x21e209d: nop    DWORD PTR [rax]
    0x21e20a0: add    rbx,0x8
    0x21e20a4: cmp    r15,rbx
    0x21e20a7: jne    21e1f00
    0x21e20ad: lea    rdi,[rsp+0x28]
    0x21e20b2: call   1f88920 <eastl::vector<GameCore::TechTypes, eastl::allocator>::~vector()@plt>
    0x21e20b7: add    rsp,0x48
    0x21e20bb: pop    rbx
    0x21e20bc: pop    r12
    0x21e20be: pop    r13
    0x21e20c0: pop    r14
    0x21e20c2: pop    r15
    0x21e20c4: pop    rbp
    0x21e20c5: ret
    0x21e20c6: jmp    21e20f2
    0x21e20c8: mov    rbx,rax
    0x21e20cb: jmp    21e20e6
    0x21e20cd: mov    rbx,rax
    0x21e20d0: jmp    21e20e6
    0x21e20d2: jmp    21e20f2
    0x21e20d4: mov    rbx,rax
    0x21e20d7: jmp    21e20e6
    0x21e20d9: mov    rbx,rax
    0x21e20dc: lea    rdi,[rsp+0x10]
    0x21e20e1: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21e20e6: lea    rdi,[rsp+0x18]
    0x21e20eb: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21e20f0: jmp    21e20f5
    0x21e20f2: mov    rbx,rax
    0x21e20f5: lea    rdi,[rsp+0x28]
    0x21e20fa: call   1f88920 <eastl::vector<GameCore::TechTypes, eastl::allocator>::~vector()@plt>
    0x21e20ff: mov    rdi,rbx
    0x21e2102: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21e1ea0";
}
// XP2 pending 0x21e2110
void GameCore::Analysis::Manager::RunUnitAnalysis() {
    /* XP2 assembly
    0x21e2110: push   rbp
    0x21e2111: push   r15
    0x21e2113: push   r14
    0x21e2115: push   r13
    0x21e2117: push   r12
    0x21e2119: push   rbx
    0x21e211a: sub    rsp,0x48
    0x21e211e: mov    r12,rdi
    0x21e2121: lea    rsi,[rip+0xc530cb]        # 2e351f3 <typeinfo name for GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))::{lambda(GameCore::Player::Instance const&, int, char const*)#1}+0x1d3>
    0x21e2128: call   1ed7340 <GameCore::Analysis::Manager::LogEntry(char const*)@plt>
    0x21e212d: lea    rsi,[rip+0xc53036]        # 2e3516a <typeinfo name for GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))::{lambda(GameCore::Player::Instance const&, int, char const*)#1}+0x14a>
    0x21e2134: call   1ed7340 <GameCore::Analysis::Manager::LogEntry(char const*)@plt>
    0x21e2139: lea    rdi,[rsp+0x28]
    0x21e213e: call   1f2dfa0 <eastl::vector<GameCore::TechTypes, eastl::allocator>::vector()@plt>
    0x21e2143: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x21e2148: mov    rbp,rax
    0x21e214b: mov    rdi,rbp
    0x21e214e: call   1f2fb40 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::begin() const@plt>
    0x21e2153: mov    rbx,rax
    0x21e2156: mov    rdi,rbp
    0x21e2159: call   1fb51e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::end() const@plt>
    0x21e215e: mov    r13,rax
    0x21e2161: cmp    rbx,r13
    0x21e2164: je     21e230d
    0x21e216a: lea    r15,[rsp+0x8]
    0x21e216f: mov    rbp,rsp
    0x21e2172: mov    QWORD PTR [rsp+0x18],r12
    0x21e2177: mov    QWORD PTR [rsp+0x20],r13
    0x21e217c: nop    DWORD PTR [rax+0x0]
    0x21e2180: mov    r14,QWORD PTR [rbx]
    0x21e2183: test   r14,r14
    0x21e2186: je     21e2300
    0x21e218c: mov    rdi,r14
    0x21e218f: call   1f94000 <GameCore::Definition::Unit::GetCollectionIndex() const@plt>
    0x21e2194: mov    rdi,r15
    0x21e2197: mov    edx,eax
    0x21e2199: call   1ebe990 <GameCore::Analysis::Manager::CalculateUnitMilitaryValue(GameCore::UnitTypes) const@plt>
    0x21e219e: xor    esi,esi
    0x21e21a0: mov    rdi,rbp
    0x21e21a3: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21e21a8: mov    rdi,r15
    0x21e21ab: mov    rsi,rbp
    0x21e21ae: call   1f09140 <FixedPointT<8u>::operator<=(FixedPointT<8u> const&) const@plt>
    0x21e21b3: test   al,al
    0x21e21b5: jne    21e2300
    0x21e21bb: mov    rdi,r14
    0x21e21be: call   1f49520 <GameCore::Definition::Unit::GetPrereqCivicReference() const@plt>
    0x21e21c3: test   rax,rax
    0x21e21c6: jne    21e2300
    0x21e21cc: mov    rdi,rbp
    0x21e21cf: lea    rsi,[rip+0xc52feb]        # 2e351c1 <typeinfo name for GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))::{lambda(GameCore::Player::Instance const&, int, char const*)#1}+0x1a1>
    0x21e21d6: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21e21db: mov    rdi,r14
    0x21e21de: call   1eef460 <GameCore::Definition::Unit::GetPrereqTechReference() const@plt>
    0x21e21e3: mov    r12,rax
    0x21e21e6: test   r12,r12
    0x21e21e9: lea    r15,[rsp+0x28]
    0x21e21ee: je     21e226a
    0x21e21f0: mov    rdi,r12
    0x21e21f3: call   1e61780 <GameCore::Definition::Technology::GetCollectionIndex() const@plt>
    0x21e21f8: mov    r13d,eax
    0x21e21fb: mov    rbp,QWORD PTR [rsp+0x18]
    0x21e2200: mov    rdi,rbp
    0x21e2203: call   1eede40 <GameCore::Analysis::Manager::GetTechnology() const@plt>
    0x21e2208: mov    rdi,rax
    0x21e220b: mov    esi,r13d
    0x21e220e: mov    rdx,r15
    0x21e2211: call   1f99940 <GameCore::Analysis::Technology::FindFullResearchPath(GameCore::TechTypes, eastl::vector<GameCore::TechTypes, eastl::allocator>&) const@plt>
    0x21e2216: mov    rdi,rbp
    0x21e2219: call   1eede40 <GameCore::Analysis::Manager::GetTechnology() const@plt>
    0x21e221e: mov    rdi,rax
    0x21e2221: mov    rsi,r15
    0x21e2224: call   1ed7730 <GameCore::Analysis::Technology::ComputeScienceCost(eastl::vector<GameCore::TechTypes, eastl::allocator> const&) const@plt>
    0x21e2229: mov    DWORD PTR [rsp+0xc],eax
    0x21e222d: mov    rdi,r12
    0x21e2230: call   1f8af50 <GameCore::Definition::Technology::GetName() const@plt>
    0x21e2235: mov    r13,rax
    0x21e2238: mov    rdi,r12
    0x21e223b: call   1e30970 <GameCore::Definition::Technology::GetEraType() const@plt>
    0x21e2240: mov    rbp,rax
    0x21e2243: mov    rdi,r15
    0x21e2246: call   1e9c8b0 <eastl::vector<GameCore::TechTypes, eastl::allocator>::size() const@plt>
    0x21e224b: mov    r8d,eax
    0x21e224e: xor    eax,eax
    0x21e2250: mov    rdi,rsp
    0x21e2253: lea    rsi,[rip+0xc52f7f]        # 2e351d9 <typeinfo name for GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))::{lambda(GameCore::Player::Instance const&, int, char const*)#1}+0x1b9>
    0x21e225a: mov    rdx,r13
    0x21e225d: mov    rcx,rbp
    0x21e2260: mov    r9d,DWORD PTR [rsp+0xc]
    0x21e2265: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x21e226a: lea    rbp,[rsp+0x10]
    0x21e226f: mov    rdi,rbp
    0x21e2272: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x21e2277: mov    esi,0x100
    0x21e227c: mov    rdi,rbp
    0x21e227f: call   1f07db0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Reserve(unsigned long)@plt>
    0x21e2284: lea    r15,[rsp+0x8]
    0x21e2289: lea    rbp,[rsp+0x10]
    0x21e228e: mov    rdi,r14
    0x21e2291: call   1ea4a90 <GameCore::Definition::Unit::GetName() const@plt>
    0x21e2296: mov    r12,rax
    0x21e2299: mov    rdi,rsp
    0x21e229c: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x21e22a1: mov    r13,rax
    0x21e22a4: mov    rdi,r14
    0x21e22a7: call   1f58450 <GameCore::Definition::Unit::GetCost() const@plt>
    0x21e22ac: mov    r14d,eax
    0x21e22af: mov    rdi,r15
    0x21e22b2: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x21e22b7: cvtss2sd xmm0,xmm0
    0x21e22bb: mov    al,0x1
    0x21e22bd: mov    rdi,rbp
    0x21e22c0: lea    rsi,[rip+0xc52f1e]        # 2e351e5 <typeinfo name for GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))::{lambda(GameCore::Player::Instance const&, int, char const*)#1}+0x1c5>
    0x21e22c7: mov    rdx,r12
    0x21e22ca: mov    rcx,r13
    0x21e22cd: mov    r8d,r14d
    0x21e22d0: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x21e22d5: mov    rdi,rbp
    0x21e22d8: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x21e22dd: mov    rsi,rax
    0x21e22e0: call   1ed7340 <GameCore::Analysis::Manager::LogEntry(char const*)@plt>
    0x21e22e5: mov    rdi,rbp
    0x21e22e8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21e22ed: mov    rbp,rsp
    0x21e22f0: mov    rdi,rbp
    0x21e22f3: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21e22f8: mov    r13,QWORD PTR [rsp+0x20]
    0x21e22fd: nop    DWORD PTR [rax]
    0x21e2300: add    rbx,0x8
    0x21e2304: cmp    r13,rbx
    0x21e2307: jne    21e2180
    0x21e230d: lea    rdi,[rsp+0x28]
    0x21e2312: call   1f88920 <eastl::vector<GameCore::TechTypes, eastl::allocator>::~vector()@plt>
    0x21e2317: add    rsp,0x48
    0x21e231b: pop    rbx
    0x21e231c: pop    r12
    0x21e231e: pop    r13
    0x21e2320: pop    r14
    0x21e2322: pop    r15
    0x21e2324: pop    rbp
    0x21e2325: ret
    0x21e2326: jmp    21e2352
    0x21e2328: mov    rbx,rax
    0x21e232b: jmp    21e2346
    0x21e232d: mov    rbx,rax
    0x21e2330: jmp    21e2346
    0x21e2332: jmp    21e2352
    0x21e2334: mov    rbx,rax
    0x21e2337: jmp    21e2346
    0x21e2339: mov    rbx,rax
    0x21e233c: lea    rdi,[rsp+0x10]
    0x21e2341: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21e2346: mov    rdi,rsp
    0x21e2349: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21e234e: jmp    21e2355
    0x21e2350: jmp    21e2352
    0x21e2352: mov    rbx,rax
    0x21e2355: lea    rdi,[rsp+0x28]
    0x21e235a: call   1f88920 <eastl::vector<GameCore::TechTypes, eastl::allocator>::~vector()@plt>
    0x21e235f: mov    rdi,rbx
    0x21e2362: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21e2110";
}
// XP2 pending 0x21e2440
void GameCore::Analysis::Manager::RunMapAnalysis() {
    /* XP2 assembly
    0x21e2440: push   rbp
    0x21e2441: push   r15
    0x21e2443: push   r14
    0x21e2445: push   r13
    0x21e2447: push   r12
    0x21e2449: push   rbx
    0x21e244a: sub    rsp,0x158
    0x21e2451: lea    rsi,[rip+0xc52da7]        # 2e351ff <typeinfo name for GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))::{lambda(GameCore::Player::Instance const&, int, char const*)#1}+0x1df>
    0x21e2458: call   1ed7340 <GameCore::Analysis::Manager::LogEntry(char const*)@plt>
    0x21e245d: lea    rsi,[rip+0xc52da5]        # 2e35209 <typeinfo name for GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))::{lambda(GameCore::Player::Instance const&, int, char const*)#1}+0x1e9>
    0x21e2464: lea    rdi,[rsp+0x38]
    0x21e2469: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21e246e: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x21e2473: mov    rbp,rax
    0x21e2476: mov    rdi,rbp
    0x21e2479: call   1e778d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::begin() const@plt>
    0x21e247e: mov    rbx,rax
    0x21e2481: mov    rdi,rbp
    0x21e2484: call   1f64f30 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::end() const@plt>
    0x21e2489: mov    r12,rax
    0x21e248c: cmp    rbx,r12
    0x21e248f: je     21e24d3
    0x21e2491: lea    r14,[rip+0xc52d8b]        # 2e35223 <typeinfo name for GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))::{lambda(GameCore::Player::Instance const&, int, char const*)#1}+0x203>
    0x21e2498: lea    r15,[rsp+0x38]
    0x21e249d: nop    DWORD PTR [rax]
    0x21e24a0: mov    rbp,QWORD PTR [rbx]
    0x21e24a3: test   rbp,rbp
    0x21e24a6: je     21e2a91
    0x21e24ac: mov    rdi,r15
    0x21e24af: mov    rsi,r14
    0x21e24b2: call   1e9bda0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Append(char const*)@plt>
    0x21e24b7: mov    rdi,rbp
    0x21e24ba: call   1e13630 <GameCore::Definition::Yield::GetName() const@plt>
    0x21e24bf: mov    rdi,r15
    0x21e24c2: mov    rsi,rax
    0x21e24c5: call   1e9bda0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Append(char const*)@plt>
    0x21e24ca: add    rbx,0x8
    0x21e24ce: cmp    r12,rbx
    0x21e24d1: jne    21e24a0
    0x21e24d3: lea    rdi,[rsp+0x38]
    0x21e24d8: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x21e24dd: mov    rsi,rax
    0x21e24e0: call   1ed7340 <GameCore::Analysis::Manager::LogEntry(char const*)@plt>
    0x21e24e5: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x21e24ea: mov    r12,rax
    0x21e24ed: test   r12,r12
    0x21e24f0: je     21e2a91
    0x21e24f6: lea    rdi,[rsp+0x90]
    0x21e24fe: call   1ea7d80 <eastl::vector<eastl::pair<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, std::__1::function<bool (GameCore::Map::Plot::Instance const&)> >, eastl::allocator>::vector()@plt>
    0x21e2503: call   21e2bd0 <eastl::pair<char const*, GameCore::Analysis::Manager::RunMapAnalysis()::$_0> eastl::make_pair<char const*, GameCore::Analysis::Manager::RunMapAnalysis()::$_0>(char const*, GameCore::Analysis::Manager::RunMapAnalysis()::$_0)>
    0x21e2508: mov    QWORD PTR [rsp+0xb0],rax
    0x21e2510: lea    rdi,[rsp+0x40]
    0x21e2515: lea    rsi,[rsp+0xb0]
    0x21e251d: call   21e2c00 <eastl::pair<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, std::__1::function<bool (GameCore::Map::Plot::Instance const&)> >::pair<char const*, GameCore::Analysis::Manager::RunMapAnalysis()::$_0>(eastl::pair<char const*, GameCore::Analysis::Manager::RunMapAnalysis()::$_0> const&)>
    0x21e2522: lea    rdi,[rsp+0x90]
    0x21e252a: lea    rsi,[rsp+0x40]
    0x21e252f: call   1e2d040 <eastl::vector<eastl::pair<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, std::__1::function<bool (GameCore::Map::Plot::Instance const&)> >, eastl::allocator>::push_back(eastl::pair<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, std::__1::function<bool (GameCore::Map::Plot::Instance const&)> >&&)@plt>
    0x21e2534: lea    rdi,[rsp+0x40]
    0x21e2539: call   1ee4180 <eastl::pair<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, std::__1::function<bool (GameCore::Map::Plot::Instance const&)> >::~pair()@plt>
    0x21e253e: call   21e2c20 <eastl::pair<char const*, GameCore::Analysis::Manager::RunMapAnalysis()::$_1> eastl::make_pair<char const*, GameCore::Analysis::Manager::RunMapAnalysis()::$_1>(char const*, GameCore::Analysis::Manager::RunMapAnalysis()::$_1)>
    0x21e2543: mov    QWORD PTR [rsp+0xb0],rax
    0x21e254b: lea    rdi,[rsp+0x40]
    0x21e2550: lea    rsi,[rsp+0xb0]
    0x21e2558: call   21e2c50 <eastl::pair<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, std::__1::function<bool (GameCore::Map::Plot::Instance const&)> >::pair<char const*, GameCore::Analysis::Manager::RunMapAnalysis()::$_1>(eastl::pair<char const*, GameCore::Analysis::Manager::RunMapAnalysis()::$_1> const&)>
    0x21e255d: lea    rdi,[rsp+0x90]
    0x21e2565: lea    rsi,[rsp+0x40]
    0x21e256a: call   1e2d040 <eastl::vector<eastl::pair<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, std::__1::function<bool (GameCore::Map::Plot::Instance const&)> >, eastl::allocator>::push_back(eastl::pair<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, std::__1::function<bool (GameCore::Map::Plot::Instance const&)> >&&)@plt>
    0x21e256f: lea    rdi,[rsp+0x40]
    0x21e2574: call   1ee4180 <eastl::pair<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, std::__1::function<bool (GameCore::Map::Plot::Instance const&)> >::~pair()@plt>
    0x21e2579: call   21e2c70 <eastl::pair<char const*, GameCore::Analysis::Manager::RunMapAnalysis()::$_2> eastl::make_pair<char const*, GameCore::Analysis::Manager::RunMapAnalysis()::$_2>(char const*, GameCore::Analysis::Manager::RunMapAnalysis()::$_2)>
    0x21e257e: mov    QWORD PTR [rsp+0xb0],rax
    0x21e2586: lea    rdi,[rsp+0x40]
    0x21e258b: lea    rsi,[rsp+0xb0]
    0x21e2593: call   21e2ca0 <eastl::pair<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, std::__1::function<bool (GameCore::Map::Plot::Instance const&)> >::pair<char const*, GameCore::Analysis::Manager::RunMapAnalysis()::$_2>(eastl::pair<char const*, GameCore::Analysis::Manager::RunMapAnalysis()::$_2> const&)>
    0x21e2598: lea    rdi,[rsp+0x90]
    0x21e25a0: lea    rsi,[rsp+0x40]
    0x21e25a5: call   1e2d040 <eastl::vector<eastl::pair<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, std::__1::function<bool (GameCore::Map::Plot::Instance const&)> >, eastl::allocator>::push_back(eastl::pair<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, std::__1::function<bool (GameCore::Map::Plot::Instance const&)> >&&)@plt>
    0x21e25aa: lea    rdi,[rsp+0x40]
    0x21e25af: call   1ee4180 <eastl::pair<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, std::__1::function<bool (GameCore::Map::Plot::Instance const&)> >::~pair()@plt>
    0x21e25b4: call   21e2cc0 <eastl::pair<char const*, GameCore::Analysis::Manager::RunMapAnalysis()::$_3> eastl::make_pair<char const*, GameCore::Analysis::Manager::RunMapAnalysis()::$_3>(char const*, GameCore::Analysis::Manager::RunMapAnalysis()::$_3)>
    0x21e25b9: mov    QWORD PTR [rsp+0xb0],rax
    0x21e25c1: lea    rdi,[rsp+0x40]
    0x21e25c6: lea    rsi,[rsp+0xb0]
    0x21e25ce: call   21e2cf0 <eastl::pair<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, std::__1::function<bool (GameCore::Map::Plot::Instance const&)> >::pair<char const*, GameCore::Analysis::Manager::RunMapAnalysis()::$_3>(eastl::pair<char const*, GameCore::Analysis::Manager::RunMapAnalysis()::$_3> const&)>
    0x21e25d3: lea    rdi,[rsp+0x90]
    0x21e25db: lea    rsi,[rsp+0x40]
    0x21e25e0: call   1e2d040 <eastl::vector<eastl::pair<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, std::__1::function<bool (GameCore::Map::Plot::Instance const&)> >, eastl::allocator>::push_back(eastl::pair<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, std::__1::function<bool (GameCore::Map::Plot::Instance const&)> >&&)@plt>
    0x21e25e5: lea    rdi,[rsp+0x40]
    0x21e25ea: call   1ee4180 <eastl::pair<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, std::__1::function<bool (GameCore::Map::Plot::Instance const&)> >::~pair()@plt>
    0x21e25ef: lea    rsi,[rip+0xc52c75]        # 2e3526b <typeinfo name for GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))::{lambda(GameCore::Player::Instance const&, int, char const*)#1}+0x24b>
    0x21e25f6: lea    rbx,[rsp+0x40]
    0x21e25fb: mov    rdi,rbx
    0x21e25fe: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x21e2603: lea    rdi,[rsp+0xb0]
    0x21e260b: mov    rsi,rbx
    0x21e260e: call   1ef9420 <eastl::set<int, eastl::less<int>, eastl::allocator>::set(eastl::allocator const&)@plt>
    0x21e2613: lea    rsi,[rip+0xc52c51]        # 2e3526b <typeinfo name for GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))::{lambda(GameCore::Player::Instance const&, int, char const*)#1}+0x24b>
    0x21e261a: lea    rbx,[rsp+0x40]
    0x21e261f: mov    rdi,rbx
    0x21e2622: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x21e2627: lea    rdi,[rsp+0xf0]
    0x21e262f: mov    rsi,rbx
    0x21e2632: call   1ef9420 <eastl::set<int, eastl::less<int>, eastl::allocator>::set(eastl::allocator const&)@plt>
    0x21e2637: call   1f1a120 <GameCore::Context::Globals::GetPlayerManager()@plt>
    0x21e263c: mov    rdi,rax
    0x21e263f: call   1f51520 <GameCore::Player::Manager::GetAlive() const@plt>
    0x21e2644: mov    rbx,rax
    0x21e2647: mov    rdi,rbx
    0x21e264a: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x21e264f: mov    rbp,rax
    0x21e2652: mov    rdi,rbx
    0x21e2655: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x21e265a: mov    rbx,rax
    0x21e265d: cmp    rbp,rbx
    0x21e2660: je     21e271d
    0x21e2666: lea    r13,[rsp+0x120]
    0x21e266e: xchg   ax,ax
    0x21e2670: mov    r14,QWORD PTR [rbp+0x0]
    0x21e2674: test   r14,r14
    0x21e2677: je     21e2710
    0x21e267d: mov    rdi,r14
    0x21e2680: call   1f6ea20 <GameCore::Player::Instance::IsBarbarian() const@plt>
    0x21e2685: test   al,al
    0x21e2687: jne    21e2710
    0x21e268d: mov    rdi,r14
    0x21e2690: call   1f53080 <GameCore::Player::Instance::IsObserver() const@plt>
    0x21e2695: test   al,al
    0x21e2697: jne    21e2710
    0x21e2699: mov    rdi,r14
    0x21e269c: call   1f9fb30 <GameCore::Player::Instance::IsScratch() const@plt>
    0x21e26a1: test   al,al
    0x21e26a3: jne    21e2710
    0x21e26a5: mov    rax,QWORD PTR [r12]
    0x21e26a9: mov    r15,QWORD PTR [rax+0x78]
    0x21e26ad: mov    rdi,r14
    0x21e26b0: call   1f4eb90 <GameCore::Player::Instance::GetStartingValues()@plt>
    0x21e26b5: mov    rdi,rax
    0x21e26b8: call   1ebe6b0 <GameCore::Player::StartingValues::GetLocation() const@plt>
    0x21e26bd: mov    rdi,r12
    0x21e26c0: mov    rsi,rax
    0x21e26c3: call   r15
    0x21e26c6: mov    r15,rax
    0x21e26c9: test   r15,r15
    0x21e26cc: je     21e2710
    0x21e26ce: mov    rdi,r14
    0x21e26d1: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x21e26d6: test   al,al
    0x21e26d8: lea    rsi,[rsp+0xf0]
    0x21e26e0: lea    rax,[rsp+0xb0]
    0x21e26e8: cmovne rsi,rax
    0x21e26ec: mov    rdi,r13
    0x21e26ef: call   21e2d10 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::function<GameCore::Analysis::Manager::RunMapAnalysis()::$_4, void>(GameCore::Analysis::Manager::RunMapAnalysis()::$_4)>
    0x21e26f4: mov    edx,0x2
    0x21e26f9: mov    rdi,r12
    0x21e26fc: mov    rsi,r15
    0x21e26ff: mov    rcx,r13
    0x21e2702: call   1f7fbd0 <GameCore::Map::IInstance::IterateNeighbors(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<void (GameCore::Map::Plot::Instance const*)>) const@plt>
    0x21e2707: mov    rdi,r13
    0x21e270a: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x21e270f: nop
    0x21e2710: add    rbp,0x8
    0x21e2714: cmp    rbx,rbp
    0x21e2717: jne    21e2670
    0x21e271d: lea    rdi,[rsp+0xb0]
    0x21e2725: call   21e2d30 <eastl::pair<char const*, GameCore::Analysis::Manager::RunMapAnalysis()::$_5> eastl::make_pair<char const*, GameCore::Analysis::Manager::RunMapAnalysis()::$_5>(char const*, GameCore::Analysis::Manager::RunMapAnalysis()::$_5)>
    0x21e272a: mov    QWORD PTR [rsp+0x10],rax
    0x21e272f: mov    QWORD PTR [rsp+0x18],rdx
    0x21e2734: lea    rdi,[rsp+0x40]
    0x21e2739: lea    rsi,[rsp+0x10]
    0x21e273e: call   21e2d70 <eastl::pair<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, std::__1::function<bool (GameCore::Map::Plot::Instance const&)> >::pair<char const*, GameCore::Analysis::Manager::RunMapAnalysis()::$_5>(eastl::pair<char const*, GameCore::Analysis::Manager::RunMapAnalysis()::$_5> const&)>
    0x21e2743: lea    rdi,[rsp+0x90]
    0x21e274b: lea    rsi,[rsp+0x40]
    0x21e2750: call   1e2d040 <eastl::vector<eastl::pair<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, std::__1::function<bool (GameCore::Map::Plot::Instance const&)> >, eastl::allocator>::push_back(eastl::pair<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, std::__1::function<bool (GameCore::Map::Plot::Instance const&)> >&&)@plt>
    0x21e2755: lea    rdi,[rsp+0x40]
    0x21e275a: call   1ee4180 <eastl::pair<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, std::__1::function<bool (GameCore::Map::Plot::Instance const&)> >::~pair()@plt>
    0x21e275f: lea    rdi,[rsp+0xf0]
    0x21e2767: call   21e2da0 <eastl::pair<char const*, GameCore::Analysis::Manager::RunMapAnalysis()::$_6> eastl::make_pair<char const*, GameCore::Analysis::Manager::RunMapAnalysis()::$_6>(char const*, GameCore::Analysis::Manager::RunMapAnalysis()::$_6)>
    0x21e276c: mov    QWORD PTR [rsp+0x10],rax
    0x21e2771: mov    QWORD PTR [rsp+0x18],rdx
    0x21e2776: lea    rdi,[rsp+0x40]
    0x21e277b: lea    rsi,[rsp+0x10]
    0x21e2780: call   21e2de0 <eastl::pair<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, std::__1::function<bool (GameCore::Map::Plot::Instance const&)> >::pair<char const*, GameCore::Analysis::Manager::RunMapAnalysis()::$_6>(eastl::pair<char const*, GameCore::Analysis::Manager::RunMapAnalysis()::$_6> const&)>
    0x21e2785: mov    QWORD PTR [rsp+0x30],r12
    0x21e278a: lea    rdi,[rsp+0x90]
    0x21e2792: lea    rsi,[rsp+0x40]
    0x21e2797: call   1e2d040 <eastl::vector<eastl::pair<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, std::__1::function<bool (GameCore::Map::Plot::Instance const&)> >, eastl::allocator>::push_back(eastl::pair<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, std::__1::function<bool (GameCore::Map::Plot::Instance const&)> >&&)@plt>
    0x21e279c: lea    rdi,[rsp+0x40]
    0x21e27a1: call   1ee4180 <eastl::pair<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, std::__1::function<bool (GameCore::Map::Plot::Instance const&)> >::~pair()@plt>
    0x21e27a6: lea    rdi,[rsp+0x40]
    0x21e27ab: call   1f57a50 <eastl::vector<int, eastl::allocator>::vector()@plt>
    0x21e27b0: lea    rbx,[rsp+0x90]
    0x21e27b8: mov    rdi,rbx
    0x21e27bb: call   1ed6330 <eastl::vector<eastl::pair<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, std::__1::function<bool (GameCore::Map::Plot::Instance const&)> >, eastl::allocator>::begin()@plt>
    0x21e27c0: mov    rbp,rax
    0x21e27c3: mov    rdi,rbx
    0x21e27c6: call   1f61b70 <eastl::vector<eastl::pair<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, std::__1::function<bool (GameCore::Map::Plot::Instance const&)> >, eastl::allocator>::end()@plt>
    0x21e27cb: mov    QWORD PTR [rsp+0x28],rbp
    0x21e27d0: mov    QWORD PTR [rsp+0xe0],rax
    0x21e27d8: cmp    rbp,rax
    0x21e27db: je     21e2a60
    0x21e27e1: mov    rdi,QWORD PTR [rsp+0x30]
    0x21e27e6: call   1f5e000 <GameCore::Map::IInstance::GetPlotCount() const@plt>
    0x21e27eb: mov    DWORD PTR [rsp+0xc],eax
    0x21e27ef: test   eax,eax
    0x21e27f1: jle    21e2a60
    0x21e27f7: lea    rdi,[rsp+0x40]
    0x21e27fc: call   1e47a60 <eastl::vector<int, eastl::allocator>::clear()@plt>
    0x21e2801: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x21e2806: mov    rdi,rax
    0x21e2809: call   1f28460 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::GetCount() const@plt>
    0x21e280e: mov    DWORD PTR [rsp+0x10],0x0
    0x21e2816: lea    rdi,[rsp+0x40]
    0x21e281b: mov    esi,eax
    0x21e281d: lea    rdx,[rsp+0x10]
    0x21e2822: call   1f93d00 <eastl::vector<int, eastl::allocator>::resize(unsigned int, int const&)@plt>
    0x21e2827: mov    rax,QWORD PTR [rsp+0x28]
    0x21e282c: lea    r13,[rax+0x10]
    0x21e2830: xor    r12d,r12d
    0x21e2833: xor    r14d,r14d
    0x21e2836: mov    rbp,QWORD PTR [rsp+0x30]
    0x21e283b: mov    r15d,DWORD PTR [rsp+0xc]
    0x21e2840: mov    QWORD PTR [rsp+0x88],r13
    0x21e2848: mov    rax,QWORD PTR [rbp+0x0]
    0x21e284c: mov    rdi,rbp
    0x21e284f: mov    esi,r14d
    0x21e2852: call   QWORD PTR [rax+0x48]
    0x21e2855: mov    rbx,rax
    0x21e2858: test   rbx,rbx
    0x21e285b: je     21e2910
    0x21e2861: mov    rdi,r13
    0x21e2864: mov    rsi,rbx
    0x21e2867: call   1f0c320 <std::__1::function<bool (GameCore::Map::Plot::Instance const&)>::operator()(GameCore::Map::Plot::Instance const&) const@plt>
    0x21e286c: test   al,al
    0x21e286e: je     21e2910
    0x21e2874: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x21e2879: mov    rbp,rax
    0x21e287c: add    r12d,0x1
    0x21e2880: mov    DWORD PTR [rsp+0x24],r12d
    0x21e2885: mov    rdi,rbp
    0x21e2888: call   1e778d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::begin() const@plt>
    0x21e288d: mov    r13,rax
    0x21e2890: mov    rdi,rbp
    0x21e2893: call   1f64f30 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::end() const@plt>
    0x21e2898: mov    r15,rax
    0x21e289b: cmp    r13,r15
    0x21e289e: je     21e28ea
    0x21e28a0: mov    r12,QWORD PTR [r13+0x0]
    0x21e28a4: test   r12,r12
    0x21e28a7: je     21e2a60
    0x21e28ad: mov    rdi,r12
    0x21e28b0: call   1f86650 <GameCore::Definition::Yield::GetCollectionIndex() const@plt>
    0x21e28b5: mov    edx,0xffffffff
    0x21e28ba: mov    ecx,0x1
    0x21e28bf: mov    rdi,rbx
    0x21e28c2: mov    esi,eax
    0x21e28c4: call   1e71110 <GameCore::Map::Plot::Instance::GetYield(GameCore::YieldTypes, GameCore::PlayerTypes, bool) const@plt>
    0x21e28c9: mov    ebp,eax
    0x21e28cb: mov    rdi,r12
    0x21e28ce: call   1f86650 <GameCore::Definition::Yield::GetCollectionIndex() const@plt>
    0x21e28d3: lea    rdi,[rsp+0x40]
    0x21e28d8: mov    esi,eax
    0x21e28da: call   1ede910 <eastl::vector<int, eastl::allocator>::at(unsigned int)@plt>
    0x21e28df: add    DWORD PTR [rax],ebp
    0x21e28e1: add    r13,0x8
    0x21e28e5: cmp    r15,r13
    0x21e28e8: jne    21e28a0
    0x21e28ea: mov    rbp,QWORD PTR [rsp+0x30]
    0x21e28ef: mov    r15d,DWORD PTR [rsp+0xc]
    0x21e28f4: mov    r12d,DWORD PTR [rsp+0x24]
    0x21e28f9: mov    r13,QWORD PTR [rsp+0x88]
    0x21e2901: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21e2910: add    r14d,0x1
    0x21e2914: cmp    r14d,r15d
    0x21e2917: jl     21e2848
    0x21e291d: lea    rbx,[rsp+0x10]
    0x21e2922: mov    rdi,rbx
    0x21e2925: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x21e292a: mov    esi,0x100
    0x21e292f: mov    rdi,rbx
    0x21e2932: call   1f07db0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Reserve(unsigned long)@plt>
    0x21e2937: mov    rdi,QWORD PTR [rsp+0x28]
    0x21e293c: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x21e2941: mov    rcx,rax
    0x21e2944: cvtsi2ss xmm1,r12d
    0x21e2949: cvtsi2ss xmm0,r15d
    0x21e294e: movss  DWORD PTR [rsp+0xc],xmm1
    0x21e2954: divss  xmm1,xmm0
    0x21e2958: mulss  xmm1,DWORD PTR [rip+0xc4fc1c]        # 2e3257c <typeinfo name for GameCore::Message::Slot<GameCore::AI::Planning::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::Planning::Manager*, void (GameCore::AI::Planning::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0x8c>
    0x21e2960: xorps  xmm0,xmm0
    0x21e2963: cvtss2sd xmm0,xmm1
    0x21e2967: mov    al,0x1
    0x21e2969: mov    rdi,rbx
    0x21e296c: lea    rsi,[rip+0xc52875]        # 2e351e8 <typeinfo name for GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))::{lambda(GameCore::Player::Instance const&, int, char const*)#1}+0x1c8>
    0x21e2973: mov    rdx,rcx
    0x21e2976: mov    ecx,r12d
    0x21e2979: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x21e297e: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x21e2983: mov    rbp,rax
    0x21e2986: mov    rdi,rbp
    0x21e2989: call   1e778d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::begin() const@plt>
    0x21e298e: mov    rbx,rax
    0x21e2991: mov    rdi,rbp
    0x21e2994: call   1f64f30 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::end() const@plt>
    0x21e2999: mov    r14,rax
    0x21e299c: cmp    rbx,r14
    0x21e299f: lea    r12,[rip+0xc52929]        # 2e352cf <typeinfo name for GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))::{lambda(GameCore::Player::Instance const&, int, char const*)#1}+0x2af>
    0x21e29a6: je     21e2a1b
    0x21e29a8: mov    rdi,QWORD PTR [rbx]
    0x21e29ab: test   rdi,rdi
    0x21e29ae: je     21e2a56
    0x21e29b4: call   1f86650 <GameCore::Definition::Yield::GetCollectionIndex() const@plt>
    0x21e29b9: lea    rdi,[rsp+0x40]
    0x21e29be: mov    esi,eax
    0x21e29c0: call   1ede910 <eastl::vector<int, eastl::allocator>::at(unsigned int)@plt>
    0x21e29c5: mov    ebp,DWORD PTR [rax]
    0x21e29c7: lea    r15,[rsp+0xe8]
    0x21e29cf: mov    rdi,r15
    0x21e29d2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x21e29d7: xorps  xmm0,xmm0
    0x21e29da: cvtsi2ss xmm0,ebp
    0x21e29de: divss  xmm0,DWORD PTR [rsp+0xc]
    0x21e29e4: cvtss2sd xmm0,xmm0
    0x21e29e8: mov    al,0x1
    0x21e29ea: mov    rdi,r15
    0x21e29ed: mov    rsi,r12
    0x21e29f0: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x21e29f5: mov    rdi,r15
    0x21e29f8: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x21e29fd: lea    rdi,[rsp+0x10]
    0x21e2a02: mov    rsi,rax
    0x21e2a05: call   1e9bda0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Append(char const*)@plt>
    0x21e2a0a: mov    rdi,r15
    0x21e2a0d: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21e2a12: add    rbx,0x8
    0x21e2a16: cmp    r14,rbx
    0x21e2a19: jne    21e29a8
    0x21e2a1b: lea    rbx,[rsp+0x10]
    0x21e2a20: mov    rdi,rbx
    0x21e2a23: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x21e2a28: mov    rsi,rax
    0x21e2a2b: call   1ed7340 <GameCore::Analysis::Manager::LogEntry(char const*)@plt>
    0x21e2a30: mov    rdi,rbx
    0x21e2a33: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21e2a38: mov    rax,QWORD PTR [rsp+0x28]
    0x21e2a3d: add    rax,0x40
    0x21e2a41: mov    QWORD PTR [rsp+0x28],rax
    0x21e2a46: cmp    rax,QWORD PTR [rsp+0xe0]
    0x21e2a4e: jne    21e27e1
    0x21e2a54: jmp    21e2a60
    0x21e2a56: lea    rdi,[rsp+0x10]
    0x21e2a5b: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21e2a60: lea    rdi,[rsp+0x40]
    0x21e2a65: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x21e2a6a: lea    rdi,[rsp+0xf0]
    0x21e2a72: call   1f1cdd0 <eastl::rbtree<int, int, eastl::less<int>, eastl::allocator, eastl::use_self<int>, false, true>::~rbtree()@plt>
    0x21e2a77: lea    rdi,[rsp+0xb0]
    0x21e2a7f: call   1f1cdd0 <eastl::rbtree<int, int, eastl::less<int>, eastl::allocator, eastl::use_self<int>, false, true>::~rbtree()@plt>
    0x21e2a84: lea    rdi,[rsp+0x90]
    0x21e2a8c: call   1ecafb0 <eastl::vector<eastl::pair<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, std::__1::function<bool (GameCore::Map::Plot::Instance const&)> >, eastl::allocator>::~vector()@plt>
    0x21e2a91: lea    rdi,[rsp+0x38]
    0x21e2a96: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21e2a9b: add    rsp,0x158
    0x21e2aa2: pop    rbx
    0x21e2aa3: pop    r12
    0x21e2aa5: pop    r13
    0x21e2aa7: pop    r14
    0x21e2aa9: pop    r15
    0x21e2aab: pop    rbp
    0x21e2aac: ret
    0x21e2aad: jmp    21e2b85
    0x21e2ab2: jmp    21e2ab9
    0x21e2ab4: jmp    21e2b85
    0x21e2ab9: mov    rbx,rax
    0x21e2abc: lea    rdi,[rsp+0x40]
    0x21e2ac1: call   1ee4180 <eastl::pair<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, std::__1::function<bool (GameCore::Map::Plot::Instance const&)> >::~pair()@plt>
    0x21e2ac6: jmp    21e2b88
    0x21e2acb: jmp    21e2b85
    0x21e2ad0: jmp    21e2b85
    0x21e2ad5: mov    rbx,rax
    0x21e2ad8: jmp    21e2b95
    0x21e2add: mov    rbx,rax
    0x21e2ae0: jmp    21e2ba2
    0x21e2ae5: jmp    21e2b03
    0x21e2ae7: mov    rbx,rax
    0x21e2aea: jmp    21e2ba2
    0x21e2aef: jmp    21e2b03
    0x21e2af1: mov    rbx,rax
    0x21e2af4: jmp    21e2ba2
    0x21e2af9: jmp    21e2b03
    0x21e2afb: mov    rbx,rax
    0x21e2afe: jmp    21e2ba2
    0x21e2b03: mov    rbx,rax
    0x21e2b06: lea    rdi,[rsp+0x40]
    0x21e2b0b: call   1ee4180 <eastl::pair<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, std::__1::function<bool (GameCore::Map::Plot::Instance const&)> >::~pair()@plt>
    0x21e2b10: jmp    21e2ba2
    0x21e2b15: mov    rbx,rax
    0x21e2b18: jmp    21e2ba2
    0x21e2b1d: jmp    21e2bb1
    0x21e2b22: jmp    21e2bb1
    0x21e2b27: jmp    21e2bb1
    0x21e2b2c: jmp    21e2bb1
    0x21e2b31: jmp    21e2b37
    0x21e2b33: jmp    21e2b76
    0x21e2b35: jmp    21e2b37
    0x21e2b37: mov    rbx,rax
    0x21e2b3a: jmp    21e2b4e
    0x21e2b3c: jmp    21e2b76
    0x21e2b3e: mov    rbx,rax
    0x21e2b41: lea    rdi,[rsp+0xe8]
    0x21e2b49: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21e2b4e: lea    rdi,[rsp+0x10]
    0x21e2b53: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21e2b58: jmp    21e2b79
    0x21e2b5a: mov    rbx,rax
    0x21e2b5d: lea    rdi,[rsp+0x120]
    0x21e2b65: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x21e2b6a: jmp    21e2b88
    0x21e2b6c: jmp    21e2b85
    0x21e2b6e: jmp    21e2b76
    0x21e2b70: jmp    21e2b85
    0x21e2b72: jmp    21e2b76
    0x21e2b74: jmp    21e2b76
    0x21e2b76: mov    rbx,rax
    0x21e2b79: lea    rdi,[rsp+0x40]
    0x21e2b7e: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x21e2b83: jmp    21e2b88
    0x21e2b85: mov    rbx,rax
    0x21e2b88: lea    rdi,[rsp+0xf0]
    0x21e2b90: call   1f1cdd0 <eastl::rbtree<int, int, eastl::less<int>, eastl::allocator, eastl::use_self<int>, false, true>::~rbtree()@plt>
    0x21e2b95: lea    rdi,[rsp+0xb0]
    0x21e2b9d: call   1f1cdd0 <eastl::rbtree<int, int, eastl::less<int>, eastl::allocator, eastl::use_self<int>, false, true>::~rbtree()@plt>
    0x21e2ba2: lea    rdi,[rsp+0x90]
    0x21e2baa: call   1ecafb0 <eastl::vector<eastl::pair<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, std::__1::function<bool (GameCore::Map::Plot::Instance const&)> >, eastl::allocator>::~vector()@plt>
    0x21e2baf: jmp    21e2bb4
    0x21e2bb1: mov    rbx,rax
    0x21e2bb4: lea    rdi,[rsp+0x38]
    0x21e2bb9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21e2bbe: mov    rdi,rbx
    0x21e2bc1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21e2440";
}
// XP2 pending 0x21e2e10
void GameCore::Analysis::Manager::RunPlayerEconomyAnalysis(const GameCore::Player::Instance * player) {
    /* XP2 assembly
    0x21e2e10: push   rbp
    0x21e2e11: push   r15
    0x21e2e13: push   r14
    0x21e2e15: push   r13
    0x21e2e17: push   r12
    0x21e2e19: push   rbx
    0x21e2e1a: sub    rsp,0x38f8
    0x21e2e21: mov    rbx,rsi
    0x21e2e24: mov    r14,rdi
    0x21e2e27: test   rbx,rbx
    0x21e2e2a: je     21e2eb7
    0x21e2e30: mov    rdi,rbx
    0x21e2e33: call   1fb6350 <GameCore::Player::Instance::IsAlive() const@plt>
    0x21e2e38: test   al,al
    0x21e2e3a: je     21e2eb7
    0x21e2e3c: mov    rdi,rbx
    0x21e2e3f: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x21e2e44: test   al,al
    0x21e2e46: je     21e2eb7
    0x21e2e48: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x21e2e4d: mov    r15,rax
    0x21e2e50: test   r15,r15
    0x21e2e53: je     21e2eb7
    0x21e2e55: mov    rdi,r15
    0x21e2e58: call   1fb93a0 <GameCore::Game::Instance::GetLocalPlayer() const@plt>
    0x21e2e5d: mov    ebp,eax
    0x21e2e5f: cmp    ebp,0xffffffff
    0x21e2e62: je     21e2eb7
    0x21e2e64: mov    rdi,rbx
    0x21e2e67: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21e2e6c: cmp    ebp,eax
    0x21e2e6e: jne    21e2eb7
    0x21e2e70: call   1e37ab0 <GameCore::Context::Globals::GetConfiguration()@plt>
    0x21e2e75: mov    r12,rax
    0x21e2e78: test   r12,r12
    0x21e2e7b: je     21e2eb7
    0x21e2e7d: call   1f0c300 <GameCore::Definitions::GetEraDefinitions()@plt>
    0x21e2e82: mov    rbp,rax
    0x21e2e85: mov    rdi,r12
    0x21e2e88: call   1e2de40 <GameCore::Configuration::Game::Instance::GetStartEra() const@plt>
    0x21e2e8d: mov    rdi,rbp
    0x21e2e90: mov    esi,eax
    0x21e2e92: call   1f08c60 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::Find(unsigned int) const@plt>
    0x21e2e97: test   rax,rax
    0x21e2e9a: je     21e2eb7
    0x21e2e9c: mov    rdi,rax
    0x21e2e9f: call   1ed9330 <GameCore::Definition::Era::GetEraType() const@plt>
    0x21e2ea4: lea    rsi,[rip+0xc5138c]        # 2e34237 <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x457>
    0x21e2eab: mov    rdi,rax
    0x21e2eae: call   1e838c0 <Platform::strcmp(char const*, char const*)@plt>
    0x21e2eb3: test   eax,eax
    0x21e2eb5: je     21e2ec9
    0x21e2eb7: add    rsp,0x38f8
    0x21e2ebe: pop    rbx
    0x21e2ebf: pop    r12
    0x21e2ec1: pop    r13
    0x21e2ec3: pop    r14
    0x21e2ec5: pop    r15
    0x21e2ec7: pop    rbp
    0x21e2ec8: ret
    0x21e2ec9: call   1ef32a0 <GameCore::Definitions::GetGameSpeedDefinitions()@plt>
    0x21e2ece: mov    rbp,rax
    0x21e2ed1: mov    rdi,r12
    0x21e2ed4: call   1f6d910 <GameCore::Configuration::Game::Instance::GetGameSpeedType() const@plt>
    0x21e2ed9: mov    rdi,rbp
    0x21e2edc: mov    esi,eax
    0x21e2ede: call   1f7e720 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed>::Find(unsigned int) const@plt>
    0x21e2ee3: test   rax,rax
    0x21e2ee6: je     21e2eb7
    0x21e2ee8: mov    rdi,rax
    0x21e2eeb: call   1f7c7b0 <GameCore::Definition::GameSpeed::GetGameSpeedType() const@plt>
    0x21e2ef0: lea    rsi,[rip+0xc523de]        # 2e352d5 <typeinfo name for GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))::{lambda(GameCore::Player::Instance const&, int, char const*)#1}+0x2b5>
    0x21e2ef7: mov    rdi,rax
    0x21e2efa: call   1e838c0 <Platform::strcmp(char const*, char const*)@plt>
    0x21e2eff: test   eax,eax
    0x21e2f01: jne    21e2eb7
    0x21e2f03: mov    rdi,rbx
    0x21e2f06: call   1e816b0 <GameCore::Player::Instance::GetConfiguration() const@plt>
    0x21e2f0b: xor    esi,esi
    0x21e2f0d: mov    rdi,rax
    0x21e2f10: call   1fb8f28 <GameCore::Configuration::Player::Instance::GetCivilizationTypeName(bool) const@plt>
    0x21e2f15: test   rax,rax
    0x21e2f18: je     21e2eb7
    0x21e2f1a: lea    r12,[rsp+0x10]
    0x21e2f1f: mov    esi,0x4
    0x21e2f24: mov    rdi,r12
    0x21e2f27: call   1e47800 <Telemetry::TagData::TagData(unsigned int)@plt>
    0x21e2f2c: lea    rsi,[rip+0xc523b5]        # 2e352e8 <typeinfo name for GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))::{lambda(GameCore::Player::Instance const&, int, char const*)#1}+0x2c8>
    0x21e2f33: mov    rdi,r12
    0x21e2f36: call   1e1db80 <Telemetry::TagData::SetTelemetryEventType(char const*)@plt>
    0x21e2f3b: lea    rsi,[rip+0xc523af]        # 2e352f1 <typeinfo name for GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))::{lambda(GameCore::Player::Instance const&, int, char const*)#1}+0x2d1>
    0x21e2f42: mov    rdi,r12
    0x21e2f45: call   1f3cf90 <Telemetry::TagData::SetTelemetryEventName(char const*)@plt>
    0x21e2f4a: call   1f11370 <Telemetry::GetSessionHash()@plt>
    0x21e2f4f: lea    rsi,[rip+0xd4cc4b]        # 2f2fba1 <typeinfo name for GameCore::Diplomacy::Manager::Initialize(GameCore::Game::Instance*)::$_0+0x281>
    0x21e2f56: mov    rdi,r12
    0x21e2f59: mov    rdx,rax
    0x21e2f5c: call   1f586b0 <void Telemetry::TagData::Add<unsigned long>(char const*, unsigned long)@plt>
    0x21e2f61: mov    rdi,r15
    0x21e2f64: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x21e2f69: movsxd rdx,eax
    0x21e2f6c: lea    rsi,[rip+0xc4756e]        # 2e2a4e1 <typeinfo name for GameCore::Message::Slot<GameCore::AI::GrandStrategic, void, GameCore::City::Instance const*, int>(GameCore::AI::GrandStrategic*, void (GameCore::AI::GrandStrategic::*)(GameCore::City::Instance const*, int))::{lambda(GameCore::City::Instance const*, int)#1}+0x2c1>
    0x21e2f73: mov    rdi,r12
    0x21e2f76: call   1e0d3c0 <void Telemetry::TagData::Add<long>(char const*, long)@plt>
    0x21e2f7b: mov    rdi,rbx
    0x21e2f7e: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21e2f83: movsxd rdx,eax
    0x21e2f86: lea    rsi,[rip+0xd2a300]        # 2f0d28d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>+0x43d>
    0x21e2f8d: mov    rdi,r12
    0x21e2f90: call   1e0d3c0 <void Telemetry::TagData::Add<long>(char const*, long)@plt>
    0x21e2f95: mov    rdi,rbx
    0x21e2f98: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x21e2f9d: mov    rdi,rax
    0x21e2fa0: call   1e34c60 <GameCore::Player::Stats::GetNumCities() const@plt>
    0x21e2fa5: movsxd rdx,eax
    0x21e2fa8: lea    rsi,[rip+0xc50f91]        # 2e33f40 <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x160>
    0x21e2faf: mov    rdi,r12
    0x21e2fb2: call   1e0d3c0 <void Telemetry::TagData::Add<long>(char const*, long)@plt>
    0x21e2fb7: mov    rdi,rbx
    0x21e2fba: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x21e2fbf: mov    rdi,rax
    0x21e2fc2: call   1f5d650 <GameCore::Player::Stats::GetPopulation() const@plt>
    0x21e2fc7: movsxd rdx,eax
    0x21e2fca: lea    rsi,[rip+0xda47e3]        # 2f877b4 <GameSummaryRepository_CurrentVersion+0x144>
    0x21e2fd1: mov    rdi,r12
    0x21e2fd4: call   1e0d3c0 <void Telemetry::TagData::Add<long>(char const*, long)@plt>
    0x21e2fd9: mov    rdi,rbx
    0x21e2fdc: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x21e2fe1: mov    esi,0x1
    0x21e2fe6: mov    edx,0x1
    0x21e2feb: mov    rdi,rax
    0x21e2fee: call   1e8f050 <GameCore::Player::Stats::GetNumDistrictsCompleted(bool, bool) const@plt>
    0x21e2ff3: movsxd rdx,eax
    0x21e2ff6: lea    rsi,[rip+0xd7a87d]        # 2f5d87a <RecycledIDContainerVersion_Current+0xf2>
    0x21e2ffd: mov    rdi,r12
    0x21e3000: call   1e0d3c0 <void Telemetry::TagData::Add<long>(char const*, long)@plt>
    0x21e3005: mov    rdi,r14
    0x21e3008: call   1ec4250 <GameCore::Analysis::Manager::GetEconomy() const@plt>
    0x21e300d: mov    r13,QWORD PTR [rip+0x193379c]        # 3b167b0 <GameCore::YIELD_FOOD-0xf1148>
    0x21e3014: mov    ecx,DWORD PTR [r13+0x0]
    0x21e3018: lea    rbp,[rsp+0x8]
    0x21e301d: mov    rdi,rbp
    0x21e3020: mov    rsi,rax
    0x21e3023: mov    rdx,rbx
    0x21e3026: call   1f95220 <GameCore::Analysis::Economy::CalculatePlayerYieldGrossRate(GameCore::Player::Instance const*, GameCore::YieldTypes) const@plt>
    0x21e302b: mov    rdi,rbp
    0x21e302e: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x21e3033: movsxd rdx,eax
    0x21e3036: lea    rsi,[rip+0xc522cb]        # 2e35308 <typeinfo name for GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))::{lambda(GameCore::Player::Instance const&, int, char const*)#1}+0x2e8>
    0x21e303d: mov    rdi,r12
    0x21e3040: call   1e0d3c0 <void Telemetry::TagData::Add<long>(char const*, long)@plt>
    0x21e3045: mov    rdi,r14
    0x21e3048: call   1ec4250 <GameCore::Analysis::Manager::GetEconomy() const@plt>
    0x21e304d: mov    ecx,DWORD PTR [r13+0x0]
    0x21e3051: lea    rbp,[rsp+0x8]
    0x21e3056: mov    rdi,rbp
    0x21e3059: mov    rsi,rax
    0x21e305c: mov    rdx,rbx
    0x21e305f: call   1f3ad60 <GameCore::Analysis::Economy::CalculatePlayerYieldNetRate(GameCore::Player::Instance const*, GameCore::YieldTypes) const@plt>
    0x21e3064: mov    rdi,rbp
    0x21e3067: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x21e306c: movsxd rdx,eax
    0x21e306f: lea    rsi,[rip+0xc522a0]        # 2e35316 <typeinfo name for GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))::{lambda(GameCore::Player::Instance const&, int, char const*)#1}+0x2f6>
    0x21e3076: mov    rdi,r12
    0x21e3079: call   1e0d3c0 <void Telemetry::TagData::Add<long>(char const*, long)@plt>
    0x21e307e: mov    rdi,r14
    0x21e3081: call   1ec4250 <GameCore::Analysis::Manager::GetEconomy() const@plt>
    0x21e3086: mov    rcx,QWORD PTR [rip+0x19297cb]        # 3b0c858 <GameCore::YIELD_PRODUCTION-0xfb0a8>
    0x21e308d: mov    ecx,DWORD PTR [rcx]
    0x21e308f: lea    rbp,[rsp+0x8]
    0x21e3094: mov    rdi,rbp
    0x21e3097: mov    rsi,rax
    0x21e309a: mov    rdx,rbx
    0x21e309d: call   1f95220 <GameCore::Analysis::Economy::CalculatePlayerYieldGrossRate(GameCore::Player::Instance const*, GameCore::YieldTypes) const@plt>
    0x21e30a2: mov    rdi,rbp
    0x21e30a5: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x21e30aa: movsxd rdx,eax
    0x21e30ad: lea    rsi,[rip+0xc5226e]        # 2e35322 <typeinfo name for GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))::{lambda(GameCore::Player::Instance const&, int, char const*)#1}+0x302>
    0x21e30b4: mov    rdi,r12
    0x21e30b7: call   1e0d3c0 <void Telemetry::TagData::Add<long>(char const*, long)@plt>
    0x21e30bc: mov    rdi,r14
    0x21e30bf: call   1ec4250 <GameCore::Analysis::Manager::GetEconomy() const@plt>
    0x21e30c4: mov    rcx,QWORD PTR [rip+0x193097d]        # 3b13a48 <GameCore::YIELD_SCIENCE-0xf3ebc>
    0x21e30cb: mov    ecx,DWORD PTR [rcx]
    0x21e30cd: lea    rbp,[rsp+0x8]
    0x21e30d2: mov    rdi,rbp
    0x21e30d5: mov    rsi,rax
    0x21e30d8: mov    rdx,rbx
    0x21e30db: call   1f95220 <GameCore::Analysis::Economy::CalculatePlayerYieldGrossRate(GameCore::Player::Instance const*, GameCore::YieldTypes) const@plt>
    0x21e30e0: mov    rdi,rbp
    0x21e30e3: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x21e30e8: movsxd rdx,eax
    0x21e30eb: lea    rsi,[rip+0xc5223f]        # 2e35331 <typeinfo name for GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))::{lambda(GameCore::Player::Instance const&, int, char const*)#1}+0x311>
    0x21e30f2: mov    rdi,r12
    0x21e30f5: call   1e0d3c0 <void Telemetry::TagData::Add<long>(char const*, long)@plt>
    0x21e30fa: mov    rdi,r14
    0x21e30fd: call   1ec4250 <GameCore::Analysis::Manager::GetEconomy() const@plt>
    0x21e3102: mov    rcx,QWORD PTR [rip+0x1939de7]        # 3b1cef0 <GameCore::YIELD_CULTURE-0xeaa00>
    0x21e3109: mov    ecx,DWORD PTR [rcx]
    0x21e310b: lea    rbp,[rsp+0x8]
    0x21e3110: mov    rdi,rbp
    0x21e3113: mov    rsi,rax
    0x21e3116: mov    rdx,rbx
    0x21e3119: call   1f95220 <GameCore::Analysis::Economy::CalculatePlayerYieldGrossRate(GameCore::Player::Instance const*, GameCore::YieldTypes) const@plt>
    0x21e311e: mov    rdi,rbp
    0x21e3121: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x21e3126: movsxd rdx,eax
    0x21e3129: lea    rsi,[rip+0xc5220d]        # 2e3533d <typeinfo name for GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))::{lambda(GameCore::Player::Instance const&, int, char const*)#1}+0x31d>
    0x21e3130: mov    rdi,r12
    0x21e3133: call   1e0d3c0 <void Telemetry::TagData::Add<long>(char const*, long)@plt>
    0x21e3138: mov    rdi,r14
    0x21e313b: call   1ec4250 <GameCore::Analysis::Manager::GetEconomy() const@plt>
    0x21e3140: mov    r13,QWORD PTR [rip+0x19298b9]        # 3b0ca00 <GameCore::YIELD_GOLD-0xfaefc>
    0x21e3147: mov    ecx,DWORD PTR [r13+0x0]
    0x21e314b: lea    rbp,[rsp+0x8]
    0x21e3150: mov    rdi,rbp
    0x21e3153: mov    rsi,rax
    0x21e3156: mov    rdx,rbx
    0x21e3159: call   1f95220 <GameCore::Analysis::Economy::CalculatePlayerYieldGrossRate(GameCore::Player::Instance const*, GameCore::YieldTypes) const@plt>
    0x21e315e: mov    rdi,rbp
    0x21e3161: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x21e3166: movsxd rdx,eax
    0x21e3169: lea    rsi,[rip+0xc521d9]        # 2e35349 <typeinfo name for GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))::{lambda(GameCore::Player::Instance const&, int, char const*)#1}+0x329>
    0x21e3170: mov    rdi,r12
    0x21e3173: call   1e0d3c0 <void Telemetry::TagData::Add<long>(char const*, long)@plt>
    0x21e3178: mov    rdi,r14
    0x21e317b: call   1ec4250 <GameCore::Analysis::Manager::GetEconomy() const@plt>
    0x21e3180: mov    ecx,DWORD PTR [r13+0x0]
    0x21e3184: lea    rbp,[rsp+0x8]
    0x21e3189: mov    rdi,rbp
    0x21e318c: mov    rsi,rax
    0x21e318f: mov    rdx,rbx
    0x21e3192: call   1f3ad60 <GameCore::Analysis::Economy::CalculatePlayerYieldNetRate(GameCore::Player::Instance const*, GameCore::YieldTypes) const@plt>
    0x21e3197: mov    rdi,rbp
    0x21e319a: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x21e319f: movsxd rdx,eax
    0x21e31a2: lea    rsi,[rip+0xc521ae]        # 2e35357 <typeinfo name for GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))::{lambda(GameCore::Player::Instance const&, int, char const*)#1}+0x337>
    0x21e31a9: mov    rdi,r12
    0x21e31ac: call   1e0d3c0 <void Telemetry::TagData::Add<long>(char const*, long)@plt>
    0x21e31b1: mov    rdi,r14
    0x21e31b4: call   1ec4250 <GameCore::Analysis::Manager::GetEconomy() const@plt>
    0x21e31b9: mov    rcx,QWORD PTR [rip+0x192c8b8]        # 3b0fa78 <GameCore::YIELD_FAITH-0xf7e7c>
    0x21e31c0: mov    ecx,DWORD PTR [rcx]
    0x21e31c2: lea    rbp,[rsp+0x8]
    0x21e31c7: mov    rdi,rbp
    0x21e31ca: mov    rsi,rax
    0x21e31cd: mov    rdx,rbx
    0x21e31d0: call   1f95220 <GameCore::Analysis::Economy::CalculatePlayerYieldGrossRate(GameCore::Player::Instance const*, GameCore::YieldTypes) const@plt>
    0x21e31d5: mov    rdi,rbp
    0x21e31d8: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x21e31dd: movsxd rdx,eax
    0x21e31e0: lea    rsi,[rip+0xc5217c]        # 2e35363 <typeinfo name for GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))::{lambda(GameCore::Player::Instance const&, int, char const*)#1}+0x343>
    0x21e31e7: mov    rdi,r12
    0x21e31ea: call   1e0d3c0 <void Telemetry::TagData::Add<long>(char const*, long)@plt>
    0x21e31ef: mov    rdi,r14
    0x21e31f2: call   1ec4250 <GameCore::Analysis::Manager::GetEconomy() const@plt>
    0x21e31f7: mov    rdi,rax
    0x21e31fa: mov    rsi,rbx
    0x21e31fd: call   1e5ce60 <GameCore::Analysis::Economy::CountOutgoingTradeRoutes(GameCore::Player::Instance const*) const@plt>
    0x21e3202: movsxd rdx,eax
    0x21e3205: lea    rsi,[rip+0xc52161]        # 2e3536d <typeinfo name for GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))::{lambda(GameCore::Player::Instance const&, int, char const*)#1}+0x34d>
    0x21e320c: mov    rdi,r12
    0x21e320f: call   1e0d3c0 <void Telemetry::TagData::Add<long>(char const*, long)@plt>
    0x21e3214: mov    rdi,r14
    0x21e3217: call   1ec4250 <GameCore::Analysis::Manager::GetEconomy() const@plt>
    0x21e321c: mov    rdi,rax
    0x21e321f: mov    rsi,rbx
    0x21e3222: call   1e79950 <GameCore::Analysis::Economy::GetOutgoingTradeRouteCapacity(GameCore::Player::Instance const*) const@plt>
    0x21e3227: movsxd rdx,eax
    0x21e322a: lea    rsi,[rip+0xc5214e]        # 2e3537f <typeinfo name for GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))::{lambda(GameCore::Player::Instance const&, int, char const*)#1}+0x35f>
    0x21e3231: mov    rdi,r12
    0x21e3234: call   1e0d3c0 <void Telemetry::TagData::Add<long>(char const*, long)@plt>
    0x21e3239: mov    rdi,r14
    0x21e323c: call   1ec4250 <GameCore::Analysis::Manager::GetEconomy() const@plt>
    0x21e3241: mov    rdi,rax
    0x21e3244: mov    rsi,rbx
    0x21e3247: call   1e99900 <GameCore::Analysis::Economy::CountEnvoysActive(GameCore::Player::Instance const*) const@plt>
    0x21e324c: movsxd rdx,eax
    0x21e324f: lea    rsi,[rip+0xc5213c]        # 2e35392 <typeinfo name for GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))::{lambda(GameCore::Player::Instance const&, int, char const*)#1}+0x372>
    0x21e3256: mov    rdi,r12
    0x21e3259: call   1e0d3c0 <void Telemetry::TagData::Add<long>(char const*, long)@plt>
    0x21e325e: mov    rdi,r15
    0x21e3261: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x21e3266: movsxd rdx,eax
    0x21e3269: lea    rsi,[rip+0xd1042a]        # 2ef369a <typeinfo name for GameCore::Message::Slot<GameCore::Game::HeroesManager, void, GameCore::PlayerTypes, FixedPointT<8u>, FixedPointT<8u> >(GameCore::Game::HeroesManager*, void (GameCore::Game::HeroesManager::*)(GameCore::PlayerTypes, FixedPointT<8u>, FixedPointT<8u>))::{lambda(GameCore::PlayerTypes, FixedPointT<8u>, FixedPointT<8u>)#1}+0xaa>
    0x21e3270: mov    rdi,r12
    0x21e3273: call   1efc090 <void Telemetry::TagData::AddConfig<long>(char const*, long)@plt>
    0x21e3278: mov    rdi,r12
    0x21e327b: call   1f75ba0 <Telemetry::PublishEvent(Telemetry::TagData&)@plt>
    0x21e3280: jmp    21e2eb7
    */
    throw "TODO: reconstruct 0x21e2e10";
}
// XP2 pending 0x21e2370
GameCore::FixedPoint GameCore::Analysis::Manager::CalculateUnitMilitaryValue(GameCore::UnitTypes unit) const {
    /* XP2 assembly
    0x21e2370: push   rbp
    0x21e2371: push   r15
    0x21e2373: push   r14
    0x21e2375: push   rbx
    0x21e2376: push   rax
    0x21e2377: mov    ebx,edx
    0x21e2379: mov    r14,rdi
    0x21e237c: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x21e2381: mov    rdi,rax
    0x21e2384: mov    esi,ebx
    0x21e2386: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x21e238b: mov    rbx,rax
    0x21e238e: test   rbx,rbx
    0x21e2391: je     21e23eb
    0x21e2393: mov    rdi,rsp
    0x21e2396: xor    esi,esi
    0x21e2398: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21e239d: mov    rdi,rbx
    0x21e23a0: call   1f5b350 <GameCore::Definition::Unit::GetCombat() const@plt>
    0x21e23a5: mov    r15d,eax
    0x21e23a8: mov    rdi,rbx
    0x21e23ab: call   1f3f160 <GameCore::Definition::Unit::GetRangedCombat() const@plt>
    0x21e23b0: mov    ebp,eax
    0x21e23b2: mov    rdi,rbx
    0x21e23b5: call   1f2efb0 <GameCore::Definition::Unit::GetBombard() const@plt>
    0x21e23ba: mov    rdi,rbx
    0x21e23bd: cmp    ebp,eax
    0x21e23bf: jle    21e23f7
    0x21e23c1: call   1f3f160 <GameCore::Definition::Unit::GetRangedCombat() const@plt>
    0x21e23c6: cmp    r15d,eax
    0x21e23c9: jg     21e2401
    0x21e23cb: mov    rdi,rbx
    0x21e23ce: call   1f3f160 <GameCore::Definition::Unit::GetRangedCombat() const@plt>
    0x21e23d3: mov    ebp,eax
    0x21e23d5: mov    rdi,rbx
    0x21e23d8: call   1f2efb0 <GameCore::Definition::Unit::GetBombard() const@plt>
    0x21e23dd: mov    rdi,rbx
    0x21e23e0: cmp    ebp,eax
    0x21e23e2: jle    21e240b
    0x21e23e4: call   1f3f160 <GameCore::Definition::Unit::GetRangedCombat() const@plt>
    0x21e23e9: jmp    21e2410
    0x21e23eb: xor    esi,esi
    0x21e23ed: mov    rdi,r14
    0x21e23f0: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21e23f5: jmp    21e2428
    0x21e23f7: call   1f2efb0 <GameCore::Definition::Unit::GetBombard() const@plt>
    0x21e23fc: cmp    r15d,eax
    0x21e23ff: jle    21e23cb
    0x21e2401: mov    rdi,rbx
    0x21e2404: call   1f5b350 <GameCore::Definition::Unit::GetCombat() const@plt>
    0x21e2409: jmp    21e2410
    0x21e240b: call   1f2efb0 <GameCore::Definition::Unit::GetBombard() const@plt>
    0x21e2410: mov    rbx,rsp
    0x21e2413: mov    rdi,rbx
    0x21e2416: mov    esi,eax
    0x21e2418: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x21e241d: mov    rdi,r14
    0x21e2420: mov    rsi,rbx
    0x21e2423: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21e2428: mov    rax,r14
    0x21e242b: add    rsp,0x8
    0x21e242f: pop    rbx
    0x21e2430: pop    r14
    0x21e2432: pop    r15
    0x21e2434: pop    rbp
    0x21e2435: ret
    */
    throw "TODO: reconstruct 0x21e2370";
}
// XP2 pending 0x21e1930
void GameCore::Analysis::Manager::InitializeLogging() {
    /* XP2 assembly
    0x21e1930: push   r15
    0x21e1932: push   r14
    0x21e1934: push   rbx
    0x21e1935: sub    rsp,0x10
    0x21e1939: lea    rsi,[rip+0xc53a5f]        # 2e3539f <typeinfo name for GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))::{lambda(GameCore::Player::Instance const&, int, char const*)#1}+0x37f>
    0x21e1940: lea    r14,[rsp+0x8]
    0x21e1945: mov    rdi,r14
    0x21e1948: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21e194d: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x21e1952: mov    rbx,rax
    0x21e1955: mov    rax,QWORD PTR [rbx]
    0x21e1958: mov    r15,QWORD PTR [rax+0x40]
    0x21e195c: mov    rdi,r14
    0x21e195f: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x21e1964: lea    rdx,[rip+0xc53a45]        # 2e353b0 <typeinfo name for GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))::{lambda(GameCore::Player::Instance const&, int, char const*)#1}+0x390>
    0x21e196b: mov    esi,0xf9cc2076
    0x21e1970: xor    ecx,ecx
    0x21e1972: mov    rdi,rbx
    0x21e1975: mov    r8,rax
    0x21e1978: call   r15
    0x21e197b: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x21e1980: mov    rcx,QWORD PTR [rax]
    0x21e1983: mov    esi,0xf9cc2076
    0x21e1988: mov    edx,0x1
    0x21e198d: mov    rdi,rax
    0x21e1990: call   QWORD PTR [rcx+0x28]
    0x21e1993: lea    rdi,[rsp+0x8]
    0x21e1998: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21e199d: add    rsp,0x10
    0x21e19a1: pop    rbx
    0x21e19a2: pop    r14
    0x21e19a4: pop    r15
    0x21e19a6: ret
    0x21e19a7: mov    rbx,rax
    0x21e19aa: lea    rdi,[rsp+0x8]
    0x21e19af: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21e19b4: mov    rdi,rbx
    0x21e19b7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21e1930";
}
// XP2 pending 0x21e1ca0
void GameCore::Analysis::Manager::LogEntry(const char * entry) {
    /* XP2 assembly
    0x21e1ca0: push   r14
    0x21e1ca2: push   rbx
    0x21e1ca3: push   rax
    0x21e1ca4: mov    r14,rsi
    0x21e1ca7: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x21e1cac: mov    rcx,QWORD PTR [rax]
    0x21e1caf: mov    esi,0xf9cc2076
    0x21e1cb4: mov    rdi,rax
    0x21e1cb7: call   QWORD PTR [rcx+0x48]
    0x21e1cba: mov    rbx,rax
    0x21e1cbd: test   rbx,rbx
    0x21e1cc0: je     21e1ce7
    0x21e1cc2: mov    rax,QWORD PTR [rbx]
    0x21e1cc5: mov    rdi,rbx
    0x21e1cc8: call   QWORD PTR [rax+0x38]
    0x21e1ccb: test   al,al
    0x21e1ccd: je     21e1ce7
    0x21e1ccf: mov    rax,QWORD PTR [rbx]
    0x21e1cd2: mov    rcx,QWORD PTR [rax+0x10]
    0x21e1cd6: xor    eax,eax
    0x21e1cd8: mov    rdi,rbx
    0x21e1cdb: mov    rsi,r14
    0x21e1cde: add    rsp,0x8
    0x21e1ce2: pop    rbx
    0x21e1ce3: pop    r14
    0x21e1ce5: jmp    rcx
    0x21e1ce7: add    rsp,0x8
    0x21e1ceb: pop    rbx
    0x21e1cec: pop    r14
    0x21e1cee: ret
    */
    throw "TODO: reconstruct 0x21e1ca0";
}
// XP2 pending 0x21e19c0
void GameCore::Analysis::Manager::SubscribeToSignals() {
    /* XP2 assembly
    0x21e19c0: push   r15
    0x21e19c2: push   r14
    0x21e19c4: push   rbx
    0x21e19c5: sub    rsp,0x70
    0x21e19c9: mov    r14,rdi
    0x21e19cc: call   1e3c9f0 <GameCore::Context::Globals::EditGame()@plt>
    0x21e19d1: test   rax,rax
    0x21e19d4: je     21e1a49
    0x21e19d6: mov    rdi,rax
    0x21e19d9: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x21e19de: mov    rbx,rax
    0x21e19e1: mov    rdx,QWORD PTR [rip+0x1935818]        # 3b17200 <GameCore::Analysis::Manager::OnPlayerTurnStarted(GameCore::Player::Instance const*)+0x1933f70>
    0x21e19e8: lea    r15,[rsp+0x40]
    0x21e19ed: xor    ecx,ecx
    0x21e19ef: mov    rdi,r15
    0x21e19f2: mov    rsi,r14
    0x21e19f5: call   1e85600 <std::__1::function<void (GameCore::Player::Instance const*)> GameCore::Message::Slot<GameCore::Analysis::Manager, void, GameCore::Player::Instance const*>(GameCore::Analysis::Manager*, void (GameCore::Analysis::Manager::*)(GameCore::Player::Instance const*))@plt>
    0x21e19fa: lea    rdi,[rsp+0x10]
    0x21e19ff: mov    rsi,r15
    0x21e1a02: call   1e8ae20 <std::__1::function<void (GameCore::Player::Instance*)>::function<std::__1::function<void (GameCore::Player::Instance const*)>, void>(std::__1::function<void (GameCore::Player::Instance const*)>)@plt>
    0x21e1a07: add    rbx,0x990
    0x21e1a0e: mov    rdi,rsp
    0x21e1a11: lea    rdx,[rsp+0x10]
    0x21e1a16: mov    rsi,rbx
    0x21e1a19: call   1f5dc00 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Player::Instance*)>)@plt>
    0x21e1a1e: add    r14,0x48
    0x21e1a22: mov    rsi,rsp
    0x21e1a25: mov    rdi,r14
    0x21e1a28: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x21e1a2d: mov    rdi,rsp
    0x21e1a30: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21e1a35: lea    rdi,[rsp+0x10]
    0x21e1a3a: call   1e855e0 <std::__1::function<void (GameCore::Player::Instance*)>::~function()@plt>
    0x21e1a3f: lea    rdi,[rsp+0x40]
    0x21e1a44: call   1e43e30 <std::__1::function<void (GameCore::Player::Instance const*)>::~function()@plt>
    0x21e1a49: add    rsp,0x70
    0x21e1a4d: pop    rbx
    0x21e1a4e: pop    r14
    0x21e1a50: pop    r15
    0x21e1a52: ret
    0x21e1a53: mov    rbx,rax
    0x21e1a56: mov    rdi,rsp
    0x21e1a59: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21e1a5e: jmp    21e1a63
    0x21e1a60: mov    rbx,rax
    0x21e1a63: lea    rdi,[rsp+0x10]
    0x21e1a68: call   1e855e0 <std::__1::function<void (GameCore::Player::Instance*)>::~function()@plt>
    0x21e1a6d: jmp    21e1a72
    0x21e1a6f: mov    rbx,rax
    0x21e1a72: lea    rdi,[rsp+0x40]
    0x21e1a77: call   1e43e30 <std::__1::function<void (GameCore::Player::Instance const*)>::~function()@plt>
    0x21e1a7c: mov    rdi,rbx
    0x21e1a7f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21e19c0";
}
// XP2 pending 0x21e1ac0
void GameCore::Analysis::Manager::UnsubscribeFromSignals() {
    /* XP2 assembly
    0x21e1ac0: push   rbx
    0x21e1ac1: mov    rbx,rdi
    0x21e1ac4: call   1e3c9f0 <GameCore::Context::Globals::EditGame()@plt>
    0x21e1ac9: test   rax,rax
    0x21e1acc: je     21e1ae9
    0x21e1ace: mov    rdi,rax
    0x21e1ad1: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x21e1ad6: lea    rdi,[rax+0x990]
    0x21e1add: add    rbx,0x48
    0x21e1ae1: mov    rsi,rbx
    0x21e1ae4: call   1f0cb50 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x21e1ae9: pop    rbx
    0x21e1aea: ret
    */
    throw "TODO: reconstruct 0x21e1ac0";
}
// XP2 pending 0x21e3290
void GameCore::Analysis::Manager::OnPlayerTurnStarted(const GameCore::Player::Instance * player) {
    /* XP2 assembly
    0x21e3290: jmp    1ec0e40 <GameCore::Analysis::Manager::RunPlayerEconomyAnalysis(GameCore::Player::Instance const*)@plt>
    */
    throw "TODO: reconstruct 0x21e3290";
}
#endif // XP2 scaffold
