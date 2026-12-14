
#if 0 // XP2 scaffold
// GameCore::AI::Trade::City
// XP2 pending 0x1ff1df0
GameCore::AI::Trade::City & GameCore::AI::Trade::City::operator=(const GameCore::AI::Trade::City &) {
    /* XP2 assembly
    0x1ff1df0: push   r14
    0x1ff1df2: push   rbx
    0x1ff1df3: push   rax
    0x1ff1df4: mov    rbx,rsi
    0x1ff1df7: mov    r14,rdi
    0x1ff1dfa: movups xmm0,XMMWORD PTR [rbx]
    0x1ff1dfd: movups XMMWORD PTR [r14],xmm0
    0x1ff1e01: lea    rdi,[r14+0x10]
    0x1ff1e05: lea    rsi,[rbx+0x10]
    0x1ff1e09: call   1e900b0 <Types::Vector<GameCore::AI::Trade::CityTradeConnection, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::AI::Trade::CityTradeConnection, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x1ff1e0e: lea    rdi,[r14+0x28]
    0x1ff1e12: add    rbx,0x28
    0x1ff1e16: mov    rsi,rbx
    0x1ff1e19: call   1eab500 <Types::Vector<GameCore::Player::CityID, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::Player::CityID, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x1ff1e1e: mov    rax,r14
    0x1ff1e21: add    rsp,0x8
    0x1ff1e25: pop    rbx
    0x1ff1e26: pop    r14
    0x1ff1e28: ret
    */
    throw "TODO: reconstruct 0x1ff1df0";
}
// XP2 pending 0x21b49d0
GameCore::AI::Trade::City::City() {
    /* XP2 assembly
    0x21b49d0: push   r14
    0x21b49d2: push   rbx
    0x21b49d3: push   rax
    0x21b49d4: mov    rbx,rdi
    0x21b49d7: lea    r14,[rbx+0x10]
    0x21b49db: xorps  xmm0,xmm0
    0x21b49de: movups XMMWORD PTR [rbx],xmm0
    0x21b49e1: mov    rdi,r14
    0x21b49e4: call   1f33240 <Types::Vector<GameCore::AI::Trade::CityTradeConnection, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x21b49e9: add    rbx,0x28
    0x21b49ed: mov    rdi,rbx
    0x21b49f0: call   1e0b7e0 <Types::Vector<GameCore::Player::CityID, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x21b49f5: add    rsp,0x8
    0x21b49f9: pop    rbx
    0x21b49fa: pop    r14
    0x21b49fc: ret
    0x21b49fd: mov    rbx,rax
    0x21b4a00: mov    rdi,r14
    0x21b4a03: call   1e78790 <Types::Vector<GameCore::AI::Trade::CityTradeConnection, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21b4a08: mov    rdi,rbx
    0x21b4a0b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21b49d0";
}
// XP2 pending 0x21b4a10
GameCore::AI::Trade::City::~City() {
    /* XP2 assembly
    0x21b4a10: push   rbx
    0x21b4a11: mov    rbx,rdi
    0x21b4a14: lea    rdi,[rbx+0x28]
    0x21b4a18: call   1f6ae50 <Types::Vector<GameCore::Player::CityID, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21b4a1d: add    rbx,0x10
    0x21b4a21: mov    rdi,rbx
    0x21b4a24: pop    rbx
    0x21b4a25: jmp    1e78790 <Types::Vector<GameCore::AI::Trade::CityTradeConnection, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    throw "TODO: reconstruct 0x21b4a10";
}
// XP2 pending 0x21b4a30
void GameCore::AI::Trade::City::Initialize(GameCore::City::Instance * city) {
    /* XP2 assembly
    0x21b4a30: mov    QWORD PTR [rdi],rsi
    0x21b4a33: ret
    */
    throw "TODO: reconstruct 0x21b4a30";
}
// XP2 pending 0x21b4a40
void GameCore::AI::Trade::City::Update() {
    /* XP2 assembly
    0x21b4a40: push   rbp
    0x21b4a41: push   r15
    0x21b4a43: push   r14
    0x21b4a45: push   r13
    0x21b4a47: push   r12
    0x21b4a49: push   rbx
    0x21b4a4a: sub    rsp,0x248
    0x21b4a51: mov    rbp,rdi
    0x21b4a54: mov    rdi,QWORD PTR [rbp+0x0]
    0x21b4a58: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x21b4a5d: mov    edi,eax
    0x21b4a5f: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x21b4a64: mov    r14,rax
    0x21b4a67: mov    rdi,r14
    0x21b4a6a: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x21b4a6f: mov    rdi,rax
    0x21b4a72: call   1ef03a0 <GameCore::AI::Targets::GetKnowledgeBase() const@plt>
    0x21b4a77: mov    rdi,rax
    0x21b4a7a: call   1e99320 <GameCore::AI::CivKnowledge::GetKnownCities() const@plt>
    0x21b4a7f: mov    rbx,rax
    0x21b4a82: mov    rdi,QWORD PTR [rbp+0x0]
    0x21b4a86: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x21b4a8b: mov    QWORD PTR [rsp+0x38],rax
    0x21b4a90: mov    rdi,r14
    0x21b4a93: call   1f22ca0 <GameCore::Player::Instance::GetVisibility() const@plt>
    0x21b4a98: mov    QWORD PTR [rsp+0x48],rax
    0x21b4a9d: lea    rdi,[rbp+0x10]
    0x21b4aa1: mov    QWORD PTR [rsp+0x8],rdi
    0x21b4aa6: call   1f7c150 <Types::Vector<GameCore::AI::Trade::CityTradeConnection, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x21b4aab: mov    DWORD PTR [rsp+0x2c],eax
    0x21b4aaf: call   1e8de30 <GameCore::Trade::Manager::Get()@plt>
    0x21b4ab4: mov    QWORD PTR [rsp+0x40],rax
    0x21b4ab9: mov    rdi,rbx
    0x21b4abc: call   1f70f00 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x21b4ac1: mov    r15,rax
    0x21b4ac4: mov    rdi,rbx
    0x21b4ac7: call   1e71510 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x21b4acc: mov    QWORD PTR [rsp+0x50],rax
    0x21b4ad1: cmp    r15,rax
    0x21b4ad4: je     21b4e26
    0x21b4ada: mov    QWORD PTR [rsp+0x30],r14
    0x21b4adf: mov    QWORD PTR [rsp+0x10],rbp
    0x21b4ae4: lea    rax,[rbp+0x28]
    0x21b4ae8: mov    QWORD PTR [rsp+0x20],rax
    0x21b4aed: xor    eax,eax
    0x21b4aef: mov    QWORD PTR [rsp+0x18],rax
    0x21b4af4: lea    rbp,[rsp+0x168]
    0x21b4afc: lea    r14,[rsp+0x78]
    0x21b4b01: mov    rbx,QWORD PTR [rsp+0x8]
    0x21b4b06: jmp    21b4d50
    0x21b4b0b: nop    DWORD PTR [rax+rax*1+0x0]
    0x21b4b10: mov    rbx,QWORD PTR [rsp+0x8]
    0x21b4b15: mov    rdi,rbx
    0x21b4b18: call   1f88730 <Types::Vector<GameCore::AI::Trade::CityTradeConnection, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x21b4b1d: cmp    r13,rax
    0x21b4b20: je     21b4bd3
    0x21b4b26: mov    rdi,r15
    0x21b4b29: call   1ecc860 <GameCore::AI::CityKnowledge::GetOwner() const@plt>
    0x21b4b2e: mov    ebx,eax
    0x21b4b30: mov    rbp,QWORD PTR [rsp+0x10]
    0x21b4b35: mov    rdi,QWORD PTR [rbp+0x0]
    0x21b4b39: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x21b4b3e: cmp    ebx,eax
    0x21b4b40: jne    21b4dfb
    0x21b4b46: lea    rbx,[rsp+0x68]
    0x21b4b4b: mov    rdi,rbx
    0x21b4b4e: mov    rsi,r15
    0x21b4b51: call   1e5a5d0 <GameCore::AI::CityKnowledge::GetId() const@plt>
    0x21b4b56: mov    rsi,QWORD PTR [rbp+0x0]
    0x21b4b5a: mov    rdi,r14
    0x21b4b5d: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x21b4b62: mov    rdi,rbx
    0x21b4b65: mov    rsi,r14
    0x21b4b68: call   1fa6cc0 <GameCore::Player::ComponentID::operator!=(GameCore::Player::ComponentID const&) const@plt>
    0x21b4b6d: test   al,al
    0x21b4b6f: je     21b4dfb
    0x21b4b75: cmp    BYTE PTR [r13+0x8],0x0
    0x21b4b7a: mov    rbx,QWORD PTR [rsp+0x8]
    0x21b4b7f: jne    21b4e00
    0x21b4b85: mov    rbx,QWORD PTR [rsp+0x10]
    0x21b4b8a: mov    rsi,QWORD PTR [rbx]
    0x21b4b8d: lea    r12,[rsp+0x60]
    0x21b4b92: mov    rdi,r12
    0x21b4b95: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x21b4b9a: lea    rbp,[rsp+0x58]
    0x21b4b9f: mov    rdi,rbp
    0x21b4ba2: mov    rsi,r15
    0x21b4ba5: call   1e5a5d0 <GameCore::AI::CityKnowledge::GetId() const@plt>
    0x21b4baa: mov    rdi,QWORD PTR [rsp+0x40]
    0x21b4baf: mov    rsi,r12
    0x21b4bb2: mov    rdx,rbp
    0x21b4bb5: call   1efb2e0 <GameCore::Trade::Manager::BestPathConnectingValue(GameCore::Player::CityID, GameCore::Player::CityID) const@plt>
    0x21b4bba: cmp    eax,0x5
    0x21b4bbd: jl     21b4d05
    0x21b4bc3: mov    BYTE PTR [r13+0x8],0x1
    0x21b4bc8: add    r13,0xc
    0x21b4bcc: xor    esi,esi
    0x21b4bce: jmp    21b4d23
    0x21b4bd3: mov    rdi,r14
    0x21b4bd6: mov    rsi,r15
    0x21b4bd9: call   1e5a5d0 <GameCore::AI::CityKnowledge::GetId() const@plt>
    0x21b4bde: mov    rdi,r14
    0x21b4be1: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x21b4be6: mov    r12,rax
    0x21b4be9: mov    rax,QWORD PTR [rsp+0x10]
    0x21b4bee: cmp    r12,QWORD PTR [rax]
    0x21b4bf1: je     21b4e00
    0x21b4bf7: test   r12,r12
    0x21b4bfa: je     21b4c9d
    0x21b4c00: mov    rdi,r12
    0x21b4c03: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x21b4c08: mov    rdi,QWORD PTR [rsp+0x48]
    0x21b4c0d: mov    rsi,rax
    0x21b4c10: call   1ee5be0 <GameCore::Map::Player::Visibility::Instance::IsRevealed(GameCore::PlotCoord const&) const@plt>
    0x21b4c15: test   al,al
    0x21b4c17: je     21b4e00
    0x21b4c1d: cmp    DWORD PTR [rsp+0x2c],0x0
    0x21b4c22: je     21b4c3a
    0x21b4c24: mov    rcx,QWORD PTR [rsp+0x18]
    0x21b4c29: lea    eax,[rcx+0x1]
    0x21b4c2c: cmp    ecx,0x1
    0x21b4c2f: mov    QWORD PTR [rsp+0x18],rax
    0x21b4c34: jg     21b4e00
    0x21b4c3a: mov    rdi,QWORD PTR [rsp+0x30]
    0x21b4c3f: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21b4c44: mov    ebx,eax
    0x21b4c46: mov    rdi,r12
    0x21b4c49: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x21b4c4e: mov    ecx,0x1
    0x21b4c53: xor    r8d,r8d
    0x21b4c56: mov    edi,ebx
    0x21b4c58: mov    rsi,QWORD PTR [rsp+0x38]
    0x21b4c5d: mov    rdx,rax
    0x21b4c60: call   1e9a460 <GameCore::Trade::Movement::TestPath(GameCore::PlayerTypes, GameCore::PlotCoord const&, GameCore::PlotCoord const&, unsigned int, GameCore::Pathfinder::ResultNodeArray*)@plt>
    0x21b4c65: test   al,al
    0x21b4c67: je     21b4d30
    0x21b4c6d: lea    rbx,[rsp+0x70]
    0x21b4c72: mov    rdi,rbx
    0x21b4c75: mov    rsi,r15
    0x21b4c78: call   1e5a5d0 <GameCore::AI::CityKnowledge::GetId() const@plt>
    0x21b4c7d: mov    rdi,r14
    0x21b4c80: mov    rsi,rbx
    0x21b4c83: call   1fb2c80 <GameCore::AI::Trade::CityTradeConnection::CityTradeConnection(GameCore::Player::CityID const&)@plt>
    0x21b4c88: mov    rbx,QWORD PTR [rsp+0x8]
    0x21b4c8d: mov    rdi,rbx
    0x21b4c90: mov    rsi,r14
    0x21b4c93: call   1ebea30 <Types::Vector<GameCore::AI::Trade::CityTradeConnection, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::Trade::CityTradeConnection&&)@plt>
    0x21b4c98: jmp    21b4e00
    0x21b4c9d: mov    rdi,rbx
    0x21b4ca0: call   1f9ac80 <Types::Vector<GameCore::AI::Trade::CityTradeConnection, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x21b4ca5: mov    r12,rax
    0x21b4ca8: mov    rdi,rbx
    0x21b4cab: call   1f88730 <Types::Vector<GameCore::AI::Trade::CityTradeConnection, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x21b4cb0: mov    r13,rbx
    0x21b4cb3: mov    rbx,rax
    0x21b4cb6: lea    rbp,[rsp+0x88]
    0x21b4cbe: mov    rdi,rbp
    0x21b4cc1: mov    rsi,r15
    0x21b4cc4: call   1e64c30 <GameCore::AI::CityKnowledge::CityKnowledge(GameCore::AI::CityKnowledge const&)@plt>
    0x21b4cc9: mov    rdi,r12
    0x21b4ccc: mov    rsi,rbx
    0x21b4ccf: mov    rdx,rbp
    0x21b4cd2: call   21b4e90 <GameCore::AI::Trade::CityTradeConnection* std::__1::remove_if<GameCore::AI::Trade::CityTradeConnection*, GameCore::AI::Trade::City::Update()::$_2>(GameCore::AI::Trade::CityTradeConnection*, GameCore::AI::Trade::CityTradeConnection*, GameCore::AI::Trade::City::Update()::$_2)>
    0x21b4cd7: mov    rbx,rax
    0x21b4cda: mov    rdi,r13
    0x21b4cdd: call   1f88730 <Types::Vector<GameCore::AI::Trade::CityTradeConnection, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x21b4ce2: mov    rdi,r13
    0x21b4ce5: mov    rsi,rbx
    0x21b4ce8: mov    rdx,rax
    0x21b4ceb: call   1e4c070 <Types::Vector<GameCore::AI::Trade::CityTradeConnection, Types::LinearAlloc::Default<1u, 0u> >::erase(GameCore::AI::Trade::CityTradeConnection*, GameCore::AI::Trade::CityTradeConnection*)@plt>
    0x21b4cf0: lea    rdi,[rsp+0x88]
    0x21b4cf8: call   21b4f20 <GameCore::AI::Trade::City::Update()::$_2::~$_2()>
    0x21b4cfd: mov    rbx,r13
    0x21b4d00: jmp    21b4e00
    0x21b4d05: mov    rdi,QWORD PTR [rbx]
    0x21b4d08: call   1fb9540 <GameCore::City::Instance::GetPopulation() const@plt>
    0x21b4d0d: mov    ebx,eax
    0x21b4d0f: mov    rdi,r15
    0x21b4d12: call   1f887e0 <GameCore::AI::CityKnowledge::GetPopulation() const@plt>
    0x21b4d17: cmp    ebx,eax
    0x21b4d19: cmovl  ebx,eax
    0x21b4d1c: imul   esi,ebx,0x64
    0x21b4d1f: add    r13,0xc
    0x21b4d23: mov    rdi,r13
    0x21b4d26: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x21b4d2b: jmp    21b4dfb
    0x21b4d30: mov    rdi,r14
    0x21b4d33: mov    rsi,r15
    0x21b4d36: call   1e5a5d0 <GameCore::AI::CityKnowledge::GetId() const@plt>
    0x21b4d3b: mov    rdi,QWORD PTR [rsp+0x20]
    0x21b4d40: mov    rsi,r14
    0x21b4d43: call   1f6e3c0 <Types::Vector<GameCore::Player::CityID, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::Player::CityID&&)@plt>
    0x21b4d48: jmp    21b4dfb
    0x21b4d4d: nop    DWORD PTR [rax]
    0x21b4d50: mov    rdi,rbx
    0x21b4d53: call   1f9ac80 <Types::Vector<GameCore::AI::Trade::CityTradeConnection, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x21b4d58: mov    r13,rax
    0x21b4d5b: mov    rdi,rbx
    0x21b4d5e: call   1f88730 <Types::Vector<GameCore::AI::Trade::CityTradeConnection, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x21b4d63: mov    rbx,rax
    0x21b4d66: mov    rdi,rbp
    0x21b4d69: mov    rsi,r15
    0x21b4d6c: call   1e64c30 <GameCore::AI::CityKnowledge::CityKnowledge(GameCore::AI::CityKnowledge const&)@plt>
    0x21b4d71: cmp    r13,rbx
    0x21b4d74: je     21b4d98
    0x21b4d76: cs nop WORD PTR [rax+rax*1+0x0]
    0x21b4d80: mov    rdi,rbp
    0x21b4d83: mov    rsi,r13
    0x21b4d86: call   21b5ec0 <GameCore::AI::Trade::City::Update()::$_1::operator()(GameCore::AI::Trade::CityTradeConnection const&) const>
    0x21b4d8b: test   al,al
    0x21b4d8d: jne    21b4d98
    0x21b4d8f: add    r13,0x10
    0x21b4d93: cmp    rbx,r13
    0x21b4d96: jne    21b4d80
    0x21b4d98: mov    rdi,rbp
    0x21b4d9b: call   21b4e80 <GameCore::AI::Trade::City::Update()::$_1::~$_1()>
    0x21b4da0: mov    rbx,QWORD PTR [rsp+0x20]
    0x21b4da5: mov    rdi,rbx
    0x21b4da8: call   1fb06f0 <Types::Vector<GameCore::Player::CityID, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x21b4dad: mov    r12,rax
    0x21b4db0: mov    rdi,rbx
    0x21b4db3: call   1ed0840 <Types::Vector<GameCore::Player::CityID, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x21b4db8: mov    rbx,rax
    0x21b4dbb: mov    rdi,r14
    0x21b4dbe: mov    rsi,r15
    0x21b4dc1: call   1e5a5d0 <GameCore::AI::CityKnowledge::GetId() const@plt>
    0x21b4dc6: cmp    r12,rbx
    0x21b4dc9: je     21b4de8
    0x21b4dcb: nop    DWORD PTR [rax+rax*1+0x0]
    0x21b4dd0: mov    rdi,r12
    0x21b4dd3: mov    rsi,r14
    0x21b4dd6: call   1f814a0 <GameCore::Player::ComponentID::operator==(GameCore::Player::ComponentID const&) const@plt>
    0x21b4ddb: test   al,al
    0x21b4ddd: jne    21b4de8
    0x21b4ddf: add    r12,0x8
    0x21b4de3: cmp    rbx,r12
    0x21b4de6: jne    21b4dd0
    0x21b4de8: mov    rdi,QWORD PTR [rsp+0x20]
    0x21b4ded: call   1ed0840 <Types::Vector<GameCore::Player::CityID, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x21b4df2: cmp    r12,rax
    0x21b4df5: je     21b4b10
    0x21b4dfb: mov    rbx,QWORD PTR [rsp+0x8]
    0x21b4e00: add    r15,0xe0
    0x21b4e07: cmp    r15,QWORD PTR [rsp+0x50]
    0x21b4e0c: lea    rbp,[rsp+0x168]
    0x21b4e14: jne    21b4d50
    0x21b4e1a: cmp    DWORD PTR [rsp+0x18],0x0
    0x21b4e1f: mov    rbp,QWORD PTR [rsp+0x10]
    0x21b4e24: jne    21b4e32
    0x21b4e26: add    rbp,0x28
    0x21b4e2a: mov    rdi,rbp
    0x21b4e2d: call   1fb4560 <Types::Vector<GameCore::Player::CityID, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x21b4e32: add    rsp,0x248
    0x21b4e39: pop    rbx
    0x21b4e3a: pop    r12
    0x21b4e3c: pop    r13
    0x21b4e3e: pop    r14
    0x21b4e40: pop    r15
    0x21b4e42: pop    rbp
    0x21b4e43: ret
    0x21b4e44: mov    rbx,rax
    0x21b4e47: lea    rdi,[rsp+0x88]
    0x21b4e4f: call   21b4f20 <GameCore::AI::Trade::City::Update()::$_2::~$_2()>
    0x21b4e54: mov    rdi,rbx
    0x21b4e57: call   1f76d40 <_Unwind_Resume@plt>
    0x21b4e5c: mov    rbx,rax
    0x21b4e5f: lea    rdi,[rsp+0x168]
    0x21b4e67: call   21b4e80 <GameCore::AI::Trade::City::Update()::$_1::~$_1()>
    0x21b4e6c: mov    rdi,rbx
    0x21b4e6f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21b4a40";
}
// XP2 pending 0x21b4f30
bool GameCore::AI::Trade::City::HasAvailableTradeRoute() const {
    /* XP2 assembly
    0x21b4f30: push   r15
    0x21b4f32: push   r14
    0x21b4f34: push   rbx
    0x21b4f35: mov    rbx,rdi
    0x21b4f38: call   1e8de30 <GameCore::Trade::Manager::Get()@plt>
    0x21b4f3d: mov    r14,rax
    0x21b4f40: mov    rdi,QWORD PTR [rbx]
    0x21b4f43: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x21b4f48: mov    edi,eax
    0x21b4f4a: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x21b4f4f: mov    r15,rax
    0x21b4f52: add    rbx,0x10
    0x21b4f56: mov    rdi,rbx
    0x21b4f59: call   1f7c150 <Types::Vector<GameCore::AI::Trade::CityTradeConnection, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x21b4f5e: cmp    eax,0x2
    0x21b4f61: jb     21b4f8e
    0x21b4f63: mov    rdi,r15
    0x21b4f66: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21b4f6b: mov    rdi,r14
    0x21b4f6e: mov    esi,eax
    0x21b4f70: call   1e665a0 <GameCore::Trade::Manager::CountOutgoingRoutes(GameCore::PlayerTypes) const@plt>
    0x21b4f75: mov    ebx,eax
    0x21b4f77: mov    rdi,r15
    0x21b4f7a: call   1f6db60 <GameCore::Player::Instance::GetTrade() const@plt>
    0x21b4f7f: mov    rdi,rax
    0x21b4f82: call   1fb9048 <GameCore::Player::Trade::GetOutgoingRouteCapacity() const@plt>
    0x21b4f87: cmp    ebx,eax
    0x21b4f89: setl   al
    0x21b4f8c: jmp    21b4f90
    0x21b4f8e: xor    eax,eax
    0x21b4f90: pop    rbx
    0x21b4f91: pop    r14
    0x21b4f93: pop    r15
    0x21b4f95: ret
    */
    throw "TODO: reconstruct 0x21b4f30";
}
// XP2 pending 0x21b4fa0
bool GameCore::AI::Trade::City::HasTradePathTo(const GameCore::Player::CityID & city) const {
    /* XP2 assembly
    0x21b4fa0: push   r15
    0x21b4fa2: push   r14
    0x21b4fa4: push   r12
    0x21b4fa6: push   rbx
    0x21b4fa7: push   rax
    0x21b4fa8: mov    r12,rsi
    0x21b4fab: mov    r14,rdi
    0x21b4fae: add    r14,0x10
    0x21b4fb2: mov    rdi,r14
    0x21b4fb5: call   1ef9620 <Types::Vector<GameCore::AI::Trade::CityTradeConnection, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x21b4fba: mov    rbx,rax
    0x21b4fbd: mov    rdi,r14
    0x21b4fc0: call   1eab510 <Types::Vector<GameCore::AI::Trade::CityTradeConnection, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x21b4fc5: mov    r15,rax
    0x21b4fc8: mov    rdi,rsp
    0x21b4fcb: mov    rsi,r12
    0x21b4fce: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x21b4fd3: cmp    rbx,r15
    0x21b4fd6: je     21b4ff8
    0x21b4fd8: mov    r12,rsp
    0x21b4fdb: nop    DWORD PTR [rax+rax*1+0x0]
    0x21b4fe0: mov    rdi,r12
    0x21b4fe3: mov    rsi,rbx
    0x21b4fe6: call   21b5f20 <GameCore::AI::Trade::City::HasTradePathTo(GameCore::Player::CityID const&) const::$_3::operator()(GameCore::AI::Trade::CityTradeConnection const&) const>
    0x21b4feb: test   al,al
    0x21b4fed: jne    21b4ff8
    0x21b4fef: add    rbx,0x10
    0x21b4ff3: cmp    r15,rbx
    0x21b4ff6: jne    21b4fe0
    0x21b4ff8: mov    rdi,r14
    0x21b4ffb: call   1eab510 <Types::Vector<GameCore::AI::Trade::CityTradeConnection, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x21b5000: cmp    rbx,rax
    0x21b5003: setne  al
    0x21b5006: add    rsp,0x8
    0x21b500a: pop    rbx
    0x21b500b: pop    r12
    0x21b500d: pop    r14
    0x21b500f: pop    r15
    0x21b5011: ret
    */
    throw "TODO: reconstruct 0x21b4fa0";
}
// XP2 pending 0x20f3740
GameCore::AI::Trade::City::const_iterator GameCore::AI::Trade::City::begin() const {
    /* XP2 assembly
    0x20f3740: add    rdi,0x10
    0x20f3744: jmp    1ef9620 <Types::Vector<GameCore::AI::Trade::CityTradeConnection, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    */
    throw "TODO: reconstruct 0x20f3740";
}
// XP2 pending 0x20f3750
GameCore::AI::Trade::City::const_iterator GameCore::AI::Trade::City::end() const {
    /* XP2 assembly
    0x20f3750: add    rdi,0x10
    0x20f3754: jmp    1eab510 <Types::Vector<GameCore::AI::Trade::CityTradeConnection, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    */
    throw "TODO: reconstruct 0x20f3750";
}
// XP2 pending 0x21b5020
void GameCore::AI::Trade::City::StartTradeRouteFrom(const GameCore::Player::CityID & origin, const GameCore::Player::CityID & destination) {
    /* XP2 assembly
    0x21b5020: push   r15
    0x21b5022: push   r14
    0x21b5024: push   rbx
    0x21b5025: sub    rsp,0x10
    0x21b5029: mov    r14,rsi
    0x21b502c: mov    rbx,rdi
    0x21b502f: mov    rsi,QWORD PTR [rbx]
    0x21b5032: lea    r15,[rsp+0x8]
    0x21b5037: mov    rdi,r15
    0x21b503a: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x21b503f: mov    rdi,r14
    0x21b5042: mov    rsi,r15
    0x21b5045: call   1f814a0 <GameCore::Player::ComponentID::operator==(GameCore::Player::ComponentID const&) const@plt>
    0x21b504a: test   al,al
    0x21b504c: je     21b5052
    0x21b504e: add    DWORD PTR [rbx+0x8],0x1
    0x21b5052: add    rsp,0x10
    0x21b5056: pop    rbx
    0x21b5057: pop    r14
    0x21b5059: pop    r15
    0x21b505b: ret
    */
    throw "TODO: reconstruct 0x21b5020";
}
// XP2 pending 0x21b5060
void GameCore::AI::Trade::City::EndTradeRouteFrom(const GameCore::Player::Instance * fromPlyr, const GameCore::Player::Instance * toPlyr, GameCore::Player::CityID cityID) {
    /* XP2 assembly
    0x21b5060: push   r15
    0x21b5062: push   r14
    0x21b5064: push   rbx
    0x21b5065: sub    rsp,0x10
    0x21b5069: mov    r14,rcx
    0x21b506c: mov    rbx,rdi
    0x21b506f: mov    rsi,QWORD PTR [rbx]
    0x21b5072: test   rsi,rsi
    0x21b5075: je     21b5097
    0x21b5077: lea    r15,[rsp+0x8]
    0x21b507c: mov    rdi,r15
    0x21b507f: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x21b5084: mov    rdi,r15
    0x21b5087: mov    rsi,r14
    0x21b508a: call   1f814a0 <GameCore::Player::ComponentID::operator==(GameCore::Player::ComponentID const&) const@plt>
    0x21b508f: test   al,al
    0x21b5091: je     21b5097
    0x21b5093: add    DWORD PTR [rbx+0x8],0xffffffff
    0x21b5097: add    rsp,0x10
    0x21b509b: pop    rbx
    0x21b509c: pop    r14
    0x21b509e: pop    r15
    0x21b50a0: ret
    */
    throw "TODO: reconstruct 0x21b5060";
}
// XP2 pending 0x21b48e0
AutoVariableString GameCore::AI::Trade::City::toString() const {
    /* XP2 assembly
    0x21b48e0: push   r15
    0x21b48e2: push   r14
    0x21b48e4: push   rbx
    0x21b48e5: sub    rsp,0x20
    0x21b48e9: mov    rbx,rsi
    0x21b48ec: mov    r14,rdi
    0x21b48ef: mov    r15,rsp
    0x21b48f2: mov    rdi,r15
    0x21b48f5: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x21b48fa: mov    esi,0x100
    0x21b48ff: mov    rdi,r15
    0x21b4902: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x21b4907: mov    edx,DWORD PTR [rbx+0x8]
    0x21b490a: lea    rsi,[rip+0xc7d71b]        # 2e3202c <typeinfo name for std::__1::__function::__base<void (GameCore::Unit::Instance const*)>+0x3c>
    0x21b4911: mov    rdi,rsp
    0x21b4914: xor    eax,eax
    0x21b4916: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x21b491b: lea    rsi,[rip+0xc48430]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x21b4922: mov    rdi,r14
    0x21b4925: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x21b492a: mov    rdi,rsp
    0x21b492d: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x21b4932: mov    rax,r14
    0x21b4935: add    rsp,0x20
    0x21b4939: pop    rbx
    0x21b493a: pop    r14
    0x21b493c: pop    r15
    0x21b493e: ret
    0x21b493f: mov    rbx,rax
    0x21b4942: mov    rdi,rsp
    0x21b4945: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x21b494a: mov    rdi,rbx
    0x21b494d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21b48e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::Trade::CityTradeConnection
// XP2 pending 0x1ff2070
GameCore::AI::Trade::CityTradeConnection::CityTradeConnection(const GameCore::AI::Trade::CityTradeConnection &) {
    /* XP2 assembly
    0x1ff2070: push   r14
    0x1ff2072: push   rbx
    0x1ff2073: push   rax
    0x1ff2074: mov    r14,rsi
    0x1ff2077: mov    rbx,rdi
    0x1ff207a: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x1ff207f: mov    al,BYTE PTR [r14+0x8]
    0x1ff2083: mov    BYTE PTR [rbx+0x8],al
    0x1ff2086: add    rbx,0xc
    0x1ff208a: add    r14,0xc
    0x1ff208e: mov    rdi,rbx
    0x1ff2091: mov    rsi,r14
    0x1ff2094: add    rsp,0x8
    0x1ff2098: pop    rbx
    0x1ff2099: pop    r14
    0x1ff209b: jmp    1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    */
    throw "TODO: reconstruct 0x1ff2070";
}
// XP2 pending 0x1ff2120
GameCore::AI::Trade::CityTradeConnection::CityTradeConnection(GameCore::AI::Trade::CityTradeConnection &&) {
    /* XP2 assembly
    0x1ff2120: push   r14
    0x1ff2122: push   rbx
    0x1ff2123: push   rax
    0x1ff2124: mov    r14,rsi
    0x1ff2127: mov    rbx,rdi
    0x1ff212a: call   1edb740 <GameCore::Player::CityID::CityID(GameCore::Player::CityID&&)@plt>
    0x1ff212f: mov    al,BYTE PTR [r14+0x8]
    0x1ff2133: mov    BYTE PTR [rbx+0x8],al
    0x1ff2136: add    rbx,0xc
    0x1ff213a: add    r14,0xc
    0x1ff213e: mov    rdi,rbx
    0x1ff2141: mov    rsi,r14
    0x1ff2144: add    rsp,0x8
    0x1ff2148: pop    rbx
    0x1ff2149: pop    r14
    0x1ff214b: jmp    1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    */
    throw "TODO: reconstruct 0x1ff2120";
}
// XP2 pending 0x21b7230
GameCore::AI::Trade::CityTradeConnection & GameCore::AI::Trade::CityTradeConnection::operator=(GameCore::AI::Trade::CityTradeConnection &&) {
    /* XP2 assembly
    0x21b7230: push   r14
    0x21b7232: push   rbx
    0x21b7233: push   rax
    0x21b7234: mov    rbx,rsi
    0x21b7237: mov    r14,rdi
    0x21b723a: call   1fb0d70 <GameCore::Player::CityID::operator=(GameCore::Player::CityID&&)@plt>
    0x21b723f: mov    al,BYTE PTR [rbx+0x8]
    0x21b7242: mov    BYTE PTR [r14+0x8],al
    0x21b7246: lea    rdi,[r14+0xc]
    0x21b724a: add    rbx,0xc
    0x21b724e: mov    rsi,rbx
    0x21b7251: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x21b7256: mov    rax,r14
    0x21b7259: add    rsp,0x8
    0x21b725d: pop    rbx
    0x21b725e: pop    r14
    0x21b7260: ret
    */
    throw "TODO: reconstruct 0x21b7230";
}
// XP2 pending 0x21b7210
GameCore::AI::Trade::CityTradeConnection::CityTradeConnection() {
    /* XP2 assembly
    0x21b7210: push   rbx
    0x21b7211: mov    rbx,rdi
    0x21b7214: call   1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    0x21b7219: mov    BYTE PTR [rbx+0x8],0x0
    0x21b721d: add    rbx,0xc
    0x21b7221: xor    esi,esi
    0x21b7223: mov    rdi,rbx
    0x21b7226: pop    rbx
    0x21b7227: jmp    1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    */
    throw "TODO: reconstruct 0x21b7210";
}
// XP2 pending 0x21b6e50
GameCore::AI::Trade::CityTradeConnection::CityTradeConnection(const GameCore::Player::CityID & id) {
    /* XP2 assembly
    0x21b6e50: push   rbx
    0x21b6e51: mov    rbx,rdi
    0x21b6e54: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x21b6e59: mov    BYTE PTR [rbx+0x8],0x0
    0x21b6e5d: add    rbx,0xc
    0x21b6e61: xor    esi,esi
    0x21b6e63: mov    rdi,rbx
    0x21b6e66: pop    rbx
    0x21b6e67: jmp    1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    */
    throw "TODO: reconstruct 0x21b6e50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::Trade::Player
// XP2 pending 0x21b50b0
GameCore::AI::Trade::Player::Player() {
    /* XP2 assembly
    0x21b50b0: mov    BYTE PTR [rdi],0x0
    0x21b50b3: mov    QWORD PTR [rdi+0x8],0x0
    0x21b50bb: mov    QWORD PTR [rdi+0x10],0xffffffffffffffff
    0x21b50c3: mov    DWORD PTR [rdi+0x18],0xffffffff
    0x21b50ca: ret
    */
    throw "TODO: reconstruct 0x21b50b0";
}
// XP2 pending 0x21b50d0
GameCore::AI::Trade::Player::~Player() {
    /* XP2 assembly
    0x21b50d0: ret
    */
    throw "TODO: reconstruct 0x21b50d0";
}
// XP2 pending 0x21b50e0
bool GameCore::AI::Trade::Player::Initialize(GameCore::Player::Instance * player, GameCore::IDType econControlId) {
    /* XP2 assembly
    0x21b50e0: cmp    BYTE PTR [rdi],0x0
    0x21b50e3: je     21b50e8
    0x21b50e5: mov    al,0x1
    0x21b50e7: ret
    0x21b50e8: mov    QWORD PTR [rdi+0x8],rsi
    0x21b50ec: mov    DWORD PTR [rdi+0x10],edx
    0x21b50ef: mov    DWORD PTR [rdi+0x14],0xffffffff
    0x21b50f6: mov    BYTE PTR [rdi],0x1
    0x21b50f9: mov    al,0x1
    0x21b50fb: ret
    */
    throw "TODO: reconstruct 0x21b50e0";
}
// XP2 pending 0x21b5100
void GameCore::AI::Trade::Player::Uninitialize() {
    /* XP2 assembly
    0x21b5100: cmp    BYTE PTR [rdi],0x0
    0x21b5103: je     21b5117
    0x21b5105: mov    BYTE PTR [rdi],0x0
    0x21b5108: mov    QWORD PTR [rdi+0x8],0x0
    0x21b5110: mov    DWORD PTR [rdi+0x10],0xffffffff
    0x21b5117: ret
    */
    throw "TODO: reconstruct 0x21b5100";
}
// XP2 pending 0x21b5120
void GameCore::AI::Trade::Player::AddNewTradeUnit(GameCore::Unit::Instance * unit) {
    /* XP2 assembly
    0x21b5120: push   r15
    0x21b5122: push   r14
    0x21b5124: push   rbx
    0x21b5125: sub    rsp,0x10
    0x21b5129: mov    r15,rsi
    0x21b512c: mov    r14,rdi
    0x21b512f: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x21b5134: mov    rbx,rax
    0x21b5137: mov    rdi,r15
    0x21b513a: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x21b513f: mov    rdi,rbx
    0x21b5142: mov    esi,eax
    0x21b5144: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x21b5149: test   rax,rax
    0x21b514c: je     21b518e
    0x21b514e: mov    rdi,rax
    0x21b5151: call   1e45f30 <GameCore::Definition::Unit::IsMakeTradeRoute() const@plt>
    0x21b5156: test   al,al
    0x21b5158: je     21b518e
    0x21b515a: mov    esi,DWORD PTR [r14+0x10]
    0x21b515e: mov    rdi,r15
    0x21b5161: call   1e67db0 <GameCore::Unit::Instance::SetAiController(unsigned int)@plt>
    0x21b5166: lea    r14,[rsp+0x8]
    0x21b516b: mov    rdi,r14
    0x21b516e: mov    rsi,r15
    0x21b5171: call   1e750e0 <GameCore::Unit::Instance::GetMovesRemaining() const@plt>
    0x21b5176: mov    rbx,rsp
    0x21b5179: xor    esi,esi
    0x21b517b: mov    rdi,rbx
    0x21b517e: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21b5183: mov    rdi,r14
    0x21b5186: mov    rsi,rbx
    0x21b5189: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x21b518e: add    rsp,0x10
    0x21b5192: pop    rbx
    0x21b5193: pop    r14
    0x21b5195: pop    r15
    0x21b5197: ret
    */
    throw "TODO: reconstruct 0x21b5120";
}
// XP2 pending 0x21b51a0
void GameCore::AI::Trade::Player::UnlockNewRoute(GameCore::RouteTypes route) {
    /* XP2 assembly
    0x21b51a0: mov    eax,DWORD PTR [rdi+0x18]
    0x21b51a3: cmp    eax,esi
    0x21b51a5: cmovl  eax,esi
    0x21b51a8: mov    DWORD PTR [rdi+0x18],eax
    0x21b51ab: ret
    */
    throw "TODO: reconstruct 0x21b51a0";
}
// XP2 pending 0x21b49b0
AutoVariableString GameCore::AI::Trade::Player::toString() const {
    /* XP2 assembly
    0x21b49b0: push   rbx
    0x21b49b1: mov    rbx,rdi
    0x21b49b4: lea    rsi,[rip+0xc48397]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x21b49bb: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x21b49c0: mov    rax,rbx
    0x21b49c3: pop    rbx
    0x21b49c4: ret
    */
    throw "TODO: reconstruct 0x21b49b0";
}
// XP2 pending 0x21b4880
bool GameCore::AI::Trade::Player::InitializeSignals() {
    /* XP2 assembly
    0x21b4880: mov    al,0x1
    0x21b4882: ret
    */
    throw "TODO: reconstruct 0x21b4880";
}
// XP2 pending 0x21b51b0
void GameCore::AI::Trade::Player::ManageTradeRoutes(GameCore::AI::Economic * econ) {
    /* XP2 assembly
    0x21b51b0: push   rbp
    0x21b51b1: mov    rbp,rsp
    0x21b51b4: push   r15
    0x21b51b6: push   r14
    0x21b51b8: push   r13
    0x21b51ba: push   r12
    0x21b51bc: push   rbx
    0x21b51bd: sub    rsp,0x228
    0x21b51c4: mov    rbx,rdi
    0x21b51c7: mov    rdi,QWORD PTR [rbx+0x8]
    0x21b51cb: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x21b51d0: test   al,al
    0x21b51d2: je     21b51e3
    0x21b51d4: lea    rsp,[rbp-0x28]
    0x21b51d8: pop    rbx
    0x21b51d9: pop    r12
    0x21b51db: pop    r13
    0x21b51dd: pop    r14
    0x21b51df: pop    r15
    0x21b51e1: pop    rbp
    0x21b51e2: ret
    0x21b51e3: lea    rdi,[rbp-0x158]
    0x21b51ea: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x21b51ef: lea    r14,[rbp-0x238]
    0x21b51f6: mov    rdi,r14
    0x21b51f9: call   1fa0e40 <GameCore::AI::Trade::TradeAiRecruiter::TradeAiRecruiter()@plt>
    0x21b51fe: mov    rdi,QWORD PTR [rbx+0x8]
    0x21b5202: call   1f0aff0 <GameCore::Player::Instance::GetAiControlManager()@plt>
    0x21b5207: mov    edx,DWORD PTR [rbx+0x10]
    0x21b520a: mov    esi,0x1
    0x21b520f: xor    r8d,r8d
    0x21b5212: xor    r9d,r9d
    0x21b5215: mov    rdi,rax
    0x21b5218: mov    rcx,r14
    0x21b521b: call   1e4f5a0 <GameCore::AI::Control::Manager::RecruitUnits(GameCore::AI::Control::ControlPriority, unsigned int, GameCore::AI::Control::UnitEvaluator*, int, bool) const@plt>
    0x21b5220: mov    rdi,QWORD PTR [rbx+0x8]
    0x21b5224: call   1f0aff0 <GameCore::Player::Instance::GetAiControlManager()@plt>
    0x21b5229: mov    esi,DWORD PTR [rbx+0x10]
    0x21b522c: lea    rdx,[rbp-0x158]
    0x21b5233: mov    rdi,rax
    0x21b5236: call   1f27580 <GameCore::AI::Control::Manager::GetMyUnits(unsigned int, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x21b523b: call   1eaf370 <GameCore::Definitions::GetDiplomaticVisibilitySource_XP1Definitions()@plt>
    0x21b5240: mov    r12,rax
    0x21b5243: call   1e72d30 <GameCore::Definitions::GetDiplomaticVisibilitySourceDefinitions()@plt>
    0x21b5248: mov    r15,rax
    0x21b524b: mov    QWORD PTR [rbp-0x40],rbx
    0x21b524f: mov    rdi,r15
    0x21b5252: call   1f8a480 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource>::begin() const@plt>
    0x21b5257: mov    rbx,rax
    0x21b525a: mov    rdi,r15
    0x21b525d: call   1fb6850 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource>::end() const@plt>
    0x21b5262: mov    r14,rax
    0x21b5265: xor    r13d,r13d
    0x21b5268: cmp    rbx,r14
    0x21b526b: je     21b5320
    0x21b5271: lea    r15,[rbp-0x238]
    0x21b5278: mov    QWORD PTR [rbp-0x68],r12
    0x21b527c: mov    QWORD PTR [rbp-0x48],r14
    0x21b5280: mov    rdi,QWORD PTR [rbx]
    0x21b5283: call   1e3fbb0 <GameCore::Definition::DiplomaticVisibilitySource::GetTypeHash() const@plt>
    0x21b5288: mov    rdi,r12
    0x21b528b: mov    esi,eax
    0x21b528d: call   1f33210 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource_XP1>::Find(unsigned int) const@plt>
    0x21b5292: test   rax,rax
    0x21b5295: je     21b5313
    0x21b5297: mov    rdi,rax
    0x21b529a: call   1ef8900 <GameCore::Definition::DiplomaticVisibilitySource_XP1::GetTradePostTraitReference() const@plt>
    0x21b529f: test   rax,rax
    0x21b52a2: je     21b5313
    0x21b52a4: mov    rdi,QWORD PTR [rbx]
    0x21b52a7: call   1f1c760 <GameCore::Definition::DiplomaticVisibilitySource::GetCollectionIndex() const@plt>
    0x21b52ac: mov    r14,r15
    0x21b52af: mov    r15d,eax
    0x21b52b2: mov    rax,QWORD PTR [rbp-0x40]
    0x21b52b6: mov    rdi,QWORD PTR [rax+0x8]
    0x21b52ba: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x21b52bf: mov    rdi,r14
    0x21b52c2: mov    rsi,rax
    0x21b52c5: mov    edx,r15d
    0x21b52c8: call   1e17a50 <GameCore::Player::Diplomacy::GetDynamicVisibility(GameCore::DiplomaticVisibilitySources) const@plt>
    0x21b52cd: mov    rdi,r14
    0x21b52d0: call   1f46270 <eastl::vector<GameCore::Player::DiploVisibilityAddition, eastl::allocator>::begin()@plt>
    0x21b52d5: mov    r15,rax
    0x21b52d8: mov    rdi,r14
    0x21b52db: call   1e6bb30 <eastl::vector<GameCore::Player::DiploVisibilityAddition, eastl::allocator>::end()@plt>
    0x21b52e0: cmp    r15,rax
    0x21b52e3: je     21b52fc
    0x21b52e5: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21b52f0: add    r13d,DWORD PTR [r15]
    0x21b52f3: add    r15,0xc
    0x21b52f7: cmp    rax,r15
    0x21b52fa: jne    21b52f0
    0x21b52fc: lea    r15,[rbp-0x238]
    0x21b5303: mov    rdi,r15
    0x21b5306: call   1eb80e0 <eastl::vector<GameCore::Player::DiploVisibilityAddition, eastl::allocator>::~vector()@plt>
    0x21b530b: mov    r12,QWORD PTR [rbp-0x68]
    0x21b530f: mov    r14,QWORD PTR [rbp-0x48]
    0x21b5313: add    rbx,0x8
    0x21b5317: cmp    rbx,r14
    0x21b531a: jne    21b5280
    0x21b5320: call   1fa2840 <GameCore::Trade::Manager::Edit()@plt>
    0x21b5325: mov    r12,rax
    0x21b5328: lea    rbx,[rbp-0x158]
    0x21b532f: mov    rdi,rbx
    0x21b5332: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x21b5337: mov    r15,rax
    0x21b533a: mov    rdi,rbx
    0x21b533d: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x21b5342: mov    QWORD PTR [rbp-0x68],rax
    0x21b5346: cmp    r15,rax
    0x21b5349: je     21b5ada
    0x21b534f: add    r13d,0x1
    0x21b5353: jmp    21b5a60
    0x21b5358: mov    rdi,QWORD PTR [rbp-0x48]
    0x21b535c: call   1fb6920 <GameCore::City::Instance::GetCityBuildAI() const@plt>
    0x21b5361: mov    rdi,rax
    0x21b5364: call   1eb2170 <GameCore::AI::CityBuild::GetTrade() const@plt>
    0x21b5369: mov    QWORD PTR [rbp-0xd0],rax
    0x21b5370: lea    rdi,[rbp-0x90]
    0x21b5377: call   21b5d30 <Types::Vector<GameCore::AI::Trade::Player::ManageTradeRoutes(GameCore::AI::Economic*)::TradeRanking, Types::LinearAlloc::Default<1u, 0u> >::Vector()>
    0x21b537c: mov    QWORD PTR [rbp-0x98],rbx
    0x21b5383: mov    rax,QWORD PTR [rbp-0x40]
    0x21b5387: mov    rdi,QWORD PTR [rax+0x8]
    0x21b538b: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x21b5390: mov    rdi,rax
    0x21b5393: call   1ef03a0 <GameCore::AI::Targets::GetKnowledgeBase() const@plt>
    0x21b5398: mov    rbx,rax
    0x21b539b: mov    rdi,rbx
    0x21b539e: call   1e99320 <GameCore::AI::CivKnowledge::GetKnownCities() const@plt>
    0x21b53a3: mov    rdi,rax
    0x21b53a6: call   1f93a60 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x21b53ab: mov    esi,eax
    0x21b53ad: lea    rdi,[rbp-0x90]
    0x21b53b4: call   21b5d60 <Types::Vector<GameCore::AI::Trade::Player::ManageTradeRoutes(GameCore::AI::Economic*)::TradeRanking, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)>
    0x21b53b9: mov    rdi,rbx
    0x21b53bc: call   1e99320 <GameCore::AI::CivKnowledge::GetKnownCities() const@plt>
    0x21b53c1: mov    rbx,rax
    0x21b53c4: mov    rdi,rbx
    0x21b53c7: call   1f70f00 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x21b53cc: mov    r14,rax
    0x21b53cf: mov    rdi,rbx
    0x21b53d2: call   1e71510 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x21b53d7: mov    QWORD PTR [rbp-0xc8],rax
    0x21b53de: cmp    r14,rax
    0x21b53e1: mov    rbx,r14
    0x21b53e4: mov    r14,r12
    0x21b53e7: lea    r12,[rbp-0x38]
    0x21b53eb: je     21b5926
    0x21b53f1: lea    rdi,[rbp-0x238]
    0x21b53f8: mov    rsi,rbx
    0x21b53fb: call   1e5a5d0 <GameCore::AI::CityKnowledge::GetId() const@plt>
    0x21b5400: mov    rdi,QWORD PTR [rbp-0xd0]
    0x21b5407: lea    rsi,[rbp-0x238]
    0x21b540e: call   1e7e9a0 <GameCore::AI::Trade::City::HasTradePathTo(GameCore::Player::CityID const&) const@plt>
    0x21b5413: test   al,al
    0x21b5415: je     21b5912
    0x21b541b: mov    QWORD PTR [rbp-0x30],rbx
    0x21b541f: mov    rdi,rbx
    0x21b5422: call   1ecc860 <GameCore::AI::CityKnowledge::GetOwner() const@plt>
    0x21b5427: mov    ebx,eax
    0x21b5429: mov    rax,QWORD PTR [rbp-0x40]
    0x21b542d: mov    rdi,QWORD PTR [rax+0x8]
    0x21b5431: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21b5436: cmp    ebx,eax
    0x21b5438: jne    21b56fb
    0x21b543e: lea    rdi,[rbp-0x140]
    0x21b5445: mov    rsi,QWORD PTR [rbp-0x30]
    0x21b5449: call   1e5a5d0 <GameCore::AI::CityKnowledge::GetId() const@plt>
    0x21b544e: lea    rdi,[rbp-0x238]
    0x21b5455: mov    rsi,QWORD PTR [rbp-0x48]
    0x21b5459: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x21b545e: lea    rdi,[rbp-0x140]
    0x21b5465: lea    rsi,[rbp-0x238]
    0x21b546c: call   1fa6cc0 <GameCore::Player::ComponentID::operator!=(GameCore::Player::ComponentID const&) const@plt>
    0x21b5471: test   al,al
    0x21b5473: mov    rbx,QWORD PTR [rbp-0x30]
    0x21b5477: je     21b5912
    0x21b547d: xor    esi,esi
    0x21b547f: mov    rdi,r12
    0x21b5482: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21b5487: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x21b548c: mov    rdi,rax
    0x21b548f: call   1f28460 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::GetCount() const@plt>
    0x21b5494: mov    r12d,eax
    0x21b5497: mov    QWORD PTR [rbp-0x60],r15
    0x21b549b: mov    QWORD PTR [rbp-0x58],r14
    0x21b549f: mov    r14d,r12d
    0x21b54a2: lea    r15,[r14*4+0xf]
    0x21b54aa: movabs rax,0x7fffffff0
    0x21b54b4: and    r15,rax
    0x21b54b7: mov    rsi,rsp
    0x21b54ba: sub    rsi,r15
    0x21b54bd: mov    rsp,rsi
    0x21b54c0: lea    rdi,[rbp-0x238]
    0x21b54c7: mov    rdx,r14
    0x21b54ca: call   1f6b2c0 <Types::BufferVector<FixedPointT<8u> >::BufferVector(FixedPointT<8u>*, unsigned long)@plt>
    0x21b54cf: call   1ebcf10 <GameCore::Rules::Economic::Get()@plt>
    0x21b54d4: mov    rbx,rax
    0x21b54d7: lea    rdi,[rbp-0x138]
    0x21b54de: mov    rsi,QWORD PTR [rbp-0x48]
    0x21b54e2: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x21b54e7: lea    rdi,[rbp-0x130]
    0x21b54ee: mov    rsi,QWORD PTR [rbp-0x30]
    0x21b54f2: call   1e5a5d0 <GameCore::AI::CityKnowledge::GetId() const@plt>
    0x21b54f7: mov    r8d,0xffffffff
    0x21b54fd: xor    r9d,r9d
    0x21b5500: mov    rdi,rbx
    0x21b5503: lea    rsi,[rbp-0x138]
    0x21b550a: lea    rdx,[rbp-0x130]
    0x21b5511: lea    rcx,[rbp-0x238]
    0x21b5518: call   1f19950 <GameCore::Rules::Economic::Instance::CalculateTradeRouteOriginYields(GameCore::Player::CityID, GameCore::Player::CityID, Types::BufferVector<FixedPointT<8u> >*, GameCore::ResourceTypes, bool)@plt>
    0x21b551d: mov    rsi,rsp
    0x21b5520: sub    rsi,r15
    0x21b5523: mov    rsp,rsi
    0x21b5526: lea    rdi,[rbp-0xc0]
    0x21b552d: mov    rdx,r14
    0x21b5530: call   1f6b2c0 <Types::BufferVector<FixedPointT<8u> >::BufferVector(FixedPointT<8u>*, unsigned long)@plt>
    0x21b5535: call   1ebcf10 <GameCore::Rules::Economic::Get()@plt>
    0x21b553a: mov    rbx,rax
    0x21b553d: lea    rdi,[rbp-0x128]
    0x21b5544: mov    rsi,QWORD PTR [rbp-0x48]
    0x21b5548: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x21b554d: lea    rdi,[rbp-0x120]
    0x21b5554: mov    rsi,QWORD PTR [rbp-0x30]
    0x21b5558: call   1e5a5d0 <GameCore::AI::CityKnowledge::GetId() const@plt>
    0x21b555d: mov    r8d,0xffffffff
    0x21b5563: xor    r9d,r9d
    0x21b5566: mov    rdi,rbx
    0x21b5569: lea    rsi,[rbp-0x128]
    0x21b5570: lea    rdx,[rbp-0x120]
    0x21b5577: lea    rcx,[rbp-0xc0]
    0x21b557e: call   1ecb220 <GameCore::Rules::Economic::Instance::CalculateTradeRouteDestinationYields(GameCore::Player::CityID, GameCore::Player::CityID, Types::BufferVector<FixedPointT<8u> >*, GameCore::ResourceTypes, bool)@plt>
    0x21b5583: test   r12d,r12d
    0x21b5586: je     21b5630
    0x21b558c: xor    ebx,ebx
    0x21b558e: mov    DWORD PTR [rbp-0x4c],r12d
    0x21b5592: movsxd r15,ebx
    0x21b5595: lea    rdi,[rbp-0x238]
    0x21b559c: mov    rsi,r15
    0x21b559f: call   1fa8b00 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::FixedBuffer<FixedPointT<8u> > >::operator[](unsigned long)@plt>
    0x21b55a4: lea    r12,[rbp-0x110]
    0x21b55ab: mov    rdi,r12
    0x21b55ae: mov    rsi,rax
    0x21b55b1: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21b55b6: lea    r14,[rbp-0x118]
    0x21b55bd: mov    rax,QWORD PTR [rbp-0x40]
    0x21b55c1: mov    rcx,QWORD PTR [rax+0x8]
    0x21b55c5: mov    rdi,r14
    0x21b55c8: mov    rsi,r12
    0x21b55cb: mov    edx,ebx
    0x21b55cd: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x21b55d2: lea    rdi,[rbp-0x38]
    0x21b55d6: mov    rsi,r14
    0x21b55d9: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21b55de: lea    rdi,[rbp-0xc0]
    0x21b55e5: mov    rsi,r15
    0x21b55e8: call   1fa8b00 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::FixedBuffer<FixedPointT<8u> > >::operator[](unsigned long)@plt>
    0x21b55ed: lea    r15,[rbp-0x108]
    0x21b55f4: mov    rdi,r15
    0x21b55f7: mov    rsi,rax
    0x21b55fa: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21b55ff: mov    rax,QWORD PTR [rbp-0x40]
    0x21b5603: mov    rcx,QWORD PTR [rax+0x8]
    0x21b5607: mov    rdi,r14
    0x21b560a: mov    rsi,r15
    0x21b560d: mov    edx,ebx
    0x21b560f: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x21b5614: lea    rdi,[rbp-0x38]
    0x21b5618: mov    rsi,r14
    0x21b561b: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21b5620: add    ebx,0x1
    0x21b5623: mov    r12d,DWORD PTR [rbp-0x4c]
    0x21b5627: cmp    ebx,r12d
    0x21b562a: jb     21b5592
    0x21b5630: lea    rdi,[rbp-0xc0]
    0x21b5637: call   1f20100 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::FixedBuffer<FixedPointT<8u> > >::~Vector()@plt>
    0x21b563c: lea    rdi,[rbp-0x238]
    0x21b5643: call   1f20100 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::FixedBuffer<FixedPointT<8u> > >::~Vector()@plt>
    0x21b5648: lea    rdi,[rbp-0x100]
    0x21b564f: mov    rsi,QWORD PTR [rbp-0x48]
    0x21b5653: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x21b5658: mov    r14,QWORD PTR [rbp-0x58]
    0x21b565c: mov    r15,QWORD PTR [rbp-0x60]
    0x21b5660: lea    r12,[rbp-0x38]
    0x21b5664: mov    rbx,QWORD PTR [rbp-0x30]
    0x21b5668: lea    rdi,[rbp-0xf8]
    0x21b566f: mov    rsi,rbx
    0x21b5672: call   1e5a5d0 <GameCore::AI::CityKnowledge::GetId() const@plt>
    0x21b5677: mov    rdi,r14
    0x21b567a: lea    rsi,[rbp-0x100]
    0x21b5681: lea    rdx,[rbp-0xf8]
    0x21b5688: call   1efb2e0 <GameCore::Trade::Manager::BestPathConnectingValue(GameCore::Player::CityID, GameCore::Player::CityID) const@plt>
    0x21b568d: test   eax,eax
    0x21b568f: jne    21b56b1
    0x21b5691: mov    esi,0x3
    0x21b5696: lea    rdi,[rbp-0x238]
    0x21b569d: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21b56a2: mov    rdi,r12
    0x21b56a5: lea    rsi,[rbp-0x238]
    0x21b56ac: call   1f43590 <FixedPointT<8u>::operator*=(FixedPointT<8u> const&)@plt>
    0x21b56b1: lea    rdi,[rbp-0xf0]
    0x21b56b8: mov    rsi,rbx
    0x21b56bb: call   1e5a5d0 <GameCore::AI::CityKnowledge::GetId() const@plt>
    0x21b56c0: lea    rdi,[rbp-0x78]
    0x21b56c4: mov    rsi,r12
    0x21b56c7: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21b56cc: lea    rdi,[rbp-0x238]
    0x21b56d3: lea    rsi,[rbp-0xf0]
    0x21b56da: lea    rdx,[rbp-0x78]
    0x21b56de: call   21b5dd0 <GameCore::AI::Trade::Player::ManageTradeRoutes(GameCore::AI::Economic*)::TradeRanking::TradeRanking(GameCore::Player::CityID, FixedPointT<8u>)>
    0x21b56e3: lea    rdi,[rbp-0x90]
    0x21b56ea: lea    rsi,[rbp-0x238]
    0x21b56f1: call   21b5d80 <Types::Vector<GameCore::AI::Trade::Player::ManageTradeRoutes(GameCore::AI::Economic*)::TradeRanking, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::Trade::Player::ManageTradeRoutes(GameCore::AI::Economic*)::TradeRanking&&)>
    0x21b56f6: jmp    21b5912
    0x21b56fb: mov    rax,QWORD PTR [rbp-0x40]
    0x21b56ff: mov    rbx,QWORD PTR [rax+0x8]
    0x21b5703: mov    rdi,QWORD PTR [rbp-0x30]
    0x21b5707: call   1ecc860 <GameCore::AI::CityKnowledge::GetOwner() const@plt>
    0x21b570c: mov    rdi,rbx
    0x21b570f: mov    esi,eax
    0x21b5711: call   1f09ab0 <GameCore::Player::Instance::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x21b5716: test   al,al
    0x21b5718: mov    rbx,QWORD PTR [rbp-0x30]
    0x21b571c: jne    21b5912
    0x21b5722: xor    esi,esi
    0x21b5724: lea    rdi,[rbp-0xc0]
    0x21b572b: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21b5730: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x21b5735: mov    rdi,rax
    0x21b5738: call   1f28460 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::GetCount() const@plt>
    0x21b573d: mov    r12d,eax
    0x21b5740: mov    edx,r12d
    0x21b5743: lea    rax,[rdx*4+0xf]
    0x21b574b: movabs rcx,0x7fffffff0
    0x21b5755: and    rax,rcx
    0x21b5758: mov    rsi,rsp
    0x21b575b: sub    rsi,rax
    0x21b575e: mov    rsp,rsi
    0x21b5761: lea    rdi,[rbp-0x238]
    0x21b5768: call   1f6b2c0 <Types::BufferVector<FixedPointT<8u> >::BufferVector(FixedPointT<8u>*, unsigned long)@plt>
    0x21b576d: call   1ebcf10 <GameCore::Rules::Economic::Get()@plt>
    0x21b5772: mov    rbx,rax
    0x21b5775: lea    rdi,[rbp-0xe8]
    0x21b577c: mov    rsi,QWORD PTR [rbp-0x48]
    0x21b5780: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x21b5785: lea    rdi,[rbp-0xe0]
    0x21b578c: mov    rsi,QWORD PTR [rbp-0x30]
    0x21b5790: call   1e5a5d0 <GameCore::AI::CityKnowledge::GetId() const@plt>
    0x21b5795: mov    r8d,0xffffffff
    0x21b579b: xor    r9d,r9d
    0x21b579e: mov    rdi,rbx
    0x21b57a1: lea    rsi,[rbp-0xe8]
    0x21b57a8: lea    rdx,[rbp-0xe0]
    0x21b57af: lea    rcx,[rbp-0x238]
    0x21b57b6: call   1f19950 <GameCore::Rules::Economic::Instance::CalculateTradeRouteOriginYields(GameCore::Player::CityID, GameCore::Player::CityID, Types::BufferVector<FixedPointT<8u> >*, GameCore::ResourceTypes, bool)@plt>
    0x21b57bb: mov    QWORD PTR [rbp-0x58],r14
    0x21b57bf: test   r12d,r12d
    0x21b57c2: je     21b581c
    0x21b57c4: xor    ebx,ebx
    0x21b57c6: mov    DWORD PTR [rbp-0x4c],r12d
    0x21b57ca: movsxd rsi,ebx
    0x21b57cd: lea    rdi,[rbp-0x238]
    0x21b57d4: call   1fa8b00 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::FixedBuffer<FixedPointT<8u> > >::operator[](unsigned long)@plt>
    0x21b57d9: lea    r14,[rbp-0x70]
    0x21b57dd: mov    rdi,r14
    0x21b57e0: mov    rsi,rax
    0x21b57e3: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21b57e8: lea    r12,[rbp-0x38]
    0x21b57ec: mov    rax,QWORD PTR [rbp-0x40]
    0x21b57f0: mov    rcx,QWORD PTR [rax+0x8]
    0x21b57f4: mov    rdi,r12
    0x21b57f7: mov    rsi,r14
    0x21b57fa: mov    edx,ebx
    0x21b57fc: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x21b5801: lea    rdi,[rbp-0xc0]
    0x21b5808: mov    rsi,r12
    0x21b580b: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x21b5810: add    ebx,0x1
    0x21b5813: mov    r12d,DWORD PTR [rbp-0x4c]
    0x21b5817: cmp    ebx,r12d
    0x21b581a: jb     21b57ca
    0x21b581c: mov    QWORD PTR [rbp-0x60],r15
    0x21b5820: lea    rdi,[rbp-0x238]
    0x21b5827: call   1f20100 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::FixedBuffer<FixedPointT<8u> > >::~Vector()@plt>
    0x21b582c: mov    rax,QWORD PTR [rbp-0x40]
    0x21b5830: mov    rdi,QWORD PTR [rax+0x8]
    0x21b5834: call   1e2c620 <GameCore::Player::Instance::GetDiplomaticAI()@plt>
    0x21b5839: mov    rbx,rax
    0x21b583c: mov    rax,QWORD PTR [rbx]
    0x21b583f: mov    r15,QWORD PTR [rax+0x38]
    0x21b5843: mov    rdi,QWORD PTR [rbp-0x30]
    0x21b5847: call   1ecc860 <GameCore::AI::CityKnowledge::GetOwner() const@plt>
    0x21b584c: mov    rdi,rbx
    0x21b584f: mov    esi,eax
    0x21b5851: call   r15
    0x21b5854: mov    r15d,eax
    0x21b5857: mov    rax,QWORD PTR [rbp-0x40]
    0x21b585b: mov    rdi,QWORD PTR [rax+0x8]
    0x21b585f: call   1f6db60 <GameCore::Player::Instance::GetTrade() const@plt>
    0x21b5864: mov    rbx,rax
    0x21b5867: mov    rdi,QWORD PTR [rbp-0x30]
    0x21b586b: call   1ecc860 <GameCore::AI::CityKnowledge::GetOwner() const@plt>
    0x21b5870: xor    edx,edx
    0x21b5872: mov    rdi,rbx
    0x21b5875: mov    esi,eax
    0x21b5877: call   1f633d0 <GameCore::Player::Trade::HasTradingPostInOpponentCity(GameCore::PlayerTypes, bool) const@plt>
    0x21b587c: movzx  ecx,r15b
    0x21b5880: lea    ecx,[rcx+rcx*1]
    0x21b5883: add    ecx,0x1
    0x21b5886: test   al,al
    0x21b5888: mov    esi,r13d
    0x21b588b: mov    eax,0x0
    0x21b5890: cmovne esi,eax
    0x21b5893: add    esi,ecx
    0x21b5895: lea    rdi,[rbp-0x238]
    0x21b589c: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21b58a1: lea    rdi,[rbp-0xc0]
    0x21b58a8: lea    rsi,[rbp-0x238]
    0x21b58af: call   1f43590 <FixedPointT<8u>::operator*=(FixedPointT<8u> const&)@plt>
    0x21b58b4: lea    r14,[rbp-0x250]
    0x21b58bb: mov    rdi,r14
    0x21b58be: mov    rsi,QWORD PTR [rbp-0x30]
    0x21b58c2: call   1e5a5d0 <GameCore::AI::CityKnowledge::GetId() const@plt>
    0x21b58c7: lea    rbx,[rbp-0xd8]
    0x21b58ce: mov    rdi,rbx
    0x21b58d1: lea    rsi,[rbp-0xc0]
    0x21b58d8: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21b58dd: lea    rdi,[rbp-0x238]
    0x21b58e4: mov    rsi,r14
    0x21b58e7: mov    rdx,rbx
    0x21b58ea: call   21b5dd0 <GameCore::AI::Trade::Player::ManageTradeRoutes(GameCore::AI::Economic*)::TradeRanking::TradeRanking(GameCore::Player::CityID, FixedPointT<8u>)>
    0x21b58ef: lea    rdi,[rbp-0x90]
    0x21b58f6: lea    rsi,[rbp-0x238]
    0x21b58fd: call   21b5d80 <Types::Vector<GameCore::AI::Trade::Player::ManageTradeRoutes(GameCore::AI::Economic*)::TradeRanking, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::Trade::Player::ManageTradeRoutes(GameCore::AI::Economic*)::TradeRanking&&)>
    0x21b5902: mov    r14,QWORD PTR [rbp-0x58]
    0x21b5906: mov    r15,QWORD PTR [rbp-0x60]
    0x21b590a: lea    r12,[rbp-0x38]
    0x21b590e: mov    rbx,QWORD PTR [rbp-0x30]
    0x21b5912: add    rbx,0xe0
    0x21b5919: cmp    rbx,QWORD PTR [rbp-0xc8]
    0x21b5920: jne    21b53f1
    0x21b5926: mov    rbx,r14
    0x21b5929: mov    QWORD PTR [rbp-0x60],r15
    0x21b592d: lea    r15,[rbp-0x90]
    0x21b5934: mov    rdi,r15
    0x21b5937: call   21b5e10 <Types::Vector<GameCore::AI::Trade::Player::ManageTradeRoutes(GameCore::AI::Economic*)::TradeRanking, Types::LinearAlloc::Default<1u, 0u> >::begin()>
    0x21b593c: mov    r14,rax
    0x21b593f: mov    rdi,r15
    0x21b5942: call   21b5e20 <Types::Vector<GameCore::AI::Trade::Player::ManageTradeRoutes(GameCore::AI::Economic*)::TradeRanking, Types::LinearAlloc::Default<1u, 0u> >::end()>
    0x21b5947: mov    rdi,r14
    0x21b594a: mov    rsi,rax
    0x21b594d: call   21b5e00 <void ASL::StdLib::Sort::sort<GameCore::AI::Trade::Player::ManageTradeRoutes(GameCore::AI::Economic*)::TradeRanking*, GameCore::AI::Trade::Player::ManageTradeRoutes(GameCore::AI::Economic*)::$_4>(GameCore::AI::Trade::Player::ManageTradeRoutes(GameCore::AI::Economic*)::TradeRanking*, GameCore::AI::Trade::Player::ManageTradeRoutes(GameCore::AI::Economic*)::TradeRanking*, GameCore::AI::Trade::Player::ManageTradeRoutes(GameCore::AI::Economic*)::$_4)>
    0x21b5952: lea    r14,[rbp-0x70]
    0x21b5956: mov    QWORD PTR [rbp-0x58],rbx
    0x21b595a: lea    r15,[rbp-0x90]
    0x21b5961: mov    rdi,r15
    0x21b5964: call   21b5e10 <Types::Vector<GameCore::AI::Trade::Player::ManageTradeRoutes(GameCore::AI::Economic*)::TradeRanking, Types::LinearAlloc::Default<1u, 0u> >::begin()>
    0x21b5969: mov    rbx,rax
    0x21b596c: mov    rdi,r15
    0x21b596f: call   21b5e20 <Types::Vector<GameCore::AI::Trade::Player::ManageTradeRoutes(GameCore::AI::Economic*)::TradeRanking, Types::LinearAlloc::Default<1u, 0u> >::end()>
    0x21b5974: mov    QWORD PTR [rbp-0x30],rax
    0x21b5978: cmp    rbx,rax
    0x21b597b: je     21b5a36
    0x21b5981: lea    r15,[rbp-0x248]
    0x21b5988: mov    rdi,r15
    0x21b598b: mov    rsi,QWORD PTR [rbp-0x48]
    0x21b598f: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x21b5994: mov    r12,r14
    0x21b5997: lea    r14,[rbp-0x240]
    0x21b599e: mov    rdi,r14
    0x21b59a1: mov    rsi,rbx
    0x21b59a4: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x21b59a9: xor    ecx,ecx
    0x21b59ab: mov    rdi,QWORD PTR [rbp-0x58]
    0x21b59af: mov    rsi,r15
    0x21b59b2: mov    rdx,r14
    0x21b59b5: mov    r14,r12
    0x21b59b8: call   1e6bd70 <GameCore::Trade::Manager::CanStartRoute(GameCore::Player::CityID, GameCore::Player::CityID, bool)@plt>
    0x21b59bd: test   al,al
    0x21b59bf: jne    21b59cd
    0x21b59c1: add    rbx,0x10
    0x21b59c5: cmp    QWORD PTR [rbp-0x30],rbx
    0x21b59c9: jne    21b5981
    0x21b59cb: jmp    21b5a36
    0x21b59cd: lea    rdi,[rbp-0x238]
    0x21b59d4: call   1eb4ce0 <GameCore::Unit::Operations::Request::Request()@plt>
    0x21b59d9: mov    rdi,QWORD PTR [rbp-0x48]
    0x21b59dd: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x21b59e2: mov    r15,rax
    0x21b59e5: mov    rdi,rbx
    0x21b59e8: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x21b59ed: mov    rdi,rax
    0x21b59f0: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x21b59f5: mov    edx,0xffffffff
    0x21b59fa: mov    rdi,r15
    0x21b59fd: mov    rsi,rax
    0x21b5a00: lea    rcx,[rbp-0x238]
    0x21b5a07: call   1fb4990 <GameCore::Unit::Operations::MakeTradeRoute::MakeRequest(GameCore::PlotCoord const&, GameCore::PlotCoord const&, GameCore::ResourceTypes, GameCore::Unit::Operations::Request*)@plt>
    0x21b5a0c: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x21b5a11: mov    rbx,QWORD PTR [rax]
    0x21b5a14: xor    ecx,ecx
    0x21b5a16: mov    rdi,rax
    0x21b5a19: mov    rsi,QWORD PTR [rbp-0x98]
    0x21b5a20: lea    rdx,[rbp-0x238]
    0x21b5a27: call   QWORD PTR [rbx+0x68]
    0x21b5a2a: lea    rdi,[rbp-0x238]
    0x21b5a31: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x21b5a36: mov    esi,0x1
    0x21b5a3b: mov    rdi,QWORD PTR [rbp-0x98]
    0x21b5a42: call   1f0b140 <GameCore::Unit::Instance::SetProcessedTurn(bool)@plt>
    0x21b5a47: mov    r12,QWORD PTR [rbp-0x58]
    0x21b5a4b: mov    r15,QWORD PTR [rbp-0x60]
    0x21b5a4f: lea    rdi,[rbp-0x90]
    0x21b5a56: call   21b5e40 <Types::Vector<GameCore::AI::Trade::Player::ManageTradeRoutes(GameCore::AI::Economic*)::TradeRanking, Types::LinearAlloc::Default<1u, 0u> >::~Vector()>
    0x21b5a5b: jmp    21b5ad0
    0x21b5a5d: nop    DWORD PTR [rax]
    0x21b5a60: mov    ebx,DWORD PTR [r15]
    0x21b5a63: mov    rax,QWORD PTR [rbp-0x40]
    0x21b5a67: mov    rdi,QWORD PTR [rax+0x8]
    0x21b5a6b: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x21b5a70: mov    rdi,rax
    0x21b5a73: mov    esi,ebx
    0x21b5a75: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x21b5a7a: mov    rbx,rax
    0x21b5a7d: test   rbx,rbx
    0x21b5a80: je     21b5ad0
    0x21b5a82: mov    rdi,rbx
    0x21b5a85: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x21b5a8a: test   al,al
    0x21b5a8c: jne    21b5ad0
    0x21b5a8e: mov    rdi,rbx
    0x21b5a91: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x21b5a96: mov    rdi,rax
    0x21b5a99: call   1f66370 <GameCore::City::CManager::GetCityAt(GameCore::PlotCoord const&)@plt>
    0x21b5a9e: mov    QWORD PTR [rbp-0x48],rax
    0x21b5aa2: cmp    QWORD PTR [rbp-0x48],0x0
    0x21b5aa7: je     21b5ad0
    0x21b5aa9: mov    rdi,rbx
    0x21b5aac: call   1f7ef30 <GameCore::Unit::Instance::GetTrade() const@plt>
    0x21b5ab1: mov    rdi,rax
    0x21b5ab4: call   1e50bc0 <GameCore::Unit::Trade::IsOnActiveRoute() const@plt>
    0x21b5ab9: test   al,al
    0x21b5abb: je     21b5358
    0x21b5ac1: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21b5ad0: add    r15,0x4
    0x21b5ad4: cmp    r15,QWORD PTR [rbp-0x68]
    0x21b5ad8: jne    21b5a60
    0x21b5ada: mov    rbx,QWORD PTR [rbp-0x40]
    0x21b5ade: mov    ecx,DWORD PTR [rbx+0x14]
    0x21b5ae1: mov    eax,DWORD PTR [rbx+0x18]
    0x21b5ae4: lea    edx,[rcx-0x1]
    0x21b5ae7: mov    DWORD PTR [rbx+0x14],edx
    0x21b5aea: test   ecx,ecx
    0x21b5aec: jg     21b5c4e
    0x21b5af2: mov    rcx,QWORD PTR [rip+0x195f4bf]        # 3b14fb8 <GameCore::AI::ROUTE_RAILROAD-0xeb930>
    0x21b5af9: cmp    eax,DWORD PTR [rcx]
    0x21b5afb: jl     21b5c4e
    0x21b5b01: lea    rdi,[rbp-0x238]
    0x21b5b08: call   1eb9b30 <GameCore::AI::GameModifierAnalysis::GameModifierAnalysis()@plt>
    0x21b5b0d: mov    rdi,QWORD PTR [rbx+0x8]
    0x21b5b11: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x21b5b16: mov    rbx,rax
    0x21b5b19: mov    rdi,rbx
    0x21b5b1c: call   1f00c70 <GameCore::Player::Cities::begin() const@plt>
    0x21b5b21: mov    QWORD PTR [rbp-0xc0],rax
    0x21b5b28: mov    rdi,rbx
    0x21b5b2b: call   1f27f60 <GameCore::Player::Cities::end() const@plt>
    0x21b5b30: mov    QWORD PTR [rbp-0x90],rax
    0x21b5b37: lea    rdi,[rbp-0xc0]
    0x21b5b3e: lea    rsi,[rbp-0x90]
    0x21b5b45: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x21b5b4a: test   al,al
    0x21b5b4c: je     21b5bfb
    0x21b5b52: lea    r15,[rbp-0xc0]
    0x21b5b59: lea    r13,[rbp-0x38]
    0x21b5b5d: nop    DWORD PTR [rax]
    0x21b5b60: mov    rdi,r15
    0x21b5b63: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x21b5b68: mov    r14,rax
    0x21b5b6b: mov    rdi,r14
    0x21b5b6e: call   1fb6920 <GameCore::City::Instance::GetCityBuildAI() const@plt>
    0x21b5b73: mov    rdi,rax
    0x21b5b76: call   1eb2170 <GameCore::AI::CityBuild::GetTrade() const@plt>
    0x21b5b7b: mov    rbx,rax
    0x21b5b7e: mov    rdi,rbx
    0x21b5b81: call   21b5e50 <GameCore::AI::Trade::Player::ManageTradeRoutes(GameCore::AI::Economic*)::$_0::operator()(GameCore::AI::Trade::City const&) const>
    0x21b5b86: mov    r12,rax
    0x21b5b89: mov    rdi,rbx
    0x21b5b8c: call   1e0db40 <GameCore::AI::Trade::City::end() const@plt>
    0x21b5b91: cmp    r12,rax
    0x21b5b94: je     21b5bdc
    0x21b5b96: mov    esi,DWORD PTR [rbp-0x230]
    0x21b5b9c: mov    rdi,r13
    0x21b5b9f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21b5ba4: lea    rbx,[r12+0xc]
    0x21b5ba9: mov    rdi,rbx
    0x21b5bac: mov    rsi,r13
    0x21b5baf: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x21b5bb4: test   al,al
    0x21b5bb6: je     21b5bdc
    0x21b5bb8: mov    rdi,rbx
    0x21b5bbb: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x21b5bc0: mov    DWORD PTR [rbp-0x230],eax
    0x21b5bc6: mov    QWORD PTR [rbp-0x1c8],r14
    0x21b5bcd: lea    rdi,[rbp-0x228]
    0x21b5bd4: mov    rsi,r12
    0x21b5bd7: call   1faf400 <GameCore::Player::ComponentID::operator=(GameCore::Player::ComponentID const&)@plt>
    0x21b5bdc: mov    rdi,r15
    0x21b5bdf: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x21b5be4: mov    rdi,r15
    0x21b5be7: lea    rsi,[rbp-0x90]
    0x21b5bee: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x21b5bf3: test   al,al
    0x21b5bf5: jne    21b5b60
    0x21b5bfb: cmp    DWORD PTR [rbp-0x230],0x0
    0x21b5c02: jle    21b5c42
    0x21b5c04: mov    rbx,QWORD PTR [rbp-0x40]
    0x21b5c08: mov    rdi,QWORD PTR [rbx+0x8]
    0x21b5c0c: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x21b5c11: lea    rdi,[rax+0x2b8]
    0x21b5c18: mov    rax,QWORD PTR [rip+0x195c9b1]        # 3b125d0 <GameCore::AI::AI_EVENT_NEEDS_RAILROAD-0xee1cc>
    0x21b5c1f: mov    esi,DWORD PTR [rax]
    0x21b5c21: lea    rdx,[rbp-0x238]
    0x21b5c28: call   1e70430 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis*), GameCore::Message::SignalBase::CollectorDefault<void> >::Dispatch(GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis*)@plt>
    0x21b5c2d: call   1ebcf10 <GameCore::Rules::Economic::Get()@plt>
    0x21b5c32: mov    esi,0xa
    0x21b5c37: mov    rdi,rax
    0x21b5c3a: call   1dff6e0 <GameCore::Rules::Economic::Instance::AdjustForGameSpeed(int)@plt>
    0x21b5c3f: mov    DWORD PTR [rbx+0x14],eax
    0x21b5c42: lea    rdi,[rbp-0x238]
    0x21b5c49: call   1ef10a0 <GameCore::AI::GameModifierAnalysis::~GameModifierAnalysis()@plt>
    0x21b5c4e: lea    rdi,[rbp-0x158]
    0x21b5c55: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21b5c5a: jmp    21b51d4
    0x21b5c5f: jmp    21b5cff
    0x21b5c64: jmp    21b5cff
    0x21b5c69: jmp    21b5d16
    0x21b5c6e: jmp    21b5cff
    0x21b5c73: jmp    21b5d16
    0x21b5c78: jmp    21b5d16
    0x21b5c7d: jmp    21b5d16
    0x21b5c82: jmp    21b5d16
    0x21b5c87: jmp    21b5cee
    0x21b5c89: jmp    21b5cee
    0x21b5c8b: jmp    21b5cee
    0x21b5c8d: jmp    21b5cd7
    0x21b5c8f: jmp    21b5cee
    0x21b5c91: jmp    21b5cee
    0x21b5c93: jmp    21b5cee
    0x21b5c95: jmp    21b5cee
    0x21b5c97: mov    rbx,rax
    0x21b5c9a: lea    rdi,[rbp-0x238]
    0x21b5ca1: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x21b5ca6: jmp    21b5cf1
    0x21b5ca8: jmp    21b5cee
    0x21b5caa: jmp    21b5cee
    0x21b5cac: jmp    21b5cee
    0x21b5cae: jmp    21b5cee
    0x21b5cb0: jmp    21b5cee
    0x21b5cb2: jmp    21b5cee
    0x21b5cb4: jmp    21b5cc2
    0x21b5cb6: jmp    21b5cd7
    0x21b5cb8: jmp    21b5cd7
    0x21b5cba: jmp    21b5cee
    0x21b5cbc: jmp    21b5d16
    0x21b5cbe: jmp    21b5d16
    0x21b5cc0: jmp    21b5cc2
    0x21b5cc2: mov    rbx,rax
    0x21b5cc5: lea    rdi,[rbp-0xc0]
    0x21b5ccc: call   1f20100 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::FixedBuffer<FixedPointT<8u> > >::~Vector()@plt>
    0x21b5cd1: jmp    21b5cda
    0x21b5cd3: jmp    21b5cff
    0x21b5cd5: jmp    21b5cee
    0x21b5cd7: mov    rbx,rax
    0x21b5cda: lea    rdi,[rbp-0x238]
    0x21b5ce1: call   1f20100 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::FixedBuffer<FixedPointT<8u> > >::~Vector()@plt>
    0x21b5ce6: jmp    21b5cf1
    0x21b5ce8: jmp    21b5cee
    0x21b5cea: jmp    21b5cff
    0x21b5cec: jmp    21b5cee
    0x21b5cee: mov    rbx,rax
    0x21b5cf1: lea    rdi,[rbp-0x90]
    0x21b5cf8: call   21b5e40 <Types::Vector<GameCore::AI::Trade::Player::ManageTradeRoutes(GameCore::AI::Economic*)::TradeRanking, Types::LinearAlloc::Default<1u, 0u> >::~Vector()>
    0x21b5cfd: jmp    21b5d19
    0x21b5cff: mov    rbx,rax
    0x21b5d02: lea    rdi,[rbp-0x238]
    0x21b5d09: call   1ef10a0 <GameCore::AI::GameModifierAnalysis::~GameModifierAnalysis()@plt>
    0x21b5d0e: jmp    21b5d19
    0x21b5d10: jmp    21b5d16
    0x21b5d12: jmp    21b5d16
    0x21b5d14: jmp    21b5d16
    0x21b5d16: mov    rbx,rax
    0x21b5d19: lea    rdi,[rbp-0x158]
    0x21b5d20: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21b5d25: mov    rdi,rbx
    0x21b5d28: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21b51b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::Trade::TradeAiRecruiter
// XP2 pending 0x21b6ed0
GameCore::AI::Trade::TradeAiRecruiter::TradeAiRecruiter() {
    /* XP2 assembly
    0x21b6ed0: push   rbx
    0x21b6ed1: mov    rbx,rdi
    0x21b6ed4: call   1dfe380 <GameCore::AI::Control::UnitEvaluator::UnitEvaluator()@plt>
    0x21b6ed9: mov    rax,QWORD PTR [rip+0x19502b0]        # 3b07190 <vtable for GameCore::AI::Trade::TradeAiRecruiter+0xe5348>
    0x21b6ee0: add    rax,0x10
    0x21b6ee4: mov    QWORD PTR [rbx],rax
    0x21b6ee7: pop    rbx
    0x21b6ee8: ret
    */
    throw "TODO: reconstruct 0x21b6ed0";
}
// XP2 pending 0x21b6ff0
bool GameCore::AI::Trade::TradeAiRecruiter::ChooseUnitsFrom(Types::Vector<GameCore::Unit::Instance *, Types::LinearAlloc::Default<1, 0> > & availableUnits) {
    /* XP2 assembly
    0x21b6ff0: push   r15
    0x21b6ff2: push   r14
    0x21b6ff4: push   rbx
    0x21b6ff5: mov    r14,rsi
    0x21b6ff8: mov    rdi,r14
    0x21b6ffb: call   1ed5b60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x21b7000: mov    rbx,rax
    0x21b7003: jmp    21b7014
    0x21b7005: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21b7010: add    rbx,0x8
    0x21b7014: mov    rdi,r14
    0x21b7017: call   1fa7de0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x21b701c: cmp    rbx,rax
    0x21b701f: je     21b706c
    0x21b7021: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x21b7026: mov    r15,rax
    0x21b7029: mov    rdi,QWORD PTR [rbx]
    0x21b702c: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x21b7031: mov    rdi,r15
    0x21b7034: mov    esi,eax
    0x21b7036: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x21b703b: mov    rdi,rax
    0x21b703e: call   1e45f30 <GameCore::Definition::Unit::IsMakeTradeRoute() const@plt>
    0x21b7043: test   al,al
    0x21b7045: je     21b705b
    0x21b7047: mov    rdi,QWORD PTR [rbx]
    0x21b704a: call   1f7ef30 <GameCore::Unit::Instance::GetTrade() const@plt>
    0x21b704f: mov    rdi,rax
    0x21b7052: call   1e50bc0 <GameCore::Unit::Trade::IsOnActiveRoute() const@plt>
    0x21b7057: test   al,al
    0x21b7059: je     21b7010
    0x21b705b: mov    rsi,rbx
    0x21b705e: lea    rbx,[rbx-0x8]
    0x21b7062: mov    rdi,r14
    0x21b7065: call   1e394e0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::erase(GameCore::Unit::Instance**)@plt>
    0x21b706a: jmp    21b7010
    0x21b706c: mov    rdi,r14
    0x21b706f: call   1eaaaf0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x21b7074: test   eax,eax
    0x21b7076: setne  al
    0x21b7079: pop    rbx
    0x21b707a: pop    r14
    0x21b707c: pop    r15
    0x21b707e: ret
    */
    throw "TODO: reconstruct 0x21b6ff0";
}
#endif // XP2 scaffold
