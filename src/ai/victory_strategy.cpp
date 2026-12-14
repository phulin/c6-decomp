
#if 0 // XP2 scaffold
// GameCore::AI::VictoryStrategy
// XP2 pending 0x21309b0
GameCore::AI::VictoryStrategy & GameCore::AI::VictoryStrategy::operator=(const GameCore::AI::VictoryStrategy &) {
    /* XP2 assembly
    0x21309b0: push   r14
    0x21309b2: push   rbx
    0x21309b3: push   rax
    0x21309b4: mov    r14,rsi
    0x21309b7: mov    rbx,rdi
    0x21309ba: call   1e8ae10 <Platform::Job::operator=(Platform::Job const&)@plt>
    0x21309bf: lea    rdi,[rbx+0x28]
    0x21309c3: lea    rsi,[r14+0x28]
    0x21309c7: call   1efe620 <GameCore::ParentPtr<GameCore::Player::Instance>::operator=(GameCore::ParentPtr<GameCore::Player::Instance> const&)@plt>
    0x21309cc: lea    rdi,[rbx+0x30]
    0x21309d0: lea    rsi,[r14+0x30]
    0x21309d4: call   1ef5aa0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x21309d9: lea    rdi,[rbx+0x48]
    0x21309dd: lea    rsi,[r14+0x48]
    0x21309e1: call   1ef5aa0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x21309e6: lea    rdi,[rbx+0x60]
    0x21309ea: lea    rsi,[r14+0x60]
    0x21309ee: call   1ef5aa0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x21309f3: lea    rdi,[rbx+0x78]
    0x21309f7: lea    rsi,[r14+0x78]
    0x21309fb: call   1ef5aa0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2130a00: lea    rdi,[rbx+0x90]
    0x2130a07: lea    rsi,[r14+0x90]
    0x2130a0e: call   1f01850 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2130a13: lea    rdi,[rbx+0xa8]
    0x2130a1a: lea    rsi,[r14+0xa8]
    0x2130a21: call   1f01850 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2130a26: lea    rdi,[rbx+0xc0]
    0x2130a2d: lea    rsi,[r14+0xc0]
    0x2130a34: call   1f80c80 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2130a39: lea    rdi,[rbx+0xd8]
    0x2130a40: lea    rsi,[r14+0xd8]
    0x2130a47: call   1f80c80 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2130a4c: mov    al,BYTE PTR [r14+0xf0]
    0x2130a53: mov    BYTE PTR [rbx+0xf0],al
    0x2130a59: mov    rax,rbx
    0x2130a5c: add    rsp,0x8
    0x2130a60: pop    rbx
    0x2130a61: pop    r14
    0x2130a63: ret
    */
    throw "TODO: reconstruct 0x21309b0";
}
// XP2 pending 0x21d87b0
GameCore::AI::VictoryStrategy::VictoryStrategy() {
    /* XP2 assembly
    0x21d87b0: push   rbp
    0x21d87b1: push   r15
    0x21d87b3: push   r14
    0x21d87b5: push   r13
    0x21d87b7: push   r12
    0x21d87b9: push   rbx
    0x21d87ba: sub    rsp,0x28
    0x21d87be: mov    rbx,rdi
    0x21d87c1: call   1f4b010 <Platform::Job::Job()@plt>
    0x21d87c6: mov    rax,QWORD PTR [rip+0x1935f8b]        # 3b0e758 <vtable for GameCore::AI::VictoryStrategy+0xec118>
    0x21d87cd: add    rax,0x10
    0x21d87d1: mov    QWORD PTR [rbx],rax
    0x21d87d4: lea    rdi,[rbx+0x28]
    0x21d87d8: xor    esi,esi
    0x21d87da: mov    QWORD PTR [rsp+0x20],rdi
    0x21d87df: call   1f18c60 <GameCore::ParentPtr<GameCore::Player::Instance>::ParentPtr(GameCore::Player::Instance*)@plt>
    0x21d87e4: lea    r14,[rbx+0x30]
    0x21d87e8: mov    rdi,r14
    0x21d87eb: call   1eb0050 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x21d87f0: lea    rbp,[rbx+0x48]
    0x21d87f4: mov    rdi,rbp
    0x21d87f7: mov    QWORD PTR [rsp+0x18],r14
    0x21d87fc: call   1eb0050 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x21d8801: lea    r13,[rbx+0x60]
    0x21d8805: mov    rdi,r13
    0x21d8808: mov    QWORD PTR [rsp+0x10],rbp
    0x21d880d: call   1eb0050 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x21d8812: lea    rbp,[rbx+0x78]
    0x21d8816: mov    rdi,rbp
    0x21d8819: call   1eb0050 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x21d881e: lea    r14,[rbx+0x90]
    0x21d8825: mov    rdi,r14
    0x21d8828: call   1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x21d882d: lea    r15,[rbx+0xa8]
    0x21d8834: mov    rdi,r15
    0x21d8837: call   1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x21d883c: lea    r12,[rbx+0xc0]
    0x21d8843: mov    rdi,r12
    0x21d8846: call   1eb6ee0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x21d884b: lea    rdi,[rbx+0xd8]
    0x21d8852: call   1eb6ee0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x21d8857: add    rsp,0x28
    0x21d885b: pop    rbx
    0x21d885c: pop    r12
    0x21d885e: pop    r13
    0x21d8860: pop    r14
    0x21d8862: pop    r15
    0x21d8864: pop    rbp
    0x21d8865: ret
    0x21d8866: mov    QWORD PTR [rsp+0x8],rax
    0x21d886b: mov    rdi,r12
    0x21d886e: call   1e5dea0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21d8873: jmp    21d887a
    0x21d8875: mov    QWORD PTR [rsp+0x8],rax
    0x21d887a: mov    rdi,r15
    0x21d887d: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21d8882: jmp    21d8889
    0x21d8884: mov    QWORD PTR [rsp+0x8],rax
    0x21d8889: mov    rdi,r14
    0x21d888c: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21d8891: jmp    21d8898
    0x21d8893: mov    QWORD PTR [rsp+0x8],rax
    0x21d8898: mov    rdi,rbp
    0x21d889b: call   1f422f0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21d88a0: jmp    21d88a7
    0x21d88a2: mov    QWORD PTR [rsp+0x8],rax
    0x21d88a7: mov    rdi,r13
    0x21d88aa: call   1f422f0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21d88af: mov    rdi,QWORD PTR [rsp+0x10]
    0x21d88b4: call   1f422f0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21d88b9: mov    rdi,QWORD PTR [rsp+0x18]
    0x21d88be: call   1f422f0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21d88c3: mov    rdi,QWORD PTR [rsp+0x20]
    0x21d88c8: call   1fb8200 <GameCore::ParentPtr<GameCore::Player::Instance>::~ParentPtr()@plt>
    0x21d88cd: mov    rdi,rbx
    0x21d88d0: call   1e147b0 <Platform::Job::~Job()@plt>
    0x21d88d5: mov    rdi,QWORD PTR [rsp+0x8]
    0x21d88da: call   1f76d40 <_Unwind_Resume@plt>
    0x21d88df: mov    QWORD PTR [rsp+0x8],rax
    0x21d88e4: jmp    21d88af
    0x21d88e6: mov    QWORD PTR [rsp+0x8],rax
    0x21d88eb: jmp    21d88b9
    0x21d88ed: mov    QWORD PTR [rsp+0x8],rax
    0x21d88f2: jmp    21d88c3
    */
    throw "TODO: reconstruct 0x21d87b0";
}
// XP2 pending 0x21d8900
GameCore::AI::VictoryStrategy::~VictoryStrategy() {
    /* XP2 assembly
    0x21d8900: push   rbx
    0x21d8901: mov    rbx,rdi
    0x21d8904: mov    rax,QWORD PTR [rip+0x1935e4d]        # 3b0e758 <vtable for GameCore::AI::VictoryStrategy+0xec118>
    0x21d890b: add    rax,0x10
    0x21d890f: mov    QWORD PTR [rbx],rax
    0x21d8912: lea    rdi,[rbx+0xd8]
    0x21d8919: call   1e5dea0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21d891e: lea    rdi,[rbx+0xc0]
    0x21d8925: call   1e5dea0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21d892a: lea    rdi,[rbx+0xa8]
    0x21d8931: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21d8936: lea    rdi,[rbx+0x90]
    0x21d893d: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21d8942: lea    rdi,[rbx+0x78]
    0x21d8946: call   1f422f0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21d894b: lea    rdi,[rbx+0x60]
    0x21d894f: call   1f422f0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21d8954: lea    rdi,[rbx+0x48]
    0x21d8958: call   1f422f0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21d895d: lea    rdi,[rbx+0x30]
    0x21d8961: call   1f422f0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21d8966: lea    rdi,[rbx+0x28]
    0x21d896a: call   1fb8200 <GameCore::ParentPtr<GameCore::Player::Instance>::~ParentPtr()@plt>
    0x21d896f: mov    rdi,rbx
    0x21d8972: pop    rbx
    0x21d8973: jmp    1e147b0 <Platform::Job::~Job()@plt>
    */
    throw "TODO: reconstruct 0x21d8900";
}
// XP2 pending 0x21d8980
GameCore::AI::VictoryStrategy::~VictoryStrategy() {
    /* XP2 assembly
    0x21d8980: push   rbx
    0x21d8981: mov    rbx,rdi
    0x21d8984: call   1e93970 <GameCore::AI::VictoryStrategy::~VictoryStrategy()@plt>
    0x21d8989: mov    rdi,rbx
    0x21d898c: pop    rbx
    0x21d898d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x21d8980";
}
// XP2 pending 0x21d89a0
void GameCore::AI::VictoryStrategy::Initialize(GameCore::Player::Instance * player) {
    /* XP2 assembly
    0x21d89a0: push   r15
    0x21d89a2: push   r14
    0x21d89a4: push   rbx
    0x21d89a5: sub    rsp,0x10
    0x21d89a9: mov    r15,rdi
    0x21d89ac: lea    r14,[rsp+0x8]
    0x21d89b1: mov    rdi,r14
    0x21d89b4: call   1f18c60 <GameCore::ParentPtr<GameCore::Player::Instance>::ParentPtr(GameCore::Player::Instance*)@plt>
    0x21d89b9: lea    rbx,[r15+0x28]
    0x21d89bd: mov    rdi,rbx
    0x21d89c0: mov    rsi,r14
    0x21d89c3: call   1efe620 <GameCore::ParentPtr<GameCore::Player::Instance>::operator=(GameCore::ParentPtr<GameCore::Player::Instance> const&)@plt>
    0x21d89c8: mov    rdi,r14
    0x21d89cb: call   1fb8200 <GameCore::ParentPtr<GameCore::Player::Instance>::~ParentPtr()@plt>
    0x21d89d0: mov    rdi,rbx
    0x21d89d3: call   1e2ed00 <GameCore::ParentPtr<GameCore::Player::Instance>::edit()@plt>
    0x21d89d8: mov    rdi,r15
    0x21d89db: mov    rsi,rax
    0x21d89de: call   1eb4260 <GameCore::AI::VictoryStrategy::InitializeLists(GameCore::Player::Instance const*)@plt>
    0x21d89e3: add    rsp,0x10
    0x21d89e7: pop    rbx
    0x21d89e8: pop    r14
    0x21d89ea: pop    r15
    0x21d89ec: ret
    */
    throw "TODO: reconstruct 0x21d89a0";
}
// XP2 pending 0x21d9e40
void GameCore::AI::VictoryStrategy::AddPlayerAgenda(GameCore::AgendaTypes agenda) {
    /* XP2 assembly
    0x21d9e40: push   rbp
    0x21d9e41: push   r15
    0x21d9e43: push   r14
    0x21d9e45: push   rbx
    0x21d9e46: push   rax
    0x21d9e47: mov    r14d,esi
    0x21d9e4a: mov    rbx,rdi
    0x21d9e4d: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x21d9e52: mov    rdi,rax
    0x21d9e55: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x21d9e5a: mov    rdi,rax
    0x21d9e5d: call   1f320f0 <GameCore::AI::GlobalAi::GetVictoryStrategyHandler()@plt>
    0x21d9e62: mov    rbp,rax
    0x21d9e65: lea    r15,[rbx+0xa8]
    0x21d9e6c: add    rbx,0x28
    0x21d9e70: mov    rdi,rbx
    0x21d9e73: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x21d9e78: mov    rdi,rax
    0x21d9e7b: call   1ec16c0 <GameCore::Player::Instance::GetHandicap() const@plt>
    0x21d9e80: mov    rdi,rbp
    0x21d9e83: mov    rsi,r15
    0x21d9e86: mov    edx,r14d
    0x21d9e89: mov    ecx,eax
    0x21d9e8b: add    rsp,0x8
    0x21d9e8f: pop    rbx
    0x21d9e90: pop    r14
    0x21d9e92: pop    r15
    0x21d9e94: pop    rbp
    0x21d9e95: jmp    1ee0eb0 <GameCore::AI::Lists::Handler<int>::ExecuteAgendaQuery(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&, GameCore::AgendaTypes, GameCore::HandicapTypes)@plt>
    */
    throw "TODO: reconstruct 0x21d9e40";
}
// XP2 pending 0x21d89f0
void GameCore::AI::VictoryStrategy::InitializePostLoad() {
    /* XP2 assembly
    0x21d89f0: push   r15
    0x21d89f2: push   r14
    0x21d89f4: push   r12
    0x21d89f6: push   rbx
    0x21d89f7: push   rax
    0x21d89f8: mov    r14,rdi
    0x21d89fb: call   1e610c0 <GameCore::Definitions::GetStrategyDefinitions()@plt>
    0x21d8a00: mov    r12,rax
    0x21d8a03: mov    rdi,r12
    0x21d8a06: call   1f21530 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy>::GetCount() const@plt>
    0x21d8a0b: test   eax,eax
    0x21d8a0d: je     21d8a5a
    0x21d8a0f: lea    r15,[r14+0x30]
    0x21d8a13: xor    ebx,ebx
    0x21d8a15: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21d8a20: mov    rdi,r15
    0x21d8a23: mov    rsi,rbx
    0x21d8a26: call   1ef4180 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x21d8a2b: cmp    BYTE PTR [rax],0x0
    0x21d8a2e: je     21d8a47
    0x21d8a30: mov    rdi,r12
    0x21d8a33: mov    esi,ebx
    0x21d8a35: call   1eb8f10 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy>::At(unsigned int) const@plt>
    0x21d8a3a: xor    edx,edx
    0x21d8a3c: mov    rdi,r14
    0x21d8a3f: mov    rsi,rax
    0x21d8a42: call   1f46a10 <GameCore::AI::VictoryStrategy::StartStrategy(GameCore::Definition::Strategy const&, bool)@plt>
    0x21d8a47: add    rbx,0x1
    0x21d8a4b: mov    rdi,r12
    0x21d8a4e: call   1f21530 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy>::GetCount() const@plt>
    0x21d8a53: mov    eax,eax
    0x21d8a55: cmp    rbx,rax
    0x21d8a58: jb     21d8a20
    0x21d8a5a: add    rsp,0x8
    0x21d8a5e: pop    rbx
    0x21d8a5f: pop    r12
    0x21d8a61: pop    r14
    0x21d8a63: pop    r15
    0x21d8a65: ret
    */
    throw "TODO: reconstruct 0x21d89f0";
}
// XP2 pending 0x21d8f90
void GameCore::AI::VictoryStrategy::Uninitialize() {
    /* XP2 assembly
    0x21d8f90: push   rbx
    0x21d8f91: mov    rbx,rdi
    0x21d8f94: lea    rdi,[rbx+0x30]
    0x21d8f98: call   1e1d4e0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x21d8f9d: lea    rdi,[rbx+0x48]
    0x21d8fa1: call   1e1d4e0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x21d8fa6: lea    rdi,[rbx+0x90]
    0x21d8fad: call   1e730f0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x21d8fb2: lea    rdi,[rbx+0xc0]
    0x21d8fb9: call   1f5e730 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x21d8fbe: add    rbx,0xd8
    0x21d8fc5: mov    rdi,rbx
    0x21d8fc8: pop    rbx
    0x21d8fc9: jmp    1f5e730 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    */
    throw "TODO: reconstruct 0x21d8f90";
}
// XP2 pending 0x21279a0
void GameCore::AI::VictoryStrategy::BeginTurn() {
    /* XP2 assembly
    0x21279a0: mov    BYTE PTR [rdi+0xf0],0x0
    0x21279a7: ret
    */
    throw "TODO: reconstruct 0x21279a0";
}
// XP2 pending 0x21d8fd0
void GameCore::AI::VictoryStrategy::DoTurnActivate() {
    /* XP2 assembly
    0x21d8fd0: push   rbp
    0x21d8fd1: push   r15
    0x21d8fd3: push   r14
    0x21d8fd5: push   r13
    0x21d8fd7: push   r12
    0x21d8fd9: push   rbx
    0x21d8fda: sub    rsp,0x18
    0x21d8fde: mov    r14,rdi
    0x21d8fe1: call   1e610c0 <GameCore::Definitions::GetStrategyDefinitions()@plt>
    0x21d8fe6: mov    r13,rax
    0x21d8fe9: mov    rdi,r13
    0x21d8fec: call   1f21530 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy>::GetCount() const@plt>
    0x21d8ff1: test   eax,eax
    0x21d8ff3: je     21d90f1
    0x21d8ff9: lea    rbp,[r14+0x78]
    0x21d8ffd: lea    r15,[r14+0x30]
    0x21d9001: lea    rax,[r14+0x60]
    0x21d9005: mov    QWORD PTR [rsp+0x10],rax
    0x21d900a: xor    ebx,ebx
    0x21d900c: nop    DWORD PTR [rax+0x0]
    0x21d9010: mov    rdi,r13
    0x21d9013: mov    esi,ebx
    0x21d9015: call   1eb8f10 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy>::At(unsigned int) const@plt>
    0x21d901a: mov    rdi,rax
    0x21d901d: call   1f01cb0 <GameCore::Definition::Strategy::GetVictoryReference() const@plt>
    0x21d9022: test   rax,rax
    0x21d9025: je     21d9059
    0x21d9027: mov    rdi,rbp
    0x21d902a: mov    rsi,rbx
    0x21d902d: call   1ef4180 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x21d9032: cmp    BYTE PTR [rax],0x0
    0x21d9035: je     21d9059
    0x21d9037: mov    rdi,r15
    0x21d903a: mov    rsi,rbx
    0x21d903d: call   1ef4180 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x21d9042: cmp    BYTE PTR [rax],0x0
    0x21d9045: jne    21d9071
    0x21d9047: mov    rdi,QWORD PTR [rsp+0x10]
    0x21d904c: mov    rsi,rbx
    0x21d904f: call   1ef4180 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x21d9054: cmp    BYTE PTR [rax],0x0
    0x21d9057: jne    21d9071
    0x21d9059: add    rbx,0x1
    0x21d905d: mov    rdi,r13
    0x21d9060: call   1f21530 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy>::GetCount() const@plt>
    0x21d9065: mov    eax,eax
    0x21d9067: cmp    rbx,rax
    0x21d906a: jb     21d9010
    0x21d906c: jmp    21d90f1
    0x21d9071: mov    rdi,r13
    0x21d9074: call   1f21530 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy>::GetCount() const@plt>
    0x21d9079: test   eax,eax
    0x21d907b: je     21d90f1
    0x21d907d: xor    ebp,ebp
    0x21d907f: mov    DWORD PTR [rsp+0xc],0x0
    0x21d9087: nop    WORD PTR [rax+rax*1+0x0]
    0x21d9090: mov    rdi,r13
    0x21d9093: mov    esi,ebp
    0x21d9095: call   1eb8f10 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy>::At(unsigned int) const@plt>
    0x21d909a: mov    rdi,rax
    0x21d909d: call   1f01cb0 <GameCore::Definition::Strategy::GetVictoryReference() const@plt>
    0x21d90a2: cmp    rbx,rbp
    0x21d90a5: je     21d90dc
    0x21d90a7: test   rax,rax
    0x21d90aa: je     21d90dc
    0x21d90ac: mov    r12,r14
    0x21d90af: mov    rdi,r15
    0x21d90b2: mov    rsi,rbp
    0x21d90b5: call   1ef4180 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x21d90ba: movzx  r14d,BYTE PTR [rax]
    0x21d90be: mov    rdi,QWORD PTR [rsp+0x10]
    0x21d90c3: mov    rsi,rbp
    0x21d90c6: call   1ef4180 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x21d90cb: test   r14b,r14b
    0x21d90ce: je     21d90d6
    0x21d90d0: mov    cl,0x1
    0x21d90d2: mov    DWORD PTR [rsp+0xc],ecx
    0x21d90d6: mov    BYTE PTR [rax],r14b
    0x21d90d9: mov    r14,r12
    0x21d90dc: add    rbp,0x1
    0x21d90e0: mov    rdi,r13
    0x21d90e3: call   1f21530 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy>::GetCount() const@plt>
    0x21d90e8: mov    eax,eax
    0x21d90ea: cmp    rbp,rax
    0x21d90ed: jb     21d9090
    0x21d90ef: jmp    21d90f9
    0x21d90f1: mov    DWORD PTR [rsp+0xc],0x0
    0x21d90f9: mov    rdi,r13
    0x21d90fc: call   1f21530 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy>::GetCount() const@plt>
    0x21d9101: test   eax,eax
    0x21d9103: je     21d91e7
    0x21d9109: lea    r15,[r14+0x60]
    0x21d910d: lea    rbx,[r14+0x30]
    0x21d9111: lea    r12,[r14+0x48]
    0x21d9115: xor    ebp,ebp
    0x21d9117: nop    WORD PTR [rax+rax*1+0x0]
    0x21d9120: mov    rdi,r15
    0x21d9123: mov    rsi,rbp
    0x21d9126: call   1ef4180 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x21d912b: cmp    BYTE PTR [rax],0x0
    0x21d912e: je     21d91d0
    0x21d9134: mov    rdi,rbx
    0x21d9137: mov    rsi,rbp
    0x21d913a: call   1ef4180 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x21d913f: cmp    BYTE PTR [rax],0x0
    0x21d9142: je     21d9180
    0x21d9144: mov    rdi,r13
    0x21d9147: mov    esi,ebp
    0x21d9149: call   1eb8f10 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy>::At(unsigned int) const@plt>
    0x21d914e: test   rax,rax
    0x21d9151: je     21d916d
    0x21d9153: mov    rdi,r13
    0x21d9156: mov    esi,ebp
    0x21d9158: call   1eb8f10 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy>::At(unsigned int) const@plt>
    0x21d915d: mov    edx,0x1
    0x21d9162: mov    rdi,r14
    0x21d9165: mov    rsi,rax
    0x21d9168: call   1ec3af0 <GameCore::AI::VictoryStrategy::EndStrategy(GameCore::Definition::Strategy const&, bool)@plt>
    0x21d916d: mov    rdi,rbx
    0x21d9170: mov    rsi,rbp
    0x21d9173: call   1ef4180 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x21d9178: mov    BYTE PTR [rax],0x0
    0x21d917b: jmp    21d91d0
    0x21d917d: nop    DWORD PTR [rax]
    0x21d9180: mov    rdi,r12
    0x21d9183: mov    rsi,rbp
    0x21d9186: call   1ef4180 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x21d918b: cmp    BYTE PTR [rax],0x0
    0x21d918e: jne    21d91d0
    0x21d9190: mov    rdi,r13
    0x21d9193: mov    esi,ebp
    0x21d9195: call   1eb8f10 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy>::At(unsigned int) const@plt>
    0x21d919a: test   rax,rax
    0x21d919d: je     21d91b9
    0x21d919f: mov    rdi,r13
    0x21d91a2: mov    esi,ebp
    0x21d91a4: call   1eb8f10 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy>::At(unsigned int) const@plt>
    0x21d91a9: mov    edx,0x1
    0x21d91ae: mov    rdi,r14
    0x21d91b1: mov    rsi,rax
    0x21d91b4: call   1f46a10 <GameCore::AI::VictoryStrategy::StartStrategy(GameCore::Definition::Strategy const&, bool)@plt>
    0x21d91b9: mov    rdi,rbx
    0x21d91bc: mov    rsi,rbp
    0x21d91bf: call   1ef4180 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x21d91c4: mov    BYTE PTR [rax],0x1
    0x21d91c7: nop    WORD PTR [rax+rax*1+0x0]
    0x21d91d0: add    rbp,0x1
    0x21d91d4: mov    rdi,r13
    0x21d91d7: call   1f21530 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy>::GetCount() const@plt>
    0x21d91dc: mov    eax,eax
    0x21d91de: cmp    rbp,rax
    0x21d91e1: jb     21d9120
    0x21d91e7: mov    eax,DWORD PTR [rsp+0xc]
    0x21d91eb: and    al,0x1
    0x21d91ed: movzx  esi,al
    0x21d91f0: mov    rdi,r14
    0x21d91f3: add    rsp,0x18
    0x21d91f7: pop    rbx
    0x21d91f8: pop    r12
    0x21d91fa: pop    r13
    0x21d91fc: pop    r14
    0x21d91fe: pop    r15
    0x21d9200: pop    rbp
    0x21d9201: jmp    1facd50 <GameCore::AI::VictoryStrategy::LogVictories(bool) const@plt>
    */
    throw "TODO: reconstruct 0x21d8fd0";
}
// XP2 pending 0x21d9960
void GameCore::AI::VictoryStrategy::Execute(const uint32 nThreadID) {
    /* XP2 assembly
    0x21d9960: push   rbp
    0x21d9961: push   r15
    0x21d9963: push   r14
    0x21d9965: push   r13
    0x21d9967: push   r12
    0x21d9969: push   rbx
    0x21d996a: sub    rsp,0x78
    0x21d996e: mov    r14,rdi
    0x21d9971: call   1e610c0 <GameCore::Definitions::GetStrategyDefinitions()@plt>
    0x21d9976: mov    r12,rax
    0x21d9979: lea    rbp,[r14+0x60]
    0x21d997d: mov    rdi,rbp
    0x21d9980: call   1ea1790 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x21d9985: mov    rbx,rax
    0x21d9988: mov    r15,rbp
    0x21d998b: mov    rdi,rbp
    0x21d998e: call   1f56fb0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x21d9993: mov    rcx,rax
    0x21d9996: sub    rcx,rbx
    0x21d9999: test   rcx,rcx
    0x21d999c: jle    21d99c8
    0x21d999e: lea    rcx,[rbx-0x1]
    0x21d99a2: sub    rcx,rax
    0x21d99a5: cmp    rcx,0xfffffffffffffffd
    0x21d99a9: mov    rdx,0xfffffffffffffffe
    0x21d99b0: cmovg  rdx,rcx
    0x21d99b4: add    rdx,rax
    0x21d99b7: add    rdx,0x2
    0x21d99bb: sub    rdx,rbx
    0x21d99be: xor    esi,esi
    0x21d99c0: mov    rdi,rbx
    0x21d99c3: call   1f59c70 <memset@plt>
    0x21d99c8: mov    QWORD PTR [rsp+0x38],r14
    0x21d99cd: lea    rbx,[r14+0x78]
    0x21d99d1: mov    rdi,rbx
    0x21d99d4: call   1ea1790 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x21d99d9: mov    r14,rax
    0x21d99dc: mov    QWORD PTR [rsp+0x58],rbx
    0x21d99e1: mov    rdi,rbx
    0x21d99e4: call   1f56fb0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x21d99e9: mov    rcx,rax
    0x21d99ec: sub    rcx,r14
    0x21d99ef: test   rcx,rcx
    0x21d99f2: jle    21d9a1e
    0x21d99f4: lea    rcx,[r14-0x1]
    0x21d99f8: sub    rcx,rax
    0x21d99fb: cmp    rcx,0xfffffffffffffffd
    0x21d99ff: mov    rdx,0xfffffffffffffffe
    0x21d9a06: cmovg  rdx,rcx
    0x21d9a0a: add    rdx,rax
    0x21d9a0d: add    rdx,0x2
    0x21d9a11: sub    rdx,r14
    0x21d9a14: xor    esi,esi
    0x21d9a16: mov    rdi,r14
    0x21d9a19: call   1f59c70 <memset@plt>
    0x21d9a1e: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x21d9a23: mov    rdi,rax
    0x21d9a26: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x21d9a2b: mov    rdi,rax
    0x21d9a2e: call   1edfc80 <GameCore::AI::GlobalAi::GetVictorySupport()@plt>
    0x21d9a33: mov    QWORD PTR [rsp+0x68],rax
    0x21d9a38: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x21d9a3d: mov    rdi,rax
    0x21d9a40: call   1e724c0 <GameCore::Game::Instance::GetVictoryManager()@plt>
    0x21d9a45: mov    r13,rax
    0x21d9a48: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x21d9a4d: mov    rdi,rax
    0x21d9a50: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x21d9a55: mov    DWORD PTR [rsp+0x2c],eax
    0x21d9a59: mov    rdi,r12
    0x21d9a5c: call   1f21530 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy>::GetCount() const@plt>
    0x21d9a61: test   eax,eax
    0x21d9a63: mov    r14,r15
    0x21d9a66: je     21d9d86
    0x21d9a6c: mov    rax,QWORD PTR [rsp+0x38]
    0x21d9a71: lea    rbx,[rax+0x48]
    0x21d9a75: lea    rcx,[rax+0xa8]
    0x21d9a7c: mov    QWORD PTR [rsp+0x48],rcx
    0x21d9a81: lea    rcx,[rax+0x28]
    0x21d9a85: mov    QWORD PTR [rsp+0x60],rcx
    0x21d9a8a: lea    rcx,[rax+0x30]
    0x21d9a8e: mov    QWORD PTR [rsp+0x30],rcx
    0x21d9a93: lea    rax,[rax+0x90]
    0x21d9a9a: mov    QWORD PTR [rsp+0x50],rax
    0x21d9a9f: xor    r15d,r15d
    0x21d9aa2: mov    QWORD PTR [rsp+0x40],r12
    0x21d9aa7: mov    QWORD PTR [rsp+0x18],r14
    0x21d9aac: mov    QWORD PTR [rsp+0x20],r13
    0x21d9ab1: mov    QWORD PTR [rsp+0x10],rbx
    0x21d9ab6: jmp    21d9cd0
    0x21d9abb: mov    rdi,rbp
    0x21d9abe: call   1edc5c0 <GameCore::Definition::Strategy::GetConditionCollection() const@plt>
    0x21d9ac3: mov    rbx,rax
    0x21d9ac6: mov    rdi,rbx
    0x21d9ac9: call   1fb6ed0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StrategyCondition>::begin() const@plt>
    0x21d9ace: mov    r13,rax
    0x21d9ad1: mov    rdi,rbx
    0x21d9ad4: call   1f8e790 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StrategyCondition>::end() const@plt>
    0x21d9ad9: mov    QWORD PTR [rsp+0x70],rax
    0x21d9ade: cmp    r13,rax
    0x21d9ae1: je     21d9bc6
    0x21d9ae7: mov    DWORD PTR [rsp+0xc],0x0
    0x21d9aef: mov    DWORD PTR [rsp+0x8],0x0
    0x21d9af7: nop    WORD PTR [rax+rax*1+0x0]
    0x21d9b00: mov    rdi,QWORD PTR [r13+0x0]
    0x21d9b04: test   rdi,rdi
    0x21d9b07: je     21d9bb5
    0x21d9b0d: mov    rbx,rbp
    0x21d9b10: call   1e6e480 <GameCore::Definition::StrategyCondition::GetConditionFunctionHash() const@plt>
    0x21d9b15: mov    ebp,eax
    0x21d9b17: mov    rdi,QWORD PTR [rsp+0x60]
    0x21d9b1c: call   1f374d0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator*()@plt>
    0x21d9b21: mov    r14,rax
    0x21d9b24: mov    rdi,QWORD PTR [r13+0x0]
    0x21d9b28: call   1e53950 <GameCore::Definition::StrategyCondition::GetThresholdValue() const@plt>
    0x21d9b2d: mov    r12d,eax
    0x21d9b30: mov    rdi,QWORD PTR [r13+0x0]
    0x21d9b34: call   1e09520 <GameCore::Definition::StrategyCondition::GetStringValue() const@plt>
    0x21d9b39: mov    rdi,QWORD PTR [rsp+0x68]
    0x21d9b3e: mov    esi,ebp
    0x21d9b40: mov    rdx,r14
    0x21d9b43: mov    ecx,r12d
    0x21d9b46: mov    r8,rax
    0x21d9b49: call   1f99ea0 <GameCore::AI::VictorySupportFunctions::MeetsCondition(unsigned int, GameCore::Player::Instance const&, int, char const*)@plt>
    0x21d9b4e: test   al,al
    0x21d9b50: je     21d9b80
    0x21d9b52: mov    rdi,QWORD PTR [r13+0x0]
    0x21d9b56: call   1f53280 <GameCore::Definition::StrategyCondition::IsExclusive() const@plt>
    0x21d9b5b: test   al,al
    0x21d9b5d: je     21d9b85
    0x21d9b5f: mov    rdi,QWORD PTR [rsp+0x58]
    0x21d9b64: mov    rsi,r15
    0x21d9b67: call   1ef4180 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x21d9b6c: mov    BYTE PTR [rax],0x1
    0x21d9b6f: jmp    21d9b8a
    0x21d9b71: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21d9b80: mov    rbp,rbx
    0x21d9b83: jmp    21d9bb5
    0x21d9b85: add    DWORD PTR [rsp+0x8],0x1
    0x21d9b8a: mov    rbp,rbx
    0x21d9b8d: mov    rdi,QWORD PTR [r13+0x0]
    0x21d9b91: call   1eb8d50 <GameCore::Definition::StrategyCondition::IsDisqualifier() const@plt>
    0x21d9b96: test   al,al
    0x21d9b98: jne    21d9be4
    0x21d9b9a: mov    rdi,QWORD PTR [r13+0x0]
    0x21d9b9e: call   1f80440 <GameCore::Definition::StrategyCondition::IsForbidden() const@plt>
    0x21d9ba3: mov    cl,0x1
    0x21d9ba5: test   al,al
    0x21d9ba7: jne    21d9baf
    0x21d9ba9: mov    eax,DWORD PTR [rsp+0xc]
    0x21d9bad: mov    ecx,eax
    0x21d9baf: mov    eax,ecx
    0x21d9bb1: mov    DWORD PTR [rsp+0xc],eax
    0x21d9bb5: add    r13,0x8
    0x21d9bb9: cmp    QWORD PTR [rsp+0x70],r13
    0x21d9bbe: jne    21d9b00
    0x21d9bc4: jmp    21d9c0c
    0x21d9bc6: mov    DWORD PTR [rsp+0x8],0x0
    0x21d9bce: mov    r12,QWORD PTR [rsp+0x40]
    0x21d9bd3: mov    r14,QWORD PTR [rsp+0x18]
    0x21d9bd8: mov    r13,QWORD PTR [rsp+0x20]
    0x21d9bdd: mov    rbx,QWORD PTR [rsp+0x10]
    0x21d9be2: jmp    21d9c36
    0x21d9be4: mov    rdi,QWORD PTR [rsp+0x10]
    0x21d9be9: mov    rsi,r15
    0x21d9bec: call   1ef4180 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x21d9bf1: mov    BYTE PTR [rax],0x1
    0x21d9bf4: mov    rdi,QWORD PTR [rsp+0x18]
    0x21d9bf9: mov    rsi,r15
    0x21d9bfc: call   1ef4180 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x21d9c01: mov    BYTE PTR [rax],0x1
    0x21d9c04: mov    DWORD PTR [rsp+0x8],0xffffffff
    0x21d9c0c: test   BYTE PTR [rsp+0xc],0x1
    0x21d9c11: mov    r12,QWORD PTR [rsp+0x40]
    0x21d9c16: jne    21d9ca0
    0x21d9c1c: cmp    DWORD PTR [rsp+0x8],0x0
    0x21d9c21: mov    r14,QWORD PTR [rsp+0x18]
    0x21d9c26: mov    r13,QWORD PTR [rsp+0x20]
    0x21d9c2b: mov    rbx,QWORD PTR [rsp+0x10]
    0x21d9c30: js     21d9d6f
    0x21d9c36: mov    rdi,QWORD PTR [rsp+0x50]
    0x21d9c3b: mov    rsi,r15
    0x21d9c3e: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x21d9c43: mov    ecx,DWORD PTR [rsp+0x2c]
    0x21d9c47: cmp    ecx,DWORD PTR [rax]
    0x21d9c49: jl     21d9d6f
    0x21d9c4f: mov    rdi,rbp
    0x21d9c52: call   1f1b380 <GameCore::Definition::Strategy::GetNumConditionsNeeded() const@plt>
    0x21d9c57: mov    ebx,eax
    0x21d9c59: mov    rdi,QWORD PTR [rsp+0x48]
    0x21d9c5e: mov    rsi,r15
    0x21d9c61: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x21d9c66: add    ebx,DWORD PTR [rax]
    0x21d9c68: mov    rdi,QWORD PTR [rsp+0x30]
    0x21d9c6d: mov    rsi,r15
    0x21d9c70: call   1ef4180 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x21d9c75: mov    rdi,r14
    0x21d9c78: mov    r14b,BYTE PTR [rax]
    0x21d9c7b: mov    rbp,rdi
    0x21d9c7e: mov    rsi,r15
    0x21d9c81: call   1ef4180 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x21d9c86: cmp    DWORD PTR [rsp+0x8],ebx
    0x21d9c8a: mov    rbx,QWORD PTR [rsp+0x10]
    0x21d9c8f: jl     21d9c95
    0x21d9c91: xor    r14b,0x1
    0x21d9c95: mov    BYTE PTR [rax],r14b
    0x21d9c98: mov    r14,rbp
    0x21d9c9b: jmp    21d9d6f
    0x21d9ca0: mov    rdi,QWORD PTR [rsp+0x30]
    0x21d9ca5: mov    rsi,r15
    0x21d9ca8: call   1ef4180 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x21d9cad: mov    bl,BYTE PTR [rax]
    0x21d9caf: mov    r14,QWORD PTR [rsp+0x18]
    0x21d9cb4: mov    rdi,r14
    0x21d9cb7: mov    rsi,r15
    0x21d9cba: call   1ef4180 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x21d9cbf: mov    BYTE PTR [rax],bl
    0x21d9cc1: mov    r13,QWORD PTR [rsp+0x20]
    0x21d9cc6: mov    rbx,QWORD PTR [rsp+0x10]
    0x21d9ccb: jmp    21d9d6f
    0x21d9cd0: mov    rdi,rbx
    0x21d9cd3: mov    rsi,r15
    0x21d9cd6: call   1ef4180 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x21d9cdb: cmp    BYTE PTR [rax],0x0
    0x21d9cde: jne    21d9d6f
    0x21d9ce4: mov    rdi,r12
    0x21d9ce7: mov    esi,r15d
    0x21d9cea: call   1eb8f10 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy>::At(unsigned int) const@plt>
    0x21d9cef: mov    rbp,rax
    0x21d9cf2: mov    rdi,rbp
    0x21d9cf5: call   1f01cb0 <GameCore::Definition::Strategy::GetVictoryReference() const@plt>
    0x21d9cfa: test   rax,rax
    0x21d9cfd: je     21d9d1d
    0x21d9cff: mov    rdi,rbp
    0x21d9d02: call   1f01cb0 <GameCore::Definition::Strategy::GetVictoryReference() const@plt>
    0x21d9d07: mov    rdi,rax
    0x21d9d0a: call   1f5cc60 <GameCore::Definition::Victory::GetCollectionIndex() const@plt>
    0x21d9d0f: mov    rdi,r13
    0x21d9d12: mov    esi,eax
    0x21d9d14: call   1ef1710 <GameCore::Game::VictoryManager::IsVictoryEnabled(GameCore::VictoryTypes) const@plt>
    0x21d9d19: test   al,al
    0x21d9d1b: je     21d9d53
    0x21d9d1d: mov    rdi,rbp
    0x21d9d20: call   1f1b380 <GameCore::Definition::Strategy::GetNumConditionsNeeded() const@plt>
    0x21d9d25: mov    ebx,eax
    0x21d9d27: mov    rdi,QWORD PTR [rsp+0x48]
    0x21d9d2c: mov    rsi,r15
    0x21d9d2f: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x21d9d34: add    ebx,DWORD PTR [rax]
    0x21d9d36: mov    rdi,rbp
    0x21d9d39: call   1edc5c0 <GameCore::Definition::Strategy::GetConditionCollection() const@plt>
    0x21d9d3e: mov    rdi,rax
    0x21d9d41: call   1e61fe0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StrategyCondition>::GetCount() const@plt>
    0x21d9d46: cmp    ebx,eax
    0x21d9d48: jle    21d9abb
    0x21d9d4e: mov    rbx,QWORD PTR [rsp+0x10]
    0x21d9d53: mov    rdi,rbx
    0x21d9d56: mov    rsi,r15
    0x21d9d59: call   1ef4180 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x21d9d5e: mov    BYTE PTR [rax],0x1
    0x21d9d61: mov    rdi,r14
    0x21d9d64: mov    rsi,r15
    0x21d9d67: call   1ef4180 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x21d9d6c: mov    BYTE PTR [rax],0x1
    0x21d9d6f: add    r15,0x1
    0x21d9d73: mov    rdi,r12
    0x21d9d76: call   1f21530 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy>::GetCount() const@plt>
    0x21d9d7b: mov    eax,eax
    0x21d9d7d: cmp    r15,rax
    0x21d9d80: jb     21d9cd0
    0x21d9d86: mov    rax,QWORD PTR [rsp+0x38]
    0x21d9d8b: mov    BYTE PTR [rax+0xf0],0x1
    0x21d9d92: add    rsp,0x78
    0x21d9d96: pop    rbx
    0x21d9d97: pop    r12
    0x21d9d99: pop    r13
    0x21d9d9b: pop    r14
    0x21d9d9d: pop    r15
    0x21d9d9f: pop    rbp
    0x21d9da0: ret
    */
    throw "TODO: reconstruct 0x21d9960";
}
// XP2 pending 0x2127c80
GameCore::FixedPoint GameCore::AI::VictoryStrategy::PseudoYieldBonus(GameCore::PseudoYieldTypes yield) const {
    /* XP2 assembly
    0x2127c80: push   rbx
    0x2127c81: mov    rbx,rdi
    0x2127c84: lea    rdi,[rsi+0xc0]
    0x2127c8b: movsxd rsi,edx
    0x2127c8e: call   1f70790 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x2127c93: mov    rdi,rbx
    0x2127c96: mov    rsi,rax
    0x2127c99: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2127c9e: mov    rax,rbx
    0x2127ca1: pop    rbx
    0x2127ca2: ret
    */
    throw "TODO: reconstruct 0x2127c80";
}
// XP2 pending 0x2127f40
GameCore::FixedPoint GameCore::AI::VictoryStrategy::YieldBonus(GameCore::YieldTypes yield) const {
    /* XP2 assembly
    0x2127f40: push   rbx
    0x2127f41: mov    rbx,rdi
    0x2127f44: lea    rdi,[rsi+0xd8]
    0x2127f4b: movsxd rsi,edx
    0x2127f4e: call   1f70790 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x2127f53: mov    rdi,rbx
    0x2127f56: mov    rsi,rax
    0x2127f59: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2127f5e: mov    rax,rbx
    0x2127f61: pop    rbx
    0x2127f62: ret
    */
    throw "TODO: reconstruct 0x2127f40";
}
// XP2 pending 0x21d9ea0
bool GameCore::AI::VictoryStrategy::IsPursuingStrategy(int iStrategyIndex) const {
    /* XP2 assembly
    0x21d9ea0: push   rbp
    0x21d9ea1: push   rbx
    0x21d9ea2: push   rax
    0x21d9ea3: mov    ebp,esi
    0x21d9ea5: mov    rbx,rdi
    0x21d9ea8: call   1e610c0 <GameCore::Definitions::GetStrategyDefinitions()@plt>
    0x21d9ead: test   ebp,ebp
    0x21d9eaf: js     21d9ed4
    0x21d9eb1: mov    rdi,rax
    0x21d9eb4: call   1f21530 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy>::GetCount() const@plt>
    0x21d9eb9: cmp    eax,ebp
    0x21d9ebb: jle    21d9ed4
    0x21d9ebd: add    rbx,0x30
    0x21d9ec1: movsxd rsi,ebp
    0x21d9ec4: mov    rdi,rbx
    0x21d9ec7: call   1e68000 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x21d9ecc: cmp    BYTE PTR [rax],0x0
    0x21d9ecf: setne  al
    0x21d9ed2: jmp    21d9ed6
    0x21d9ed4: xor    eax,eax
    0x21d9ed6: add    rsp,0x8
    0x21d9eda: pop    rbx
    0x21d9edb: pop    rbp
    0x21d9edc: ret
    */
    throw "TODO: reconstruct 0x21d9ea0";
}
// XP2 pending 0x21d8620
AutoVariableString GameCore::AI::VictoryStrategy::toString() const {
    /* XP2 assembly
    0x21d8620: push   r15
    0x21d8622: push   r14
    0x21d8624: push   r12
    0x21d8626: push   rbx
    0x21d8627: sub    rsp,0x18
    0x21d862b: mov    r14,rsi
    0x21d862e: mov    rbx,rdi
    0x21d8631: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x21d8636: mov    esi,0x80
    0x21d863b: mov    rdi,rbx
    0x21d863e: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x21d8643: lea    rsi,[rip+0xd8018d]        # 2f587d7 <Serialization::CurrentVersion+0x87b>
    0x21d864a: xor    eax,eax
    0x21d864c: mov    rdi,rbx
    0x21d864f: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x21d8654: lea    r15,[r14+0x28]
    0x21d8658: lea    r12,[rsp+0x10]
    0x21d865d: xor    esi,esi
    0x21d865f: mov    rdi,r12
    0x21d8662: call   1f18c60 <GameCore::ParentPtr<GameCore::Player::Instance>::ParentPtr(GameCore::Player::Instance*)@plt>
    0x21d8667: mov    rdi,r15
    0x21d866a: mov    rsi,r12
    0x21d866d: call   1e12e40 <GameCore::ParentPtr<GameCore::Player::Instance>::operator!=(GameCore::ParentPtr<GameCore::Player::Instance> const&) const@plt>
    0x21d8672: mov    ecx,eax
    0x21d8674: mov    eax,0xffffffff
    0x21d8679: test   cl,cl
    0x21d867b: je     21d868d
    0x21d867d: mov    rdi,r15
    0x21d8680: call   1f00a90 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->() const@plt>
    0x21d8685: mov    rdi,rax
    0x21d8688: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21d868d: mov    DWORD PTR [rsp+0xc],eax
    0x21d8691: lea    rsi,[rsp+0xc]
    0x21d8696: mov    rdi,rbx
    0x21d8699: call   1ee4e20 <operator<<(AutoVariableString&, GameCore::PlayerTypes const&)@plt>
    0x21d869e: lea    rdi,[rsp+0x10]
    0x21d86a3: call   1fb8200 <GameCore::ParentPtr<GameCore::Player::Instance>::~ParentPtr()@plt>
    0x21d86a8: lea    rsi,[rip+0xc5b807]        # 2e33eb6 <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0xd6>
    0x21d86af: mov    rdi,rbx
    0x21d86b2: call   1f84650 <eastl::basic_string<char, eastl::allocator>::append(char const*)@plt>
    0x21d86b7: lea    rsi,[r14+0x30]
    0x21d86bb: mov    rdi,rbx
    0x21d86be: call   1e039b0 <AutoVariableString& operator<< <bool, Types::LinearAlloc::Default<1u, 0u> >(AutoVariableString&, Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x21d86c3: lea    rsi,[rip+0xc5b7fb]        # 2e33ec5 <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0xe5>
    0x21d86ca: mov    rdi,rbx
    0x21d86cd: call   1f84650 <eastl::basic_string<char, eastl::allocator>::append(char const*)@plt>
    0x21d86d2: lea    rsi,[r14+0x48]
    0x21d86d6: mov    rdi,rbx
    0x21d86d9: call   1e039b0 <AutoVariableString& operator<< <bool, Types::LinearAlloc::Default<1u, 0u> >(AutoVariableString&, Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x21d86de: lea    rsi,[rip+0xc5b7ee]        # 2e33ed3 <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0xf3>
    0x21d86e5: mov    rdi,rbx
    0x21d86e8: call   1f84650 <eastl::basic_string<char, eastl::allocator>::append(char const*)@plt>
    0x21d86ed: lea    rsi,[r14+0x60]
    0x21d86f1: mov    rdi,rbx
    0x21d86f4: call   1e039b0 <AutoVariableString& operator<< <bool, Types::LinearAlloc::Default<1u, 0u> >(AutoVariableString&, Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x21d86f9: lea    rsi,[rip+0xc5b7e7]        # 2e33ee7 <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x107>
    0x21d8700: mov    rdi,rbx
    0x21d8703: call   1f84650 <eastl::basic_string<char, eastl::allocator>::append(char const*)@plt>
    0x21d8708: lea    rsi,[r14+0x90]
    0x21d870f: mov    rdi,rbx
    0x21d8712: call   1e26ee0 <AutoVariableString& operator<< <int, Types::LinearAlloc::Default<1u, 0u> >(AutoVariableString&, Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x21d8717: lea    rsi,[rip+0xc570c5]        # 2e2f7e3 <typeinfo name for GameCore::Message::Slot<GameCore::AI::Research, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::Research*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Research::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0x153>
    0x21d871e: mov    rdi,rbx
    0x21d8721: call   1f84650 <eastl::basic_string<char, eastl::allocator>::append(char const*)@plt>
    0x21d8726: lea    rsi,[r14+0xd8]
    0x21d872d: mov    rdi,rbx
    0x21d8730: call   1e7b150 <AutoVariableString& operator<< <FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >(AutoVariableString&, Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x21d8735: lea    rsi,[rip+0xc5b7bb]        # 2e33ef7 <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x117>
    0x21d873c: mov    rdi,rbx
    0x21d873f: call   1f84650 <eastl::basic_string<char, eastl::allocator>::append(char const*)@plt>
    0x21d8744: lea    rsi,[r14+0xc0]
    0x21d874b: mov    rdi,rbx
    0x21d874e: call   1e7b150 <AutoVariableString& operator<< <FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >(AutoVariableString&, Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x21d8753: lea    rsi,[rip+0xc5b7ae]        # 2e33f08 <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x128>
    0x21d875a: mov    rdi,rbx
    0x21d875d: call   1f84650 <eastl::basic_string<char, eastl::allocator>::append(char const*)@plt>
    0x21d8762: add    r14,0xa8
    0x21d8769: mov    rdi,rbx
    0x21d876c: mov    rsi,r14
    0x21d876f: call   1e26ee0 <AutoVariableString& operator<< <int, Types::LinearAlloc::Default<1u, 0u> >(AutoVariableString&, Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x21d8774: mov    rax,rbx
    0x21d8777: add    rsp,0x18
    0x21d877b: pop    rbx
    0x21d877c: pop    r12
    0x21d877e: pop    r14
    0x21d8780: pop    r15
    0x21d8782: ret
    0x21d8783: mov    r14,rax
    0x21d8786: lea    rdi,[rsp+0x10]
    0x21d878b: call   1fb8200 <GameCore::ParentPtr<GameCore::Player::Instance>::~ParentPtr()@plt>
    0x21d8790: jmp    21d8795
    0x21d8792: mov    r14,rax
    0x21d8795: mov    rdi,rbx
    0x21d8798: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x21d879d: mov    rdi,r14
    0x21d87a0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21d8620";
}
// XP2 pending 0x21d8390
void GameCore::AI::VictoryStrategy::InitializeLists(const GameCore::Player::Instance * player) {
    /* XP2 assembly
    0x21d8390: push   rbp
    0x21d8391: push   r15
    0x21d8393: push   r14
    0x21d8395: push   r13
    0x21d8397: push   r12
    0x21d8399: push   rbx
    0x21d839a: sub    rsp,0x18
    0x21d839e: mov    r15,rsi
    0x21d83a1: mov    r13,rdi
    0x21d83a4: call   1e610c0 <GameCore::Definitions::GetStrategyDefinitions()@plt>
    0x21d83a9: mov    r14,rax
    0x21d83ac: mov    rdi,r15
    0x21d83af: call   1f7cfc0 <GameCore::AI::GlobalAi::HasAiPersonality(GameCore::Player::Instance const*)@plt>
    0x21d83b4: test   al,al
    0x21d83b6: je     21d845c
    0x21d83bc: mov    rdi,r15
    0x21d83bf: call   1f82820 <GameCore::AI::GlobalAi::GetLeaderType(GameCore::Player::Instance const*)@plt>
    0x21d83c4: mov    ebp,eax
    0x21d83c6: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x21d83cb: mov    rdi,rax
    0x21d83ce: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x21d83d3: mov    rdi,rax
    0x21d83d6: call   1f320f0 <GameCore::AI::GlobalAi::GetVictoryStrategyHandler()@plt>
    0x21d83db: cmp    ebp,0xffffffff
    0x21d83de: je     21d8431
    0x21d83e0: mov    QWORD PTR [rsp+0x10],rax
    0x21d83e5: call   1f50f90 <GameCore::Definitions::GetLeaderDefinitions()@plt>
    0x21d83ea: mov    rdi,rax
    0x21d83ed: mov    esi,ebp
    0x21d83ef: call   1f8e8b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>::At(unsigned int) const@plt>
    0x21d83f4: mov    rdi,rax
    0x21d83f7: call   1e61160 <GameCore::Definition::Leader::GetLeaderType() const@plt>
    0x21d83fc: mov    rbx,rax
    0x21d83ff: lea    rbp,[r13+0xa8]
    0x21d8406: mov    rdi,r15
    0x21d8409: call   1f5a0e0 <GameCore::Player::Instance::GetCivilizationType() const@plt>
    0x21d840e: mov    r12d,eax
    0x21d8411: mov    rdi,r15
    0x21d8414: call   1ec16c0 <GameCore::Player::Instance::GetHandicap() const@plt>
    0x21d8419: mov    rdi,QWORD PTR [rsp+0x10]
    0x21d841e: mov    rsi,rbp
    0x21d8421: mov    rdx,rbx
    0x21d8424: mov    ecx,r12d
    0x21d8427: mov    r8d,eax
    0x21d842a: call   1eb4050 <GameCore::AI::Lists::Handler<int>::ExecuteLeaderQuery(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&, char const*, GameCore::CivilizationTypes, GameCore::HandicapTypes)@plt>
    0x21d842f: jmp    21d845c
    0x21d8431: lea    rbp,[r13+0xa8]
    0x21d8438: call   1e610c0 <GameCore::Definitions::GetStrategyDefinitions()@plt>
    0x21d843d: mov    rdi,rax
    0x21d8440: call   1f21530 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy>::GetCount() const@plt>
    0x21d8445: mov    DWORD PTR [rsp+0x8],0x0
    0x21d844d: lea    rdx,[rsp+0x8]
    0x21d8452: mov    rdi,rbp
    0x21d8455: mov    esi,eax
    0x21d8457: call   1ec9630 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, int const&)@plt>
    0x21d845c: lea    rbp,[r13+0x30]
    0x21d8460: mov    rdi,r14
    0x21d8463: call   1f21530 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy>::GetCount() const@plt>
    0x21d8468: mov    BYTE PTR [rsp+0x8],0x0
    0x21d846d: lea    rdx,[rsp+0x8]
    0x21d8472: mov    rdi,rbp
    0x21d8475: mov    esi,eax
    0x21d8477: call   1e30190 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, bool const&)@plt>
    0x21d847c: lea    rbp,[r13+0x48]
    0x21d8480: mov    rdi,r14
    0x21d8483: call   1f21530 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy>::GetCount() const@plt>
    0x21d8488: mov    BYTE PTR [rsp+0x8],0x0
    0x21d848d: lea    rdx,[rsp+0x8]
    0x21d8492: mov    rdi,rbp
    0x21d8495: mov    esi,eax
    0x21d8497: call   1e30190 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, bool const&)@plt>
    0x21d849c: lea    rbp,[r13+0x60]
    0x21d84a0: mov    rdi,r14
    0x21d84a3: call   1f21530 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy>::GetCount() const@plt>
    0x21d84a8: mov    BYTE PTR [rsp+0x8],0x0
    0x21d84ad: lea    rdx,[rsp+0x8]
    0x21d84b2: mov    rdi,rbp
    0x21d84b5: mov    esi,eax
    0x21d84b7: call   1e30190 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, bool const&)@plt>
    0x21d84bc: lea    rbp,[r13+0x78]
    0x21d84c0: mov    rdi,r14
    0x21d84c3: call   1f21530 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy>::GetCount() const@plt>
    0x21d84c8: mov    BYTE PTR [rsp+0x8],0x0
    0x21d84cd: lea    rdx,[rsp+0x8]
    0x21d84d2: mov    rdi,rbp
    0x21d84d5: mov    esi,eax
    0x21d84d7: call   1e30190 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, bool const&)@plt>
    0x21d84dc: lea    rbp,[r13+0x90]
    0x21d84e3: mov    rdi,r14
    0x21d84e6: call   1f21530 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy>::GetCount() const@plt>
    0x21d84eb: mov    DWORD PTR [rsp+0x8],0xffffffff
    0x21d84f3: lea    rdx,[rsp+0x8]
    0x21d84f8: mov    rdi,rbp
    0x21d84fb: mov    esi,eax
    0x21d84fd: call   1ec9630 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, int const&)@plt>
    0x21d8502: lea    rbp,[r13+0xc0]
    0x21d8509: call   1e3cf10 <GameCore::Definitions::GetPseudoYieldDefinitions()@plt>
    0x21d850e: mov    rdi,rax
    0x21d8511: call   1f47810 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>::GetCount() const@plt>
    0x21d8516: mov    ebx,eax
    0x21d8518: lea    r14,[rsp+0x8]
    0x21d851d: xor    esi,esi
    0x21d851f: mov    rdi,r14
    0x21d8522: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21d8527: mov    rdi,rbp
    0x21d852a: mov    esi,ebx
    0x21d852c: mov    rdx,r14
    0x21d852f: call   1f32130 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, FixedPointT<8u> const&)@plt>
    0x21d8534: add    r13,0xd8
    0x21d853b: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x21d8540: mov    rdi,rax
    0x21d8543: call   1f28460 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::GetCount() const@plt>
    0x21d8548: mov    ebx,eax
    0x21d854a: lea    rbp,[rsp+0x8]
    0x21d854f: xor    esi,esi
    0x21d8551: mov    rdi,rbp
    0x21d8554: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21d8559: mov    rdi,r13
    0x21d855c: mov    esi,ebx
    0x21d855e: mov    rdx,rbp
    0x21d8561: call   1f32130 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, FixedPointT<8u> const&)@plt>
    0x21d8566: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x21d856b: mov    rbp,QWORD PTR [rax]
    0x21d856e: lea    rdx,[rip+0xc5b8b3]        # 2e33e28 <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x48>
    0x21d8575: lea    r8,[rip+0xc5b8f0]        # 2e33e6c <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x8c>
    0x21d857c: mov    esi,0x1dc59580
    0x21d8581: xor    ecx,ecx
    0x21d8583: mov    rdi,rax
    0x21d8586: call   QWORD PTR [rbp+0x40]
    0x21d8589: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x21d858e: mov    rbx,rax
    0x21d8591: mov    rax,QWORD PTR [rbx]
    0x21d8594: mov    rbp,QWORD PTR [rax+0x28]
    0x21d8598: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x21d859d: mov    rcx,QWORD PTR [rax]
    0x21d85a0: mov    esi,0x10b39140
    0x21d85a5: mov    rdi,rax
    0x21d85a8: call   QWORD PTR [rcx+0x20]
    0x21d85ab: movzx  edx,al
    0x21d85ae: mov    esi,0x1dc59580
    0x21d85b3: mov    rdi,rbx
    0x21d85b6: call   rbp
    0x21d85b8: add    rsp,0x18
    0x21d85bc: pop    rbx
    0x21d85bd: pop    r12
    0x21d85bf: pop    r13
    0x21d85c1: pop    r14
    0x21d85c3: pop    r15
    0x21d85c5: pop    rbp
    0x21d85c6: ret
    */
    throw "TODO: reconstruct 0x21d8390";
}
// XP2 pending 0x21d8a70
void GameCore::AI::VictoryStrategy::StartStrategy(const GameCore::Definition::Strategy & strategy, bool signalStart) {
    /* XP2 assembly
    0x21d8a70: push   rbp
    0x21d8a71: push   r15
    0x21d8a73: push   r14
    0x21d8a75: push   r13
    0x21d8a77: push   r12
    0x21d8a79: push   rbx
    0x21d8a7a: sub    rsp,0x48
    0x21d8a7e: mov    DWORD PTR [rsp+0x14],edx
    0x21d8a82: mov    QWORD PTR [rsp+0x8],rdi
    0x21d8a87: mov    QWORD PTR [rsp+0x18],rsi
    0x21d8a8c: mov    rdi,rsi
    0x21d8a8f: call   1f66820 <GameCore::Definition::Strategy::GetYieldCollection() const@plt>
    0x21d8a94: mov    rbp,rax
    0x21d8a97: mov    rdi,rbp
    0x21d8a9a: call   1e50dc0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Strategy_YieldPriority>::begin() const@plt>
    0x21d8a9f: mov    rbx,rax
    0x21d8aa2: mov    rdi,rbp
    0x21d8aa5: call   1e665d0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Strategy_YieldPriority>::end() const@plt>
    0x21d8aaa: mov    rbp,rax
    0x21d8aad: cmp    rbx,rbp
    0x21d8ab0: je     21d8b98
    0x21d8ab6: mov    rax,QWORD PTR [rsp+0x8]
    0x21d8abb: lea    r14,[rax+0xd8]
    0x21d8ac2: lea    r15,[rax+0xc0]
    0x21d8ac9: lea    r12,[rsp+0x38]
    0x21d8ace: lea    r13,[rsp+0x40]
    0x21d8ad3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21d8ae0: mov    rdi,QWORD PTR [rbx]
    0x21d8ae3: test   rdi,rdi
    0x21d8ae6: je     21d8b8b
    0x21d8aec: call   1e94320 <GameCore::Definition::Strategy_YieldPriority::GetYieldReference() const@plt>
    0x21d8af1: test   rax,rax
    0x21d8af4: je     21d8b3a
    0x21d8af6: mov    rdi,QWORD PTR [rbx]
    0x21d8af9: call   1ee7a70 <GameCore::Definition::Strategy_YieldPriority::GetPercentageDelta() const@plt>
    0x21d8afe: xorps  xmm0,xmm0
    0x21d8b01: cvtsi2ss xmm0,eax
    0x21d8b05: mulss  xmm0,DWORD PTR [rip+0xc25077]        # 2dfdb84 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x54>
    0x21d8b0d: mov    rdi,r13
    0x21d8b10: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x21d8b15: mov    rdi,QWORD PTR [rbx]
    0x21d8b18: call   1e94320 <GameCore::Definition::Strategy_YieldPriority::GetYieldReference() const@plt>
    0x21d8b1d: mov    rdi,rax
    0x21d8b20: call   1f86650 <GameCore::Definition::Yield::GetCollectionIndex() const@plt>
    0x21d8b25: mov    esi,eax
    0x21d8b27: mov    rdi,r14
    0x21d8b2a: call   1e591e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x21d8b2f: mov    rdi,rax
    0x21d8b32: mov    rsi,r13
    0x21d8b35: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21d8b3a: mov    rdi,QWORD PTR [rbx]
    0x21d8b3d: call   1e2e0c0 <GameCore::Definition::Strategy_YieldPriority::GetPseudoYieldReference() const@plt>
    0x21d8b42: test   rax,rax
    0x21d8b45: je     21d8b8b
    0x21d8b47: mov    rdi,QWORD PTR [rbx]
    0x21d8b4a: call   1ee7a70 <GameCore::Definition::Strategy_YieldPriority::GetPercentageDelta() const@plt>
    0x21d8b4f: xorps  xmm0,xmm0
    0x21d8b52: cvtsi2ss xmm0,eax
    0x21d8b56: mulss  xmm0,DWORD PTR [rip+0xc25026]        # 2dfdb84 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x54>
    0x21d8b5e: mov    rdi,r12
    0x21d8b61: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x21d8b66: mov    rdi,QWORD PTR [rbx]
    0x21d8b69: call   1e2e0c0 <GameCore::Definition::Strategy_YieldPriority::GetPseudoYieldReference() const@plt>
    0x21d8b6e: mov    rdi,rax
    0x21d8b71: call   1f413b0 <GameCore::Definition::PseudoYield::GetCollectionIndex() const@plt>
    0x21d8b76: mov    esi,eax
    0x21d8b78: mov    rdi,r15
    0x21d8b7b: call   1e591e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x21d8b80: mov    rdi,rax
    0x21d8b83: mov    rsi,r12
    0x21d8b86: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21d8b8b: add    rbx,0x8
    0x21d8b8f: cmp    rbp,rbx
    0x21d8b92: jne    21d8ae0
    0x21d8b98: call   1e6ce80 <GameCore::Definitions::GetAiListDefinitions()@plt>
    0x21d8b9d: mov    QWORD PTR [rsp+0x20],rax
    0x21d8ba2: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x21d8ba7: mov    rdi,rax
    0x21d8baa: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x21d8baf: mov    QWORD PTR [rsp],rax
    0x21d8bb3: mov    rdi,QWORD PTR [rsp+0x18]
    0x21d8bb8: call   1e2ed80 <GameCore::Definition::Strategy::GetPriorityCollection() const@plt>
    0x21d8bbd: mov    r14,rax
    0x21d8bc0: mov    rdi,r14
    0x21d8bc3: call   1e5ac90 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Strategy_Priority>::begin() const@plt>
    0x21d8bc8: mov    rbx,rax
    0x21d8bcb: mov    rdi,r14
    0x21d8bce: call   1efe6f0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Strategy_Priority>::end() const@plt>
    0x21d8bd3: mov    QWORD PTR [rsp+0x28],rax
    0x21d8bd8: cmp    rbx,rax
    0x21d8bdb: je     21d8f01
    0x21d8be1: mov    rax,QWORD PTR [rsp+0x8]
    0x21d8be6: lea    r14,[rax+0x28]
    0x21d8bea: nop    WORD PTR [rax+rax*1+0x0]
    0x21d8bf0: mov    QWORD PTR [rsp+0x30],rbx
    0x21d8bf5: mov    rdi,QWORD PTR [rbx]
    0x21d8bf8: test   rdi,rdi
    0x21d8bfb: je     21d8eed
    0x21d8c01: call   1ef4550 <GameCore::Definition::Strategy_Priority::GetListType() const@plt>
    0x21d8c06: mov    r12,rax
    0x21d8c09: mov    rbx,QWORD PTR [rsp+0x20]
    0x21d8c0e: mov    rdi,rbx
    0x21d8c11: call   1ec5170 <GameCore::Definition::DefinitionCollection<GameCore::Definition::AiList>::begin() const@plt>
    0x21d8c16: mov    r15,rax
    0x21d8c19: mov    rdi,rbx
    0x21d8c1c: call   1f30cc0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::AiList>::end() const@plt>
    0x21d8c21: mov    r13,rax
    0x21d8c24: cmp    r15,r13
    0x21d8c27: je     21d8eed
    0x21d8c2d: nop    DWORD PTR [rax]
    0x21d8c30: mov    rdi,QWORD PTR [r15]
    0x21d8c33: call   1e7ac50 <GameCore::Definition::AiList::GetListType() const@plt>
    0x21d8c38: mov    rdi,r12
    0x21d8c3b: mov    rsi,rax
    0x21d8c3e: call   1fb52f0 <strcmp@plt>
    0x21d8c43: test   eax,eax
    0x21d8c45: jne    21d8ee0
    0x21d8c4b: mov    rdi,QWORD PTR [r15]
    0x21d8c4e: call   1eb75a0 <GameCore::Definition::AiList::GetSystem() const@plt>
    0x21d8c53: mov    rdi,rax
    0x21d8c56: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21d8c5b: cmp    eax,0x14310ae0
    0x21d8c60: jle    21d8c98
    0x21d8c62: cmp    eax,0x54ab82b4
    0x21d8c67: jg     21d8cce
    0x21d8c69: cmp    eax,0x413f7bdd
    0x21d8c6e: jg     21d8d5d
    0x21d8c74: cmp    eax,0x14310ae1
    0x21d8c79: je     21d8dcd
    0x21d8c7f: cmp    eax,0x15ed6580
    0x21d8c84: jne    21d8ee0
    0x21d8c8a: mov    rdi,QWORD PTR [rsp]
    0x21d8c8e: call   1e3ab60 <GameCore::AI::GlobalAi::GetDistrictsHandler()@plt>
    0x21d8c93: jmp    21d8e15
    0x21d8c98: cmp    eax,0xe501003e
    0x21d8c9d: jle    21d8cfd
    0x21d8c9f: cmp    eax,0xea560de0
    0x21d8ca4: jg     21d8d81
    0x21d8caa: cmp    eax,0xe501003f
    0x21d8caf: je     21d8dc2
    0x21d8cb5: cmp    eax,0xe9d065dc
    0x21d8cba: jne    21d8ee0
    0x21d8cc0: mov    rdi,QWORD PTR [rsp]
    0x21d8cc4: call   1f3e6c0 <GameCore::AI::GlobalAi::GetCitySettlementHandler()@plt>
    0x21d8cc9: jmp    21d8e15
    0x21d8cce: cmp    eax,0x6ffd0611
    0x21d8cd3: jg     21d8da2
    0x21d8cd9: cmp    eax,0x54ab82b5
    0x21d8cde: je     21d8e0c
    0x21d8ce4: cmp    eax,0x5a1a2e0d
    0x21d8ce9: jne    21d8ee0
    0x21d8cef: mov    rdi,QWORD PTR [rsp]
    0x21d8cf3: call   1f26370 <GameCore::AI::GlobalAi::GetProjectsHandler()@plt>
    0x21d8cf8: jmp    21d8e15
    0x21d8cfd: cmp    eax,0xab05df1f
    0x21d8d02: je     21d8e4b
    0x21d8d08: cmp    eax,0xd1258a11
    0x21d8d0d: je     21d8e87
    0x21d8d13: cmp    eax,0xd83be4e8
    0x21d8d18: jne    21d8ee0
    0x21d8d1e: mov    rdi,QWORD PTR [rsp]
    0x21d8d22: call   1ebdcd0 <GameCore::AI::GlobalAi::GetCitySiteHandler()@plt>
    0x21d8d27: mov    rbx,rax
    0x21d8d2a: mov    rdi,r14
    0x21d8d2d: call   1f374d0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator*()@plt>
    0x21d8d32: mov    rbp,rax
    0x21d8d35: mov    rdi,r14
    0x21d8d38: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x21d8d3d: mov    rdi,rax
    0x21d8d40: call   1ec16c0 <GameCore::Player::Instance::GetHandicap() const@plt>
    0x21d8d45: xor    r8d,r8d
    0x21d8d48: mov    rdi,rbx
    0x21d8d4b: mov    rsi,r12
    0x21d8d4e: mov    rdx,rbp
    0x21d8d51: mov    ecx,eax
    0x21d8d53: call   1efc120 <GameCore::AI::Lists::Handler<GameCore::AI::CitySiteEvaluation>::AddListDirectly(char const*, GameCore::Player::Instance&, GameCore::HandicapTypes, bool)@plt>
    0x21d8d58: jmp    21d8ee0
    0x21d8d5d: cmp    eax,0x413f7bde
    0x21d8d62: je     21d8e92
    0x21d8d68: cmp    eax,0x51650bec
    0x21d8d6d: jne    21d8ee0
    0x21d8d73: mov    rdi,QWORD PTR [rsp]
    0x21d8d77: call   1e02760 <GameCore::AI::GlobalAi::GetOperationsHandler()@plt>
    0x21d8d7c: jmp    21d8e15
    0x21d8d81: cmp    eax,0xea560de1
    0x21d8d86: je     21d8e9d
    0x21d8d8c: cmp    eax,0x751ffb9
    0x21d8d91: jne    21d8ee0
    0x21d8d97: mov    rdi,QWORD PTR [rsp]
    0x21d8d9b: call   1f50270 <GameCore::AI::GlobalAi::GetCommemorationsHandler()@plt>
    0x21d8da0: jmp    21d8e15
    0x21d8da2: cmp    eax,0x6ffd0612
    0x21d8da7: je     21d8dc2
    0x21d8da9: cmp    eax,0x7436a90f
    0x21d8dae: jne    21d8ee0
    0x21d8db4: mov    rdi,QWORD PTR [rsp]
    0x21d8db8: call   1e6bca0 <GameCore::AI::GlobalAi::GetYieldBonusHandler()@plt>
    0x21d8dbd: jmp    21d8ea6
    0x21d8dc2: mov    rdi,QWORD PTR [rsp]
    0x21d8dc6: call   1f33310 <GameCore::AI::GlobalAi::GetAgendaHandler()@plt>
    0x21d8dcb: jmp    21d8e15
    0x21d8dcd: mov    rdi,QWORD PTR [rsp]
    0x21d8dd1: call   1e37810 <GameCore::AI::GlobalAi::GetTriggeredTreesHandler()@plt>
    0x21d8dd6: mov    rbx,rax
    0x21d8dd9: mov    rdi,r14
    0x21d8ddc: call   1f374d0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator*()@plt>
    0x21d8de1: mov    rbp,rax
    0x21d8de4: mov    rdi,r14
    0x21d8de7: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x21d8dec: mov    rdi,rax
    0x21d8def: call   1ec16c0 <GameCore::Player::Instance::GetHandicap() const@plt>
    0x21d8df4: xor    r8d,r8d
    0x21d8df7: mov    rdi,rbx
    0x21d8dfa: mov    rsi,r12
    0x21d8dfd: mov    rdx,rbp
    0x21d8e00: mov    ecx,eax
    0x21d8e02: call   1e64e40 <GameCore::AI::Lists::Handler<GameCore::AI::TriggeredTreeInfo>::AddListDirectly(char const*, GameCore::Player::Instance&, GameCore::HandicapTypes, bool)@plt>
    0x21d8e07: jmp    21d8ee0
    0x21d8e0c: mov    rdi,QWORD PTR [rsp]
    0x21d8e10: call   1eb74a0 <GameCore::AI::GlobalAi::GetDiploActionHandler()@plt>
    0x21d8e15: mov    rbx,rax
    0x21d8e18: mov    rdi,r14
    0x21d8e1b: call   1f374d0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator*()@plt>
    0x21d8e20: mov    rbp,rax
    0x21d8e23: mov    rdi,r14
    0x21d8e26: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x21d8e2b: mov    rdi,rax
    0x21d8e2e: call   1ec16c0 <GameCore::Player::Instance::GetHandicap() const@plt>
    0x21d8e33: xor    r8d,r8d
    0x21d8e36: mov    rdi,rbx
    0x21d8e39: mov    rsi,r12
    0x21d8e3c: mov    rdx,rbp
    0x21d8e3f: mov    ecx,eax
    0x21d8e41: call   1e46550 <GameCore::AI::Lists::Handler<int>::AddListDirectly(char const*, GameCore::Player::Instance&, GameCore::HandicapTypes, bool)@plt>
    0x21d8e46: jmp    21d8ee0
    0x21d8e4b: mov    rdi,QWORD PTR [rsp]
    0x21d8e4f: call   1e43dd0 <GameCore::AI::GlobalAi::GetTechsHandler()@plt>
    0x21d8e54: mov    rbx,rax
    0x21d8e57: mov    rdi,r14
    0x21d8e5a: call   1f374d0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator*()@plt>
    0x21d8e5f: mov    rbp,rax
    0x21d8e62: mov    rdi,r14
    0x21d8e65: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x21d8e6a: mov    rdi,rax
    0x21d8e6d: call   1ec16c0 <GameCore::Player::Instance::GetHandicap() const@plt>
    0x21d8e72: xor    r8d,r8d
    0x21d8e75: mov    rdi,rbx
    0x21d8e78: mov    rsi,r12
    0x21d8e7b: mov    rdx,rbp
    0x21d8e7e: mov    ecx,eax
    0x21d8e80: call   1eac9c0 <GameCore::AI::Lists::Handler<bool>::AddListDirectly(char const*, GameCore::Player::Instance&, GameCore::HandicapTypes, bool)@plt>
    0x21d8e85: jmp    21d8ee0
    0x21d8e87: mov    rdi,QWORD PTR [rsp]
    0x21d8e8b: call   1f66b80 <GameCore::AI::GlobalAi::GetYieldSensitivityHandler()@plt>
    0x21d8e90: jmp    21d8ea6
    0x21d8e92: mov    rdi,QWORD PTR [rsp]
    0x21d8e96: call   1f92bd0 <GameCore::AI::GlobalAi::GetPseudoYieldBonusHandler()@plt>
    0x21d8e9b: jmp    21d8ea6
    0x21d8e9d: mov    rdi,QWORD PTR [rsp]
    0x21d8ea1: call   1f59070 <GameCore::AI::GlobalAi::GetScoutUseHandler()@plt>
    0x21d8ea6: mov    rbx,rax
    0x21d8ea9: mov    rdi,r14
    0x21d8eac: call   1f374d0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator*()@plt>
    0x21d8eb1: mov    rbp,rax
    0x21d8eb4: mov    rdi,r14
    0x21d8eb7: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x21d8ebc: mov    rdi,rax
    0x21d8ebf: call   1ec16c0 <GameCore::Player::Instance::GetHandicap() const@plt>
    0x21d8ec4: xor    r8d,r8d
    0x21d8ec7: mov    rdi,rbx
    0x21d8eca: mov    rsi,r12
    0x21d8ecd: mov    rdx,rbp
    0x21d8ed0: mov    ecx,eax
    0x21d8ed2: call   1e57d30 <GameCore::AI::Lists::Handler<FixedPointT<8u> >::AddListDirectly(char const*, GameCore::Player::Instance&, GameCore::HandicapTypes, bool)@plt>
    0x21d8ed7: nop    WORD PTR [rax+rax*1+0x0]
    0x21d8ee0: add    r15,0x8
    0x21d8ee4: cmp    r13,r15
    0x21d8ee7: jne    21d8c30
    0x21d8eed: mov    rbx,QWORD PTR [rsp+0x30]
    0x21d8ef2: add    rbx,0x8
    0x21d8ef6: cmp    rbx,QWORD PTR [rsp+0x28]
    0x21d8efb: jne    21d8bf0
    0x21d8f01: cmp    BYTE PTR [rsp+0x14],0x0
    0x21d8f06: je     21d8f7c
    0x21d8f08: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x21d8f0d: mov    rdi,rax
    0x21d8f10: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x21d8f15: mov    ebx,eax
    0x21d8f17: add    ebx,0x14
    0x21d8f1a: mov    rbp,QWORD PTR [rsp+0x8]
    0x21d8f1f: lea    r15,[rbp+0x90]
    0x21d8f26: mov    r14,QWORD PTR [rsp+0x18]
    0x21d8f2b: mov    rdi,r14
    0x21d8f2e: call   1efaf90 <GameCore::Definition::Strategy::GetCollectionIndex() const@plt>
    0x21d8f33: mov    esi,eax
    0x21d8f35: mov    rdi,r15
    0x21d8f38: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x21d8f3d: mov    DWORD PTR [rax],ebx
    0x21d8f3f: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x21d8f44: mov    rdi,rax
    0x21d8f47: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x21d8f4c: lea    rbx,[rax+0x1098]
    0x21d8f53: add    rbp,0x28
    0x21d8f57: mov    rdi,rbp
    0x21d8f5a: call   1f374d0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator*()@plt>
    0x21d8f5f: mov    rbp,rax
    0x21d8f62: mov    rdi,r14
    0x21d8f65: call   1efaf90 <GameCore::Definition::Strategy::GetCollectionIndex() const@plt>
    0x21d8f6a: mov    ecx,0x1
    0x21d8f6f: mov    rdi,rbx
    0x21d8f72: mov    rsi,rbp
    0x21d8f75: mov    edx,eax
    0x21d8f77: call   1e1c0f0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const&, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::Dispatch(GameCore::Player::Instance const&, int, bool)@plt>
    0x21d8f7c: add    rsp,0x48
    0x21d8f80: pop    rbx
    0x21d8f81: pop    r12
    0x21d8f83: pop    r13
    0x21d8f85: pop    r14
    0x21d8f87: pop    r15
    0x21d8f89: pop    rbp
    0x21d8f8a: ret
    */
    throw "TODO: reconstruct 0x21d8a70";
}
// XP2 pending 0x21d9210
void GameCore::AI::VictoryStrategy::EndStrategy(const GameCore::Definition::Strategy & strategy, bool signalEnd) {
    /* XP2 assembly
    0x21d9210: push   rbp
    0x21d9211: push   r15
    0x21d9213: push   r14
    0x21d9215: push   r13
    0x21d9217: push   r12
    0x21d9219: push   rbx
    0x21d921a: sub    rsp,0x48
    0x21d921e: mov    DWORD PTR [rsp+0x14],edx
    0x21d9222: mov    r15,rsi
    0x21d9225: mov    rbp,rdi
    0x21d9228: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x21d922d: mov    rdi,rax
    0x21d9230: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x21d9235: mov    ebx,eax
    0x21d9237: add    ebx,0x14
    0x21d923a: mov    QWORD PTR [rsp+0x8],rbp
    0x21d923f: lea    r14,[rbp+0x90]
    0x21d9246: mov    rdi,r15
    0x21d9249: call   1efaf90 <GameCore::Definition::Strategy::GetCollectionIndex() const@plt>
    0x21d924e: mov    esi,eax
    0x21d9250: mov    rdi,r14
    0x21d9253: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x21d9258: mov    DWORD PTR [rax],ebx
    0x21d925a: mov    QWORD PTR [rsp+0x18],r15
    0x21d925f: mov    rdi,r15
    0x21d9262: call   1f66820 <GameCore::Definition::Strategy::GetYieldCollection() const@plt>
    0x21d9267: mov    rbp,rax
    0x21d926a: mov    rdi,rbp
    0x21d926d: call   1e50dc0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Strategy_YieldPriority>::begin() const@plt>
    0x21d9272: mov    rbx,rax
    0x21d9275: mov    rdi,rbp
    0x21d9278: call   1e665d0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Strategy_YieldPriority>::end() const@plt>
    0x21d927d: mov    rbp,rax
    0x21d9280: cmp    rbx,rbp
    0x21d9283: je     21d9368
    0x21d9289: mov    rax,QWORD PTR [rsp+0x8]
    0x21d928e: lea    r14,[rax+0xd8]
    0x21d9295: lea    r15,[rax+0xc0]
    0x21d929c: lea    r12,[rsp+0x38]
    0x21d92a1: lea    r13,[rsp+0x40]
    0x21d92a6: cs nop WORD PTR [rax+rax*1+0x0]
    0x21d92b0: mov    rdi,QWORD PTR [rbx]
    0x21d92b3: test   rdi,rdi
    0x21d92b6: je     21d935b
    0x21d92bc: call   1e94320 <GameCore::Definition::Strategy_YieldPriority::GetYieldReference() const@plt>
    0x21d92c1: test   rax,rax
    0x21d92c4: je     21d930a
    0x21d92c6: mov    rdi,QWORD PTR [rbx]
    0x21d92c9: call   1ee7a70 <GameCore::Definition::Strategy_YieldPriority::GetPercentageDelta() const@plt>
    0x21d92ce: xorps  xmm0,xmm0
    0x21d92d1: cvtsi2ss xmm0,eax
    0x21d92d5: mulss  xmm0,DWORD PTR [rip+0xc248a7]        # 2dfdb84 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x54>
    0x21d92dd: mov    rdi,r13
    0x21d92e0: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x21d92e5: mov    rdi,QWORD PTR [rbx]
    0x21d92e8: call   1e94320 <GameCore::Definition::Strategy_YieldPriority::GetYieldReference() const@plt>
    0x21d92ed: mov    rdi,rax
    0x21d92f0: call   1f86650 <GameCore::Definition::Yield::GetCollectionIndex() const@plt>
    0x21d92f5: mov    esi,eax
    0x21d92f7: mov    rdi,r14
    0x21d92fa: call   1e591e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x21d92ff: mov    rdi,rax
    0x21d9302: mov    rsi,r13
    0x21d9305: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x21d930a: mov    rdi,QWORD PTR [rbx]
    0x21d930d: call   1e2e0c0 <GameCore::Definition::Strategy_YieldPriority::GetPseudoYieldReference() const@plt>
    0x21d9312: test   rax,rax
    0x21d9315: je     21d935b
    0x21d9317: mov    rdi,QWORD PTR [rbx]
    0x21d931a: call   1ee7a70 <GameCore::Definition::Strategy_YieldPriority::GetPercentageDelta() const@plt>
    0x21d931f: xorps  xmm0,xmm0
    0x21d9322: cvtsi2ss xmm0,eax
    0x21d9326: mulss  xmm0,DWORD PTR [rip+0xc24856]        # 2dfdb84 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x54>
    0x21d932e: mov    rdi,r12
    0x21d9331: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x21d9336: mov    rdi,QWORD PTR [rbx]
    0x21d9339: call   1e2e0c0 <GameCore::Definition::Strategy_YieldPriority::GetPseudoYieldReference() const@plt>
    0x21d933e: mov    rdi,rax
    0x21d9341: call   1f413b0 <GameCore::Definition::PseudoYield::GetCollectionIndex() const@plt>
    0x21d9346: mov    esi,eax
    0x21d9348: mov    rdi,r15
    0x21d934b: call   1e591e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x21d9350: mov    rdi,rax
    0x21d9353: mov    rsi,r12
    0x21d9356: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x21d935b: add    rbx,0x8
    0x21d935f: cmp    rbp,rbx
    0x21d9362: jne    21d92b0
    0x21d9368: call   1e6ce80 <GameCore::Definitions::GetAiListDefinitions()@plt>
    0x21d936d: mov    QWORD PTR [rsp+0x20],rax
    0x21d9372: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x21d9377: mov    rdi,rax
    0x21d937a: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x21d937f: mov    QWORD PTR [rsp],rax
    0x21d9383: mov    rdi,QWORD PTR [rsp+0x18]
    0x21d9388: call   1e2ed80 <GameCore::Definition::Strategy::GetPriorityCollection() const@plt>
    0x21d938d: mov    r14,rax
    0x21d9390: mov    rdi,r14
    0x21d9393: call   1e5ac90 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Strategy_Priority>::begin() const@plt>
    0x21d9398: mov    rbx,rax
    0x21d939b: mov    rdi,r14
    0x21d939e: call   1efe6f0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Strategy_Priority>::end() const@plt>
    0x21d93a3: mov    QWORD PTR [rsp+0x28],rax
    0x21d93a8: cmp    rbx,rax
    0x21d93ab: je     21d96e1
    0x21d93b1: mov    rax,QWORD PTR [rsp+0x8]
    0x21d93b6: lea    r14,[rax+0x28]
    0x21d93ba: nop    WORD PTR [rax+rax*1+0x0]
    0x21d93c0: mov    QWORD PTR [rsp+0x30],rbx
    0x21d93c5: mov    rdi,QWORD PTR [rbx]
    0x21d93c8: test   rdi,rdi
    0x21d93cb: je     21d96cd
    0x21d93d1: call   1ef4550 <GameCore::Definition::Strategy_Priority::GetListType() const@plt>
    0x21d93d6: mov    r12,rax
    0x21d93d9: mov    rbx,QWORD PTR [rsp+0x20]
    0x21d93de: mov    rdi,rbx
    0x21d93e1: call   1ec5170 <GameCore::Definition::DefinitionCollection<GameCore::Definition::AiList>::begin() const@plt>
    0x21d93e6: mov    r15,rax
    0x21d93e9: mov    rdi,rbx
    0x21d93ec: call   1f30cc0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::AiList>::end() const@plt>
    0x21d93f1: mov    r13,rax
    0x21d93f4: cmp    r15,r13
    0x21d93f7: je     21d96cd
    0x21d93fd: nop    DWORD PTR [rax]
    0x21d9400: mov    rdi,QWORD PTR [r15]
    0x21d9403: call   1e7ac50 <GameCore::Definition::AiList::GetListType() const@plt>
    0x21d9408: mov    rdi,r12
    0x21d940b: mov    rsi,rax
    0x21d940e: call   1fb52f0 <strcmp@plt>
    0x21d9413: test   eax,eax
    0x21d9415: jne    21d96c0
    0x21d941b: mov    rdi,QWORD PTR [r15]
    0x21d941e: call   1eb75a0 <GameCore::Definition::AiList::GetSystem() const@plt>
    0x21d9423: mov    rdi,rax
    0x21d9426: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21d942b: cmp    eax,0x14310ae0
    0x21d9430: jle    21d9468
    0x21d9432: cmp    eax,0x54ab82b4
    0x21d9437: jg     21d949e
    0x21d9439: cmp    eax,0x413f7bdd
    0x21d943e: jg     21d9530
    0x21d9444: cmp    eax,0x14310ae1
    0x21d9449: je     21d95a0
    0x21d944f: cmp    eax,0x15ed6580
    0x21d9454: jne    21d96c0
    0x21d945a: mov    rdi,QWORD PTR [rsp]
    0x21d945e: call   1e3ab60 <GameCore::AI::GlobalAi::GetDistrictsHandler()@plt>
    0x21d9463: jmp    21d95eb
    0x21d9468: cmp    eax,0xe501003e
    0x21d946d: jle    21d94cd
    0x21d946f: cmp    eax,0xea560de0
    0x21d9474: jg     21d9554
    0x21d947a: cmp    eax,0xe501003f
    0x21d947f: je     21d9595
    0x21d9485: cmp    eax,0xe9d065dc
    0x21d948a: jne    21d96c0
    0x21d9490: mov    rdi,QWORD PTR [rsp]
    0x21d9494: call   1f3e6c0 <GameCore::AI::GlobalAi::GetCitySettlementHandler()@plt>
    0x21d9499: jmp    21d95eb
    0x21d949e: cmp    eax,0x6ffd0611
    0x21d94a3: jg     21d9575
    0x21d94a9: cmp    eax,0x54ab82b5
    0x21d94ae: je     21d95e2
    0x21d94b4: cmp    eax,0x5a1a2e0d
    0x21d94b9: jne    21d96c0
    0x21d94bf: mov    rdi,QWORD PTR [rsp]
    0x21d94c3: call   1f26370 <GameCore::AI::GlobalAi::GetProjectsHandler()@plt>
    0x21d94c8: jmp    21d95eb
    0x21d94cd: cmp    eax,0xab05df1f
    0x21d94d2: je     21d9624
    0x21d94d8: cmp    eax,0xd1258a11
    0x21d94dd: je     21d9663
    0x21d94e3: cmp    eax,0xd83be4e8
    0x21d94e8: jne    21d96c0
    0x21d94ee: mov    rdi,QWORD PTR [rsp]
    0x21d94f2: call   1ebdcd0 <GameCore::AI::GlobalAi::GetCitySiteHandler()@plt>
    0x21d94f7: mov    rbx,rax
    0x21d94fa: mov    rdi,r14
    0x21d94fd: call   1f374d0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator*()@plt>
    0x21d9502: mov    rbp,rax
    0x21d9505: mov    rdi,r14
    0x21d9508: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x21d950d: mov    rdi,rax
    0x21d9510: call   1ec16c0 <GameCore::Player::Instance::GetHandicap() const@plt>
    0x21d9515: mov    r8d,0x1
    0x21d951b: mov    rdi,rbx
    0x21d951e: mov    rsi,r12
    0x21d9521: mov    rdx,rbp
    0x21d9524: mov    ecx,eax
    0x21d9526: call   1efc120 <GameCore::AI::Lists::Handler<GameCore::AI::CitySiteEvaluation>::AddListDirectly(char const*, GameCore::Player::Instance&, GameCore::HandicapTypes, bool)@plt>
    0x21d952b: jmp    21d96c0
    0x21d9530: cmp    eax,0x413f7bde
    0x21d9535: je     21d966e
    0x21d953b: cmp    eax,0x51650bec
    0x21d9540: jne    21d96c0
    0x21d9546: mov    rdi,QWORD PTR [rsp]
    0x21d954a: call   1e02760 <GameCore::AI::GlobalAi::GetOperationsHandler()@plt>
    0x21d954f: jmp    21d95eb
    0x21d9554: cmp    eax,0xea560de1
    0x21d9559: je     21d9679
    0x21d955f: cmp    eax,0x751ffb9
    0x21d9564: jne    21d96c0
    0x21d956a: mov    rdi,QWORD PTR [rsp]
    0x21d956e: call   1f50270 <GameCore::AI::GlobalAi::GetCommemorationsHandler()@plt>
    0x21d9573: jmp    21d95eb
    0x21d9575: cmp    eax,0x6ffd0612
    0x21d957a: je     21d9595
    0x21d957c: cmp    eax,0x7436a90f
    0x21d9581: jne    21d96c0
    0x21d9587: mov    rdi,QWORD PTR [rsp]
    0x21d958b: call   1e6bca0 <GameCore::AI::GlobalAi::GetYieldBonusHandler()@plt>
    0x21d9590: jmp    21d9682
    0x21d9595: mov    rdi,QWORD PTR [rsp]
    0x21d9599: call   1f33310 <GameCore::AI::GlobalAi::GetAgendaHandler()@plt>
    0x21d959e: jmp    21d95eb
    0x21d95a0: mov    rdi,QWORD PTR [rsp]
    0x21d95a4: call   1e37810 <GameCore::AI::GlobalAi::GetTriggeredTreesHandler()@plt>
    0x21d95a9: mov    rbx,rax
    0x21d95ac: mov    rdi,r14
    0x21d95af: call   1f374d0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator*()@plt>
    0x21d95b4: mov    rbp,rax
    0x21d95b7: mov    rdi,r14
    0x21d95ba: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x21d95bf: mov    rdi,rax
    0x21d95c2: call   1ec16c0 <GameCore::Player::Instance::GetHandicap() const@plt>
    0x21d95c7: mov    r8d,0x1
    0x21d95cd: mov    rdi,rbx
    0x21d95d0: mov    rsi,r12
    0x21d95d3: mov    rdx,rbp
    0x21d95d6: mov    ecx,eax
    0x21d95d8: call   1e64e40 <GameCore::AI::Lists::Handler<GameCore::AI::TriggeredTreeInfo>::AddListDirectly(char const*, GameCore::Player::Instance&, GameCore::HandicapTypes, bool)@plt>
    0x21d95dd: jmp    21d96c0
    0x21d95e2: mov    rdi,QWORD PTR [rsp]
    0x21d95e6: call   1eb74a0 <GameCore::AI::GlobalAi::GetDiploActionHandler()@plt>
    0x21d95eb: mov    rbx,rax
    0x21d95ee: mov    rdi,r14
    0x21d95f1: call   1f374d0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator*()@plt>
    0x21d95f6: mov    rbp,rax
    0x21d95f9: mov    rdi,r14
    0x21d95fc: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x21d9601: mov    rdi,rax
    0x21d9604: call   1ec16c0 <GameCore::Player::Instance::GetHandicap() const@plt>
    0x21d9609: mov    r8d,0x1
    0x21d960f: mov    rdi,rbx
    0x21d9612: mov    rsi,r12
    0x21d9615: mov    rdx,rbp
    0x21d9618: mov    ecx,eax
    0x21d961a: call   1e46550 <GameCore::AI::Lists::Handler<int>::AddListDirectly(char const*, GameCore::Player::Instance&, GameCore::HandicapTypes, bool)@plt>
    0x21d961f: jmp    21d96c0
    0x21d9624: mov    rdi,QWORD PTR [rsp]
    0x21d9628: call   1e43dd0 <GameCore::AI::GlobalAi::GetTechsHandler()@plt>
    0x21d962d: mov    rbx,rax
    0x21d9630: mov    rdi,r14
    0x21d9633: call   1f374d0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator*()@plt>
    0x21d9638: mov    rbp,rax
    0x21d963b: mov    rdi,r14
    0x21d963e: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x21d9643: mov    rdi,rax
    0x21d9646: call   1ec16c0 <GameCore::Player::Instance::GetHandicap() const@plt>
    0x21d964b: mov    r8d,0x1
    0x21d9651: mov    rdi,rbx
    0x21d9654: mov    rsi,r12
    0x21d9657: mov    rdx,rbp
    0x21d965a: mov    ecx,eax
    0x21d965c: call   1eac9c0 <GameCore::AI::Lists::Handler<bool>::AddListDirectly(char const*, GameCore::Player::Instance&, GameCore::HandicapTypes, bool)@plt>
    0x21d9661: jmp    21d96c0
    0x21d9663: mov    rdi,QWORD PTR [rsp]
    0x21d9667: call   1f66b80 <GameCore::AI::GlobalAi::GetYieldSensitivityHandler()@plt>
    0x21d966c: jmp    21d9682
    0x21d966e: mov    rdi,QWORD PTR [rsp]
    0x21d9672: call   1f92bd0 <GameCore::AI::GlobalAi::GetPseudoYieldBonusHandler()@plt>
    0x21d9677: jmp    21d9682
    0x21d9679: mov    rdi,QWORD PTR [rsp]
    0x21d967d: call   1f59070 <GameCore::AI::GlobalAi::GetScoutUseHandler()@plt>
    0x21d9682: mov    rbx,rax
    0x21d9685: mov    rdi,r14
    0x21d9688: call   1f374d0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator*()@plt>
    0x21d968d: mov    rbp,rax
    0x21d9690: mov    rdi,r14
    0x21d9693: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x21d9698: mov    rdi,rax
    0x21d969b: call   1ec16c0 <GameCore::Player::Instance::GetHandicap() const@plt>
    0x21d96a0: mov    r8d,0x1
    0x21d96a6: mov    rdi,rbx
    0x21d96a9: mov    rsi,r12
    0x21d96ac: mov    rdx,rbp
    0x21d96af: mov    ecx,eax
    0x21d96b1: call   1e57d30 <GameCore::AI::Lists::Handler<FixedPointT<8u> >::AddListDirectly(char const*, GameCore::Player::Instance&, GameCore::HandicapTypes, bool)@plt>
    0x21d96b6: cs nop WORD PTR [rax+rax*1+0x0]
    0x21d96c0: add    r15,0x8
    0x21d96c4: cmp    r13,r15
    0x21d96c7: jne    21d9400
    0x21d96cd: mov    rbx,QWORD PTR [rsp+0x30]
    0x21d96d2: add    rbx,0x8
    0x21d96d6: cmp    rbx,QWORD PTR [rsp+0x28]
    0x21d96db: jne    21d93c0
    0x21d96e1: cmp    BYTE PTR [rsp+0x14],0x0
    0x21d96e6: je     21d9726
    0x21d96e8: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x21d96ed: mov    rdi,rax
    0x21d96f0: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x21d96f5: lea    rbx,[rax+0x1098]
    0x21d96fc: mov    rdi,QWORD PTR [rsp+0x8]
    0x21d9701: add    rdi,0x28
    0x21d9705: call   1f374d0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator*()@plt>
    0x21d970a: mov    rbp,rax
    0x21d970d: mov    rdi,QWORD PTR [rsp+0x18]
    0x21d9712: call   1efaf90 <GameCore::Definition::Strategy::GetCollectionIndex() const@plt>
    0x21d9717: xor    ecx,ecx
    0x21d9719: mov    rdi,rbx
    0x21d971c: mov    rsi,rbp
    0x21d971f: mov    edx,eax
    0x21d9721: call   1e1c0f0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const&, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::Dispatch(GameCore::Player::Instance const&, int, bool)@plt>
    0x21d9726: add    rsp,0x48
    0x21d972a: pop    rbx
    0x21d972b: pop    r12
    0x21d972d: pop    r13
    0x21d972f: pop    r14
    0x21d9731: pop    r15
    0x21d9733: pop    rbp
    0x21d9734: ret
    */
    throw "TODO: reconstruct 0x21d9210";
}
// XP2 pending 0x21d9740
void GameCore::AI::VictoryStrategy::LogVictories(bool startedExclusive) const {
    /* XP2 assembly
    0x21d9740: push   rbp
    0x21d9741: push   r15
    0x21d9743: push   r14
    0x21d9745: push   r13
    0x21d9747: push   r12
    0x21d9749: push   rbx
    0x21d974a: sub    rsp,0x38
    0x21d974e: mov    DWORD PTR [rsp+0xc],esi
    0x21d9752: mov    r13,rdi
    0x21d9755: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x21d975a: mov    rcx,QWORD PTR [rax]
    0x21d975d: mov    esi,0x1dc59580
    0x21d9762: mov    rdi,rax
    0x21d9765: call   QWORD PTR [rcx+0x48]
    0x21d9768: mov    rbx,rax
    0x21d976b: test   rbx,rbx
    0x21d976e: je     21d9947
    0x21d9774: mov    rax,QWORD PTR [rbx]
    0x21d9777: mov    rdi,rbx
    0x21d977a: call   QWORD PTR [rax+0x38]
    0x21d977d: test   al,al
    0x21d977f: je     21d9947
    0x21d9785: call   1e610c0 <GameCore::Definitions::GetStrategyDefinitions()@plt>
    0x21d978a: mov    rbp,rax
    0x21d978d: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x21d9792: mov    rdi,rax
    0x21d9795: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x21d979a: mov    DWORD PTR [rsp+0x8],eax
    0x21d979e: mov    rdi,rbp
    0x21d97a1: call   1f21530 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy>::GetCount() const@plt>
    0x21d97a6: test   eax,eax
    0x21d97a8: je     21d9947
    0x21d97ae: lea    rax,[r13+0x28]
    0x21d97b2: mov    QWORD PTR [rsp+0x18],rax
    0x21d97b7: lea    rax,[r13+0x30]
    0x21d97bb: mov    QWORD PTR [rsp+0x10],rax
    0x21d97c0: lea    rax,[r13+0x60]
    0x21d97c4: mov    QWORD PTR [rsp+0x30],rax
    0x21d97c9: lea    rax,[r13+0x48]
    0x21d97cd: mov    QWORD PTR [rsp+0x28],rax
    0x21d97d2: lea    rax,[r13+0x78]
    0x21d97d6: mov    QWORD PTR [rsp+0x20],rax
    0x21d97db: xor    r13d,r13d
    0x21d97de: xchg   ax,ax
    0x21d97e0: mov    rdi,QWORD PTR [rsp+0x30]
    0x21d97e5: mov    rsi,r13
    0x21d97e8: call   1e68000 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x21d97ed: cmp    BYTE PTR [rax],0x0
    0x21d97f0: je     21d98a0
    0x21d97f6: mov    rax,QWORD PTR [rbx]
    0x21d97f9: mov    r14,QWORD PTR [rax+0x10]
    0x21d97fd: mov    rdi,QWORD PTR [rsp+0x18]
    0x21d9802: call   1f00a90 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->() const@plt>
    0x21d9807: mov    rdi,rax
    0x21d980a: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21d980f: mov    r15d,eax
    0x21d9812: mov    rdi,rbp
    0x21d9815: mov    esi,r13d
    0x21d9818: call   1eb8f10 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy>::At(unsigned int) const@plt>
    0x21d981d: mov    rdi,rax
    0x21d9820: call   1eb7150 <GameCore::Definition::Strategy::GetStrategyType() const@plt>
    0x21d9825: mov    r12,rax
    0x21d9828: mov    rdi,QWORD PTR [rsp+0x28]
    0x21d982d: mov    rsi,r13
    0x21d9830: call   1e68000 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x21d9835: cmp    BYTE PTR [rax],0x0
    0x21d9838: lea    r9,[rip+0xc5a651]        # 2e33e90 <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0xb0>
    0x21d983f: jne    21d987c
    0x21d9841: mov    rdi,QWORD PTR [rsp+0x10]
    0x21d9846: mov    rsi,r13
    0x21d9849: call   1e68000 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x21d984e: cmp    BYTE PTR [rax],0x0
    0x21d9851: lea    r9,[rip+0xc5a656]        # 2e33eae <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0xce>
    0x21d9858: je     21d987c
    0x21d985a: mov    rdi,QWORD PTR [rsp+0x20]
    0x21d985f: mov    rsi,r13
    0x21d9862: call   1e68000 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x21d9867: cmp    BYTE PTR [rax],0x0
    0x21d986a: lea    r9,[rip+0xc5a629]        # 2e33e9a <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0xba>
    0x21d9871: lea    rax,[rip+0xc5a62c]        # 2e33ea4 <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0xc4>
    0x21d9878: cmove  r9,rax
    0x21d987c: xor    eax,eax
    0x21d987e: mov    rdi,rbx
    0x21d9881: lea    rsi,[rip+0xc530bf]        # 2e2c947 <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x4e7>
    0x21d9888: mov    edx,DWORD PTR [rsp+0x8]
    0x21d988c: mov    ecx,r15d
    0x21d988f: mov    r8,r12
    0x21d9892: call   r14
    0x21d9895: jmp    21d9930
    0x21d989a: nop    WORD PTR [rax+rax*1+0x0]
    0x21d98a0: cmp    BYTE PTR [rsp+0xc],0x0
    0x21d98a5: je     21d9930
    0x21d98ab: mov    rdi,QWORD PTR [rsp+0x10]
    0x21d98b0: mov    rsi,r13
    0x21d98b3: call   1e68000 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x21d98b8: cmp    BYTE PTR [rax],0x0
    0x21d98bb: je     21d9930
    0x21d98bd: mov    rdi,rbp
    0x21d98c0: mov    esi,r13d
    0x21d98c3: call   1eb8f10 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy>::At(unsigned int) const@plt>
    0x21d98c8: mov    rdi,rax
    0x21d98cb: call   1f01cb0 <GameCore::Definition::Strategy::GetVictoryReference() const@plt>
    0x21d98d0: test   rax,rax
    0x21d98d3: je     21d9930
    0x21d98d5: mov    rax,QWORD PTR [rbx]
    0x21d98d8: mov    r14,QWORD PTR [rax+0x10]
    0x21d98dc: mov    rdi,QWORD PTR [rsp+0x18]
    0x21d98e1: call   1f00a90 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->() const@plt>
    0x21d98e6: mov    rdi,rax
    0x21d98e9: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21d98ee: mov    r15d,eax
    0x21d98f1: mov    rdi,rbp
    0x21d98f4: mov    esi,r13d
    0x21d98f7: call   1eb8f10 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy>::At(unsigned int) const@plt>
    0x21d98fc: mov    rdi,rax
    0x21d98ff: call   1eb7150 <GameCore::Definition::Strategy::GetStrategyType() const@plt>
    0x21d9904: mov    r8,rax
    0x21d9907: xor    eax,eax
    0x21d9909: mov    rdi,rbx
    0x21d990c: lea    rsi,[rip+0xc53034]        # 2e2c947 <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x4e7>
    0x21d9913: mov    edx,DWORD PTR [rsp+0x8]
    0x21d9917: mov    ecx,r15d
    0x21d991a: lea    r9,[rip+0xc5a579]        # 2e33e9a <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0xba>
    0x21d9921: jmp    21d9892
    0x21d9926: cs nop WORD PTR [rax+rax*1+0x0]
    0x21d9930: add    r13,0x1
    0x21d9934: mov    rdi,rbp
    0x21d9937: call   1f21530 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy>::GetCount() const@plt>
    0x21d993c: mov    eax,eax
    0x21d993e: cmp    r13,rax
    0x21d9941: jb     21d97e0
    0x21d9947: add    rsp,0x38
    0x21d994b: pop    rbx
    0x21d994c: pop    r12
    0x21d994e: pop    r13
    0x21d9950: pop    r14
    0x21d9952: pop    r15
    0x21d9954: pop    rbp
    0x21d9955: ret
    */
    throw "TODO: reconstruct 0x21d9740";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::VictorySupportFunctions
// XP2 pending 0x21018a0
GameCore::AI::VictorySupportFunctions::~VictorySupportFunctions() {
    /* XP2 assembly
    0x21018a0: jmp    1eae8f0 <eastl::hashtable<unsigned int, eastl::pair<unsigned int const, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)> >, eastl::allocator, eastl::use_first<eastl::pair<unsigned int const, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)> > >, eastl::equal_to<unsigned int>, eastl::hash<unsigned int>, eastl::mod_range_hashing, eastl::default_ranged_hash, eastl::prime_rehash_policy, false, true, true>::~hashtable()@plt>
    */
    throw "TODO: reconstruct 0x21018a0";
}
// XP2 pending 0x21d9ee0
GameCore::AI::VictorySupportFunctions::VictorySupportFunctions() {
    /* XP2 assembly
    0x21d9ee0: push   r14
    0x21d9ee2: push   rbx
    0x21d9ee3: push   rax
    0x21d9ee4: mov    rbx,rdi
    0x21d9ee7: lea    rsi,[rip+0xc20d96]        # 2dfac84 <_fini+0xcb0>
    0x21d9eee: mov    r14,rsp
    0x21d9ef1: mov    rdi,r14
    0x21d9ef4: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x21d9ef9: mov    rdi,rbx
    0x21d9efc: mov    rsi,r14
    0x21d9eff: call   1e33560 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::hash_map(eastl::allocator const&)@plt>
    0x21d9f04: add    rsp,0x8
    0x21d9f08: pop    rbx
    0x21d9f09: pop    r14
    0x21d9f0b: ret
    */
    throw "TODO: reconstruct 0x21d9ee0";
}
// XP2 pending 0x21d9f10
void GameCore::AI::VictorySupportFunctions::Initialize() {
    /* XP2 assembly
    0x21d9f10: push   r14
    0x21d9f12: push   rbx
    0x21d9f13: sub    rsp,0x48
    0x21d9f17: mov    rbx,rdi
    0x21d9f1a: mov    QWORD PTR [rsp+0x10],rbx
    0x21d9f1f: lea    rdi,[rip+0xc59fed]        # 2e33f13 <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x133>
    0x21d9f26: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21d9f2b: mov    DWORD PTR [rsp+0xc],eax
    0x21d9f2f: lea    rsi,[rsp+0xc]
    0x21d9f34: mov    rdi,rbx
    0x21d9f37: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21d9f3c: lea    rsi,[rsp+0x10]
    0x21d9f41: mov    rdi,rax
    0x21d9f44: call   21daa70 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>& std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=<GameCore::AI::VictorySupportFunctions::Initialize()::$_0, void>(GameCore::AI::VictorySupportFunctions::Initialize()::$_0&&)>
    0x21d9f49: mov    rdx,QWORD PTR [rip+0x193c798]        # 3b166e8 <GameCore::AI::VictorySupportFunctions::FoundedReligion(GameCore::Player::Instance const&, int, char const*)+0x193bc38>
    0x21d9f50: lea    rdi,[rsp+0x10]
    0x21d9f55: xor    ecx,ecx
    0x21d9f57: mov    rsi,rbx
    0x21d9f5a: call   1faf1f0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)> GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))@plt>
    0x21d9f5f: lea    rdi,[rip+0xc59fbd]        # 2e33f23 <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x143>
    0x21d9f66: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21d9f6b: mov    DWORD PTR [rsp+0xc],eax
    0x21d9f6f: lea    rsi,[rsp+0xc]
    0x21d9f74: mov    rdi,rbx
    0x21d9f77: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21d9f7c: lea    r14,[rsp+0x10]
    0x21d9f81: mov    rdi,rax
    0x21d9f84: mov    rsi,r14
    0x21d9f87: call   1ed3ea0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=(std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>&&)@plt>
    0x21d9f8c: mov    rdi,r14
    0x21d9f8f: call   1f1da80 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::~function()@plt>
    0x21d9f94: mov    rdx,QWORD PTR [rip+0x193ea25]        # 3b189c0 <GameCore::AI::VictorySupportFunctions::UnconvertedCities(GameCore::Player::Instance const&, int, char const*)+0x193def0>
    0x21d9f9b: lea    rdi,[rsp+0x10]
    0x21d9fa0: xor    ecx,ecx
    0x21d9fa2: mov    rsi,rbx
    0x21d9fa5: call   1faf1f0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)> GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))@plt>
    0x21d9faa: lea    rdi,[rip+0xc59f83]        # 2e33f34 <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x154>
    0x21d9fb1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21d9fb6: mov    DWORD PTR [rsp+0xc],eax
    0x21d9fba: lea    rsi,[rsp+0xc]
    0x21d9fbf: mov    rdi,rbx
    0x21d9fc2: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21d9fc7: lea    r14,[rsp+0x10]
    0x21d9fcc: mov    rdi,rax
    0x21d9fcf: mov    rsi,r14
    0x21d9fd2: call   1ed3ea0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=(std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>&&)@plt>
    0x21d9fd7: mov    rdi,r14
    0x21d9fda: call   1f1da80 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::~function()@plt>
    0x21d9fdf: mov    QWORD PTR [rsp+0x10],rbx
    0x21d9fe4: lea    rdi,[rip+0xc59f5c]        # 2e33f47 <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x167>
    0x21d9feb: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21d9ff0: mov    DWORD PTR [rsp+0xc],eax
    0x21d9ff4: lea    rsi,[rsp+0xc]
    0x21d9ff9: mov    rdi,rbx
    0x21d9ffc: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da001: lea    rsi,[rsp+0x10]
    0x21da006: mov    rdi,rax
    0x21da009: call   21dab50 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>& std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=<GameCore::AI::VictorySupportFunctions::Initialize()::$_1, void>(GameCore::AI::VictorySupportFunctions::Initialize()::$_1&&)>
    0x21da00e: mov    QWORD PTR [rsp+0x10],rbx
    0x21da013: lea    rdi,[rip+0xc59f3f]        # 2e33f59 <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x179>
    0x21da01a: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21da01f: mov    DWORD PTR [rsp+0xc],eax
    0x21da023: lea    rsi,[rsp+0xc]
    0x21da028: mov    rdi,rbx
    0x21da02b: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da030: lea    rsi,[rsp+0x10]
    0x21da035: mov    rdi,rax
    0x21da038: call   21dab90 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>& std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=<GameCore::AI::VictorySupportFunctions::Initialize()::$_2, void>(GameCore::AI::VictorySupportFunctions::Initialize()::$_2&&)>
    0x21da03d: mov    QWORD PTR [rsp+0x10],rbx
    0x21da042: lea    rdi,[rip+0xc59f1d]        # 2e33f66 <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x186>
    0x21da049: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21da04e: mov    DWORD PTR [rsp+0xc],eax
    0x21da052: lea    rsi,[rsp+0xc]
    0x21da057: mov    rdi,rbx
    0x21da05a: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da05f: lea    rsi,[rsp+0x10]
    0x21da064: mov    rdi,rax
    0x21da067: call   21dabd0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>& std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=<GameCore::AI::VictorySupportFunctions::Initialize()::$_3, void>(GameCore::AI::VictorySupportFunctions::Initialize()::$_3&&)>
    0x21da06c: mov    QWORD PTR [rsp+0x10],rbx
    0x21da071: lea    rdi,[rip+0xc59eff]        # 2e33f77 <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x197>
    0x21da078: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21da07d: mov    DWORD PTR [rsp+0xc],eax
    0x21da081: lea    rsi,[rsp+0xc]
    0x21da086: mov    rdi,rbx
    0x21da089: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da08e: lea    rsi,[rsp+0x10]
    0x21da093: mov    rdi,rax
    0x21da096: call   21dac10 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>& std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=<GameCore::AI::VictorySupportFunctions::Initialize()::$_4, void>(GameCore::AI::VictorySupportFunctions::Initialize()::$_4&&)>
    0x21da09b: mov    QWORD PTR [rsp+0x10],rbx
    0x21da0a0: lea    rdi,[rip+0xc59ee1]        # 2e33f88 <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x1a8>
    0x21da0a7: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21da0ac: mov    DWORD PTR [rsp+0xc],eax
    0x21da0b0: lea    rsi,[rsp+0xc]
    0x21da0b5: mov    rdi,rbx
    0x21da0b8: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da0bd: lea    rsi,[rsp+0x10]
    0x21da0c2: mov    rdi,rax
    0x21da0c5: call   21dac50 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>& std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=<GameCore::AI::VictorySupportFunctions::Initialize()::$_5, void>(GameCore::AI::VictorySupportFunctions::Initialize()::$_5&&)>
    0x21da0ca: mov    rdx,QWORD PTR [rip+0x1937017]        # 3b110e8 <GameCore::AI::VictorySupportFunctions::HasGreatWorks(GameCore::Player::Instance const&, int, char const*)+0x1936458>
    0x21da0d1: lea    rdi,[rsp+0x10]
    0x21da0d6: xor    ecx,ecx
    0x21da0d8: mov    rsi,rbx
    0x21da0db: call   1faf1f0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)> GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))@plt>
    0x21da0e0: lea    rdi,[rip+0xc59eb4]        # 2e33f9b <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x1bb>
    0x21da0e7: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21da0ec: mov    DWORD PTR [rsp+0xc],eax
    0x21da0f0: lea    rsi,[rsp+0xc]
    0x21da0f5: mov    rdi,rbx
    0x21da0f8: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da0fd: lea    r14,[rsp+0x10]
    0x21da102: mov    rdi,rax
    0x21da105: mov    rsi,r14
    0x21da108: call   1ed3ea0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=(std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>&&)@plt>
    0x21da10d: mov    rdi,r14
    0x21da110: call   1f1da80 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::~function()@plt>
    0x21da115: mov    rdx,QWORD PTR [rip+0x192c434]        # 3b06550 <GameCore::AI::VictorySupportFunctions::TouristsTaken(GameCore::Player::Instance const&, int, char const*)+0x192b840>
    0x21da11c: lea    rdi,[rsp+0x10]
    0x21da121: xor    ecx,ecx
    0x21da123: mov    rsi,rbx
    0x21da126: call   1faf1f0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)> GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))@plt>
    0x21da12b: lea    rdi,[rip+0xc59e79]        # 2e33fab <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x1cb>
    0x21da132: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21da137: mov    DWORD PTR [rsp+0xc],eax
    0x21da13b: lea    rsi,[rsp+0xc]
    0x21da140: mov    rdi,rbx
    0x21da143: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da148: lea    r14,[rsp+0x10]
    0x21da14d: mov    rdi,rax
    0x21da150: mov    rsi,r14
    0x21da153: call   1ed3ea0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=(std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>&&)@plt>
    0x21da158: mov    rdi,r14
    0x21da15b: call   1f1da80 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::~function()@plt>
    0x21da160: mov    rdx,QWORD PTR [rip+0x193c4a1]        # 3b16608 <GameCore::AI::VictorySupportFunctions::HasTakenCapital(GameCore::Player::Instance const&, int, char const*)+0x193b838>
    0x21da167: lea    rdi,[rsp+0x10]
    0x21da16c: xor    ecx,ecx
    0x21da16e: mov    rsi,rbx
    0x21da171: call   1faf1f0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)> GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))@plt>
    0x21da176: lea    rdi,[rip+0xc59e3d]        # 2e33fba <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x1da>
    0x21da17d: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21da182: mov    DWORD PTR [rsp+0xc],eax
    0x21da186: lea    rsi,[rsp+0xc]
    0x21da18b: mov    rdi,rbx
    0x21da18e: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da193: lea    r14,[rsp+0x10]
    0x21da198: mov    rdi,rax
    0x21da19b: mov    rsi,r14
    0x21da19e: call   1ed3ea0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=(std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>&&)@plt>
    0x21da1a3: mov    rdi,r14
    0x21da1a6: call   1f1da80 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::~function()@plt>
    0x21da1ab: mov    rdx,QWORD PTR [rip+0x19343d6]        # 3b0e588 <GameCore::AI::VictorySupportFunctions::HasOpponents(GameCore::Player::Instance const&, int, char const*)+0x19336f8>
    0x21da1b2: lea    rdi,[rsp+0x10]
    0x21da1b7: xor    ecx,ecx
    0x21da1b9: mov    rsi,rbx
    0x21da1bc: call   1faf1f0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)> GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))@plt>
    0x21da1c1: lea    rdi,[rip+0xc59e04]        # 2e33fcc <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x1ec>
    0x21da1c8: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21da1cd: mov    DWORD PTR [rsp+0xc],eax
    0x21da1d1: lea    rsi,[rsp+0xc]
    0x21da1d6: mov    rdi,rbx
    0x21da1d9: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da1de: lea    r14,[rsp+0x10]
    0x21da1e3: mov    rdi,rax
    0x21da1e6: mov    rsi,r14
    0x21da1e9: call   1ed3ea0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=(std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>&&)@plt>
    0x21da1ee: mov    rdi,r14
    0x21da1f1: call   1f1da80 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::~function()@plt>
    0x21da1f6: mov    rdx,QWORD PTR [rip+0x192ca73]        # 3b06c70 <GameCore::AI::VictorySupportFunctions::AheadInMilitary(GameCore::Player::Instance const&, int, char const*)+0x192bd40>
    0x21da1fd: lea    rdi,[rsp+0x10]
    0x21da202: xor    ecx,ecx
    0x21da204: mov    rsi,rbx
    0x21da207: call   1faf1f0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)> GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))@plt>
    0x21da20c: lea    rdi,[rip+0xc59dc7]        # 2e33fda <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x1fa>
    0x21da213: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21da218: mov    DWORD PTR [rsp+0xc],eax
    0x21da21c: lea    rsi,[rsp+0xc]
    0x21da221: mov    rdi,rbx
    0x21da224: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da229: lea    r14,[rsp+0x10]
    0x21da22e: mov    rdi,rax
    0x21da231: mov    rsi,r14
    0x21da234: call   1ed3ea0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=(std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>&&)@plt>
    0x21da239: mov    rdi,r14
    0x21da23c: call   1f1da80 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::~function()@plt>
    0x21da241: mov    rdx,QWORD PTR [rip+0x193dbc0]        # 3b17e08 <GameCore::AI::VictorySupportFunctions::AheadInScore(GameCore::Player::Instance const&, int, char const*)+0x193ce08>
    0x21da248: lea    rdi,[rsp+0x10]
    0x21da24d: xor    ecx,ecx
    0x21da24f: mov    rsi,rbx
    0x21da252: call   1faf1f0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)> GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))@plt>
    0x21da257: lea    rdi,[rip+0xc59d8b]        # 2e33fe9 <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x209>
    0x21da25e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21da263: mov    DWORD PTR [rsp+0xc],eax
    0x21da267: lea    rsi,[rsp+0xc]
    0x21da26c: mov    rdi,rbx
    0x21da26f: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da274: lea    r14,[rsp+0x10]
    0x21da279: mov    rdi,rax
    0x21da27c: mov    rsi,r14
    0x21da27f: call   1ed3ea0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=(std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>&&)@plt>
    0x21da284: mov    rdi,r14
    0x21da287: call   1f1da80 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::~function()@plt>
    0x21da28c: mov    rdx,QWORD PTR [rip+0x1941f9d]        # 3b1c230 <GameCore::AI::VictorySupportFunctions::LeadsNextPlaceInScore(GameCore::Player::Instance const&, int, char const*)+0x1941180>
    0x21da293: lea    rdi,[rsp+0x10]
    0x21da298: xor    ecx,ecx
    0x21da29a: mov    rsi,rbx
    0x21da29d: call   1faf1f0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)> GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))@plt>
    0x21da2a2: lea    rdi,[rip+0xc59d4c]        # 2e33ff5 <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x215>
    0x21da2a9: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21da2ae: mov    DWORD PTR [rsp+0xc],eax
    0x21da2b2: lea    rsi,[rsp+0xc]
    0x21da2b7: mov    rdi,rbx
    0x21da2ba: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da2bf: lea    r14,[rsp+0x10]
    0x21da2c4: mov    rdi,rax
    0x21da2c7: mov    rsi,r14
    0x21da2ca: call   1ed3ea0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=(std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>&&)@plt>
    0x21da2cf: mov    rdi,r14
    0x21da2d2: call   1f1da80 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::~function()@plt>
    0x21da2d7: mov    QWORD PTR [rsp+0x10],rbx
    0x21da2dc: lea    rdi,[rip+0xc59d23]        # 2e34006 <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x226>
    0x21da2e3: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21da2e8: mov    DWORD PTR [rsp+0xc],eax
    0x21da2ec: lea    rsi,[rsp+0xc]
    0x21da2f1: mov    rdi,rbx
    0x21da2f4: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da2f9: lea    rsi,[rsp+0x10]
    0x21da2fe: mov    rdi,rax
    0x21da301: call   21db150 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>& std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=<GameCore::AI::VictorySupportFunctions::Initialize()::$_6, void>(GameCore::AI::VictorySupportFunctions::Initialize()::$_6&&)>
    0x21da306: mov    QWORD PTR [rsp+0x10],rbx
    0x21da30b: lea    rdi,[rip+0xc59d03]        # 2e34015 <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x235>
    0x21da312: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21da317: mov    DWORD PTR [rsp+0xc],eax
    0x21da31b: lea    rsi,[rsp+0xc]
    0x21da320: mov    rdi,rbx
    0x21da323: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da328: lea    rsi,[rsp+0x10]
    0x21da32d: mov    rdi,rax
    0x21da330: call   21db190 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>& std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=<GameCore::AI::VictorySupportFunctions::Initialize()::$_7, void>(GameCore::AI::VictorySupportFunctions::Initialize()::$_7&&)>
    0x21da335: mov    QWORD PTR [rsp+0x10],rbx
    0x21da33a: lea    rdi,[rip+0xc59cdf]        # 2e34020 <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x240>
    0x21da341: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21da346: mov    DWORD PTR [rsp+0xc],eax
    0x21da34a: lea    rsi,[rsp+0xc]
    0x21da34f: mov    rdi,rbx
    0x21da352: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da357: lea    rsi,[rsp+0x10]
    0x21da35c: mov    rdi,rax
    0x21da35f: call   21db1d0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>& std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=<GameCore::AI::VictorySupportFunctions::Initialize()::$_8, void>(GameCore::AI::VictorySupportFunctions::Initialize()::$_8&&)>
    0x21da364: mov    QWORD PTR [rsp+0x10],rbx
    0x21da369: lea    rdi,[rip+0xc59cbd]        # 2e3402d <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x24d>
    0x21da370: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21da375: mov    DWORD PTR [rsp+0xc],eax
    0x21da379: lea    rsi,[rsp+0xc]
    0x21da37e: mov    rdi,rbx
    0x21da381: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da386: lea    rsi,[rsp+0x10]
    0x21da38b: mov    rdi,rax
    0x21da38e: call   21db210 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>& std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=<GameCore::AI::VictorySupportFunctions::Initialize()::$_9, void>(GameCore::AI::VictorySupportFunctions::Initialize()::$_9&&)>
    0x21da393: mov    QWORD PTR [rsp+0x10],rbx
    0x21da398: lea    rdi,[rip+0xc59c9a]        # 2e34039 <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x259>
    0x21da39f: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21da3a4: mov    DWORD PTR [rsp+0xc],eax
    0x21da3a8: lea    rsi,[rsp+0xc]
    0x21da3ad: mov    rdi,rbx
    0x21da3b0: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da3b5: lea    rsi,[rsp+0x10]
    0x21da3ba: mov    rdi,rax
    0x21da3bd: call   21db250 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>& std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=<GameCore::AI::VictorySupportFunctions::Initialize()::$_10, void>(GameCore::AI::VictorySupportFunctions::Initialize()::$_10&&)>
    0x21da3c2: mov    QWORD PTR [rsp+0x10],rbx
    0x21da3c7: lea    rdi,[rip+0xc59c7a]        # 2e34048 <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x268>
    0x21da3ce: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21da3d3: mov    DWORD PTR [rsp+0xc],eax
    0x21da3d7: lea    rsi,[rsp+0xc]
    0x21da3dc: mov    rdi,rbx
    0x21da3df: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da3e4: lea    rsi,[rsp+0x10]
    0x21da3e9: mov    rdi,rax
    0x21da3ec: call   21db290 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>& std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=<GameCore::AI::VictorySupportFunctions::Initialize()::$_11, void>(GameCore::AI::VictorySupportFunctions::Initialize()::$_11&&)>
    0x21da3f1: mov    QWORD PTR [rsp+0x10],rbx
    0x21da3f6: lea    rdi,[rip+0xc59c59]        # 2e34056 <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x276>
    0x21da3fd: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21da402: mov    DWORD PTR [rsp+0xc],eax
    0x21da406: lea    rsi,[rsp+0xc]
    0x21da40b: mov    rdi,rbx
    0x21da40e: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da413: lea    rsi,[rsp+0x10]
    0x21da418: mov    rdi,rax
    0x21da41b: call   21db2d0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>& std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=<GameCore::AI::VictorySupportFunctions::Initialize()::$_12, void>(GameCore::AI::VictorySupportFunctions::Initialize()::$_12&&)>
    0x21da420: mov    QWORD PTR [rsp+0x10],rbx
    0x21da425: lea    rdi,[rip+0xc59c34]        # 2e34060 <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x280>
    0x21da42c: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21da431: mov    DWORD PTR [rsp+0xc],eax
    0x21da435: lea    rsi,[rsp+0xc]
    0x21da43a: mov    rdi,rbx
    0x21da43d: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da442: lea    rsi,[rsp+0x10]
    0x21da447: mov    rdi,rax
    0x21da44a: call   21db310 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>& std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=<GameCore::AI::VictorySupportFunctions::Initialize()::$_13, void>(GameCore::AI::VictorySupportFunctions::Initialize()::$_13&&)>
    0x21da44f: mov    QWORD PTR [rsp+0x10],rbx
    0x21da454: lea    rdi,[rip+0xc59c0f]        # 2e3406a <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x28a>
    0x21da45b: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21da460: mov    DWORD PTR [rsp+0xc],eax
    0x21da464: lea    rsi,[rsp+0xc]
    0x21da469: mov    rdi,rbx
    0x21da46c: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da471: lea    rsi,[rsp+0x10]
    0x21da476: mov    rdi,rax
    0x21da479: call   21db350 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>& std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=<GameCore::AI::VictorySupportFunctions::Initialize()::$_14, void>(GameCore::AI::VictorySupportFunctions::Initialize()::$_14&&)>
    0x21da47e: mov    rdx,QWORD PTR [rip+0x1947b03]        # 3b21f88 <GameCore::AI::VictorySupportFunctions::HasScientificWonder(GameCore::Player::Instance const&, int, char const*)+0x1946bf8>
    0x21da485: lea    rdi,[rsp+0x10]
    0x21da48a: xor    ecx,ecx
    0x21da48c: mov    rsi,rbx
    0x21da48f: call   1faf1f0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)> GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))@plt>
    0x21da494: lea    rdi,[rip+0xc59bde]        # 2e34079 <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x299>
    0x21da49b: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21da4a0: mov    DWORD PTR [rsp+0xc],eax
    0x21da4a4: lea    rsi,[rsp+0xc]
    0x21da4a9: mov    rdi,rbx
    0x21da4ac: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da4b1: lea    r14,[rsp+0x10]
    0x21da4b6: mov    rdi,rax
    0x21da4b9: mov    rsi,r14
    0x21da4bc: call   1ed3ea0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=(std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>&&)@plt>
    0x21da4c1: mov    rdi,r14
    0x21da4c4: call   1f1da80 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::~function()@plt>
    0x21da4c9: mov    rdx,QWORD PTR [rip+0x1947468]        # 3b21938 <GameCore::AI::VictorySupportFunctions::HasTechLead(GameCore::Player::Instance const&, int, char const*)+0x1946418>
    0x21da4d0: lea    rdi,[rsp+0x10]
    0x21da4d5: xor    ecx,ecx
    0x21da4d7: mov    rsi,rbx
    0x21da4da: call   1faf1f0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)> GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))@plt>
    0x21da4df: lea    rdi,[rip+0xc59ba7]        # 2e3408d <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x2ad>
    0x21da4e6: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21da4eb: mov    DWORD PTR [rsp+0xc],eax
    0x21da4ef: lea    rsi,[rsp+0xc]
    0x21da4f4: mov    rdi,rbx
    0x21da4f7: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da4fc: lea    r14,[rsp+0x10]
    0x21da501: mov    rdi,rax
    0x21da504: mov    rsi,r14
    0x21da507: call   1ed3ea0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=(std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>&&)@plt>
    0x21da50c: mov    rdi,r14
    0x21da50f: call   1f1da80 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::~function()@plt>
    0x21da514: mov    rdx,QWORD PTR [rip+0x1946b25]        # 3b21040 <GameCore::AI::VictorySupportFunctions::FinishedSpaceProject(GameCore::Player::Instance const&, int, char const*)+0x1945a50>
    0x21da51b: lea    rdi,[rsp+0x10]
    0x21da520: xor    ecx,ecx
    0x21da522: mov    rsi,rbx
    0x21da525: call   1faf1f0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)> GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))@plt>
    0x21da52a: lea    rdi,[rip+0xc59b6a]        # 2e3409b <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x2bb>
    0x21da531: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21da536: mov    DWORD PTR [rsp+0xc],eax
    0x21da53a: lea    rsi,[rsp+0xc]
    0x21da53f: mov    rdi,rbx
    0x21da542: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da547: lea    r14,[rsp+0x10]
    0x21da54c: mov    rdi,rax
    0x21da54f: mov    rsi,r14
    0x21da552: call   1ed3ea0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=(std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>&&)@plt>
    0x21da557: mov    rdi,r14
    0x21da55a: call   1f1da80 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::~function()@plt>
    0x21da55f: mov    rdx,QWORD PTR [rip+0x1947802]        # 3b21d68 <GameCore::AI::VictorySupportFunctions::BehindInMilitary(GameCore::Player::Instance const&, int, char const*)+0x19466e8>
    0x21da566: lea    rdi,[rsp+0x10]
    0x21da56b: xor    ecx,ecx
    0x21da56d: mov    rsi,rbx
    0x21da570: call   1faf1f0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)> GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))@plt>
    0x21da575: lea    rdi,[rip+0xc59b36]        # 2e340b2 <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x2d2>
    0x21da57c: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21da581: mov    DWORD PTR [rsp+0xc],eax
    0x21da585: lea    rsi,[rsp+0xc]
    0x21da58a: mov    rdi,rbx
    0x21da58d: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da592: lea    r14,[rsp+0x10]
    0x21da597: mov    rdi,rax
    0x21da59a: mov    rsi,r14
    0x21da59d: call   1ed3ea0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=(std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>&&)@plt>
    0x21da5a2: mov    rdi,r14
    0x21da5a5: call   1f1da80 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::~function()@plt>
    0x21da5aa: mov    rdx,QWORD PTR [rip+0x193c057]        # 3b16608 <GameCore::AI::VictorySupportFunctions::HasTakenCapital(GameCore::Player::Instance const&, int, char const*)+0x193b838>
    0x21da5b1: lea    rdi,[rsp+0x10]
    0x21da5b6: xor    ecx,ecx
    0x21da5b8: mov    rsi,rbx
    0x21da5bb: call   1faf1f0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)> GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))@plt>
    0x21da5c0: lea    rdi,[rip+0xc59af9]        # 2e340c0 <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x2e0>
    0x21da5c7: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21da5cc: mov    DWORD PTR [rsp+0xc],eax
    0x21da5d0: lea    rsi,[rsp+0xc]
    0x21da5d5: mov    rdi,rbx
    0x21da5d8: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da5dd: lea    r14,[rsp+0x10]
    0x21da5e2: mov    rdi,rax
    0x21da5e5: mov    rsi,r14
    0x21da5e8: call   1ed3ea0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=(std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>&&)@plt>
    0x21da5ed: mov    rdi,r14
    0x21da5f0: call   1f1da80 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::~function()@plt>
    0x21da5f5: mov    rdx,QWORD PTR [rip+0x193c00c]        # 3b16608 <GameCore::AI::VictorySupportFunctions::HasTakenCapital(GameCore::Player::Instance const&, int, char const*)+0x193b838>
    0x21da5fc: lea    rdi,[rsp+0x10]
    0x21da601: xor    ecx,ecx
    0x21da603: mov    rsi,rbx
    0x21da606: call   1faf1f0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)> GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))@plt>
    0x21da60b: lea    rdi,[rip+0xc59acc]        # 2e340de <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x2fe>
    0x21da612: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21da617: mov    DWORD PTR [rsp+0xc],eax
    0x21da61b: lea    rsi,[rsp+0xc]
    0x21da620: mov    rdi,rbx
    0x21da623: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da628: lea    r14,[rsp+0x10]
    0x21da62d: mov    rdi,rax
    0x21da630: mov    rsi,r14
    0x21da633: call   1ed3ea0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=(std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>&&)@plt>
    0x21da638: mov    rdi,r14
    0x21da63b: call   1f1da80 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::~function()@plt>
    0x21da640: mov    rdx,QWORD PTR [rip+0x193bfc1]        # 3b16608 <GameCore::AI::VictorySupportFunctions::HasTakenCapital(GameCore::Player::Instance const&, int, char const*)+0x193b838>
    0x21da647: lea    rdi,[rsp+0x10]
    0x21da64c: xor    ecx,ecx
    0x21da64e: mov    rsi,rbx
    0x21da651: call   1faf1f0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)> GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))@plt>
    0x21da656: lea    rdi,[rip+0xc59aa1]        # 2e340fe <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x31e>
    0x21da65d: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21da662: mov    DWORD PTR [rsp+0xc],eax
    0x21da666: lea    rsi,[rsp+0xc]
    0x21da66b: mov    rdi,rbx
    0x21da66e: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da673: lea    r14,[rsp+0x10]
    0x21da678: mov    rdi,rax
    0x21da67b: mov    rsi,r14
    0x21da67e: call   1ed3ea0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=(std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>&&)@plt>
    0x21da683: mov    rdi,r14
    0x21da686: call   1f1da80 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::~function()@plt>
    0x21da68b: mov    rdx,QWORD PTR [rip+0x192ed36]        # 3b093c8 <GameCore::AI::VictorySupportFunctions::HasAgenda(GameCore::Player::Instance const&, int, char const*)+0x192dc58>
    0x21da692: lea    rdi,[rsp+0x10]
    0x21da697: xor    ecx,ecx
    0x21da699: mov    rsi,rbx
    0x21da69c: call   1faf1f0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)> GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))@plt>
    0x21da6a1: lea    rdi,[rip+0xc59a7b]        # 2e34123 <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x343>
    0x21da6a8: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21da6ad: mov    DWORD PTR [rsp+0xc],eax
    0x21da6b1: lea    rsi,[rsp+0xc]
    0x21da6b6: mov    rdi,rbx
    0x21da6b9: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da6be: lea    r14,[rsp+0x10]
    0x21da6c3: mov    rdi,rax
    0x21da6c6: mov    rsi,r14
    0x21da6c9: call   1ed3ea0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=(std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>&&)@plt>
    0x21da6ce: mov    rdi,r14
    0x21da6d1: call   1f1da80 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::~function()@plt>
    0x21da6d6: mov    rdx,QWORD PTR [rip+0x192da0b]        # 3b080e8 <GameCore::AI::VictorySupportFunctions::CanSeeSettleSpot(GameCore::Player::Instance const&, int, char const*)+0x192c8f8>
    0x21da6dd: lea    rdi,[rsp+0x10]
    0x21da6e2: xor    ecx,ecx
    0x21da6e4: mov    rsi,rbx
    0x21da6e7: call   1faf1f0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)> GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))@plt>
    0x21da6ec: lea    rdi,[rip+0xc59a3b]        # 2e3412e <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x34e>
    0x21da6f3: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21da6f8: mov    DWORD PTR [rsp+0xc],eax
    0x21da6fc: lea    rsi,[rsp+0xc]
    0x21da701: mov    rdi,rbx
    0x21da704: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da709: lea    r14,[rsp+0x10]
    0x21da70e: mov    rdi,rax
    0x21da711: mov    rsi,r14
    0x21da714: call   1ed3ea0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=(std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>&&)@plt>
    0x21da719: mov    rdi,r14
    0x21da71c: call   1f1da80 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::~function()@plt>
    0x21da721: mov    rdx,QWORD PTR [rip+0x19411c8]        # 3b1b8f0 <GameCore::AI::VictorySupportFunctions::FewCities(GameCore::Player::Instance const&, int, char const*)+0x19400a0>
    0x21da728: lea    rdi,[rsp+0x10]
    0x21da72d: xor    ecx,ecx
    0x21da72f: mov    rsi,rbx
    0x21da732: call   1faf1f0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)> GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))@plt>
    0x21da737: lea    rdi,[rip+0xc59a00]        # 2e3413e <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x35e>
    0x21da73e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21da743: mov    DWORD PTR [rsp+0xc],eax
    0x21da747: lea    rsi,[rsp+0xc]
    0x21da74c: mov    rdi,rbx
    0x21da74f: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da754: lea    r14,[rsp+0x10]
    0x21da759: mov    rdi,rax
    0x21da75c: mov    rsi,r14
    0x21da75f: call   1ed3ea0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=(std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>&&)@plt>
    0x21da764: mov    rdi,r14
    0x21da767: call   1f1da80 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::~function()@plt>
    0x21da76c: mov    rdx,QWORD PTR [rip+0x193ddc5]        # 3b18538 <GameCore::AI::VictorySupportFunctions::FewCityUnderThreat(GameCore::Player::Instance const&, int, char const*)+0x193ccc8>
    0x21da773: lea    rdi,[rsp+0x10]
    0x21da778: xor    ecx,ecx
    0x21da77a: mov    rsi,rbx
    0x21da77d: call   1faf1f0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)> GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))@plt>
    0x21da782: lea    rdi,[rip+0xc599c2]        # 2e3414b <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x36b>
    0x21da789: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21da78e: mov    DWORD PTR [rsp+0xc],eax
    0x21da792: lea    rsi,[rsp+0xc]
    0x21da797: mov    rdi,rbx
    0x21da79a: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da79f: lea    r14,[rsp+0x10]
    0x21da7a4: mov    rdi,rax
    0x21da7a7: mov    rsi,r14
    0x21da7aa: call   1ed3ea0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=(std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>&&)@plt>
    0x21da7af: mov    rdi,r14
    0x21da7b2: call   1f1da80 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::~function()@plt>
    0x21da7b7: mov    rdx,QWORD PTR [rip+0x1930e5a]        # 3b0b618 <GameCore::AI::VictorySupportFunctions::FewMajorWars(GameCore::Player::Instance const&, int, char const*)+0x192fcf8>
    0x21da7be: lea    rdi,[rsp+0x10]
    0x21da7c3: xor    ecx,ecx
    0x21da7c5: mov    rsi,rbx
    0x21da7c8: call   1faf1f0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)> GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))@plt>
    0x21da7cd: lea    rdi,[rip+0xc5998b]        # 2e3415f <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x37f>
    0x21da7d4: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21da7d9: mov    DWORD PTR [rsp+0xc],eax
    0x21da7dd: lea    rsi,[rsp+0xc]
    0x21da7e2: mov    rdi,rbx
    0x21da7e5: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da7ea: lea    r14,[rsp+0x10]
    0x21da7ef: mov    rdi,rax
    0x21da7f2: mov    rsi,r14
    0x21da7f5: call   1ed3ea0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=(std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>&&)@plt>
    0x21da7fa: mov    rdi,r14
    0x21da7fd: call   1f1da80 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::~function()@plt>
    0x21da802: mov    rdx,QWORD PTR [rip+0x192d04f]        # 3b07858 <GameCore::AI::VictorySupportFunctions::IsInDarkAge(GameCore::Player::Instance const&, int, char const*)+0x192bf18>
    0x21da809: lea    rdi,[rsp+0x10]
    0x21da80e: xor    ecx,ecx
    0x21da810: mov    rsi,rbx
    0x21da813: call   1faf1f0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)> GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))@plt>
    0x21da818: lea    rdi,[rip+0xc5994f]        # 2e3416e <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x38e>
    0x21da81f: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21da824: mov    DWORD PTR [rsp+0xc],eax
    0x21da828: lea    rsi,[rsp+0xc]
    0x21da82d: mov    rdi,rbx
    0x21da830: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da835: lea    r14,[rsp+0x10]
    0x21da83a: mov    rdi,rax
    0x21da83d: mov    rsi,r14
    0x21da840: call   1ed3ea0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=(std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>&&)@plt>
    0x21da845: mov    rdi,r14
    0x21da848: call   1f1da80 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::~function()@plt>
    0x21da84d: mov    rdx,QWORD PTR [rip+0x1932264]        # 3b0cab8 <GameCore::AI::VictorySupportFunctions::CallLuaFunction(GameCore::Player::Instance const&, int, char const*)+0x1931148>
    0x21da854: lea    rdi,[rsp+0x10]
    0x21da859: xor    ecx,ecx
    0x21da85b: mov    rsi,rbx
    0x21da85e: call   1faf1f0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)> GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))@plt>
    0x21da863: lea    rdi,[rip+0xc59913]        # 2e3417d <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x39d>
    0x21da86a: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21da86f: mov    DWORD PTR [rsp+0xc],eax
    0x21da873: lea    rsi,[rsp+0xc]
    0x21da878: mov    rdi,rbx
    0x21da87b: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da880: lea    r14,[rsp+0x10]
    0x21da885: mov    rdi,rax
    0x21da888: mov    rsi,r14
    0x21da88b: call   1ed3ea0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=(std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>&&)@plt>
    0x21da890: mov    rdi,r14
    0x21da893: call   1f1da80 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::~function()@plt>
    0x21da898: mov    rdx,QWORD PTR [rip+0x193fd71]        # 3b1a610 <GameCore::AI::VictorySupportFunctions::IsOnIsland(GameCore::Player::Instance const&, int, char const*)+0x193ebc0>
    0x21da89f: lea    rdi,[rsp+0x10]
    0x21da8a4: xor    ecx,ecx
    0x21da8a6: mov    rsi,rbx
    0x21da8a9: call   1faf1f0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)> GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))@plt>
    0x21da8ae: lea    rdi,[rip+0xc598da]        # 2e3418f <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x3af>
    0x21da8b5: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21da8ba: mov    DWORD PTR [rsp+0xc],eax
    0x21da8be: lea    rsi,[rsp+0xc]
    0x21da8c3: mov    rdi,rbx
    0x21da8c6: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da8cb: lea    r14,[rsp+0x10]
    0x21da8d0: mov    rdi,rax
    0x21da8d3: mov    rsi,r14
    0x21da8d6: call   1ed3ea0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=(std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>&&)@plt>
    0x21da8db: mov    rdi,r14
    0x21da8de: call   1f1da80 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::~function()@plt>
    0x21da8e3: mov    rdx,QWORD PTR [rip+0x192f35e]        # 3b09c48 <GameCore::AI::VictorySupportFunctions::CannotFoundReligion(GameCore::Player::Instance const&, int, char const*)+0x192e1d8>
    0x21da8ea: lea    rdi,[rsp+0x10]
    0x21da8ef: xor    ecx,ecx
    0x21da8f1: mov    rsi,rbx
    0x21da8f4: call   1faf1f0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)> GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))@plt>
    0x21da8f9: lea    rdi,[rip+0xc5989c]        # 2e3419c <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x3bc>
    0x21da900: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21da905: mov    DWORD PTR [rsp+0xc],eax
    0x21da909: lea    rsi,[rsp+0xc]
    0x21da90e: mov    rdi,rbx
    0x21da911: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da916: lea    r14,[rsp+0x10]
    0x21da91b: mov    rdi,rax
    0x21da91e: mov    rsi,r14
    0x21da921: call   1ed3ea0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=(std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>&&)@plt>
    0x21da926: mov    rdi,r14
    0x21da929: call   1f1da80 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::~function()@plt>
    0x21da92e: mov    rdx,QWORD PTR [rip+0x192fa6b]        # 3b0a3a0 <GameCore::AI::VictorySupportFunctions::HandicapBelow(GameCore::Player::Instance const&, int, char const*)+0x192e850>
    0x21da935: lea    rdi,[rsp+0x10]
    0x21da93a: xor    ecx,ecx
    0x21da93c: mov    rsi,rbx
    0x21da93f: call   1faf1f0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)> GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))@plt>
    0x21da944: lea    rdi,[rip+0xc59867]        # 2e341b2 <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x3d2>
    0x21da94b: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21da950: mov    DWORD PTR [rsp+0xc],eax
    0x21da954: lea    rsi,[rsp+0xc]
    0x21da959: mov    rdi,rbx
    0x21da95c: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da961: lea    r14,[rsp+0x10]
    0x21da966: mov    rdi,rax
    0x21da969: mov    rsi,r14
    0x21da96c: call   1ed3ea0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=(std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>&&)@plt>
    0x21da971: mov    rdi,r14
    0x21da974: call   1f1da80 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::~function()@plt>
    0x21da979: mov    rdx,QWORD PTR [rip+0x19392a8]        # 3b13c28 <GameCore::AI::VictorySupportFunctions::ReligionDestroyed(GameCore::Player::Instance const&, int, char const*)+0x19380b8>
    0x21da980: lea    rdi,[rsp+0x10]
    0x21da985: xor    ecx,ecx
    0x21da987: mov    rsi,rbx
    0x21da98a: call   1faf1f0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)> GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))@plt>
    0x21da98f: lea    rdi,[rip+0xc59831]        # 2e341c7 <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x3e7>
    0x21da996: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21da99b: mov    DWORD PTR [rsp+0xc],eax
    0x21da99f: lea    rsi,[rsp+0xc]
    0x21da9a4: mov    rdi,rbx
    0x21da9a7: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da9ac: lea    r14,[rsp+0x10]
    0x21da9b1: mov    rdi,rax
    0x21da9b4: mov    rsi,r14
    0x21da9b7: call   1ed3ea0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=(std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>&&)@plt>
    0x21da9bc: mov    rdi,r14
    0x21da9bf: call   1f1da80 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::~function()@plt>
    0x21da9c4: mov    rdx,QWORD PTR [rip+0x193212d]        # 3b0caf8 <GameCore::AI::VictorySupportFunctions::IsNotMajorCiv(GameCore::Player::Instance const&, int, char const*)+0x1930e68>
    0x21da9cb: lea    rdi,[rsp+0x10]
    0x21da9d0: xor    ecx,ecx
    0x21da9d2: mov    rsi,rbx
    0x21da9d5: call   1faf1f0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)> GameCore::Message::Slot<GameCore::AI::VictorySupportFunctions, bool, GameCore::Player::Instance const&, int, char const*>(GameCore::AI::VictorySupportFunctions*, bool (GameCore::AI::VictorySupportFunctions::*)(GameCore::Player::Instance const&, int, char const*))@plt>
    0x21da9da: lea    rdi,[rip+0xc597f9]        # 2e341da <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x3fa>
    0x21da9e1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21da9e6: mov    DWORD PTR [rsp+0xc],eax
    0x21da9ea: lea    rsi,[rsp+0xc]
    0x21da9ef: mov    rdi,rbx
    0x21da9f2: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21da9f7: lea    rbx,[rsp+0x10]
    0x21da9fc: mov    rdi,rax
    0x21da9ff: mov    rsi,rbx
    0x21daa02: call   1ed3ea0 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator=(std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>&&)@plt>
    0x21daa07: mov    rdi,rbx
    0x21daa0a: call   1f1da80 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::~function()@plt>
    0x21daa0f: add    rsp,0x48
    0x21daa13: pop    rbx
    0x21daa14: pop    r14
    0x21daa16: ret
    0x21daa17: jmp    21daa4d
    0x21daa19: jmp    21daa4d
    0x21daa1b: jmp    21daa4d
    0x21daa1d: jmp    21daa4d
    0x21daa1f: jmp    21daa4d
    0x21daa21: jmp    21daa4d
    0x21daa23: jmp    21daa4d
    0x21daa25: jmp    21daa4d
    0x21daa27: jmp    21daa4d
    0x21daa29: jmp    21daa4d
    0x21daa2b: jmp    21daa4d
    0x21daa2d: jmp    21daa4d
    0x21daa2f: jmp    21daa4d
    0x21daa31: jmp    21daa4d
    0x21daa33: jmp    21daa4d
    0x21daa35: jmp    21daa4d
    0x21daa37: jmp    21daa4d
    0x21daa39: jmp    21daa4d
    0x21daa3b: jmp    21daa4d
    0x21daa3d: jmp    21daa4d
    0x21daa3f: jmp    21daa4d
    0x21daa41: jmp    21daa4d
    0x21daa43: jmp    21daa4d
    0x21daa45: jmp    21daa4d
    0x21daa47: jmp    21daa4d
    0x21daa49: jmp    21daa4d
    0x21daa4b: jmp    21daa4d
    0x21daa4d: mov    rbx,rax
    0x21daa50: lea    rdi,[rsp+0x10]
    0x21daa55: call   1f1da80 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::~function()@plt>
    0x21daa5a: mov    rdi,rbx
    0x21daa5d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21d9f10";
}
// XP2 pending 0x21dbca0
void GameCore::AI::VictorySupportFunctions::Uninitialize() {
    /* XP2 assembly
    0x21dbca0: jmp    1f48550 <eastl::hashtable<unsigned int, eastl::pair<unsigned int const, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)> >, eastl::allocator, eastl::use_first<eastl::pair<unsigned int const, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)> > >, eastl::equal_to<unsigned int>, eastl::hash<unsigned int>, eastl::mod_range_hashing, eastl::default_ranged_hash, eastl::prime_rehash_policy, false, true, true>::clear()@plt>
    */
    throw "TODO: reconstruct 0x21dbca0";
}
// XP2 pending 0x21d9db0
bool GameCore::AI::VictorySupportFunctions::MeetsCondition(uint conditionHash, const GameCore::Player::Instance & player, int threshold, const char * stringVal) {
    /* XP2 assembly
    0x21d9db0: push   rbp
    0x21d9db1: push   r15
    0x21d9db3: push   r14
    0x21d9db5: push   r13
    0x21d9db7: push   r12
    0x21d9db9: push   rbx
    0x21d9dba: sub    rsp,0x28
    0x21d9dbe: mov    r14,r8
    0x21d9dc1: mov    r15d,ecx
    0x21d9dc4: mov    r12,rdx
    0x21d9dc7: mov    rbp,rdi
    0x21d9dca: mov    DWORD PTR [rsp+0x4],esi
    0x21d9dce: lea    r13,[rsp+0x18]
    0x21d9dd3: lea    rdx,[rsp+0x4]
    0x21d9dd8: mov    rdi,r13
    0x21d9ddb: mov    rsi,rbp
    0x21d9dde: call   1e52c70 <eastl::hashtable<unsigned int, eastl::pair<unsigned int const, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)> >, eastl::allocator, eastl::use_first<eastl::pair<unsigned int const, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)> > >, eastl::equal_to<unsigned int>, eastl::hash<unsigned int>, eastl::mod_range_hashing, eastl::default_ranged_hash, eastl::prime_rehash_policy, false, true, true>::find(unsigned int const&)@plt>
    0x21d9de3: lea    rbx,[rsp+0x8]
    0x21d9de8: mov    rdi,rbx
    0x21d9deb: mov    rsi,rbp
    0x21d9dee: call   1f83780 <eastl::hashtable<unsigned int, eastl::pair<unsigned int const, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)> >, eastl::allocator, eastl::use_first<eastl::pair<unsigned int const, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)> > >, eastl::equal_to<unsigned int>, eastl::hash<unsigned int>, eastl::mod_range_hashing, eastl::default_ranged_hash, eastl::prime_rehash_policy, false, true, true>::end()@plt>
    0x21d9df3: mov    rdi,r13
    0x21d9df6: mov    rsi,rbx
    0x21d9df9: call   1e77d00 <bool eastl::operator!=<eastl::pair<unsigned int const, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)> >, false>(eastl::hashtable_iterator_base<eastl::pair<unsigned int const, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)> >, false> const&, eastl::hashtable_iterator_base<eastl::pair<unsigned int const, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)> >, false> const&)@plt>
    0x21d9dfe: test   al,al
    0x21d9e00: je     21d9e22
    0x21d9e02: lea    rsi,[rsp+0x4]
    0x21d9e07: mov    rdi,rbp
    0x21d9e0a: call   1f48c20 <eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>::operator[](unsigned int const&)@plt>
    0x21d9e0f: mov    rdi,rax
    0x21d9e12: mov    rsi,r12
    0x21d9e15: mov    edx,r15d
    0x21d9e18: mov    rcx,r14
    0x21d9e1b: call   1e70e20 <std::__1::function<bool (GameCore::Player::Instance const&, int, char const*)>::operator()(GameCore::Player::Instance const&, int, char const*) const@plt>
    0x21d9e20: jmp    21d9e24
    0x21d9e22: xor    eax,eax
    0x21d9e24: add    rsp,0x28
    0x21d9e28: pop    rbx
    0x21d9e29: pop    r12
    0x21d9e2b: pop    r13
    0x21d9e2d: pop    r14
    0x21d9e2f: pop    r15
    0x21d9e31: pop    rbp
    0x21d9e32: ret
    */
    throw "TODO: reconstruct 0x21d9db0";
}
// XP2 pending 0x21dbcb0
bool GameCore::AI::VictorySupportFunctions::GoodYieldCity(const GameCore::Player::Instance & player, int threshold, GameCore::YieldTypes yield) {
    /* XP2 assembly
    0x21dbcb0: push   rbp
    0x21dbcb1: push   r15
    0x21dbcb3: push   r14
    0x21dbcb5: push   r13
    0x21dbcb7: push   r12
    0x21dbcb9: push   rbx
    0x21dbcba: sub    rsp,0x28
    0x21dbcbe: mov    r14d,ecx
    0x21dbcc1: mov    r15d,edx
    0x21dbcc4: mov    rdi,rsi
    0x21dbcc7: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x21dbccc: mov    rdi,rax
    0x21dbccf: call   1e17130 <GameCore::Player::Cities::GetList() const@plt>
    0x21dbcd4: mov    rbx,rax
    0x21dbcd7: mov    rdi,rbx
    0x21dbcda: call   1f56590 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::begin() const@plt>
    0x21dbcdf: mov    QWORD PTR [rsp+0x10],rax
    0x21dbce4: mov    rdi,rbx
    0x21dbce7: call   1f3a150 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::end() const@plt>
    0x21dbcec: mov    QWORD PTR [rsp+0x8],rax
    0x21dbcf1: lea    rdi,[rsp+0x10]
    0x21dbcf6: lea    rsi,[rsp+0x8]
    0x21dbcfb: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x21dbd00: test   al,al
    0x21dbd02: je     21dbd71
    0x21dbd04: lea    rbx,[rsp+0x10]
    0x21dbd09: lea    r12,[rsp+0x20]
    0x21dbd0e: lea    rbp,[rsp+0x18]
    0x21dbd13: lea    r13,[rsp+0x8]
    0x21dbd18: nop    DWORD PTR [rax+rax*1+0x0]
    0x21dbd20: mov    rdi,rbx
    0x21dbd23: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x21dbd28: mov    rdi,rax
    0x21dbd2b: call   1fb6920 <GameCore::City::Instance::GetCityBuildAI() const@plt>
    0x21dbd30: xor    ecx,ecx
    0x21dbd32: mov    rdi,r12
    0x21dbd35: mov    rsi,rax
    0x21dbd38: mov    edx,r14d
    0x21dbd3b: call   1eee2d0 <GameCore::AI::CityBuild::YieldAdvantage(GameCore::YieldTypes, bool) const@plt>
    0x21dbd40: mov    rdi,rbp
    0x21dbd43: mov    esi,r15d
    0x21dbd46: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21dbd4b: mov    rdi,r12
    0x21dbd4e: mov    rsi,rbp
    0x21dbd51: call   1f46d50 <FixedPointT<8u>::operator>=(FixedPointT<8u> const&) const@plt>
    0x21dbd56: test   al,al
    0x21dbd58: jne    21dbd75
    0x21dbd5a: mov    rdi,rbx
    0x21dbd5d: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x21dbd62: mov    rdi,rbx
    0x21dbd65: mov    rsi,r13
    0x21dbd68: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x21dbd6d: test   al,al
    0x21dbd6f: jne    21dbd20
    0x21dbd71: xor    eax,eax
    0x21dbd73: jmp    21dbd77
    0x21dbd75: mov    al,0x1
    0x21dbd77: add    rsp,0x28
    0x21dbd7b: pop    rbx
    0x21dbd7c: pop    r12
    0x21dbd7e: pop    r13
    0x21dbd80: pop    r14
    0x21dbd82: pop    r15
    0x21dbd84: pop    rbp
    0x21dbd85: ret
    */
    throw "TODO: reconstruct 0x21dbcb0";
}
// XP2 pending 0x21dbd90
bool GameCore::AI::VictorySupportFunctions::GoodYieldEmpire(const GameCore::Player::Instance & player, int threshold, GameCore::YieldTypes yield) {
    /* XP2 assembly
    0x21dbd90: push   rbp
    0x21dbd91: push   r15
    0x21dbd93: push   r14
    0x21dbd95: push   r13
    0x21dbd97: push   r12
    0x21dbd99: push   rbx
    0x21dbd9a: sub    rsp,0x28
    0x21dbd9e: mov    ebx,ecx
    0x21dbda0: mov    DWORD PTR [rsp+0x8],edx
    0x21dbda4: mov    rbp,rsi
    0x21dbda7: mov    rdi,rbp
    0x21dbdaa: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x21dbdaf: mov    rdi,rsp
    0x21dbdb2: mov    ecx,0x1
    0x21dbdb7: mov    rsi,rax
    0x21dbdba: mov    DWORD PTR [rsp+0xc],ebx
    0x21dbdbe: mov    edx,ebx
    0x21dbdc0: call   1eba5f0 <GameCore::Player::Stats::GetYield(GameCore::YieldTypes, bool) const@plt>
    0x21dbdc5: mov    QWORD PTR [rsp+0x18],rbp
    0x21dbdca: mov    rdi,rbp
    0x21dbdcd: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x21dbdd2: mov    QWORD PTR [rsp+0x10],rax
    0x21dbdd7: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x21dbddc: mov    rdi,rax
    0x21dbddf: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x21dbde4: mov    rbx,rax
    0x21dbde7: mov    rdi,rbx
    0x21dbdea: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x21dbdef: mov    rbp,rax
    0x21dbdf2: mov    rdi,rbx
    0x21dbdf5: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x21dbdfa: mov    r13,rax
    0x21dbdfd: cmp    rbp,r13
    0x21dbe00: je     21dbe9f
    0x21dbe06: xor    r14d,r14d
    0x21dbe09: xor    r12d,r12d
    0x21dbe0c: nop    DWORD PTR [rax+0x0]
    0x21dbe10: mov    rdi,QWORD PTR [rbp+0x0]
    0x21dbe14: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21dbe19: mov    r15d,eax
    0x21dbe1c: mov    rdi,QWORD PTR [rsp+0x18]
    0x21dbe21: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21dbe26: cmp    r15d,eax
    0x21dbe29: jne    21dbe40
    0x21dbe2b: add    r14d,0x1
    0x21dbe2f: add    r12d,0x1
    0x21dbe33: jmp    21dbe90
    0x21dbe35: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21dbe40: mov    rdi,QWORD PTR [rbp+0x0]
    0x21dbe44: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21dbe49: mov    rdi,QWORD PTR [rsp+0x10]
    0x21dbe4e: mov    esi,eax
    0x21dbe50: call   1fb9448 <GameCore::Player::Diplomacy::HasMet(GameCore::PlayerTypes) const@plt>
    0x21dbe55: test   al,al
    0x21dbe57: je     21dbe90
    0x21dbe59: add    r12d,0x1
    0x21dbe5d: mov    rdi,QWORD PTR [rbp+0x0]
    0x21dbe61: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x21dbe66: mov    ecx,0x1
    0x21dbe6b: lea    rbx,[rsp+0x20]
    0x21dbe70: mov    rdi,rbx
    0x21dbe73: mov    rsi,rax
    0x21dbe76: mov    edx,DWORD PTR [rsp+0xc]
    0x21dbe7a: call   1eba5f0 <GameCore::Player::Stats::GetYield(GameCore::YieldTypes, bool) const@plt>
    0x21dbe7f: mov    rdi,rbx
    0x21dbe82: mov    rsi,rsp
    0x21dbe85: call   1f09140 <FixedPointT<8u>::operator<=(FixedPointT<8u> const&) const@plt>
    0x21dbe8a: movzx  eax,al
    0x21dbe8d: add    r14d,eax
    0x21dbe90: add    rbp,0x8
    0x21dbe94: cmp    r13,rbp
    0x21dbe97: jne    21dbe10
    0x21dbe9d: jmp    21dbea5
    0x21dbe9f: xor    r12d,r12d
    0x21dbea2: xor    r14d,r14d
    0x21dbea5: imul   r12d,DWORD PTR [rsp+0x8]
    0x21dbeab: movsxd rax,r12d
    0x21dbeae: imul   rax,rax,0x51eb851f
    0x21dbeb5: mov    rcx,rax
    0x21dbeb8: shr    rcx,0x3f
    0x21dbebc: sar    rax,0x25
    0x21dbec0: add    eax,ecx
    0x21dbec2: cmp    r14d,eax
    0x21dbec5: setge  al
    0x21dbec8: add    rsp,0x28
    0x21dbecc: pop    rbx
    0x21dbecd: pop    r12
    0x21dbecf: pop    r13
    0x21dbed1: pop    r14
    0x21dbed3: pop    r15
    0x21dbed5: pop    rbp
    0x21dbed6: ret
    */
    throw "TODO: reconstruct 0x21dbd90";
}
// XP2 pending 0x21dbee0
bool GameCore::AI::VictorySupportFunctions::HasGreatPerson(const GameCore::Player::Instance & player, int threshold, const GameCore::Definition::GreatPersonClass * gpType) {
    /* XP2 assembly
    0x21dbee0: push   rbp
    0x21dbee1: push   r15
    0x21dbee3: push   r14
    0x21dbee5: push   rbx
    0x21dbee6: push   rax
    0x21dbee7: mov    r14d,edx
    0x21dbeea: mov    rbx,rsi
    0x21dbeed: test   rcx,rcx
    0x21dbef0: je     21dbf22
    0x21dbef2: mov    rdi,rcx
    0x21dbef5: call   1e0b030 <GameCore::Definition::GreatPersonClass::GetCollectionIndex() const@plt>
    0x21dbefa: mov    r15d,eax
    0x21dbefd: call   1ee6b80 <GameCore::Game::GreatPeople::Get()@plt>
    0x21dbf02: mov    rbp,rax
    0x21dbf05: mov    rdi,rbx
    0x21dbf08: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21dbf0d: mov    rdi,rbp
    0x21dbf10: mov    esi,r15d
    0x21dbf13: mov    edx,eax
    0x21dbf15: call   1e88440 <GameCore::Game::GreatPeople::CountPeopleReceivedByPlayer(GameCore::GreatPersonClassTypes, GameCore::PlayerTypes) const@plt>
    0x21dbf1a: cmp    eax,r14d
    0x21dbf1d: setge  al
    0x21dbf20: jmp    21dbf24
    0x21dbf22: xor    eax,eax
    0x21dbf24: add    rsp,0x8
    0x21dbf28: pop    rbx
    0x21dbf29: pop    r14
    0x21dbf2b: pop    r15
    0x21dbf2d: pop    rbp
    0x21dbf2e: ret
    */
    throw "TODO: reconstruct 0x21dbee0";
}
// XP2 pending 0x21dbf30
bool GameCore::AI::VictorySupportFunctions::IsInEra(const GameCore::Player::Instance & player, int, uint eraHash) {
    /* XP2 assembly
    0x21dbf30: push   rbp
    0x21dbf31: push   r15
    0x21dbf33: push   r14
    0x21dbf35: push   rbx
    0x21dbf36: push   rax
    0x21dbf37: mov    ebx,ecx
    0x21dbf39: mov    r14,rsi
    0x21dbf3c: call   1f0c300 <GameCore::Definitions::GetEraDefinitions()@plt>
    0x21dbf41: mov    rdi,rax
    0x21dbf44: mov    esi,ebx
    0x21dbf46: call   1f08c60 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::Find(unsigned int) const@plt>
    0x21dbf4b: mov    rbx,rax
    0x21dbf4e: test   rbx,rbx
    0x21dbf51: je     21dbf94
    0x21dbf53: mov    rdi,r14
    0x21dbf56: call   1e09b80 <GameCore::Player::Instance::GetEra() const@plt>
    0x21dbf5b: cmp    eax,0xffffffff
    0x21dbf5e: je     21dbf94
    0x21dbf60: call   1f0c300 <GameCore::Definitions::GetEraDefinitions()@plt>
    0x21dbf65: mov    r15,rax
    0x21dbf68: mov    rdi,r14
    0x21dbf6b: call   1e09b80 <GameCore::Player::Instance::GetEra() const@plt>
    0x21dbf70: mov    rdi,r15
    0x21dbf73: mov    esi,eax
    0x21dbf75: call   1e4cae0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::At(unsigned int) const@plt>
    0x21dbf7a: mov    rdi,rax
    0x21dbf7d: call   1e563b0 <GameCore::Definition::Era::GetChronologyIndex() const@plt>
    0x21dbf82: mov    ebp,eax
    0x21dbf84: mov    rdi,rbx
    0x21dbf87: call   1e563b0 <GameCore::Definition::Era::GetChronologyIndex() const@plt>
    0x21dbf8c: mov    ecx,eax
    0x21dbf8e: mov    al,0x1
    0x21dbf90: cmp    ebp,ecx
    0x21dbf92: jge    21dbf96
    0x21dbf94: xor    eax,eax
    0x21dbf96: add    rsp,0x8
    0x21dbf9a: pop    rbx
    0x21dbf9b: pop    r14
    0x21dbf9d: pop    r15
    0x21dbf9f: pop    rbp
    0x21dbfa0: ret
    */
    throw "TODO: reconstruct 0x21dbf30";
}
// XP2 pending 0x21daab0
bool GameCore::AI::VictorySupportFunctions::FoundedReligion(const GameCore::Player::Instance & player, int threshold, const char *) {
    /* XP2 assembly
    0x21daab0: push   rax
    0x21daab1: mov    rdi,rsi
    0x21daab4: call   1e76360 <GameCore::Player::Instance::GetReligion() const@plt>
    0x21daab9: mov    rdi,rax
    0x21daabc: pop    rax
    0x21daabd: jmp    1e6bd90 <GameCore::Player::Religion::HasCreatedReligion() const@plt>
    */
    throw "TODO: reconstruct 0x21daab0";
}
// XP2 pending 0x21daad0
bool GameCore::AI::VictorySupportFunctions::UnconvertedCities(const GameCore::Player::Instance & player, int threshold, const char *) {
    /* XP2 assembly
    0x21daad0: push   rbp
    0x21daad1: push   r15
    0x21daad3: push   r14
    0x21daad5: push   rbx
    0x21daad6: push   rax
    0x21daad7: mov    r14d,edx
    0x21daada: mov    rdi,rsi
    0x21daadd: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x21daae2: mov    rdi,rax
    0x21daae5: call   1ef03a0 <GameCore::AI::Targets::GetKnowledgeBase() const@plt>
    0x21daaea: mov    rdi,rax
    0x21daaed: call   1e99320 <GameCore::AI::CivKnowledge::GetKnownCities() const@plt>
    0x21daaf2: mov    rbp,rax
    0x21daaf5: mov    rdi,rbp
    0x21daaf8: call   1f70f00 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x21daafd: mov    rbx,rax
    0x21dab00: mov    rdi,rbp
    0x21dab03: call   1e71510 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x21dab08: mov    r15,rax
    0x21dab0b: xor    ebp,ebp
    0x21dab0d: cmp    rbx,r15
    0x21dab10: je     21dab3d
    0x21dab12: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21dab20: mov    rdi,rbx
    0x21dab23: call   1ea0be0 <GameCore::AI::CityKnowledge::GetReligion() const@plt>
    0x21dab28: xor    ecx,ecx
    0x21dab2a: test   eax,eax
    0x21dab2c: setle  cl
    0x21dab2f: add    ebp,ecx
    0x21dab31: add    rbx,0xe0
    0x21dab38: cmp    r15,rbx
    0x21dab3b: jne    21dab20
    0x21dab3d: cmp    ebp,r14d
    0x21dab40: setge  al
    0x21dab43: add    rsp,0x8
    0x21dab47: pop    rbx
    0x21dab48: pop    r14
    0x21dab4a: pop    r15
    0x21dab4c: pop    rbp
    0x21dab4d: ret
    */
    throw "TODO: reconstruct 0x21daad0";
}
// XP2 pending 0x21dac90
bool GameCore::AI::VictorySupportFunctions::HasGreatWorks(const GameCore::Player::Instance & player, int threshold, const char *) {
    /* XP2 assembly
    0x21dac90: push   rbp
    0x21dac91: push   r15
    0x21dac93: push   r14
    0x21dac95: push   r13
    0x21dac97: push   r12
    0x21dac99: push   rbx
    0x21dac9a: push   rax
    0x21dac9b: mov    r14d,edx
    0x21dac9e: mov    r15,rsi
    0x21daca1: call   1f532a0 <GameCore::Game::Culture::Get()@plt>
    0x21daca6: mov    rdi,rax
    0x21daca9: call   1f70f10 <GameCore::Game::Culture::GetGreatWorks() const@plt>
    0x21dacae: mov    rbx,rax
    0x21dacb1: mov    rdi,rbx
    0x21dacb4: call   1eb35b0 <eastl::vector<GameCore::Game::GreatWork, eastl::allocator>::begin() const@plt>
    0x21dacb9: mov    rbp,rax
    0x21dacbc: mov    rdi,rbx
    0x21dacbf: call   1f5c4f0 <eastl::vector<GameCore::Game::GreatWork, eastl::allocator>::end() const@plt>
    0x21dacc4: mov    r12,rax
    0x21dacc7: xor    ebx,ebx
    0x21dacc9: cmp    rbp,r12
    0x21daccc: je     21dacef
    0x21dacce: xchg   ax,ax
    0x21dacd0: mov    r13d,DWORD PTR [rbp+0x4]
    0x21dacd4: mov    rdi,r15
    0x21dacd7: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21dacdc: xor    ecx,ecx
    0x21dacde: cmp    r13d,eax
    0x21dace1: sete   cl
    0x21dace4: add    ebx,ecx
    0x21dace6: add    rbp,0x18
    0x21dacea: cmp    r12,rbp
    0x21daced: jne    21dacd0
    0x21dacef: cmp    ebx,r14d
    0x21dacf2: setge  al
    0x21dacf5: add    rsp,0x8
    0x21dacf9: pop    rbx
    0x21dacfa: pop    r12
    0x21dacfc: pop    r13
    0x21dacfe: pop    r14
    0x21dad00: pop    r15
    0x21dad02: pop    rbp
    0x21dad03: ret
    */
    throw "TODO: reconstruct 0x21dac90";
}
// XP2 pending 0x21dad10
bool GameCore::AI::VictorySupportFunctions::TouristsTaken(const GameCore::Player::Instance & player, int threshold, const char *) {
    /* XP2 assembly
    0x21dad10: push   rbp
    0x21dad11: push   r15
    0x21dad13: push   r14
    0x21dad15: push   r13
    0x21dad17: push   r12
    0x21dad19: push   rbx
    0x21dad1a: push   rax
    0x21dad1b: mov    r14d,edx
    0x21dad1e: mov    r15,rsi
    0x21dad21: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x21dad26: mov    rdi,rax
    0x21dad29: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x21dad2e: mov    rbp,rax
    0x21dad31: mov    rdi,rbp
    0x21dad34: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x21dad39: mov    rbx,rax
    0x21dad3c: mov    rdi,rbp
    0x21dad3f: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x21dad44: mov    r12,rax
    0x21dad47: xor    r13d,r13d
    0x21dad4a: cmp    rbx,r12
    0x21dad4d: je     21dadbb
    0x21dad4f: nop
    0x21dad50: mov    rdi,QWORD PTR [rbx]
    0x21dad53: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21dad58: mov    ebp,eax
    0x21dad5a: mov    rdi,r15
    0x21dad5d: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21dad62: cmp    ebp,eax
    0x21dad64: je     21dad7d
    0x21dad66: mov    rdi,QWORD PTR [rbx]
    0x21dad69: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x21dad6e: mov    rdi,rax
    0x21dad71: call   1e03a10 <GameCore::Player::Culture::GetStaycationers() const@plt>
    0x21dad76: cmp    r13d,eax
    0x21dad79: cmovl  r13d,eax
    0x21dad7d: add    rbx,0x8
    0x21dad81: cmp    r12,rbx
    0x21dad84: jne    21dad50
    0x21dad86: test   r13d,r13d
    0x21dad89: jle    21dadb8
    0x21dad8b: mov    rdi,r15
    0x21dad8e: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x21dad93: mov    rdi,rax
    0x21dad96: call   1e893e0 <GameCore::Player::Culture::GetTouristsTo() const@plt>
    0x21dad9b: imul   r13d,r14d
    0x21dad9f: cvtsi2ss xmm0,r13d
    0x21dada4: mulss  xmm0,DWORD PTR [rip+0xc22dd8]        # 2dfdb84 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x54>
    0x21dadac: cvttss2si ecx,xmm0
    0x21dadb0: cmp    eax,ecx
    0x21dadb2: setge  r13b
    0x21dadb6: jmp    21dadbb
    0x21dadb8: xor    r13d,r13d
    0x21dadbb: mov    eax,r13d
    0x21dadbe: add    rsp,0x8
    0x21dadc2: pop    rbx
    0x21dadc3: pop    r12
    0x21dadc5: pop    r13
    0x21dadc7: pop    r14
    0x21dadc9: pop    r15
    0x21dadcb: pop    rbp
    0x21dadcc: ret
    */
    throw "TODO: reconstruct 0x21dad10";
}
// XP2 pending 0x21dadd0
bool GameCore::AI::VictorySupportFunctions::HasTakenCapital(const GameCore::Player::Instance & player, int threshold, const char *) {
    /* XP2 assembly
    0x21dadd0: push   rbp
    0x21dadd1: push   r15
    0x21dadd3: push   r14
    0x21dadd5: push   r13
    0x21dadd7: push   r12
    0x21dadd9: push   rbx
    0x21dadda: sub    rsp,0x18
    0x21dadde: mov    r14d,edx
    0x21dade1: mov    r15,rsi
    0x21dade4: mov    rdi,r15
    0x21dade7: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x21dadec: mov    rbx,rax
    0x21dadef: mov    rdi,rbx
    0x21dadf2: call   1f00c70 <GameCore::Player::Cities::begin() const@plt>
    0x21dadf7: mov    QWORD PTR [rsp+0x10],rax
    0x21dadfc: mov    rdi,rbx
    0x21dadff: call   1f27f60 <GameCore::Player::Cities::end() const@plt>
    0x21dae04: mov    QWORD PTR [rsp+0x8],rax
    0x21dae09: lea    rdi,[rsp+0x10]
    0x21dae0e: lea    rsi,[rsp+0x8]
    0x21dae13: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x21dae18: xor    r13d,r13d
    0x21dae1b: test   al,al
    0x21dae1d: je     21dae7a
    0x21dae1f: xor    r13d,r13d
    0x21dae22: lea    rbp,[rsp+0x10]
    0x21dae27: lea    r12,[rsp+0x8]
    0x21dae2c: nop    DWORD PTR [rax+0x0]
    0x21dae30: mov    rdi,rbp
    0x21dae33: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x21dae38: mov    rbx,rax
    0x21dae3b: mov    rdi,rbx
    0x21dae3e: call   1f0a7c0 <GameCore::City::Instance::IsOriginalCapital() const@plt>
    0x21dae43: test   al,al
    0x21dae45: je     21dae63
    0x21dae47: mov    rdi,rbx
    0x21dae4a: call   1f5db80 <GameCore::City::IInstance::GetOriginalOwner() const@plt>
    0x21dae4f: mov    ebx,eax
    0x21dae51: mov    rdi,r15
    0x21dae54: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21dae59: xor    ecx,ecx
    0x21dae5b: cmp    ebx,eax
    0x21dae5d: setne  cl
    0x21dae60: add    r13d,ecx
    0x21dae63: mov    rdi,rbp
    0x21dae66: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x21dae6b: mov    rdi,rbp
    0x21dae6e: mov    rsi,r12
    0x21dae71: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x21dae76: test   al,al
    0x21dae78: jne    21dae30
    0x21dae7a: cmp    r13d,r14d
    0x21dae7d: setge  al
    0x21dae80: add    rsp,0x18
    0x21dae84: pop    rbx
    0x21dae85: pop    r12
    0x21dae87: pop    r13
    0x21dae89: pop    r14
    0x21dae8b: pop    r15
    0x21dae8d: pop    rbp
    0x21dae8e: ret
    */
    throw "TODO: reconstruct 0x21dadd0";
}
// XP2 pending 0x21dae90
bool GameCore::AI::VictorySupportFunctions::HasOpponents(const GameCore::Player::Instance & player, int threshold, const char *) {
    /* XP2 assembly
    0x21dae90: push   rbp
    0x21dae91: push   r15
    0x21dae93: push   r14
    0x21dae95: push   r12
    0x21dae97: push   rbx
    0x21dae98: mov    r14d,edx
    0x21dae9b: mov    rdi,rsi
    0x21dae9e: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x21daea3: mov    r12,rax
    0x21daea6: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x21daeab: mov    rdi,rax
    0x21daeae: call   1f67580 <GameCore::Player::Manager::GetAliveMajorIDs() const@plt>
    0x21daeb3: mov    r15,rax
    0x21daeb6: mov    rdi,r15
    0x21daeb9: call   1e93750 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x21daebe: mov    rbp,rax
    0x21daec1: mov    rdi,r15
    0x21daec4: call   1e53530 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x21daec9: mov    r15,rax
    0x21daecc: xor    ebx,ebx
    0x21daece: cmp    rbp,r15
    0x21daed1: je     21daf1c
    0x21daed3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21daee0: mov    esi,DWORD PTR [rbp+0x0]
    0x21daee3: mov    rdi,r12
    0x21daee6: call   1ec31a0 <GameCore::Player::Diplomacy::HasDenounced(GameCore::PlayerTypes) const@plt>
    0x21daeeb: test   al,al
    0x21daeed: jne    21daf10
    0x21daeef: mov    esi,DWORD PTR [rbp+0x0]
    0x21daef2: mov    rdi,r12
    0x21daef5: call   1e083b0 <GameCore::Player::Diplomacy::HasBeenDenouncedBy(GameCore::PlayerTypes) const@plt>
    0x21daefa: test   al,al
    0x21daefc: jne    21daf10
    0x21daefe: mov    esi,DWORD PTR [rbp+0x0]
    0x21daf01: mov    rdi,r12
    0x21daf04: call   1fb8b98 <GameCore::Player::Diplomacy::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x21daf09: test   al,al
    0x21daf0b: je     21daf13
    0x21daf0d: nop    DWORD PTR [rax]
    0x21daf10: add    ebx,0x1
    0x21daf13: add    rbp,0x4
    0x21daf17: cmp    r15,rbp
    0x21daf1a: jne    21daee0
    0x21daf1c: cmp    ebx,r14d
    0x21daf1f: setge  al
    0x21daf22: pop    rbx
    0x21daf23: pop    r12
    0x21daf25: pop    r14
    0x21daf27: pop    r15
    0x21daf29: pop    rbp
    0x21daf2a: ret
    */
    throw "TODO: reconstruct 0x21dae90";
}
// XP2 pending 0x21daf30
bool GameCore::AI::VictorySupportFunctions::AheadInMilitary(const GameCore::Player::Instance & player, int threshold, const char *) {
    /* XP2 assembly
    0x21daf30: push   rbp
    0x21daf31: push   r15
    0x21daf33: push   r14
    0x21daf35: push   r12
    0x21daf37: push   rbx
    0x21daf38: mov    r12d,edx
    0x21daf3b: mov    rbp,rsi
    0x21daf3e: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x21daf43: mov    rdi,rax
    0x21daf46: call   1fb9790 <GameCore::Player::Manager::GetAliveMajorsCount() const@plt>
    0x21daf4b: mov    ebx,eax
    0x21daf4d: mov    rdi,rbp
    0x21daf50: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x21daf55: mov    esi,0xffffffff
    0x21daf5a: mov    edx,0x1
    0x21daf5f: mov    rdi,rax
    0x21daf62: call   1ee8610 <GameCore::Player::Stats::GetMilitaryStrength(GameCore::DomainTypes, bool) const@plt>
    0x21daf67: mov    r14d,eax
    0x21daf6a: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x21daf6f: mov    rdi,rax
    0x21daf72: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x21daf77: mov    r15,rax
    0x21daf7a: mov    rdi,r15
    0x21daf7d: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x21daf82: mov    rbp,rax
    0x21daf85: mov    rdi,r15
    0x21daf88: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x21daf8d: mov    r15,rax
    0x21daf90: cmp    rbp,r15
    0x21daf93: je     21daff1
    0x21daf95: cvtsi2ss xmm0,r12d
    0x21daf9a: mulss  xmm0,DWORD PTR [rip+0xc22be2]        # 2dfdb84 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x54>
    0x21dafa2: cvtsi2ss xmm1,ebx
    0x21dafa6: mulss  xmm1,xmm0
    0x21dafaa: addss  xmm1,DWORD PTR [rip+0xc213a2]        # 2dfc354 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xa4>
    0x21dafb2: cvttss2si r12d,xmm1
    0x21dafb7: nop    WORD PTR [rax+rax*1+0x0]
    0x21dafc0: mov    rdi,QWORD PTR [rbp+0x0]
    0x21dafc4: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x21dafc9: mov    esi,0xffffffff
    0x21dafce: mov    edx,0x1
    0x21dafd3: mov    rdi,rax
    0x21dafd6: call   1ee8610 <GameCore::Player::Stats::GetMilitaryStrength(GameCore::DomainTypes, bool) const@plt>
    0x21dafdb: cmp    eax,r14d
    0x21dafde: jle    21dafe8
    0x21dafe0: add    ebx,0xffffffff
    0x21dafe3: cmp    ebx,r12d
    0x21dafe6: jle    21daff5
    0x21dafe8: add    rbp,0x8
    0x21dafec: cmp    r15,rbp
    0x21dafef: jne    21dafc0
    0x21daff1: xor    eax,eax
    0x21daff3: jmp    21daff7
    0x21daff5: mov    al,0x1
    0x21daff7: pop    rbx
    0x21daff8: pop    r12
    0x21daffa: pop    r14
    0x21daffc: pop    r15
    0x21daffe: pop    rbp
    0x21dafff: ret
    */
    throw "TODO: reconstruct 0x21daf30";
}
// XP2 pending 0x21db000
bool GameCore::AI::VictorySupportFunctions::AheadInScore(const GameCore::Player::Instance & player, int threshold, const char *) {
    /* XP2 assembly
    0x21db000: push   rbp
    0x21db001: push   r15
    0x21db003: push   r14
    0x21db005: push   r12
    0x21db007: push   rbx
    0x21db008: mov    r12d,edx
    0x21db00b: mov    rbp,rsi
    0x21db00e: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x21db013: mov    rdi,rax
    0x21db016: call   1fb9790 <GameCore::Player::Manager::GetAliveMajorsCount() const@plt>
    0x21db01b: mov    ebx,eax
    0x21db01d: mov    rdi,rbp
    0x21db020: call   1e3d8c0 <GameCore::Player::Instance::GetScore() const@plt>
    0x21db025: mov    r14d,eax
    0x21db028: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x21db02d: mov    rdi,rax
    0x21db030: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x21db035: mov    r15,rax
    0x21db038: mov    rdi,r15
    0x21db03b: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x21db040: mov    rbp,rax
    0x21db043: mov    rdi,r15
    0x21db046: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x21db04b: mov    r15,rax
    0x21db04e: cmp    rbp,r15
    0x21db051: je     21db09f
    0x21db053: cvtsi2ss xmm0,r12d
    0x21db058: mulss  xmm0,DWORD PTR [rip+0xc22b24]        # 2dfdb84 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x54>
    0x21db060: cvtsi2ss xmm1,ebx
    0x21db064: mulss  xmm1,xmm0
    0x21db068: addss  xmm1,DWORD PTR [rip+0xc212e4]        # 2dfc354 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xa4>
    0x21db070: cvttss2si r12d,xmm1
    0x21db075: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21db080: mov    rdi,QWORD PTR [rbp+0x0]
    0x21db084: call   1e3d8c0 <GameCore::Player::Instance::GetScore() const@plt>
    0x21db089: cmp    eax,r14d
    0x21db08c: jle    21db096
    0x21db08e: add    ebx,0xffffffff
    0x21db091: cmp    ebx,r12d
    0x21db094: jle    21db0a3
    0x21db096: add    rbp,0x8
    0x21db09a: cmp    r15,rbp
    0x21db09d: jne    21db080
    0x21db09f: xor    eax,eax
    0x21db0a1: jmp    21db0a5
    0x21db0a3: mov    al,0x1
    0x21db0a5: pop    rbx
    0x21db0a6: pop    r12
    0x21db0a8: pop    r14
    0x21db0aa: pop    r15
    0x21db0ac: pop    rbp
    0x21db0ad: ret
    */
    throw "TODO: reconstruct 0x21db000";
}
// XP2 pending 0x21db0b0
bool GameCore::AI::VictorySupportFunctions::LeadsNextPlaceInScore(const GameCore::Player::Instance & player, int threshold, const char *) {
    /* XP2 assembly
    0x21db0b0: push   rbp
    0x21db0b1: push   r15
    0x21db0b3: push   r14
    0x21db0b5: push   r12
    0x21db0b7: push   rbx
    0x21db0b8: mov    r14d,edx
    0x21db0bb: mov    rbx,rsi
    0x21db0be: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x21db0c3: mov    rdi,rax
    0x21db0c6: call   1fb9790 <GameCore::Player::Manager::GetAliveMajorsCount() const@plt>
    0x21db0cb: mov    rdi,rbx
    0x21db0ce: call   1e3d8c0 <GameCore::Player::Instance::GetScore() const@plt>
    0x21db0d3: mov    r15d,eax
    0x21db0d6: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x21db0db: mov    rdi,rax
    0x21db0de: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x21db0e3: mov    rbp,rax
    0x21db0e6: mov    rdi,rbp
    0x21db0e9: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x21db0ee: mov    rbx,rax
    0x21db0f1: mov    rdi,rbp
    0x21db0f4: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x21db0f9: mov    r12,rax
    0x21db0fc: mov    ebp,0xffffffff
    0x21db101: cmp    rbx,r12
    0x21db104: je     21db134
    0x21db106: cs nop WORD PTR [rax+rax*1+0x0]
    0x21db110: mov    rdi,QWORD PTR [rbx]
    0x21db113: call   1e3d8c0 <GameCore::Player::Instance::GetScore() const@plt>
    0x21db118: cmp    eax,r15d
    0x21db11b: jge    21db12b
    0x21db11d: cmp    eax,ebp
    0x21db11f: mov    ecx,ebp
    0x21db121: cmovge ecx,eax
    0x21db124: test   ebp,ebp
    0x21db126: cmovs  ecx,eax
    0x21db129: mov    ebp,ecx
    0x21db12b: add    rbx,0x8
    0x21db12f: cmp    r12,rbx
    0x21db132: jne    21db110
    0x21db134: add    ebp,r14d
    0x21db137: cmp    ebp,r15d
    0x21db13a: setl   al
    0x21db13d: pop    rbx
    0x21db13e: pop    r12
    0x21db140: pop    r14
    0x21db142: pop    r15
    0x21db144: pop    rbp
    0x21db145: ret
    */
    throw "TODO: reconstruct 0x21db0b0";
}
// XP2 pending 0x21dbfb0
bool GameCore::AI::VictorySupportFunctions::HasDiploPoints(const GameCore::Player::Instance & player, int threshold, const char *) {
    /* XP2 assembly
    0x21dbfb0: push   rbp
    0x21dbfb1: push   rbx
    0x21dbfb2: push   rax
    0x21dbfb3: mov    ebp,edx
    0x21dbfb5: mov    rdi,rsi
    0x21dbfb8: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x21dbfbd: mov    rdi,rax
    0x21dbfc0: call   1e40e40 <GameCore::Player::Stats::GetDiplomaticVictoryPoints() const@plt>
    0x21dbfc5: mov    rbx,rsp
    0x21dbfc8: mov    rdi,rbx
    0x21dbfcb: mov    rsi,rax
    0x21dbfce: call   1e59960 <TrackedValue::Value() const@plt>
    0x21dbfd3: mov    rdi,rbx
    0x21dbfd6: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x21dbfdb: cmp    eax,ebp
    0x21dbfdd: setge  al
    0x21dbfe0: add    rsp,0x8
    0x21dbfe4: pop    rbx
    0x21dbfe5: pop    rbp
    0x21dbfe6: ret
    */
    throw "TODO: reconstruct 0x21dbfb0";
}
// XP2 pending 0x21dbff0
bool GameCore::AI::VictorySupportFunctions::LeadsDiploPoints(const GameCore::Player::Instance & player, int threshold, const char *) {
    /* XP2 assembly
    0x21dbff0: push   rbp
    0x21dbff1: push   r15
    0x21dbff3: push   r14
    0x21dbff5: push   r13
    0x21dbff7: push   r12
    0x21dbff9: push   rbx
    0x21dbffa: sub    rsp,0x28
    0x21dbffe: mov    DWORD PTR [rsp+0x8],edx
    0x21dc002: mov    QWORD PTR [rsp+0x10],rsi
    0x21dc007: mov    rdi,rsi
    0x21dc00a: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x21dc00f: mov    rdi,rax
    0x21dc012: call   1e40e40 <GameCore::Player::Stats::GetDiplomaticVictoryPoints() const@plt>
    0x21dc017: lea    rbx,[rsp+0x20]
    0x21dc01c: mov    rdi,rbx
    0x21dc01f: mov    rsi,rax
    0x21dc022: call   1e59960 <TrackedValue::Value() const@plt>
    0x21dc027: mov    rdi,rbx
    0x21dc02a: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x21dc02f: mov    DWORD PTR [rsp+0xc],eax
    0x21dc033: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x21dc038: mov    rdi,rax
    0x21dc03b: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x21dc040: mov    rbx,rax
    0x21dc043: mov    rdi,rbx
    0x21dc046: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x21dc04b: mov    rbp,rax
    0x21dc04e: mov    rdi,rbx
    0x21dc051: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x21dc056: mov    r12,rax
    0x21dc059: mov    r13d,0x1
    0x21dc05f: cmp    rbp,r12
    0x21dc062: je     21dc0cb
    0x21dc064: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21dc070: mov    r14,QWORD PTR [rbp+0x0]
    0x21dc074: mov    rdi,r14
    0x21dc077: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21dc07c: mov    r15d,eax
    0x21dc07f: mov    rdi,QWORD PTR [rsp+0x10]
    0x21dc084: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21dc089: cmp    r15d,eax
    0x21dc08c: je     21dc0c2
    0x21dc08e: mov    rdi,r14
    0x21dc091: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x21dc096: mov    rdi,rax
    0x21dc099: call   1e40e40 <GameCore::Player::Stats::GetDiplomaticVictoryPoints() const@plt>
    0x21dc09e: lea    rbx,[rsp+0x18]
    0x21dc0a3: mov    rdi,rbx
    0x21dc0a6: mov    rsi,rax
    0x21dc0a9: call   1e59960 <TrackedValue::Value() const@plt>
    0x21dc0ae: mov    rdi,rbx
    0x21dc0b1: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x21dc0b6: xor    ecx,ecx
    0x21dc0b8: cmp    eax,DWORD PTR [rsp+0xc]
    0x21dc0bc: setg   cl
    0x21dc0bf: add    r13d,ecx
    0x21dc0c2: add    rbp,0x8
    0x21dc0c6: cmp    r12,rbp
    0x21dc0c9: jne    21dc070
    0x21dc0cb: cmp    r13d,DWORD PTR [rsp+0x8]
    0x21dc0d0: setl   al
    0x21dc0d3: add    rsp,0x28
    0x21dc0d7: pop    rbx
    0x21dc0d8: pop    r12
    0x21dc0da: pop    r13
    0x21dc0dc: pop    r14
    0x21dc0de: pop    r15
    0x21dc0e0: pop    rbp
    0x21dc0e1: ret
    */
    throw "TODO: reconstruct 0x21dbff0";
}
// XP2 pending 0x21dc0f0
bool GameCore::AI::VictorySupportFunctions::PercentDiploPoints(const GameCore::Player::Instance & player, int threshold, const char *) {
    /* XP2 assembly
    0x21dc0f0: push   rbp
    0x21dc0f1: push   r14
    0x21dc0f3: push   rbx
    0x21dc0f4: sub    rsp,0x10
    0x21dc0f8: mov    r14d,edx
    0x21dc0fb: mov    rbx,rsi
    0x21dc0fe: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x21dc103: mov    rdi,rax
    0x21dc106: call   1e364d0 <GameCore::Game::Instance::GetParameters()@plt>
    0x21dc10b: mov    rdi,rax
    0x21dc10e: call   1f3d8b0 <GameCore::Game::GlobalParameters::DIPLOMATIC_VICTORY_POINTS_REQUIRED() const@plt>
    0x21dc113: mov    ebp,eax
    0x21dc115: mov    rdi,rbx
    0x21dc118: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x21dc11d: mov    rdi,rax
    0x21dc120: call   1e40e40 <GameCore::Player::Stats::GetDiplomaticVictoryPoints() const@plt>
    0x21dc125: lea    rbx,[rsp+0x8]
    0x21dc12a: mov    rdi,rbx
    0x21dc12d: mov    rsi,rax
    0x21dc130: call   1e59960 <TrackedValue::Value() const@plt>
    0x21dc135: mov    rdi,rbx
    0x21dc138: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x21dc13d: imul   eax,eax,0x64
    0x21dc140: imul   ebp,r14d
    0x21dc144: cmp    eax,ebp
    0x21dc146: setge  al
    0x21dc149: add    rsp,0x10
    0x21dc14d: pop    rbx
    0x21dc14e: pop    r14
    0x21dc150: pop    rbp
    0x21dc151: ret
    */
    throw "TODO: reconstruct 0x21dc0f0";
}
// XP2 pending 0x21db390
bool GameCore::AI::VictorySupportFunctions::HasScientificWonder(const GameCore::Player::Instance & player, int threshold, const char *) {
    /* XP2 assembly
    0x21db390: push   rbp
    0x21db391: push   r15
    0x21db393: push   r14
    0x21db395: push   r13
    0x21db397: push   r12
    0x21db399: push   rbx
    0x21db39a: sub    rsp,0x28
    0x21db39e: mov    DWORD PTR [rsp+0xc],edx
    0x21db3a2: mov    QWORD PTR [rsp+0x10],rsi
    0x21db3a7: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x21db3ac: mov    rbx,rax
    0x21db3af: mov    rdi,rbx
    0x21db3b2: call   1eceb00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::begin() const@plt>
    0x21db3b7: mov    rbp,rax
    0x21db3ba: mov    rdi,rbx
    0x21db3bd: call   1e09660 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::end() const@plt>
    0x21db3c2: mov    r14,rax
    0x21db3c5: xor    r12d,r12d
    0x21db3c8: cmp    rbp,r14
    0x21db3cb: je     21db506
    0x21db3d1: lea    r15,[rsp+0x20]
    0x21db3d6: mov    QWORD PTR [rsp],r14
    0x21db3da: jmp    21db490
    0x21db3df: mov    rdi,QWORD PTR [rsp+0x10]
    0x21db3e4: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x21db3e9: mov    rbx,rax
    0x21db3ec: mov    rdi,rbx
    0x21db3ef: call   1f00c70 <GameCore::Player::Cities::begin() const@plt>
    0x21db3f4: mov    QWORD PTR [rsp+0x20],rax
    0x21db3f9: mov    rdi,rbx
    0x21db3fc: call   1f27f60 <GameCore::Player::Cities::end() const@plt>
    0x21db401: mov    QWORD PTR [rsp+0x18],rax
    0x21db406: mov    r15,r13
    0x21db409: mov    rdi,r15
    0x21db40c: lea    r13,[rsp+0x18]
    0x21db411: mov    rsi,r13
    0x21db414: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x21db419: test   al,al
    0x21db41b: je     21db480
    0x21db41d: mov    r14,QWORD PTR [rsp]
    0x21db421: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21db430: mov    rdi,r15
    0x21db433: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x21db438: mov    rdi,rax
    0x21db43b: call   1f64d60 <GameCore::City::Instance::GetBuildings() const@plt>
    0x21db440: mov    rbx,rax
    0x21db443: mov    rdi,QWORD PTR [rbp+0x0]
    0x21db447: call   1e58e50 <GameCore::Definition::Building::GetCollectionIndex() const@plt>
    0x21db44c: mov    rdi,rbx
    0x21db44f: mov    esi,eax
    0x21db451: call   1fb8bc0 <GameCore::City::Buildings::HasBuilding(GameCore::BuildingTypes) const@plt>
    0x21db456: movzx  eax,al
    0x21db459: add    r12d,eax
    0x21db45c: test   al,al
    0x21db45e: jne    21db4fd
    0x21db464: mov    rdi,r15
    0x21db467: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x21db46c: mov    rdi,r15
    0x21db46f: mov    rsi,r13
    0x21db472: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x21db477: test   al,al
    0x21db479: jne    21db430
    0x21db47b: jmp    21db4fd
    0x21db480: mov    r14,QWORD PTR [rsp]
    0x21db484: jmp    21db4fd
    0x21db486: cs nop WORD PTR [rax+rax*1+0x0]
    0x21db490: mov    rdi,QWORD PTR [rbp+0x0]
    0x21db494: call   1ea0f80 <GameCore::Definition::Building::IsIsWonder() const@plt>
    0x21db499: test   al,al
    0x21db49b: je     21db4fd
    0x21db49d: mov    r13,r15
    0x21db4a0: mov    rdi,QWORD PTR [rbp+0x0]
    0x21db4a4: call   1e83100 <GameCore::Definition::Building::GetYieldChanges() const@plt>
    0x21db4a9: mov    rbx,rax
    0x21db4ac: mov    rdi,rbx
    0x21db4af: call   1f35f60 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_YieldChange>::begin() const@plt>
    0x21db4b4: mov    r14,rax
    0x21db4b7: mov    rdi,rbx
    0x21db4ba: call   1f0b770 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_YieldChange>::end() const@plt>
    0x21db4bf: mov    r15,rax
    0x21db4c2: cmp    r14,r15
    0x21db4c5: je     21db4f6
    0x21db4c7: mov    rbx,QWORD PTR [rip+0x193857a]        # 3b13a48 <GameCore::YIELD_SCIENCE-0xf3ebc>
    0x21db4ce: xchg   ax,ax
    0x21db4d0: mov    rdi,QWORD PTR [r14]
    0x21db4d3: test   rdi,rdi
    0x21db4d6: je     21db4ed
    0x21db4d8: call   1f9e8d0 <GameCore::Definition::Building_YieldChange::GetYieldReference() const@plt>
    0x21db4dd: mov    rdi,rax
    0x21db4e0: call   1f86650 <GameCore::Definition::Yield::GetCollectionIndex() const@plt>
    0x21db4e5: cmp    eax,DWORD PTR [rbx]
    0x21db4e7: je     21db3df
    0x21db4ed: add    r14,0x8
    0x21db4f1: cmp    r15,r14
    0x21db4f4: jne    21db4d0
    0x21db4f6: mov    r14,QWORD PTR [rsp]
    0x21db4fa: mov    r15,r13
    0x21db4fd: add    rbp,0x8
    0x21db501: cmp    rbp,r14
    0x21db504: jne    21db490
    0x21db506: cmp    r12d,DWORD PTR [rsp+0xc]
    0x21db50b: setge  al
    0x21db50e: add    rsp,0x28
    0x21db512: pop    rbx
    0x21db513: pop    r12
    0x21db515: pop    r13
    0x21db517: pop    r14
    0x21db519: pop    r15
    0x21db51b: pop    rbp
    0x21db51c: ret
    */
    throw "TODO: reconstruct 0x21db390";
}
// XP2 pending 0x21db680
bool GameCore::AI::VictorySupportFunctions::BehindInMilitary(const GameCore::Player::Instance & player, int threshold, const char *) {
    /* XP2 assembly
    0x21db680: push   rbp
    0x21db681: push   r15
    0x21db683: push   r14
    0x21db685: push   r13
    0x21db687: push   r12
    0x21db689: push   rbx
    0x21db68a: push   rax
    0x21db68b: mov    r15d,edx
    0x21db68e: mov    rbx,rsi
    0x21db691: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x21db696: mov    rdi,rax
    0x21db699: call   1fb9790 <GameCore::Player::Manager::GetAliveMajorsCount() const@plt>
    0x21db69e: mov    r12d,eax
    0x21db6a1: mov    rdi,rbx
    0x21db6a4: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x21db6a9: mov    ebp,0x1
    0x21db6ae: mov    esi,0xffffffff
    0x21db6b3: mov    edx,0x1
    0x21db6b8: mov    rdi,rax
    0x21db6bb: call   1ee8610 <GameCore::Player::Stats::GetMilitaryStrength(GameCore::DomainTypes, bool) const@plt>
    0x21db6c0: mov    r14d,eax
    0x21db6c3: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x21db6c8: mov    rdi,rax
    0x21db6cb: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x21db6d0: mov    r13,rax
    0x21db6d3: mov    rdi,r13
    0x21db6d6: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x21db6db: mov    rbx,rax
    0x21db6de: mov    rdi,r13
    0x21db6e1: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x21db6e6: mov    r13,rax
    0x21db6e9: cmp    rbx,r13
    0x21db6ec: je     21db750
    0x21db6ee: cvtsi2ss xmm0,r15d
    0x21db6f3: mulss  xmm0,DWORD PTR [rip+0xc2f6e1]        # 2e0addc <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x3c>
    0x21db6fb: addss  xmm0,DWORD PTR [rip+0xc1f569]        # 2dfac6c <_fini+0xc98>
    0x21db703: cvtsi2ss xmm1,r12d
    0x21db708: mulss  xmm1,xmm0
    0x21db70c: addss  xmm1,DWORD PTR [rip+0xc20c40]        # 2dfc354 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xa4>
    0x21db714: cvttss2si r15d,xmm1
    0x21db719: nop    DWORD PTR [rax+0x0]
    0x21db720: mov    rdi,QWORD PTR [rbx]
    0x21db723: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x21db728: mov    esi,0xffffffff
    0x21db72d: mov    edx,0x1
    0x21db732: mov    rdi,rax
    0x21db735: call   1ee8610 <GameCore::Player::Stats::GetMilitaryStrength(GameCore::DomainTypes, bool) const@plt>
    0x21db73a: cmp    eax,r14d
    0x21db73d: jle    21db747
    0x21db73f: add    ebp,0x1
    0x21db742: cmp    ebp,r15d
    0x21db745: jge    21db754
    0x21db747: add    rbx,0x8
    0x21db74b: cmp    r13,rbx
    0x21db74e: jne    21db720
    0x21db750: xor    eax,eax
    0x21db752: jmp    21db756
    0x21db754: mov    al,0x1
    0x21db756: add    rsp,0x8
    0x21db75a: pop    rbx
    0x21db75b: pop    r12
    0x21db75d: pop    r13
    0x21db75f: pop    r14
    0x21db761: pop    r15
    0x21db763: pop    rbp
    0x21db764: ret
    */
    throw "TODO: reconstruct 0x21db680";
}
// XP2 pending 0x21db520
bool GameCore::AI::VictorySupportFunctions::HasTechLead(const GameCore::Player::Instance & player, int threshold, const char *) {
    /* XP2 assembly
    0x21db520: push   rbp
    0x21db521: push   r15
    0x21db523: push   r14
    0x21db525: push   r13
    0x21db527: push   r12
    0x21db529: push   rbx
    0x21db52a: push   rax
    0x21db52b: mov    r12d,edx
    0x21db52e: mov    rbx,rsi
    0x21db531: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x21db536: mov    rdi,rax
    0x21db539: call   1fb9790 <GameCore::Player::Manager::GetAliveMajorsCount() const@plt>
    0x21db53e: mov    r13d,eax
    0x21db541: mov    rdi,rbx
    0x21db544: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x21db549: mov    rdi,rax
    0x21db54c: call   1f0d930 <GameCore::Player::Stats::GetNumTechsResearched() const@plt>
    0x21db551: mov    r15d,eax
    0x21db554: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x21db559: mov    rdi,rax
    0x21db55c: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x21db561: mov    rbx,rax
    0x21db564: mov    rdi,rbx
    0x21db567: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x21db56c: mov    rbp,rax
    0x21db56f: mov    rdi,rbx
    0x21db572: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x21db577: mov    r14,rax
    0x21db57a: mov    al,0x1
    0x21db57c: cmp    rbp,r14
    0x21db57f: je     21db5dd
    0x21db581: cvtsi2ss xmm0,r12d
    0x21db586: mulss  xmm0,DWORD PTR [rip+0xc225f6]        # 2dfdb84 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x54>
    0x21db58e: cvtsi2ss xmm1,r13d
    0x21db593: mulss  xmm1,xmm0
    0x21db597: addss  xmm1,DWORD PTR [rip+0xc20db5]        # 2dfc354 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xa4>
    0x21db59f: cvttss2si r12d,xmm1
    0x21db5a4: xor    ebx,ebx
    0x21db5a6: cs nop WORD PTR [rax+rax*1+0x0]
    0x21db5b0: mov    rdi,QWORD PTR [rbp+0x0]
    0x21db5b4: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x21db5b9: mov    rdi,rax
    0x21db5bc: call   1f0d930 <GameCore::Player::Stats::GetNumTechsResearched() const@plt>
    0x21db5c1: cmp    eax,r15d
    0x21db5c4: jle    21db5ce
    0x21db5c6: cmp    ebx,r12d
    0x21db5c9: jge    21db5db
    0x21db5cb: add    ebx,0x1
    0x21db5ce: add    rbp,0x8
    0x21db5d2: cmp    r14,rbp
    0x21db5d5: jne    21db5b0
    0x21db5d7: mov    al,0x1
    0x21db5d9: jmp    21db5dd
    0x21db5db: xor    eax,eax
    0x21db5dd: add    rsp,0x8
    0x21db5e1: pop    rbx
    0x21db5e2: pop    r12
    0x21db5e4: pop    r13
    0x21db5e6: pop    r14
    0x21db5e8: pop    r15
    0x21db5ea: pop    rbp
    0x21db5eb: ret
    */
    throw "TODO: reconstruct 0x21db520";
}
// XP2 pending 0x21db5f0
bool GameCore::AI::VictorySupportFunctions::FinishedSpaceProject(const GameCore::Player::Instance & player, int threshold, const char *) {
    /* XP2 assembly
    0x21db5f0: push   rbp
    0x21db5f1: push   r15
    0x21db5f3: push   r14
    0x21db5f5: push   r12
    0x21db5f7: push   rbx
    0x21db5f8: mov    r14d,edx
    0x21db5fb: mov    rdi,rsi
    0x21db5fe: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x21db603: mov    r15,rax
    0x21db606: call   1fa6760 <GameCore::Definitions::GetProjectDefinitions()@plt>
    0x21db60b: mov    rbx,rax
    0x21db60e: mov    rdi,rbx
    0x21db611: call   1e14930 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>::begin() const@plt>
    0x21db616: mov    rbp,rax
    0x21db619: mov    rdi,rbx
    0x21db61c: call   1e2c7e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>::end() const@plt>
    0x21db621: mov    r12,rax
    0x21db624: xor    ebx,ebx
    0x21db626: cmp    rbp,r12
    0x21db629: je     21db662
    0x21db62b: nop    DWORD PTR [rax+rax*1+0x0]
    0x21db630: mov    rdi,QWORD PTR [rbp+0x0]
    0x21db634: call   1e84ee0 <GameCore::Definition::Project::IsSpaceRace() const@plt>
    0x21db639: test   al,al
    0x21db63b: je     21db659
    0x21db63d: mov    rdi,QWORD PTR [rbp+0x0]
    0x21db641: call   1e54a70 <GameCore::Definition::Project::GetCollectionIndex() const@plt>
    0x21db646: mov    rdi,r15
    0x21db649: mov    esi,eax
    0x21db64b: call   1f46820 <GameCore::Player::Stats::GetNumProjectsAdvanced(GameCore::ProjectTypes) const@plt>
    0x21db650: xor    ecx,ecx
    0x21db652: test   eax,eax
    0x21db654: setg   cl
    0x21db657: add    ebx,ecx
    0x21db659: add    rbp,0x8
    0x21db65d: cmp    r12,rbp
    0x21db660: jne    21db630
    0x21db662: cmp    ebx,r14d
    0x21db665: setge  al
    0x21db668: pop    rbx
    0x21db669: pop    r12
    0x21db66b: pop    r14
    0x21db66d: pop    r15
    0x21db66f: pop    rbp
    0x21db670: ret
    */
    throw "TODO: reconstruct 0x21db5f0";
}
// XP2 pending 0x21db770
bool GameCore::AI::VictorySupportFunctions::HasAgenda(const GameCore::Player::Instance & player, int threshold, const char * agendaName) {
    /* XP2 assembly
    0x21db770: push   rbp
    0x21db771: push   r14
    0x21db773: push   rbx
    0x21db774: mov    rbp,rcx
    0x21db777: mov    rbx,rsi
    0x21db77a: call   1ef1980 <GameCore::Definitions::GetAgendaDefinitions()@plt>
    0x21db77f: mov    rdi,rax
    0x21db782: mov    rsi,rbp
    0x21db785: call   1f12580 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>::Find(char const*) const@plt>
    0x21db78a: test   rax,rax
    0x21db78d: je     21db79b
    0x21db78f: mov    rdi,rax
    0x21db792: call   1f7d1e0 <GameCore::Definition::Agenda::GetCollectionIndex() const@plt>
    0x21db797: mov    ebp,eax
    0x21db799: jmp    21db7a0
    0x21db79b: mov    ebp,0xffffffff
    0x21db7a0: mov    rdi,rbx
    0x21db7a3: call   1edb750 <GameCore::Player::Instance::GetAgendas() const@plt>
    0x21db7a8: mov    r14,rax
    0x21db7ab: mov    rdi,r14
    0x21db7ae: call   1f84c00 <Types::Vector<GameCore::AgendaTypes, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x21db7b3: mov    rbx,rax
    0x21db7b6: mov    rdi,r14
    0x21db7b9: call   1ea9110 <Types::Vector<GameCore::AgendaTypes, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x21db7be: cmp    rbx,rax
    0x21db7c1: je     21db7dd
    0x21db7c3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21db7d0: cmp    DWORD PTR [rbx],ebp
    0x21db7d2: je     21db7dd
    0x21db7d4: add    rbx,0x4
    0x21db7d8: cmp    rax,rbx
    0x21db7db: jne    21db7d0
    0x21db7dd: mov    rdi,r14
    0x21db7e0: call   1ea9110 <Types::Vector<GameCore::AgendaTypes, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x21db7e5: cmp    rbx,rax
    0x21db7e8: setne  al
    0x21db7eb: pop    rbx
    0x21db7ec: pop    r14
    0x21db7ee: pop    rbp
    0x21db7ef: ret
    */
    throw "TODO: reconstruct 0x21db770";
}
// XP2 pending 0x21db7f0
bool GameCore::AI::VictorySupportFunctions::CanSeeSettleSpot(const GameCore::Player::Instance & player, int threshold, const char *) {
    /* XP2 assembly
    0x21db7f0: push   rbp
    0x21db7f1: push   r15
    0x21db7f3: push   r14
    0x21db7f5: push   rbx
    0x21db7f6: sub    rsp,0x18
    0x21db7fa: mov    r15d,edx
    0x21db7fd: mov    rbx,rsi
    0x21db800: lea    r14,[rsp+0x10]
    0x21db805: mov    rdi,r14
    0x21db808: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x21db80d: mov    rdi,rbx
    0x21db810: call   1f5d820 <GameCore::Player::Instance::GetGrandStrategicAI() const@plt>
    0x21db815: mov    rbx,rax
    0x21db818: lea    rbp,[rsp+0x8]
    0x21db81d: mov    rdi,rbp
    0x21db820: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x21db825: mov    rdi,rbx
    0x21db828: mov    rsi,r14
    0x21db82b: mov    rdx,rbp
    0x21db82e: call   1e7dbc0 <GameCore::AI::GrandStrategic::GetBestSettleLocation(GameCore::PlotCoord&, GameCore::PlotCoord) const@plt>
    0x21db833: cmp    eax,r15d
    0x21db836: setge  al
    0x21db839: add    rsp,0x18
    0x21db83d: pop    rbx
    0x21db83e: pop    r14
    0x21db840: pop    r15
    0x21db842: pop    rbp
    0x21db843: ret
    */
    throw "TODO: reconstruct 0x21db7f0";
}
// XP2 pending 0x21db850
bool GameCore::AI::VictorySupportFunctions::FewCities(const GameCore::Player::Instance & player, int threshold, const char *) {
    /* XP2 assembly
    0x21db850: push   rbx
    0x21db851: mov    ebx,edx
    0x21db853: mov    rdi,rsi
    0x21db856: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x21db85b: mov    rdi,rax
    0x21db85e: call   1eed140 <GameCore::Player::Cities::GetCount() const@plt>
    0x21db863: cmp    eax,ebx
    0x21db865: setle  al
    0x21db868: pop    rbx
    0x21db869: ret
    */
    throw "TODO: reconstruct 0x21db850";
}
// XP2 pending 0x21db870
bool GameCore::AI::VictorySupportFunctions::FewCityUnderThreat(const GameCore::Player::Instance & player, int threshold, const char *) {
    /* XP2 assembly
    0x21db870: push   rbp
    0x21db871: push   r15
    0x21db873: push   r14
    0x21db875: push   rbx
    0x21db876: sub    rsp,0x18
    0x21db87a: mov    r14d,edx
    0x21db87d: mov    rdi,rsi
    0x21db880: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x21db885: mov    rbx,rax
    0x21db888: mov    rdi,rbx
    0x21db88b: call   1f00c70 <GameCore::Player::Cities::begin() const@plt>
    0x21db890: mov    QWORD PTR [rsp+0x10],rax
    0x21db895: mov    rdi,rbx
    0x21db898: call   1f27f60 <GameCore::Player::Cities::end() const@plt>
    0x21db89d: mov    QWORD PTR [rsp+0x8],rax
    0x21db8a2: lea    rdi,[rsp+0x10]
    0x21db8a7: lea    rsi,[rsp+0x8]
    0x21db8ac: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x21db8b1: test   al,al
    0x21db8b3: je     21db90b
    0x21db8b5: xor    ebp,ebp
    0x21db8b7: lea    rbx,[rsp+0x10]
    0x21db8bc: lea    r15,[rsp+0x8]
    0x21db8c1: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21db8d0: mov    rdi,rbx
    0x21db8d3: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x21db8d8: mov    rdi,rax
    0x21db8db: call   1fb6920 <GameCore::City::Instance::GetCityBuildAI() const@plt>
    0x21db8e0: mov    rdi,rax
    0x21db8e3: call   1e066f0 <GameCore::AI::CityBuild::IsUnderThreat() const@plt>
    0x21db8e8: test   al,al
    0x21db8ea: je     21db8f4
    0x21db8ec: cmp    ebp,r14d
    0x21db8ef: jge    21db918
    0x21db8f1: add    ebp,0x1
    0x21db8f4: mov    rdi,rbx
    0x21db8f7: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x21db8fc: mov    rdi,rbx
    0x21db8ff: mov    rsi,r15
    0x21db902: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x21db907: test   al,al
    0x21db909: jne    21db8d0
    0x21db90b: mov    al,0x1
    0x21db90d: add    rsp,0x18
    0x21db911: pop    rbx
    0x21db912: pop    r14
    0x21db914: pop    r15
    0x21db916: pop    rbp
    0x21db917: ret
    0x21db918: xor    eax,eax
    0x21db91a: jmp    21db90d
    */
    throw "TODO: reconstruct 0x21db870";
}
// XP2 pending 0x21db920
bool GameCore::AI::VictorySupportFunctions::FewMajorWars(const GameCore::Player::Instance & player, int threshold, const char *) {
    /* XP2 assembly
    0x21db920: push   rbx
    0x21db921: mov    ebx,edx
    0x21db923: mov    rdi,rsi
    0x21db926: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x21db92b: mov    rdi,rax
    0x21db92e: call   1e4d620 <GameCore::Player::Diplomacy::NumMajorCivWars() const@plt>
    0x21db933: cmp    eax,ebx
    0x21db935: setle  al
    0x21db938: pop    rbx
    0x21db939: ret
    */
    throw "TODO: reconstruct 0x21db920";
}
// XP2 pending 0x21db940
bool GameCore::AI::VictorySupportFunctions::IsInDarkAge(const GameCore::Player::Instance & player, int threshold, const char *) {
    /* XP2 assembly
    0x21db940: push   r14
    0x21db942: push   rbx
    0x21db943: push   rax
    0x21db944: mov    rbx,rsi
    0x21db947: call   1f652f0 <GameCore::Game::Eras::Get()@plt>
    0x21db94c: mov    r14,rax
    0x21db94f: mov    rdi,rbx
    0x21db952: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21db957: mov    rdi,r14
    0x21db95a: mov    esi,eax
    0x21db95c: add    rsp,0x8
    0x21db960: pop    rbx
    0x21db961: pop    r14
    0x21db963: jmp    1efa460 <GameCore::Game::Eras::HasDarkAge(GameCore::PlayerTypes) const@plt>
    */
    throw "TODO: reconstruct 0x21db940";
}
// XP2 pending 0x21db970
bool GameCore::AI::VictorySupportFunctions::CallLuaFunction(const GameCore::Player::Instance & player, int threshold, const char * functionName) {
    /* XP2 assembly
    0x21db970: push   rbp
    0x21db971: push   r15
    0x21db973: push   r14
    0x21db975: push   r13
    0x21db977: push   r12
    0x21db979: push   rbx
    0x21db97a: sub    rsp,0x18
    0x21db97e: mov    r12,rcx
    0x21db981: mov    r15d,edx
    0x21db984: mov    rbp,rsi
    0x21db987: test   r12,r12
    0x21db98a: je     21dba18
    0x21db990: lea    rbx,[rsp+0x10]
    0x21db995: mov    rdi,rbx
    0x21db998: call   1e9b140 <GameCore::Lua::Args::Handle::Handle()@plt>
    0x21db99d: call   1f614b0 <GameCore::Context::Globals::GetScriptSystem()@plt>
    0x21db9a2: mov    r14,rax
    0x21db9a5: mov    rdi,rbx
    0x21db9a8: call   1f89d80 <GameCore::Lua::Args::Handle::operator->() const@plt>
    0x21db9ad: mov    rbx,rax
    0x21db9b0: mov    rax,QWORD PTR [rbx]
    0x21db9b3: mov    r13,QWORD PTR [rax+0x20]
    0x21db9b7: mov    rdi,rbp
    0x21db9ba: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21db9bf: mov    rdi,rbx
    0x21db9c2: mov    esi,eax
    0x21db9c4: call   r13
    0x21db9c7: lea    rdi,[rsp+0x10]
    0x21db9cc: call   1f89d80 <GameCore::Lua::Args::Handle::operator->() const@plt>
    0x21db9d1: mov    rcx,QWORD PTR [rax]
    0x21db9d4: mov    rdi,rax
    0x21db9d7: mov    esi,r15d
    0x21db9da: call   QWORD PTR [rcx+0x20]
    0x21db9dd: mov    BYTE PTR [rsp+0xf],0x0
    0x21db9e2: lea    rdi,[rsp+0x10]
    0x21db9e7: call   1f3abb0 <GameCore::Lua::Args::Handle::get() const@plt>
    0x21db9ec: lea    rcx,[rsp+0xf]
    0x21db9f1: mov    rdi,r14
    0x21db9f4: mov    rsi,r12
    0x21db9f7: mov    rdx,rax
    0x21db9fa: call   1e970e0 <GameCore::Lua::Utility::CallHook(GameCore::Interfaces::IScriptSystem1*, char const*, GameCore::Interfaces::IScriptSystemArgs1*, bool&)@plt>
    0x21db9ff: mov    ebp,eax
    0x21dba01: cmp    BYTE PTR [rsp+0xf],0x0
    0x21dba06: setne  bl
    0x21dba09: lea    rdi,[rsp+0x10]
    0x21dba0e: call   1f55710 <GameCore::Lua::Args::Handle::~Handle()@plt>
    0x21dba13: test   bpl,bpl
    0x21dba16: jne    21dba1a
    0x21dba18: xor    ebx,ebx
    0x21dba1a: mov    eax,ebx
    0x21dba1c: add    rsp,0x18
    0x21dba20: pop    rbx
    0x21dba21: pop    r12
    0x21dba23: pop    r13
    0x21dba25: pop    r14
    0x21dba27: pop    r15
    0x21dba29: pop    rbp
    0x21dba2a: ret
    0x21dba2b: jmp    21dba2d
    0x21dba2d: mov    rbx,rax
    0x21dba30: lea    rdi,[rsp+0x10]
    0x21dba35: call   1f55710 <GameCore::Lua::Args::Handle::~Handle()@plt>
    0x21dba3a: mov    rdi,rbx
    0x21dba3d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21db970";
}
// XP2 pending 0x21dba50
bool GameCore::AI::VictorySupportFunctions::IsOnIsland(const GameCore::Player::Instance & player, int threshold, const char *) {
    /* XP2 assembly
    0x21dba50: push   rax
    0x21dba51: mov    rdi,rsi
    0x21dba54: call   1f5d820 <GameCore::Player::Instance::GetGrandStrategicAI() const@plt>
    0x21dba59: mov    rdi,rax
    0x21dba5c: pop    rax
    0x21dba5d: jmp    1f05f00 <GameCore::AI::GrandStrategic::IsOnIsland() const@plt>
    */
    throw "TODO: reconstruct 0x21dba50";
}
// XP2 pending 0x21dba70
bool GameCore::AI::VictorySupportFunctions::CannotFoundReligion(const GameCore::Player::Instance & player, int threshold, const char *) {
    /* XP2 assembly
    0x21dba70: push   rbp
    0x21dba71: push   r15
    0x21dba73: push   r14
    0x21dba75: push   r12
    0x21dba77: push   rbx
    0x21dba78: mov    r14,rsi
    0x21dba7b: mov    rdi,r14
    0x21dba7e: call   1e76360 <GameCore::Player::Instance::GetReligion() const@plt>
    0x21dba83: mov    rdi,rax
    0x21dba86: call   1e6bd90 <GameCore::Player::Religion::HasCreatedReligion() const@plt>
    0x21dba8b: test   al,al
    0x21dba8d: je     21dba97
    0x21dba8f: xor    r15d,r15d
    0x21dba92: jmp    21dbb3c
    0x21dba97: call   1f8abd0 <GameCore::Definitions::GetGreatPersonClassDefinitions()@plt>
    0x21dba9c: mov    rbp,rax
    0x21dba9f: mov    rdi,rbp
    0x21dbaa2: call   1e21bd0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>::begin() const@plt>
    0x21dbaa7: mov    rbx,rax
    0x21dbaaa: mov    rdi,rbp
    0x21dbaad: call   1e37620 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>::end() const@plt>
    0x21dbab2: mov    rbp,rax
    0x21dbab5: mov    r15b,0x1
    0x21dbab8: cmp    rbx,rbp
    0x21dbabb: je     21dbb3c
    0x21dbabd: mov    r12,QWORD PTR [rip+0x192c8cc]        # 3b08390 <GameCore::PSEUDOYIELD_GPP_PROPHET-0xf8354>
    0x21dbac4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21dbad0: mov    rdi,QWORD PTR [rbx]
    0x21dbad3: call   1e81aa0 <GameCore::Definition::GreatPersonClass::GetPseudoYieldReference() const@plt>
    0x21dbad8: test   rax,rax
    0x21dbadb: je     21dbaf3
    0x21dbadd: mov    rdi,QWORD PTR [rbx]
    0x21dbae0: call   1e81aa0 <GameCore::Definition::GreatPersonClass::GetPseudoYieldReference() const@plt>
    0x21dbae5: mov    rdi,rax
    0x21dbae8: call   1f413b0 <GameCore::Definition::PseudoYield::GetCollectionIndex() const@plt>
    0x21dbaed: cmp    eax,DWORD PTR [r12]
    0x21dbaf1: je     21dbafe
    0x21dbaf3: add    rbx,0x8
    0x21dbaf7: cmp    rbp,rbx
    0x21dbafa: jne    21dbad0
    0x21dbafc: jmp    21dbb3c
    0x21dbafe: call   1ee6b80 <GameCore::Game::GreatPeople::Get()@plt>
    0x21dbb03: mov    rbp,rax
    0x21dbb06: mov    rdi,QWORD PTR [rbx]
    0x21dbb09: call   1e0b030 <GameCore::Definition::GreatPersonClass::GetCollectionIndex() const@plt>
    0x21dbb0e: mov    ebx,eax
    0x21dbb10: mov    rdi,rbp
    0x21dbb13: mov    esi,ebx
    0x21dbb15: call   1fb9128 <GameCore::Game::GreatPeople::IsClassAvailable(GameCore::GreatPersonClassTypes) const@plt>
    0x21dbb1a: test   al,al
    0x21dbb1c: jne    21dba8f
    0x21dbb22: mov    rdi,r14
    0x21dbb25: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21dbb2a: mov    rdi,rbp
    0x21dbb2d: mov    esi,ebx
    0x21dbb2f: mov    edx,eax
    0x21dbb31: call   1e88440 <GameCore::Game::GreatPeople::CountPeopleReceivedByPlayer(GameCore::GreatPersonClassTypes, GameCore::PlayerTypes) const@plt>
    0x21dbb36: test   eax,eax
    0x21dbb38: sete   r15b
    0x21dbb3c: mov    eax,r15d
    0x21dbb3f: pop    rbx
    0x21dbb40: pop    r12
    0x21dbb42: pop    r14
    0x21dbb44: pop    r15
    0x21dbb46: pop    rbp
    0x21dbb47: ret
    */
    throw "TODO: reconstruct 0x21dba70";
}
// XP2 pending 0x21dbb50
bool GameCore::AI::VictorySupportFunctions::HandicapBelow(const GameCore::Player::Instance & player, int threshold, const char *) {
    /* XP2 assembly
    0x21dbb50: push   rbx
    0x21dbb51: mov    ebx,edx
    0x21dbb53: mov    rdi,rsi
    0x21dbb56: call   1ec16c0 <GameCore::Player::Instance::GetHandicap() const@plt>
    0x21dbb5b: cmp    eax,ebx
    0x21dbb5d: setle  al
    0x21dbb60: pop    rbx
    0x21dbb61: ret
    */
    throw "TODO: reconstruct 0x21dbb50";
}
// XP2 pending 0x21dbb70
bool GameCore::AI::VictorySupportFunctions::ReligionDestroyed(const GameCore::Player::Instance & player, int threshold, const char *) {
    /* XP2 assembly
    0x21dbb70: push   rbp
    0x21dbb71: push   r15
    0x21dbb73: push   r14
    0x21dbb75: push   r13
    0x21dbb77: push   r12
    0x21dbb79: push   rbx
    0x21dbb7a: sub    rsp,0x18
    0x21dbb7e: mov    rbx,rsi
    0x21dbb81: mov    rdi,rbx
    0x21dbb84: call   1e76360 <GameCore::Player::Instance::GetReligion() const@plt>
    0x21dbb89: mov    rdi,rax
    0x21dbb8c: call   1e6bd90 <GameCore::Player::Religion::HasCreatedReligion() const@plt>
    0x21dbb91: test   al,al
    0x21dbb93: je     21dbc6c
    0x21dbb99: mov    rdi,rbx
    0x21dbb9c: call   1e76360 <GameCore::Player::Instance::GetReligion() const@plt>
    0x21dbba1: mov    rdi,rax
    0x21dbba4: call   1fb8ea0 <GameCore::Player::Religion::GetReligionTypeCreated() const@plt>
    0x21dbba9: mov    ebx,eax
    0x21dbbab: cmp    ebx,0xffffffff
    0x21dbbae: je     21dbc6c
    0x21dbbb4: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x21dbbb9: mov    rdi,rax
    0x21dbbbc: call   1f51520 <GameCore::Player::Manager::GetAlive() const@plt>
    0x21dbbc1: mov    rbp,rax
    0x21dbbc4: mov    rdi,rbp
    0x21dbbc7: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x21dbbcc: mov    r12,rax
    0x21dbbcf: mov    rdi,rbp
    0x21dbbd2: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x21dbbd7: mov    r14b,0x1
    0x21dbbda: mov    QWORD PTR [rsp],rax
    0x21dbbde: cmp    r12,rax
    0x21dbbe1: je     21dbc6f
    0x21dbbe7: lea    rbp,[rsp+0x10]
    0x21dbbec: lea    r13,[rsp+0x8]
    0x21dbbf1: mov    rdi,QWORD PTR [r12]
    0x21dbbf5: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x21dbbfa: mov    r15,rax
    0x21dbbfd: mov    rdi,r15
    0x21dbc00: call   1f00c70 <GameCore::Player::Cities::begin() const@plt>
    0x21dbc05: mov    QWORD PTR [rsp+0x10],rax
    0x21dbc0a: mov    rdi,r15
    0x21dbc0d: call   1f27f60 <GameCore::Player::Cities::end() const@plt>
    0x21dbc12: mov    QWORD PTR [rsp+0x8],rax
    0x21dbc17: jmp    21dbc28
    0x21dbc19: nop    DWORD PTR [rax+0x0]
    0x21dbc20: mov    rdi,rbp
    0x21dbc23: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x21dbc28: mov    rdi,rbp
    0x21dbc2b: mov    rsi,r13
    0x21dbc2e: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x21dbc33: test   al,al
    0x21dbc35: je     21dbc60
    0x21dbc37: mov    rdi,rbp
    0x21dbc3a: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x21dbc3f: mov    rdi,rax
    0x21dbc42: call   1f105c0 <GameCore::City::Instance::GetReligion() const@plt>
    0x21dbc47: mov    rdi,rax
    0x21dbc4a: call   1fb8f20 <GameCore::City::Religion::GetMajorityReligion() const@plt>
    0x21dbc4f: cmp    eax,ebx
    0x21dbc51: jne    21dbc20
    0x21dbc53: jmp    21dbc6c
    0x21dbc55: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21dbc60: add    r12,0x8
    0x21dbc64: cmp    r12,QWORD PTR [rsp]
    0x21dbc68: jne    21dbbf1
    0x21dbc6a: jmp    21dbc6f
    0x21dbc6c: xor    r14d,r14d
    0x21dbc6f: mov    eax,r14d
    0x21dbc72: add    rsp,0x18
    0x21dbc76: pop    rbx
    0x21dbc77: pop    r12
    0x21dbc79: pop    r13
    0x21dbc7b: pop    r14
    0x21dbc7d: pop    r15
    0x21dbc7f: pop    rbp
    0x21dbc80: ret
    */
    throw "TODO: reconstruct 0x21dbb70";
}
// XP2 pending 0x21dbc90
bool GameCore::AI::VictorySupportFunctions::IsNotMajorCiv(const GameCore::Player::Instance & player, int threshold, const char *) {
    /* XP2 assembly
    0x21dbc90: push   rax
    0x21dbc91: mov    rdi,rsi
    0x21dbc94: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x21dbc99: xor    al,0x1
    0x21dbc9b: pop    rcx
    0x21dbc9c: ret
    */
    throw "TODO: reconstruct 0x21dbc90";
}
#endif // XP2 scaffold
