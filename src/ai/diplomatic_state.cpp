
#if 0 // XP2 scaffold
// GameCore::AI::DiplomaticState
// XP2 pending 0x2095c90
GameCore::AI::DiplomaticState::DiplomaticState() {
    /* XP2 assembly
    0x2095c90: push   rbp
    0x2095c91: push   r15
    0x2095c93: push   r14
    0x2095c95: push   r13
    0x2095c97: push   r12
    0x2095c99: push   rbx
    0x2095c9a: push   rax
    0x2095c9b: mov    rbx,rdi
    0x2095c9e: mov    DWORD PTR [rbx],0xffffffff
    0x2095ca4: lea    r14,[rbx+0x8]
    0x2095ca8: mov    rdi,r14
    0x2095cab: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2095cb0: mov    DWORD PTR [rbx+0x10],0xffffffff
    0x2095cb7: lea    rdi,[rbx+0x14]
    0x2095cbb: xor    esi,esi
    0x2095cbd: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2095cc2: mov    WORD PTR [rbx+0x18],0x0
    0x2095cc8: mov    BYTE PTR [rbx+0x1a],0x0
    0x2095ccc: lea    r15,[rbx+0x20]
    0x2095cd0: mov    rdi,r15
    0x2095cd3: call   1f3bbf0 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::vector()@plt>
    0x2095cd8: lea    r12,[rbx+0x40]
    0x2095cdc: mov    rdi,r12
    0x2095cdf: call   1f3bbf0 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::vector()@plt>
    0x2095ce4: lea    r13,[rbx+0x60]
    0x2095ce8: mov    rdi,r13
    0x2095ceb: call   1f3bbf0 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::vector()@plt>
    0x2095cf0: mov    rbp,rbx
    0x2095cf3: sub    rbp,0xffffffffffffff80
    0x2095cf7: mov    rdi,rbp
    0x2095cfa: call   1eab4b0 <eastl::vector<GameCore::AI::DiplomaticTransition, eastl::allocator>::vector()@plt>
    0x2095cff: lea    rdi,[rbx+0xa0]
    0x2095d06: call   1f9bad0 <eastl::vector<GameCore::AI::TriggeredTransition, eastl::allocator>::vector()@plt>
    0x2095d0b: mov    DWORD PTR [rbx+0xc0],0xffffffff
    0x2095d15: add    rsp,0x8
    0x2095d19: pop    rbx
    0x2095d1a: pop    r12
    0x2095d1c: pop    r13
    0x2095d1e: pop    r14
    0x2095d20: pop    r15
    0x2095d22: pop    rbp
    0x2095d23: ret
    0x2095d24: mov    rbx,rax
    0x2095d27: mov    rdi,rbp
    0x2095d2a: call   1e57cd0 <eastl::vector<GameCore::AI::DiplomaticTransition, eastl::allocator>::~vector()@plt>
    0x2095d2f: jmp    2095d34
    0x2095d31: mov    rbx,rax
    0x2095d34: mov    rdi,r13
    0x2095d37: call   1e5fd90 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::~vector()@plt>
    0x2095d3c: jmp    2095d41
    0x2095d3e: mov    rbx,rax
    0x2095d41: mov    rdi,r12
    0x2095d44: call   1e5fd90 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::~vector()@plt>
    0x2095d49: jmp    2095d4e
    0x2095d4b: mov    rbx,rax
    0x2095d4e: mov    rdi,r15
    0x2095d51: call   1e5fd90 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::~vector()@plt>
    0x2095d56: jmp    2095d5b
    0x2095d58: mov    rbx,rax
    0x2095d5b: mov    rdi,r14
    0x2095d5e: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2095d63: mov    rdi,rbx
    0x2095d66: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2095c90";
}
// XP2 pending 0x2095d70
GameCore::AI::DiplomaticState::~DiplomaticState() {
    /* XP2 assembly
    0x2095d70: push   r15
    0x2095d72: push   r14
    0x2095d74: push   rbx
    0x2095d75: mov    rbx,rdi
    0x2095d78: mov    r14,rbx
    0x2095d7b: sub    r14,0xffffffffffffff80
    0x2095d7f: mov    rdi,r14
    0x2095d82: call   1e68c30 <eastl::vector<GameCore::AI::DiplomaticTransition, eastl::allocator>::clear()@plt>
    0x2095d87: lea    r15,[rbx+0xa0]
    0x2095d8e: mov    rdi,r15
    0x2095d91: call   1e782a0 <eastl::vector<GameCore::AI::TriggeredTransition, eastl::allocator>::clear()@plt>
    0x2095d96: mov    rdi,r15
    0x2095d99: call   1f8e9b0 <eastl::vector<GameCore::AI::TriggeredTransition, eastl::allocator>::~vector()@plt>
    0x2095d9e: mov    rdi,r14
    0x2095da1: call   1e57cd0 <eastl::vector<GameCore::AI::DiplomaticTransition, eastl::allocator>::~vector()@plt>
    0x2095da6: lea    rdi,[rbx+0x60]
    0x2095daa: call   1e5fd90 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::~vector()@plt>
    0x2095daf: lea    rdi,[rbx+0x40]
    0x2095db3: call   1e5fd90 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::~vector()@plt>
    0x2095db8: lea    rdi,[rbx+0x20]
    0x2095dbc: call   1e5fd90 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::~vector()@plt>
    0x2095dc1: add    rbx,0x8
    0x2095dc5: mov    rdi,rbx
    0x2095dc8: pop    rbx
    0x2095dc9: pop    r14
    0x2095dcb: pop    r15
    0x2095dcd: jmp    1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    */
    throw "TODO: reconstruct 0x2095d70";
}
// XP2 pending 0x2095de0
GameCore::AI::DiplomaticState::DiplomaticState(GameCore::AI::DiplomaticState && rhs) {
    /* XP2 assembly
    0x2095de0: push   rbp
    0x2095de1: push   r15
    0x2095de3: push   r14
    0x2095de5: push   r13
    0x2095de7: push   r12
    0x2095de9: push   rbx
    0x2095dea: sub    rsp,0x18
    0x2095dee: mov    r13,rsi
    0x2095df1: mov    rbx,rdi
    0x2095df4: mov    DWORD PTR [rbx],0xffffffff
    0x2095dfa: lea    rdi,[rbx+0x8]
    0x2095dfe: mov    QWORD PTR [rsp+0x10],rdi
    0x2095e03: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2095e08: mov    DWORD PTR [rbx+0x10],0xffffffff
    0x2095e0f: lea    rdi,[rbx+0x14]
    0x2095e13: xor    esi,esi
    0x2095e15: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2095e1a: mov    WORD PTR [rbx+0x18],0x0
    0x2095e20: mov    BYTE PTR [rbx+0x1a],0x0
    0x2095e24: lea    rbp,[rbx+0x20]
    0x2095e28: mov    rdi,rbp
    0x2095e2b: call   1f3bbf0 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::vector()@plt>
    0x2095e30: lea    r12,[rbx+0x40]
    0x2095e34: mov    rdi,r12
    0x2095e37: mov    QWORD PTR [rsp+0x8],rbp
    0x2095e3c: call   1f3bbf0 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::vector()@plt>
    0x2095e41: lea    rbp,[rbx+0x60]
    0x2095e45: mov    rdi,rbp
    0x2095e48: call   1f3bbf0 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::vector()@plt>
    0x2095e4d: mov    r14,rbx
    0x2095e50: sub    r14,0xffffffffffffff80
    0x2095e54: mov    rdi,r14
    0x2095e57: call   1eab4b0 <eastl::vector<GameCore::AI::DiplomaticTransition, eastl::allocator>::vector()@plt>
    0x2095e5c: lea    r15,[rbx+0xa0]
    0x2095e63: mov    rdi,r15
    0x2095e66: call   1f9bad0 <eastl::vector<GameCore::AI::TriggeredTransition, eastl::allocator>::vector()@plt>
    0x2095e6b: mov    DWORD PTR [rbx+0xc0],0xffffffff
    0x2095e75: mov    rdi,rbx
    0x2095e78: mov    rsi,r13
    0x2095e7b: call   1f794f0 <GameCore::AI::DiplomaticState::operator=(GameCore::AI::DiplomaticState&&)@plt>
    0x2095e80: add    rsp,0x18
    0x2095e84: pop    rbx
    0x2095e85: pop    r12
    0x2095e87: pop    r13
    0x2095e89: pop    r14
    0x2095e8b: pop    r15
    0x2095e8d: pop    rbp
    0x2095e8e: ret
    0x2095e8f: mov    rbx,rax
    0x2095e92: mov    rdi,r15
    0x2095e95: call   1f8e9b0 <eastl::vector<GameCore::AI::TriggeredTransition, eastl::allocator>::~vector()@plt>
    0x2095e9a: jmp    2095e9f
    0x2095e9c: mov    rbx,rax
    0x2095e9f: mov    rdi,r14
    0x2095ea2: call   1e57cd0 <eastl::vector<GameCore::AI::DiplomaticTransition, eastl::allocator>::~vector()@plt>
    0x2095ea7: jmp    2095eac
    0x2095ea9: mov    rbx,rax
    0x2095eac: mov    rdi,rbp
    0x2095eaf: call   1e5fd90 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::~vector()@plt>
    0x2095eb4: jmp    2095eb9
    0x2095eb6: mov    rbx,rax
    0x2095eb9: mov    rdi,r12
    0x2095ebc: call   1e5fd90 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::~vector()@plt>
    0x2095ec1: jmp    2095ec6
    0x2095ec3: mov    rbx,rax
    0x2095ec6: mov    rdi,QWORD PTR [rsp+0x8]
    0x2095ecb: call   1e5fd90 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::~vector()@plt>
    0x2095ed0: jmp    2095ed5
    0x2095ed2: mov    rbx,rax
    0x2095ed5: mov    rdi,QWORD PTR [rsp+0x10]
    0x2095eda: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2095edf: mov    rdi,rbx
    0x2095ee2: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2095de0";
}
// XP2 pending 0x2095ef0
GameCore::AI::DiplomaticState & GameCore::AI::DiplomaticState::operator=(GameCore::AI::DiplomaticState && rhs) {
    /* XP2 assembly
    0x2095ef0: push   r15
    0x2095ef2: push   r14
    0x2095ef4: push   r13
    0x2095ef6: push   r12
    0x2095ef8: push   rbx
    0x2095ef9: sub    rsp,0x10
    0x2095efd: mov    rbx,rsi
    0x2095f00: mov    r14,rdi
    0x2095f03: mov    eax,DWORD PTR [r14+0xc0]
    0x2095f0a: mov    ecx,DWORD PTR [rbx+0xc0]
    0x2095f10: mov    DWORD PTR [r14+0xc0],ecx
    0x2095f17: mov    DWORD PTR [rbx+0xc0],eax
    0x2095f1d: mov    eax,DWORD PTR [r14]
    0x2095f20: mov    ecx,DWORD PTR [rbx]
    0x2095f22: mov    DWORD PTR [r14],ecx
    0x2095f25: mov    DWORD PTR [rbx],eax
    0x2095f27: lea    r12,[r14+0x8]
    0x2095f2b: lea    r15,[rbx+0x8]
    0x2095f2f: mov    rdi,rsp
    0x2095f32: mov    rsi,r12
    0x2095f35: call   1ebedb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2095f3a: mov    rdi,r12
    0x2095f3d: mov    rsi,r15
    0x2095f40: call   1f72b30 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2095f45: mov    rsi,rsp
    0x2095f48: mov    rdi,r15
    0x2095f4b: call   1f72b30 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2095f50: mov    rdi,rsp
    0x2095f53: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2095f58: mov    eax,DWORD PTR [r14+0x10]
    0x2095f5c: mov    ecx,DWORD PTR [rbx+0x10]
    0x2095f5f: mov    DWORD PTR [r14+0x10],ecx
    0x2095f63: mov    DWORD PTR [rbx+0x10],eax
    0x2095f66: lea    r15,[r14+0x14]
    0x2095f6a: lea    r12,[rbx+0x14]
    0x2095f6e: lea    r13,[rsp+0x8]
    0x2095f73: mov    rdi,r13
    0x2095f76: mov    rsi,r15
    0x2095f79: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2095f7e: mov    rdi,r15
    0x2095f81: mov    rsi,r12
    0x2095f84: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2095f89: mov    rdi,r12
    0x2095f8c: mov    rsi,r13
    0x2095f8f: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2095f94: mov    al,BYTE PTR [r14+0x18]
    0x2095f98: mov    cl,BYTE PTR [rbx+0x18]
    0x2095f9b: mov    BYTE PTR [r14+0x18],cl
    0x2095f9f: mov    BYTE PTR [rbx+0x18],al
    0x2095fa2: mov    al,BYTE PTR [r14+0x19]
    0x2095fa6: mov    cl,BYTE PTR [rbx+0x19]
    0x2095fa9: mov    BYTE PTR [r14+0x19],cl
    0x2095fad: mov    BYTE PTR [rbx+0x19],al
    0x2095fb0: mov    al,BYTE PTR [r14+0x1a]
    0x2095fb4: mov    cl,BYTE PTR [rbx+0x1a]
    0x2095fb7: mov    BYTE PTR [r14+0x1a],cl
    0x2095fbb: mov    BYTE PTR [rbx+0x1a],al
    0x2095fbe: lea    rdi,[r14+0x20]
    0x2095fc2: lea    rsi,[rbx+0x20]
    0x2095fc6: call   1eb27f0 <void eastl::swap<GameCore::AI::DiplomaticActions, eastl::allocator>(eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>&, eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>&)@plt>
    0x2095fcb: lea    rdi,[r14+0x40]
    0x2095fcf: lea    rsi,[rbx+0x40]
    0x2095fd3: call   1eb27f0 <void eastl::swap<GameCore::AI::DiplomaticActions, eastl::allocator>(eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>&, eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>&)@plt>
    0x2095fd8: lea    rdi,[r14+0x60]
    0x2095fdc: lea    rsi,[rbx+0x60]
    0x2095fe0: call   1eb27f0 <void eastl::swap<GameCore::AI::DiplomaticActions, eastl::allocator>(eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>&, eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>&)@plt>
    0x2095fe5: mov    rdi,r14
    0x2095fe8: sub    rdi,0xffffffffffffff80
    0x2095fec: mov    rsi,rbx
    0x2095fef: sub    rsi,0xffffffffffffff80
    0x2095ff3: call   1faa840 <void eastl::swap<GameCore::AI::DiplomaticTransition, eastl::allocator>(eastl::vector<GameCore::AI::DiplomaticTransition, eastl::allocator>&, eastl::vector<GameCore::AI::DiplomaticTransition, eastl::allocator>&)@plt>
    0x2095ff8: lea    rdi,[r14+0xa0]
    0x2095fff: add    rbx,0xa0
    0x2096006: mov    rsi,rbx
    0x2096009: call   1f8e210 <void eastl::swap<GameCore::AI::TriggeredTransition, eastl::allocator>(eastl::vector<GameCore::AI::TriggeredTransition, eastl::allocator>&, eastl::vector<GameCore::AI::TriggeredTransition, eastl::allocator>&)@plt>
    0x209600e: mov    rax,r14
    0x2096011: add    rsp,0x10
    0x2096015: pop    rbx
    0x2096016: pop    r12
    0x2096018: pop    r13
    0x209601a: pop    r14
    0x209601c: pop    r15
    0x209601e: ret
    0x209601f: mov    rbx,rax
    0x2096022: mov    rdi,rsp
    0x2096025: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x209602a: mov    rdi,rbx
    0x209602d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2095ef0";
}
// XP2 pending 0x2096040
void GameCore::AI::DiplomaticState::Initialize(GameCore::PlayerTypes owner, GameCore::PlayerTypes opponent, bool allowSecondStateChange) {
    /* XP2 assembly
    0x2096040: push   rbp
    0x2096041: push   r15
    0x2096043: push   r14
    0x2096045: push   r12
    0x2096047: push   rbx
    0x2096048: mov    r12d,ecx
    0x209604b: mov    r15d,edx
    0x209604e: mov    ebp,esi
    0x2096050: mov    r14,rdi
    0x2096053: mov    bl,BYTE PTR [r14+0x1a]
    0x2096057: mov    WORD PTR [r14+0x18],0x0
    0x209605e: mov    BYTE PTR [r14+0x1a],0x0
    0x2096063: lea    rdi,[r14+0x14]
    0x2096067: xor    esi,esi
    0x2096069: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x209606e: mov    DWORD PTR [r14],r15d
    0x2096071: mov    DWORD PTR [r14+0xc0],ebp
    0x2096078: cmp    bl,0x0
    0x209607b: je     2096086
    0x209607d: test   r12b,r12b
    0x2096080: je     209610e
    0x2096086: mov    edi,ebp
    0x2096088: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x209608d: mov    rdi,rax
    0x2096090: call   1e763c0 <GameCore::Player::Instance::GetLevel() const@plt>
    0x2096095: mov    ebx,eax
    0x2096097: call   1fb79a0 <GameCore::Definitions::GetCivilizationLevelDefinitions()@plt>
    0x209609c: mov    rdi,rax
    0x209609f: mov    esi,ebx
    0x20960a1: call   1f1faf0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CivilizationLevel>::Find(unsigned int) const@plt>
    0x20960a6: mov    rbx,rax
    0x20960a9: test   rbx,rbx
    0x20960ac: je     209610e
    0x20960ae: call   1e37ab0 <GameCore::Context::Globals::GetConfiguration()@plt>
    0x20960b3: mov    rdi,rax
    0x20960b6: mov    esi,r15d
    0x20960b9: call   1f72ff0 <GameCore::Configuration::Game::Instance::GetPlayerConfiguration(unsigned int) const@plt>
    0x20960be: mov    rdi,rax
    0x20960c1: call   1fb9160 <GameCore::Configuration::Player::Instance::GetCivilizationLevelTypeID() const@plt>
    0x20960c6: mov    r15d,eax
    0x20960c9: mov    rdi,rbx
    0x20960cc: call   1e9a790 <GameCore::Definition::CivilizationLevel::GetDiplomaticStartCollection() const@plt>
    0x20960d1: mov    rbp,rax
    0x20960d4: mov    rdi,rbp
    0x20960d7: call   1f61fa0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticStartState>::begin() const@plt>
    0x20960dc: mov    rbx,rax
    0x20960df: mov    rdi,rbp
    0x20960e2: call   1e32fc0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticStartState>::end() const@plt>
    0x20960e7: mov    rbp,rax
    0x20960ea: cmp    rbx,rbp
    0x20960ed: je     209610e
    0x20960ef: nop
    0x20960f0: mov    rdi,QWORD PTR [rbx]
    0x20960f3: call   1e23440 <GameCore::Definition::DiplomaticStartState::GetOpponentCivLevelReference() const@plt>
    0x20960f8: mov    rdi,rax
    0x20960fb: call   1efa7a0 <GameCore::Definition::CivilizationLevel::GetTypeHash() const@plt>
    0x2096100: cmp    eax,r15d
    0x2096103: je     2096117
    0x2096105: add    rbx,0x8
    0x2096109: cmp    rbp,rbx
    0x209610c: jne    20960f0
    0x209610e: pop    rbx
    0x209610f: pop    r12
    0x2096111: pop    r14
    0x2096113: pop    r15
    0x2096115: pop    rbp
    0x2096116: ret
    0x2096117: mov    rdi,QWORD PTR [rbx]
    0x209611a: call   1f1eda0 <GameCore::Definition::DiplomaticStartState::GetDiplomaticStateReference() const@plt>
    0x209611f: mov    rdi,rax
    0x2096122: call   1ec8b40 <GameCore::Definition::DiplomaticState::GetCollectionIndex() const@plt>
    0x2096127: xor    edx,edx
    0x2096129: mov    rdi,r14
    0x209612c: mov    esi,eax
    0x209612e: pop    rbx
    0x209612f: pop    r12
    0x2096131: pop    r14
    0x2096133: pop    r15
    0x2096135: pop    rbp
    0x2096136: jmp    1f96170 <GameCore::AI::DiplomaticState::ChangeState(int, bool)@plt>
    */
    throw "TODO: reconstruct 0x2096040";
}
// XP2 pending 0x2096140
void GameCore::AI::DiplomaticState::Uninitialize(GameCore::AI::Diplomatic * ownerDiplomacy) {
    /* XP2 assembly
    0x2096140: push   rbx
    0x2096141: mov    rbx,rdi
    0x2096144: mov    DWORD PTR [rbx],0xffffffff
    0x209614a: mov    rdi,rsi
    0x209614d: call   1f48050 <GameCore::AI::Diplomatic::GetPlayerId() const@plt>
    0x2096152: mov    edi,eax
    0x2096154: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2096159: mov    DWORD PTR [rbx+0xc0],0xffffffff
    0x2096163: mov    WORD PTR [rbx+0x19],0x0
    0x2096169: lea    rdi,[rbx+0x14]
    0x209616d: xor    esi,esi
    0x209616f: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x2096174: lea    rdi,[rbx+0x8]
    0x2096178: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x209617d: mov    DWORD PTR [rbx+0x10],0xffffffff
    0x2096184: lea    rdi,[rbx+0x20]
    0x2096188: call   1ec1080 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::clear()@plt>
    0x209618d: lea    rdi,[rbx+0x40]
    0x2096191: call   1ec1080 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::clear()@plt>
    0x2096196: lea    rdi,[rbx+0x60]
    0x209619a: call   1ec1080 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::clear()@plt>
    0x209619f: mov    rdi,rbx
    0x20961a2: sub    rdi,0xffffffffffffff80
    0x20961a6: call   1e68c30 <eastl::vector<GameCore::AI::DiplomaticTransition, eastl::allocator>::clear()@plt>
    0x20961ab: add    rbx,0xa0
    0x20961b2: mov    rdi,rbx
    0x20961b5: pop    rbx
    0x20961b6: jmp    1e782a0 <eastl::vector<GameCore::AI::TriggeredTransition, eastl::allocator>::clear()@plt>
    */
    throw "TODO: reconstruct 0x2096140";
}
// XP2 pending 0x206d8f0
void GameCore::AI::DiplomaticState::Activate(bool active) {
    /* XP2 assembly
    0x206d8f0: mov    BYTE PTR [rdi+0x18],sil
    0x206d8f4: ret
    */
    throw "TODO: reconstruct 0x206d8f0";
}
// XP2 pending 0x206d8d0
bool GameCore::AI::DiplomaticState::IsValid() const {
    /* XP2 assembly
    0x206d8d0: mov    al,BYTE PTR [rdi+0x18]
    0x206d8d3: ret
    */
    throw "TODO: reconstruct 0x206d8d0";
}
// XP2 pending 0x206d8e0
GameCore::PlayerTypes GameCore::AI::DiplomaticState::GetOpponent() const {
    /* XP2 assembly
    0x206d8e0: mov    eax,DWORD PTR [rdi]
    0x206d8e2: ret
    */
    throw "TODO: reconstruct 0x206d8e0";
}
// XP2 pending 0x206df60
const char * GameCore::AI::DiplomaticState::GetStateName() const {
    /* XP2 assembly
    0x206df60: add    rdi,0x8
    0x206df64: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x206df60";
}
// XP2 pending 0x206df70
int GameCore::AI::DiplomaticState::GetStateIndex() const {
    /* XP2 assembly
    0x206df70: mov    eax,DWORD PTR [rdi+0x10]
    0x206df73: ret
    */
    throw "TODO: reconstruct 0x206df70";
}
// XP2 pending 0x206e000
GameCore::FixedPoint GameCore::AI::DiplomaticState::GetDiplomaticBonus() const {
    /* XP2 assembly
    0x206e000: push   rbx
    0x206e001: mov    rbx,rdi
    0x206e004: add    rsi,0x14
    0x206e008: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x206e00d: mov    rax,rbx
    0x206e010: pop    rbx
    0x206e011: ret
    */
    throw "TODO: reconstruct 0x206e000";
}
// XP2 pending 0x206d940
bool GameCore::AI::DiplomaticState::HasChangedState() const {
    /* XP2 assembly
    0x206d940: mov    al,BYTE PTR [rdi+0x1a]
    0x206d943: ret
    */
    throw "TODO: reconstruct 0x206d940";
}
// XP2 pending 0x20961c0
void GameCore::AI::DiplomaticState::InitializeSignals(GameCore::AI::Diplomatic * ownerDiplomacy) {
    /* XP2 assembly
    0x20961c0: ret
    */
    throw "TODO: reconstruct 0x20961c0";
}
// XP2 pending 0x206d950
const GameCore::AI::ActionList & GameCore::AI::DiplomaticState::GetAllowedActions() const {
    /* XP2 assembly
    0x206d950: lea    rax,[rdi+0x20]
    0x206d954: ret
    */
    throw "TODO: reconstruct 0x206d950";
}
// XP2 pending 0x206f940
const GameCore::AI::ActionList & GameCore::AI::DiplomaticState::GetResponseActions() const {
    /* XP2 assembly
    0x206f940: lea    rax,[rdi+0x40]
    0x206f944: ret
    */
    throw "TODO: reconstruct 0x206f940";
}
// XP2 pending 0x2095280
AutoVariableString GameCore::AI::DiplomaticState::toString() const {
    /* XP2 assembly
    0x2095280: push   rbp
    0x2095281: push   r15
    0x2095283: push   r14
    0x2095285: push   r13
    0x2095287: push   r12
    0x2095289: push   rbx
    0x209528a: push   rax
    0x209528b: mov    rbx,rsi
    0x209528e: mov    r14,rdi
    0x2095291: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2095296: mov    esi,0x200
    0x209529b: mov    rdi,r14
    0x209529e: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x20952a3: mov    eax,DWORD PTR [rbx]
    0x20952a5: mov    DWORD PTR [rsp+0x4],eax
    0x20952a9: mov    eax,DWORD PTR [rbx+0xc0]
    0x20952af: mov    DWORD PTR [rsp],eax
    0x20952b2: lea    rdi,[rbx+0x8]
    0x20952b6: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x20952bb: mov    r13,rax
    0x20952be: mov    ebp,DWORD PTR [rbx+0x10]
    0x20952c1: movzx  r15d,BYTE PTR [rbx+0x18]
    0x20952c6: movzx  r12d,BYTE PTR [rbx+0x19]
    0x20952cb: lea    rdi,[rbx+0x14]
    0x20952cf: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x20952d4: cvtss2sd xmm0,xmm0
    0x20952d8: lea    rsi,[rip+0xd72b65]        # 2e07e44 <typeinfo name for GameCore::AI::DiplomaticActionEvaluators::AssociateWithAllianceType<GameCore::AI::ProposeAllianceEvaluator>(GameCore::AI::DiplomaticActions, GameCore::AllianceTypes, bool)::{lambda(GameCore::Player::Instance&, GameCore::Player::Instance const&)#1}+0xb4>
    0x20952df: mov    al,0x1
    0x20952e1: mov    rdi,r14
    0x20952e4: mov    edx,DWORD PTR [rsp]
    0x20952e7: mov    ecx,DWORD PTR [rsp+0x4]
    0x20952eb: mov    r8,r13
    0x20952ee: mov    r9d,ebp
    0x20952f1: push   r12
    0x20952f3: push   r15
    0x20952f5: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x20952fa: add    rsp,0x10
    0x20952fe: lea    rsi,[rbx+0x20]
    0x2095302: mov    rdi,r14
    0x2095305: call   1f54050 <AutoVariableString& operator<< <GameCore::AI::DiplomaticActions, eastl::allocator>(AutoVariableString&, eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator> const&)@plt>
    0x209530a: lea    rsi,[rbx+0x40]
    0x209530e: mov    rdi,r14
    0x2095311: call   1f54050 <AutoVariableString& operator<< <GameCore::AI::DiplomaticActions, eastl::allocator>(AutoVariableString&, eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator> const&)@plt>
    0x2095316: lea    rsi,[rip+0xd72b82]        # 2e07e9f <typeinfo name for GameCore::AI::DiplomaticActionEvaluators::AssociateWithAllianceType<GameCore::AI::ProposeAllianceEvaluator>(GameCore::AI::DiplomaticActions, GameCore::AllianceTypes, bool)::{lambda(GameCore::Player::Instance&, GameCore::Player::Instance const&)#1}+0x10f>
    0x209531d: mov    rdi,r14
    0x2095320: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x2095325: add    rbx,0x60
    0x2095329: mov    rdi,r14
    0x209532c: mov    rsi,rbx
    0x209532f: call   1f54050 <AutoVariableString& operator<< <GameCore::AI::DiplomaticActions, eastl::allocator>(AutoVariableString&, eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator> const&)@plt>
    0x2095334: mov    rax,r14
    0x2095337: add    rsp,0x8
    0x209533b: pop    rbx
    0x209533c: pop    r12
    0x209533e: pop    r13
    0x2095340: pop    r14
    0x2095342: pop    r15
    0x2095344: pop    rbp
    0x2095345: ret
    0x2095346: mov    rbx,rax
    0x2095349: mov    rdi,r14
    0x209534c: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2095351: mov    rdi,rbx
    0x2095354: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2095280";
}
// XP2 pending 0x20964f0
void GameCore::AI::DiplomaticState::UpdateScore(const GameCore::AI::Diplomatic * ownerDiplomacy) {
    /* XP2 assembly
    0x20964f0: push   rbp
    0x20964f1: push   r15
    0x20964f3: push   r14
    0x20964f5: push   r13
    0x20964f7: push   r12
    0x20964f9: push   rbx
    0x20964fa: sub    rsp,0x18
    0x20964fe: mov    r14,rsi
    0x2096501: mov    r15,rdi
    0x2096504: cmp    BYTE PTR [r15+0x18],0x0
    0x2096509: je     209657c
    0x209650b: mov    esi,DWORD PTR [r15]
    0x209650e: cmp    esi,0xffffffff
    0x2096511: je     209657c
    0x2096513: mov    rax,QWORD PTR [r14]
    0x2096516: mov    rdi,r14
    0x2096519: call   QWORD PTR [rax+0x58]
    0x209651c: lea    rdi,[rsp+0x8]
    0x2096521: mov    esi,eax
    0x2096523: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2096528: mov    rbp,r15
    0x209652b: sub    rbp,0xffffffffffffff80
    0x209652f: mov    rdi,rbp
    0x2096532: call   1e78cb0 <eastl::vector<GameCore::AI::DiplomaticTransition, eastl::allocator>::begin()@plt>
    0x2096537: mov    rbx,rax
    0x209653a: mov    rdi,rbp
    0x209653d: call   1fb2130 <eastl::vector<GameCore::AI::DiplomaticTransition, eastl::allocator>::end()@plt>
    0x2096542: mov    r12,rax
    0x2096545: cmp    rbx,r12
    0x2096548: je     209657c
    0x209654a: lea    r13,[rsp+0x10]
    0x209654f: nop
    0x2096550: mov    ebp,DWORD PTR [r15]
    0x2096553: mov    rdi,r13
    0x2096556: lea    rsi,[rsp+0x8]
    0x209655b: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2096560: mov    rdi,rbx
    0x2096563: mov    rsi,r14
    0x2096566: mov    edx,ebp
    0x2096568: mov    rcx,r13
    0x209656b: call   1e31cc0 <GameCore::AI::DiplomaticTransition::Setup(GameCore::AI::Diplomatic const*, GameCore::PlayerTypes, FixedPointT<8u>)@plt>
    0x2096570: add    rbx,0xc8
    0x2096577: cmp    r12,rbx
    0x209657a: jne    2096550
    0x209657c: add    rsp,0x18
    0x2096580: pop    rbx
    0x2096581: pop    r12
    0x2096583: pop    r13
    0x2096585: pop    r14
    0x2096587: pop    r15
    0x2096589: pop    rbp
    0x209658a: ret
    */
    throw "TODO: reconstruct 0x20964f0";
}
// XP2 pending 0x20961d0
void GameCore::AI::DiplomaticState::UpdateState(GameCore::AI::Diplomatic * ownerDiplomacy) {
    /* XP2 assembly
    0x20961d0: push   rbp
    0x20961d1: push   r15
    0x20961d3: push   r14
    0x20961d5: push   r13
    0x20961d7: push   r12
    0x20961d9: push   rbx
    0x20961da: sub    rsp,0x48
    0x20961de: mov    r12,rsi
    0x20961e1: mov    rbx,rdi
    0x20961e4: cmp    BYTE PTR [rbx+0x18],0x0
    0x20961e8: je     20964bb
    0x20961ee: cmp    BYTE PTR [rbx+0x19],0x0
    0x20961f2: jne    20964bb
    0x20961f8: cmp    DWORD PTR [rbx],0xffffffff
    0x20961fb: je     20964bb
    0x2096201: mov    WORD PTR [rbx+0x19],0x1
    0x2096207: lea    r15,[rbx+0x60]
    0x209620b: mov    rdi,r15
    0x209620e: call   1ec1080 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::clear()@plt>
    0x2096213: mov    QWORD PTR [rsp+0x10],rbx
    0x2096218: lea    rbx,[rbx+0x20]
    0x209621c: mov    rdi,rbx
    0x209621f: call   1e37fe0 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::begin()@plt>
    0x2096224: mov    rbp,rax
    0x2096227: mov    rdi,rbx
    0x209622a: call   1e257e0 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::end()@plt>
    0x209622f: mov    rbx,rax
    0x2096232: cmp    rbp,rbx
    0x2096235: je     2096298
    0x2096237: lea    r13,[rsp+0x40]
    0x209623c: lea    r14,[rsp+0x20]
    0x2096241: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2096250: mov    edx,DWORD PTR [rbp+0x0]
    0x2096253: mov    DWORD PTR [rsp+0x8],edx
    0x2096257: mov    rax,QWORD PTR [rsp+0x10]
    0x209625c: mov    ecx,DWORD PTR [rax]
    0x209625e: mov    rdi,r13
    0x2096261: mov    rsi,r12
    0x2096264: call   1eb2780 <GameCore::AI::Diplomatic::DealValue(GameCore::AI::DiplomaticActions, GameCore::PlayerTypes) const@plt>
    0x2096269: xor    esi,esi
    0x209626b: mov    rdi,r14
    0x209626e: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2096273: mov    rdi,r13
    0x2096276: mov    rsi,r14
    0x2096279: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x209627e: test   al,al
    0x2096280: je     209628f
    0x2096282: mov    rdi,r15
    0x2096285: lea    rsi,[rsp+0x8]
    0x209628a: call   1f97460 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::push_back(GameCore::AI::DiplomaticActions const&)@plt>
    0x209628f: add    rbp,0x4
    0x2096293: cmp    rbx,rbp
    0x2096296: jne    2096250
    0x2096298: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x209629d: mov    rdi,rax
    0x20962a0: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x20962a5: mov    r14,QWORD PTR [rsp+0x10]
    0x20962aa: sub    r14,0xffffffffffffff80
    0x20962ae: mov    rdi,r14
    0x20962b1: call   1e78cb0 <eastl::vector<GameCore::AI::DiplomaticTransition, eastl::allocator>::begin()@plt>
    0x20962b6: mov    rbx,rax
    0x20962b9: mov    rdi,r14
    0x20962bc: call   1fb2130 <eastl::vector<GameCore::AI::DiplomaticTransition, eastl::allocator>::end()@plt>
    0x20962c1: mov    rbp,rax
    0x20962c4: cmp    rbx,rbp
    0x20962c7: je     2096309
    0x20962c9: nop    DWORD PTR [rax+0x0]
    0x20962d0: mov    rdi,rbx
    0x20962d3: call   1fa3480 <GameCore::AI::DiplomaticTransition::MustTransition() const@plt>
    0x20962d8: test   al,al
    0x20962da: je     20962fd
    0x20962dc: mov    rdi,rbx
    0x20962df: call   1eea6e0 <GameCore::AI::DiplomaticTransition::RunTransitionScript()@plt>
    0x20962e4: mov    rcx,QWORD PTR [rsp+0x10]
    0x20962e9: movzx  ecx,BYTE PTR [rcx+0x1a]
    0x20962ed: test   al,al
    0x20962ef: jne    20964ae
    0x20962f5: test   cl,cl
    0x20962f7: jne    20964b2
    0x20962fd: add    rbx,0xc8
    0x2096304: cmp    rbp,rbx
    0x2096307: jne    20962d0
    0x2096309: mov    QWORD PTR [rsp+0x30],r15
    0x209630e: lea    rdi,[rsp+0x8]
    0x2096313: xor    esi,esi
    0x2096315: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x209631a: mov    rdi,r14
    0x209631d: call   1e78cb0 <eastl::vector<GameCore::AI::DiplomaticTransition, eastl::allocator>::begin()@plt>
    0x2096322: mov    rbx,rax
    0x2096325: mov    rdi,r14
    0x2096328: call   1fb2130 <eastl::vector<GameCore::AI::DiplomaticTransition, eastl::allocator>::end()@plt>
    0x209632d: mov    r15,rax
    0x2096330: cmp    rbx,r15
    0x2096333: je     20964b2
    0x2096339: xor    eax,eax
    0x209633b: mov    QWORD PTR [rsp+0x18],rax
    0x2096340: mov    QWORD PTR [rsp+0x28],r15
    0x2096345: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2096350: mov    rdi,rbx
    0x2096353: call   1e11c70 <GameCore::AI::DiplomaticTransition::WantsTransition() const@plt>
    0x2096358: test   al,al
    0x209635a: je     2096465
    0x2096360: mov    rbp,QWORD PTR [rsp+0x30]
    0x2096365: mov    rdi,rbp
    0x2096368: call   1e37fe0 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::begin()@plt>
    0x209636d: mov    r14,rax
    0x2096370: mov    rdi,rbp
    0x2096373: call   1e257e0 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::end()@plt>
    0x2096378: mov    r12,rax
    0x209637b: cmp    r14,r12
    0x209637e: je     2096402
    0x2096384: call   1f4fa60 <GameCore::Definitions::GetDiplomaticActionDefinitions()@plt>
    0x2096389: mov    esi,DWORD PTR [r14]
    0x209638c: mov    rdi,rax
    0x209638f: call   1e088e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>::At(unsigned int) const@plt>
    0x2096394: mov    rdi,rax
    0x2096397: call   1e95ff0 <GameCore::Definition::DiplomaticAction::GetValidStates() const@plt>
    0x209639c: mov    r13,rax
    0x209639f: mov    rdi,r13
    0x20963a2: call   1e2be80 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticState>::begin() const@plt>
    0x20963a7: mov    rbp,rax
    0x20963aa: mov    rdi,r13
    0x20963ad: call   1e63800 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticState>::end() const@plt>
    0x20963b2: mov    r13,rax
    0x20963b5: cmp    rbp,r13
    0x20963b8: je     2096465
    0x20963be: xchg   ax,ax
    0x20963c0: mov    rdi,QWORD PTR [rbp+0x0]
    0x20963c4: test   rdi,rdi
    0x20963c7: je     20963de
    0x20963c9: call   1ec8b40 <GameCore::Definition::DiplomaticState::GetCollectionIndex() const@plt>
    0x20963ce: mov    r15d,eax
    0x20963d1: mov    rdi,rbx
    0x20963d4: call   1e164c0 <GameCore::AI::DiplomaticTransition::GetTransitionIndex() const@plt>
    0x20963d9: cmp    r15d,eax
    0x20963dc: je     20963f0
    0x20963de: add    rbp,0x8
    0x20963e2: cmp    r13,rbp
    0x20963e5: jne    20963c0
    0x20963e7: jmp    2096460
    0x20963e9: nop    DWORD PTR [rax+0x0]
    0x20963f0: add    r14,0x4
    0x20963f4: cmp    r14,r12
    0x20963f7: mov    r15,QWORD PTR [rsp+0x28]
    0x20963fc: jne    2096384
    0x2096402: cmp    QWORD PTR [rsp+0x18],0x0
    0x2096408: je     209642b
    0x209640a: lea    rbp,[rsp+0x38]
    0x209640f: mov    rdi,rbp
    0x2096412: mov    rsi,rbx
    0x2096415: call   1ebc600 <GameCore::AI::DiplomaticTransition::TransitionScore() const@plt>
    0x209641a: mov    rdi,rbp
    0x209641d: lea    rsi,[rsp+0x8]
    0x2096422: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x2096427: test   al,al
    0x2096429: je     2096465
    0x209642b: lea    rbp,[rsp+0x20]
    0x2096430: mov    rdi,rbp
    0x2096433: mov    rsi,rbx
    0x2096436: call   1ebc600 <GameCore::AI::DiplomaticTransition::TransitionScore() const@plt>
    0x209643b: lea    rdi,[rsp+0x8]
    0x2096440: mov    rsi,rbp
    0x2096443: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2096448: mov    rax,rbx
    0x209644b: mov    QWORD PTR [rsp+0x18],rax
    0x2096450: jmp    2096465
    0x2096452: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2096460: mov    r15,QWORD PTR [rsp+0x28]
    0x2096465: add    rbx,0xc8
    0x209646c: cmp    rbx,r15
    0x209646f: jne    2096350
    0x2096475: mov    rbx,QWORD PTR [rsp+0x18]
    0x209647a: test   rbx,rbx
    0x209647d: je     20964b2
    0x209647f: mov    rdi,rbx
    0x2096482: call   1eea6e0 <GameCore::AI::DiplomaticTransition::RunTransitionScript()@plt>
    0x2096487: test   al,al
    0x2096489: je     20964b2
    0x209648b: mov    rax,QWORD PTR [rsp+0x10]
    0x2096490: cmp    BYTE PTR [rax+0x1a],0x0
    0x2096494: jne    20964b2
    0x2096496: mov    rdi,rbx
    0x2096499: call   1e4f780 <GameCore::AI::DiplomaticTransition::GetStateIndex() const@plt>
    0x209649e: xor    edx,edx
    0x20964a0: mov    rdi,QWORD PTR [rsp+0x10]
    0x20964a5: mov    esi,eax
    0x20964a7: call   1f96170 <GameCore::AI::DiplomaticState::ChangeState(int, bool)@plt>
    0x20964ac: jmp    20964b2
    0x20964ae: test   cl,cl
    0x20964b0: je     20964ca
    0x20964b2: mov    rax,QWORD PTR [rsp+0x10]
    0x20964b7: mov    BYTE PTR [rax+0x19],0x0
    0x20964bb: add    rsp,0x48
    0x20964bf: pop    rbx
    0x20964c0: pop    r12
    0x20964c2: pop    r13
    0x20964c4: pop    r14
    0x20964c6: pop    r15
    0x20964c8: pop    rbp
    0x20964c9: ret
    0x20964ca: mov    rdi,rbx
    0x20964cd: call   1e4f780 <GameCore::AI::DiplomaticTransition::GetStateIndex() const@plt>
    0x20964d2: xor    edx,edx
    0x20964d4: mov    rbx,QWORD PTR [rsp+0x10]
    0x20964d9: mov    rdi,rbx
    0x20964dc: mov    esi,eax
    0x20964de: call   1f96170 <GameCore::AI::DiplomaticState::ChangeState(int, bool)@plt>
    0x20964e3: mov    BYTE PTR [rbx+0x19],0x0
    0x20964e7: jmp    20964bb
    */
    throw "TODO: reconstruct 0x20961d0";
}
// XP2 pending 0x2096590
void GameCore::AI::DiplomaticState::ImmediateUpdate(GameCore::PlayerTypes opponent) {
    /* XP2 assembly
    0x2096590: push   rbx
    0x2096591: mov    rbx,rdi
    0x2096594: cmp    DWORD PTR [rbx],esi
    0x2096596: jne    20965cc
    0x2096598: mov    edi,DWORD PTR [rbx+0xc0]
    0x209659e: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x20965a3: mov    rdi,rax
    0x20965a6: call   1e486c0 <GameCore::Player::Instance::GetDiplomaticAI() const@plt>
    0x20965ab: mov    rdi,rbx
    0x20965ae: mov    rsi,rax
    0x20965b1: call   1e8cd20 <GameCore::AI::DiplomaticState::UpdateScore(GameCore::AI::Diplomatic const*)@plt>
    0x20965b6: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x20965bb: mov    rdi,rax
    0x20965be: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x20965c3: mov    rdi,rax
    0x20965c6: pop    rbx
    0x20965c7: jmp    1f4b450 <GameCore::AI::GlobalAi::WaitForJobs()@plt>
    0x20965cc: pop    rbx
    0x20965cd: ret
    */
    throw "TODO: reconstruct 0x2096590";
}
// XP2 pending 0x20965d0
void GameCore::AI::DiplomaticState::Trigger(GameCore::AI::DiplomaticTriggers trigger) {
    /* XP2 assembly
    0x20965d0: push   rbp
    0x20965d1: push   r15
    0x20965d3: push   r14
    0x20965d5: push   rbx
    0x20965d6: push   rax
    0x20965d7: mov    r15d,esi
    0x20965da: mov    r14,rdi
    0x20965dd: lea    rbp,[r14+0xa0]
    0x20965e4: mov    rdi,rbp
    0x20965e7: call   1f5aba0 <eastl::vector<GameCore::AI::TriggeredTransition, eastl::allocator>::begin()@plt>
    0x20965ec: mov    rbx,rax
    0x20965ef: mov    rdi,rbp
    0x20965f2: call   1edfe40 <eastl::vector<GameCore::AI::TriggeredTransition, eastl::allocator>::end()@plt>
    0x20965f7: mov    rbp,rax
    0x20965fa: cmp    rbx,rbp
    0x20965fd: je     209663b
    0x20965ff: nop
    0x2096600: mov    rdi,rbx
    0x2096603: call   1e87060 <GameCore::AI::TriggeredTransition::Trigger() const@plt>
    0x2096608: cmp    eax,r15d
    0x209660b: je     2096618
    0x209660d: add    rbx,0x10
    0x2096611: cmp    rbp,rbx
    0x2096614: jne    2096600
    0x2096616: jmp    209663b
    0x2096618: mov    rdi,rbx
    0x209661b: call   1fadf10 <GameCore::AI::TriggeredTransition::Next() const@plt>
    0x2096620: test   eax,eax
    0x2096622: js     209663b
    0x2096624: cmp    eax,DWORD PTR [r14+0x10]
    0x2096628: je     2096636
    0x209662a: xor    edx,edx
    0x209662c: mov    rdi,r14
    0x209662f: mov    esi,eax
    0x2096631: call   1f96170 <GameCore::AI::DiplomaticState::ChangeState(int, bool)@plt>
    0x2096636: mov    BYTE PTR [r14+0x1a],0x1
    0x209663b: add    rsp,0x8
    0x209663f: pop    rbx
    0x2096640: pop    r14
    0x2096642: pop    r15
    0x2096644: pop    rbp
    0x2096645: ret
    */
    throw "TODO: reconstruct 0x20965d0";
}
// XP2 pending 0x2094e90
void GameCore::AI::DiplomaticState::ChangeState(int stateIndex, bool fromLoad) {
    /* XP2 assembly
    0x2094e90: push   rbp
    0x2094e91: push   r15
    0x2094e93: push   r14
    0x2094e95: push   r13
    0x2094e97: push   r12
    0x2094e99: push   rbx
    0x2094e9a: sub    rsp,0x28
    0x2094e9e: mov    r14d,edx
    0x2094ea1: mov    ebx,esi
    0x2094ea3: mov    rbp,rdi
    0x2094ea6: call   1e7cbc0 <GameCore::Definitions::GetDiplomaticStateDefinitions()@plt>
    0x2094eab: mov    rdi,rax
    0x2094eae: mov    esi,ebx
    0x2094eb0: call   1f99530 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticState>::At(unsigned int) const@plt>
    0x2094eb5: mov    r13,rax
    0x2094eb8: test   r13,r13
    0x2094ebb: je     2095212
    0x2094ec1: mov    DWORD PTR [rsp+0x4],r14d
    0x2094ec6: mov    eax,DWORD PTR [rbp+0x10]
    0x2094ec9: mov    DWORD PTR [rsp],eax
    0x2094ecc: mov    rdi,r13
    0x2094ecf: call   1f18e10 <GameCore::Definition::DiplomaticState::GetStateType() const@plt>
    0x2094ed4: lea    rdi,[rbp+0x8]
    0x2094ed8: mov    rsi,rax
    0x2094edb: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2094ee0: mov    DWORD PTR [rbp+0x10],ebx
    0x2094ee3: mov    rdi,r13
    0x2094ee6: call   1ee7b50 <GameCore::Definition::DiplomaticState::GetDiplomaticYieldBonus() const@plt>
    0x2094eeb: cvtsi2ss xmm0,eax
    0x2094eef: mulss  xmm0,DWORD PTR [rip+0xd68c8d]        # 2dfdb84 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x54>
    0x2094ef7: lea    rdi,[rbp+0x14]
    0x2094efb: call   1f49130 <FixedPointT<8u>::operator=(float)@plt>
    0x2094f00: mov    BYTE PTR [rbp+0x1a],0x1
    0x2094f04: lea    r12,[rbp+0x20]
    0x2094f08: mov    rdi,r12
    0x2094f0b: call   1ec1080 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::clear()@plt>
    0x2094f10: lea    r15,[rbp+0x40]
    0x2094f14: mov    rdi,r15
    0x2094f17: call   1ec1080 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::clear()@plt>
    0x2094f1c: mov    r14,rbp
    0x2094f1f: sub    r14,0xffffffffffffff80
    0x2094f23: mov    rdi,r14
    0x2094f26: call   1e68c30 <eastl::vector<GameCore::AI::DiplomaticTransition, eastl::allocator>::clear()@plt>
    0x2094f2b: mov    rdi,r13
    0x2094f2e: call   1f914c0 <GameCore::Definition::DiplomaticState::GetTransitionsOut() const@plt>
    0x2094f33: mov    rdi,rax
    0x2094f36: call   1e8c410 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticStateTransition>::GetCount() const@plt>
    0x2094f3b: mov    rdi,r14
    0x2094f3e: mov    esi,eax
    0x2094f40: call   1f48a30 <eastl::vector<GameCore::AI::DiplomaticTransition, eastl::allocator>::reserve(unsigned int)@plt>
    0x2094f45: mov    QWORD PTR [rsp+0x18],rbp
    0x2094f4a: lea    rbx,[rbp+0xa0]
    0x2094f51: mov    rdi,rbx
    0x2094f54: call   1e782a0 <eastl::vector<GameCore::AI::TriggeredTransition, eastl::allocator>::clear()@plt>
    0x2094f59: call   1eaafd0 <GameCore::Definitions::GetDiplomaticTriggerDefinitions()@plt>
    0x2094f5e: mov    rdi,rax
    0x2094f61: call   1e8d0d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticTrigger>::GetCount() const@plt>
    0x2094f66: mov    QWORD PTR [rsp+0x20],rbx
    0x2094f6b: mov    rdi,rbx
    0x2094f6e: mov    esi,eax
    0x2094f70: call   1e56af0 <eastl::vector<GameCore::AI::TriggeredTransition, eastl::allocator>::reserve(unsigned int)@plt>
    0x2094f75: mov    QWORD PTR [rsp+0x10],r13
    0x2094f7a: mov    rdi,r13
    0x2094f7d: call   1e14e50 <GameCore::Definition::DiplomaticState::GetValidActions() const@plt>
    0x2094f82: mov    rbp,rax
    0x2094f85: mov    rdi,rbp
    0x2094f88: call   1fb0c10 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticStateAction>::begin() const@plt>
    0x2094f8d: mov    rbx,rax
    0x2094f90: mov    rdi,rbp
    0x2094f93: call   1f03860 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticStateAction>::end() const@plt>
    0x2094f98: mov    r13,rax
    0x2094f9b: cmp    rbx,r13
    0x2094f9e: je     2095023
    0x2094fa4: lea    rbp,[rsp+0x8]
    0x2094fa9: jmp    2094fd0
    0x2094fab: mov    rdi,QWORD PTR [rbx]
    0x2094fae: call   1e81080 <GameCore::Definition::DiplomaticStateAction::GetDiplomaticActionReference() const@plt>
    0x2094fb3: mov    rdi,rax
    0x2094fb6: call   1f55530 <GameCore::Definition::DiplomaticAction::GetCollectionIndex() const@plt>
    0x2094fbb: mov    DWORD PTR [rsp+0xc],eax
    0x2094fbf: mov    rdi,r12
    0x2094fc2: lea    rsi,[rsp+0xc]
    0x2094fc7: jmp    2095015
    0x2094fc9: nop    DWORD PTR [rax+0x0]
    0x2094fd0: mov    rdi,QWORD PTR [rbx]
    0x2094fd3: test   rdi,rdi
    0x2094fd6: je     209501a
    0x2094fd8: call   1e81080 <GameCore::Definition::DiplomaticStateAction::GetDiplomaticActionReference() const@plt>
    0x2094fdd: test   rax,rax
    0x2094fe0: je     209501a
    0x2094fe2: mov    rdi,QWORD PTR [rbx]
    0x2094fe5: call   1f58d50 <GameCore::Definition::DiplomaticStateAction::IsAiAllowed() const@plt>
    0x2094fea: test   al,al
    0x2094fec: je     2094ffb
    0x2094fee: mov    rdi,QWORD PTR [rbx]
    0x2094ff1: call   1e7dd20 <GameCore::Definition::DiplomaticStateAction::GetTransitionStateReference() const@plt>
    0x2094ff6: test   rax,rax
    0x2094ff9: je     2094fab
    0x2094ffb: mov    rdi,QWORD PTR [rbx]
    0x2094ffe: call   1e81080 <GameCore::Definition::DiplomaticStateAction::GetDiplomaticActionReference() const@plt>
    0x2095003: mov    rdi,rax
    0x2095006: call   1f55530 <GameCore::Definition::DiplomaticAction::GetCollectionIndex() const@plt>
    0x209500b: mov    DWORD PTR [rsp+0x8],eax
    0x209500f: mov    rdi,r15
    0x2095012: mov    rsi,rbp
    0x2095015: call   1f632e0 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::push_back(GameCore::AI::DiplomaticActions&&)@plt>
    0x209501a: add    rbx,0x8
    0x209501e: cmp    r13,rbx
    0x2095021: jne    2094fd0
    0x2095023: mov    rdi,r12
    0x2095026: call   1e37fe0 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::begin()@plt>
    0x209502b: mov    rbx,rax
    0x209502e: mov    rdi,r12
    0x2095031: call   1e257e0 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::end()@plt>
    0x2095036: mov    rdi,rbx
    0x2095039: mov    rsi,rax
    0x209503c: call   1f84350 <void ASL::StdLib::Sort::sort<GameCore::AI::DiplomaticActions*>(GameCore::AI::DiplomaticActions*, GameCore::AI::DiplomaticActions*)@plt>
    0x2095041: mov    rdi,r15
    0x2095044: call   1e37fe0 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::begin()@plt>
    0x2095049: mov    rbx,rax
    0x209504c: mov    rdi,r15
    0x209504f: call   1e257e0 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::end()@plt>
    0x2095054: mov    rdi,rbx
    0x2095057: mov    rsi,rax
    0x209505a: call   1f84350 <void ASL::StdLib::Sort::sort<GameCore::AI::DiplomaticActions*>(GameCore::AI::DiplomaticActions*, GameCore::AI::DiplomaticActions*)@plt>
    0x209505f: mov    rdi,QWORD PTR [rsp+0x10]
    0x2095064: call   1f914c0 <GameCore::Definition::DiplomaticState::GetTransitionsOut() const@plt>
    0x2095069: mov    rbp,rax
    0x209506c: mov    rdi,rbp
    0x209506f: call   1f41010 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticStateTransition>::begin() const@plt>
    0x2095074: mov    rbx,rax
    0x2095077: mov    rdi,rbp
    0x209507a: call   1f68ad0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticStateTransition>::end() const@plt>
    0x209507f: mov    r15,rax
    0x2095082: cmp    rbx,r15
    0x2095085: je     20950c1
    0x2095087: nop    WORD PTR [rax+rax*1+0x0]
    0x2095090: mov    rdi,r14
    0x2095093: call   1e99ba0 <eastl::vector<GameCore::AI::DiplomaticTransition, eastl::allocator>::push_back()@plt>
    0x2095098: mov    rdi,r14
    0x209509b: call   1ea7550 <eastl::vector<GameCore::AI::DiplomaticTransition, eastl::allocator>::back()@plt>
    0x20950a0: mov    rbp,rax
    0x20950a3: mov    rdi,QWORD PTR [rbx]
    0x20950a6: call   1e0bcc0 <GameCore::Definition::DiplomaticStateTransition::GetCollectionIndex() const@plt>
    0x20950ab: mov    rdi,rbp
    0x20950ae: mov    esi,eax
    0x20950b0: mov    rdx,r12
    0x20950b3: call   1f62230 <GameCore::AI::DiplomaticTransition::Initialize(int, eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator> const&)@plt>
    0x20950b8: add    rbx,0x8
    0x20950bc: cmp    r15,rbx
    0x20950bf: jne    2095090
    0x20950c1: call   1e37ab0 <GameCore::Context::Globals::GetConfiguration()@plt>
    0x20950c6: mov    r12,QWORD PTR [rsp+0x18]
    0x20950cb: mov    esi,DWORD PTR [r12+0xc0]
    0x20950d3: mov    rdi,rax
    0x20950d6: call   1f72ff0 <GameCore::Configuration::Game::Instance::GetPlayerConfiguration(unsigned int) const@plt>
    0x20950db: mov    rdi,rax
    0x20950de: call   1fb9160 <GameCore::Configuration::Player::Instance::GetCivilizationLevelTypeID() const@plt>
    0x20950e3: mov    r15d,eax
    0x20950e6: call   1e37ab0 <GameCore::Context::Globals::GetConfiguration()@plt>
    0x20950eb: mov    esi,DWORD PTR [r12]
    0x20950ef: mov    rdi,rax
    0x20950f2: call   1f72ff0 <GameCore::Configuration::Game::Instance::GetPlayerConfiguration(unsigned int) const@plt>
    0x20950f7: mov    rdi,rax
    0x20950fa: call   1fb9160 <GameCore::Configuration::Player::Instance::GetCivilizationLevelTypeID() const@plt>
    0x20950ff: mov    r14d,eax
    0x2095102: call   1f83020 <GameCore::Definitions::GetDiplomaticTriggeredTransitionDefinitions()@plt>
    0x2095107: mov    rbp,rax
    0x209510a: mov    rdi,rbp
    0x209510d: call   1ec3500 <GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticTriggeredTransition>::begin() const@plt>
    0x2095112: mov    rbx,rax
    0x2095115: mov    rdi,rbp
    0x2095118: call   1e61dd0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticTriggeredTransition>::end() const@plt>
    0x209511d: mov    rbp,rax
    0x2095120: cmp    rbx,rbp
    0x2095123: je     20951cd
    0x2095129: mov    r13,QWORD PTR [rsp+0x20]
    0x209512e: xchg   ax,ax
    0x2095130: mov    rdi,QWORD PTR [rbx]
    0x2095133: call   1f650d0 <GameCore::Definition::DiplomaticTriggeredTransition::GetCivLevelReference() const@plt>
    0x2095138: mov    rdi,rax
    0x209513b: call   1e16500 <GameCore::Definition::CivilizationLevel::GetCivilizationLevelTypeHash() const@plt>
    0x2095140: cmp    eax,r15d
    0x2095143: jne    20951c0
    0x2095145: mov    rdi,QWORD PTR [rbx]
    0x2095148: call   1ebc480 <GameCore::Definition::DiplomaticTriggeredTransition::GetOpponentCivLevelReference() const@plt>
    0x209514d: mov    rdi,rax
    0x2095150: call   1e16500 <GameCore::Definition::CivilizationLevel::GetCivilizationLevelTypeHash() const@plt>
    0x2095155: cmp    eax,r14d
    0x2095158: jne    20951c0
    0x209515a: mov    rdi,QWORD PTR [rbx]
    0x209515d: call   1f2b570 <GameCore::Definition::DiplomaticTriggeredTransition::GetTriggerReference() const@plt>
    0x2095162: mov    rdi,rax
    0x2095165: call   1f83510 <GameCore::Definition::DiplomaticTrigger::GetRequiredStateCollection() const@plt>
    0x209516a: mov    rdi,rax
    0x209516d: call   1ebd490 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticState>::GetCount() const@plt>
    0x2095172: test   eax,eax
    0x2095174: je     2095197
    0x2095176: mov    rdi,QWORD PTR [rbx]
    0x2095179: call   1f2b570 <GameCore::Definition::DiplomaticTriggeredTransition::GetTriggerReference() const@plt>
    0x209517e: mov    rdi,rax
    0x2095181: call   1f83510 <GameCore::Definition::DiplomaticTrigger::GetRequiredStateCollection() const@plt>
    0x2095186: mov    rdi,rax
    0x2095189: mov    rsi,QWORD PTR [rsp+0x10]
    0x209518e: call   1f019d0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticState>::Contains(GameCore::Definition::DiplomaticState const*) const@plt>
    0x2095193: test   al,al
    0x2095195: je     20951c0
    0x2095197: mov    rdi,r13
    0x209519a: call   1e735f0 <eastl::vector<GameCore::AI::TriggeredTransition, eastl::allocator>::push_back()@plt>
    0x209519f: mov    rdi,r13
    0x20951a2: call   1f3a220 <eastl::vector<GameCore::AI::TriggeredTransition, eastl::allocator>::back()@plt>
    0x20951a7: mov    rsi,QWORD PTR [rbx]
    0x20951aa: mov    rdi,rax
    0x20951ad: call   1e424d0 <GameCore::AI::TriggeredTransition::Initialize(GameCore::Definition::DiplomaticTriggeredTransition const*)@plt>
    0x20951b2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20951c0: add    rbx,0x8
    0x20951c4: cmp    rbp,rbx
    0x20951c7: jne    2095130
    0x20951cd: cmp    BYTE PTR [r12+0x18],0x0
    0x20951d3: mov    eax,DWORD PTR [rsp+0x4]
    0x20951d7: je     2095212
    0x20951d9: test   al,al
    0x20951db: jne    2095212
    0x20951dd: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x20951e2: mov    esi,DWORD PTR [r12+0xc0]
    0x20951ea: mov    rdi,rax
    0x20951ed: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x20951f2: mov    rdi,rax
    0x20951f5: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x20951fa: lea    rdi,[rax+0x2a0]
    0x2095201: mov    esi,DWORD PTR [r12]
    0x2095205: mov    ecx,DWORD PTR [r12+0x10]
    0x209520a: mov    edx,DWORD PTR [rsp]
    0x209520d: call   1f44990 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, int, int), GameCore::Message::SignalBase::CollectorDefault<void> >::Dispatch(GameCore::PlayerTypes, int, int)@plt>
    0x2095212: add    rsp,0x28
    0x2095216: pop    rbx
    0x2095217: pop    r12
    0x2095219: pop    r13
    0x209521b: pop    r14
    0x209521d: pop    r15
    0x209521f: pop    rbp
    0x2095220: ret
    */
    throw "TODO: reconstruct 0x2094e90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::DiplomaticTransition
// XP2 pending 0x20985c0
GameCore::AI::DiplomaticTransition & GameCore::AI::DiplomaticTransition::operator=(const GameCore::AI::DiplomaticTransition &) {
    /* XP2 assembly
    0x20985c0: push   r14
    0x20985c2: push   rbx
    0x20985c3: push   rax
    0x20985c4: mov    rbx,rsi
    0x20985c7: mov    r14,rdi
    0x20985ca: mov    eax,DWORD PTR [rbx+0x8]
    0x20985cd: mov    DWORD PTR [r14+0x8],eax
    0x20985d1: mov    rax,QWORD PTR [rbx]
    0x20985d4: mov    QWORD PTR [r14],rax
    0x20985d7: lea    rdi,[r14+0xc]
    0x20985db: lea    rsi,[rbx+0xc]
    0x20985df: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x20985e4: mov    eax,DWORD PTR [rbx+0x10]
    0x20985e7: mov    DWORD PTR [r14+0x10],eax
    0x20985eb: lea    rdi,[r14+0x18]
    0x20985ef: lea    rsi,[rbx+0x18]
    0x20985f3: call   1ec8340 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x20985f8: movups xmm0,XMMWORD PTR [rbx+0x20]
    0x20985fc: movups xmm1,XMMWORD PTR [rbx+0x30]
    0x2098600: movups XMMWORD PTR [r14+0x20],xmm0
    0x2098605: movups XMMWORD PTR [r14+0x30],xmm1
    0x209860a: mov    rax,QWORD PTR [rbx+0x3d]
    0x209860e: mov    QWORD PTR [r14+0x3d],rax
    0x2098612: lea    rdi,[r14+0x48]
    0x2098616: lea    rsi,[rbx+0x48]
    0x209861a: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x209861f: movups xmm0,XMMWORD PTR [rbx+0x4c]
    0x2098623: movups xmm1,XMMWORD PTR [rbx+0x58]
    0x2098627: movups XMMWORD PTR [r14+0x4c],xmm0
    0x209862c: movups XMMWORD PTR [r14+0x58],xmm1
    0x2098631: lea    rdi,[r14+0x68]
    0x2098635: lea    rsi,[rbx+0x68]
    0x2098639: call   1f0d790 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::operator=(eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator> const&)@plt>
    0x209863e: lea    rdi,[r14+0x88]
    0x2098645: lea    rsi,[rbx+0x88]
    0x209864c: call   1f0d790 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::operator=(eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator> const&)@plt>
    0x2098651: lea    rdi,[r14+0xa8]
    0x2098658: add    rbx,0xa8
    0x209865f: mov    rsi,rbx
    0x2098662: call   1f0d790 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::operator=(eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator> const&)@plt>
    0x2098667: mov    rax,r14
    0x209866a: add    rsp,0x8
    0x209866e: pop    rbx
    0x209866f: pop    r14
    0x2098671: ret
    */
    throw "TODO: reconstruct 0x20985c0";
}
// XP2 pending 0x2098770
GameCore::AI::DiplomaticTransition::DiplomaticTransition(const GameCore::AI::DiplomaticTransition &) {
    /* XP2 assembly
    0x2098770: push   r15
    0x2098772: push   r14
    0x2098774: push   r13
    0x2098776: push   r12
    0x2098778: push   rbx
    0x2098779: mov    r15,rsi
    0x209877c: mov    rbx,rdi
    0x209877f: mov    eax,DWORD PTR [r15+0x8]
    0x2098783: mov    DWORD PTR [rbx+0x8],eax
    0x2098786: mov    rax,QWORD PTR [r15]
    0x2098789: mov    QWORD PTR [rbx],rax
    0x209878c: lea    rdi,[rbx+0xc]
    0x2098790: lea    rsi,[r15+0xc]
    0x2098794: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2098799: mov    eax,DWORD PTR [r15+0x10]
    0x209879d: mov    DWORD PTR [rbx+0x10],eax
    0x20987a0: lea    r14,[rbx+0x18]
    0x20987a4: lea    rsi,[r15+0x18]
    0x20987a8: mov    rdi,r14
    0x20987ab: call   1f8f2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x20987b0: mov    rax,QWORD PTR [r15+0x3d]
    0x20987b4: mov    QWORD PTR [rbx+0x3d],rax
    0x20987b8: movups xmm0,XMMWORD PTR [r15+0x20]
    0x20987bd: movups xmm1,XMMWORD PTR [r15+0x30]
    0x20987c2: movups XMMWORD PTR [rbx+0x30],xmm1
    0x20987c6: movups XMMWORD PTR [rbx+0x20],xmm0
    0x20987ca: lea    rdi,[rbx+0x48]
    0x20987ce: lea    rsi,[r15+0x48]
    0x20987d2: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20987d7: movups xmm0,XMMWORD PTR [r15+0x4c]
    0x20987dc: movups xmm1,XMMWORD PTR [r15+0x58]
    0x20987e1: movups XMMWORD PTR [rbx+0x58],xmm1
    0x20987e5: movups XMMWORD PTR [rbx+0x4c],xmm0
    0x20987e9: lea    r12,[rbx+0x68]
    0x20987ed: lea    rsi,[r15+0x68]
    0x20987f1: mov    rdi,r12
    0x20987f4: call   1f035c0 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::vector(eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator> const&)@plt>
    0x20987f9: lea    r13,[rbx+0x88]
    0x2098800: lea    rsi,[r15+0x88]
    0x2098807: mov    rdi,r13
    0x209880a: call   1f035c0 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::vector(eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator> const&)@plt>
    0x209880f: add    rbx,0xa8
    0x2098816: add    r15,0xa8
    0x209881d: mov    rdi,rbx
    0x2098820: mov    rsi,r15
    0x2098823: call   1f035c0 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::vector(eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator> const&)@plt>
    0x2098828: pop    rbx
    0x2098829: pop    r12
    0x209882b: pop    r13
    0x209882d: pop    r14
    0x209882f: pop    r15
    0x2098831: ret
    0x2098832: mov    rbx,rax
    0x2098835: mov    rdi,r13
    0x2098838: call   1e5fd90 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::~vector()@plt>
    0x209883d: jmp    2098842
    0x209883f: mov    rbx,rax
    0x2098842: mov    rdi,r12
    0x2098845: call   1e5fd90 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::~vector()@plt>
    0x209884a: jmp    209884f
    0x209884c: mov    rbx,rax
    0x209884f: mov    rdi,r14
    0x2098852: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2098857: mov    rdi,rbx
    0x209885a: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2098770";
}
// XP2 pending 0x2095400
GameCore::AI::DiplomaticTransition::DiplomaticTransition() {
    /* XP2 assembly
    0x2095400: push   r15
    0x2095402: push   r14
    0x2095404: push   r12
    0x2095406: push   rbx
    0x2095407: push   rax
    0x2095408: mov    rbx,rdi
    0x209540b: mov    QWORD PTR [rbx],0x0
    0x2095412: mov    DWORD PTR [rbx+0x8],0xffffffff
    0x2095419: lea    rdi,[rbx+0xc]
    0x209541d: xor    esi,esi
    0x209541f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2095424: mov    DWORD PTR [rbx+0x10],0xffffffff
    0x209542b: lea    r14,[rbx+0x18]
    0x209542f: mov    rdi,r14
    0x2095432: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2095437: mov    DWORD PTR [rbx+0x20],0xffffffff
    0x209543e: mov    BYTE PTR [rbx+0x24],0x0
    0x2095442: mov    DWORD PTR [rbx+0x28],0xffffffff
    0x2095449: mov    BYTE PTR [rbx+0x2c],0x0
    0x209544d: mov    DWORD PTR [rbx+0x30],0xffffffff
    0x2095454: mov    BYTE PTR [rbx+0x34],0x0
    0x2095458: mov    DWORD PTR [rbx+0x38],0xffffffff
    0x209545f: mov    BYTE PTR [rbx+0x3c],0x0
    0x2095463: mov    DWORD PTR [rbx+0x40],0xffffffff
    0x209546a: mov    BYTE PTR [rbx+0x44],0x0
    0x209546e: lea    rdi,[rbx+0x48]
    0x2095472: xor    esi,esi
    0x2095474: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2095479: mov    DWORD PTR [rbx+0x4c],0xffffffff
    0x2095480: lea    r15,[rbx+0x68]
    0x2095484: xorps  xmm0,xmm0
    0x2095487: movups XMMWORD PTR [rbx+0x58],xmm0
    0x209548b: mov    rdi,r15
    0x209548e: call   1f3bbf0 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::vector()@plt>
    0x2095493: lea    r12,[rbx+0x88]
    0x209549a: mov    rdi,r12
    0x209549d: call   1f3bbf0 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::vector()@plt>
    0x20954a2: add    rbx,0xa8
    0x20954a9: mov    rdi,rbx
    0x20954ac: call   1f3bbf0 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::vector()@plt>
    0x20954b1: add    rsp,0x8
    0x20954b5: pop    rbx
    0x20954b6: pop    r12
    0x20954b8: pop    r14
    0x20954ba: pop    r15
    0x20954bc: ret
    0x20954bd: mov    rbx,rax
    0x20954c0: mov    rdi,r12
    0x20954c3: call   1e5fd90 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::~vector()@plt>
    0x20954c8: jmp    20954cd
    0x20954ca: mov    rbx,rax
    0x20954cd: mov    rdi,r15
    0x20954d0: call   1e5fd90 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::~vector()@plt>
    0x20954d5: jmp    20954da
    0x20954d7: mov    rbx,rax
    0x20954da: mov    rdi,r14
    0x20954dd: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x20954e2: mov    rdi,rbx
    0x20954e5: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2095400";
}
// XP2 pending 0x20954f0
GameCore::AI::DiplomaticTransition::~DiplomaticTransition() {
    /* XP2 assembly
    0x20954f0: push   rbx
    0x20954f1: mov    rbx,rdi
    0x20954f4: lea    rdi,[rbx+0xa8]
    0x20954fb: call   1e5fd90 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::~vector()@plt>
    0x2095500: lea    rdi,[rbx+0x88]
    0x2095507: call   1e5fd90 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::~vector()@plt>
    0x209550c: lea    rdi,[rbx+0x68]
    0x2095510: call   1e5fd90 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::~vector()@plt>
    0x2095515: add    rbx,0x18
    0x2095519: mov    rdi,rbx
    0x209551c: pop    rbx
    0x209551d: jmp    1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    */
    throw "TODO: reconstruct 0x20954f0";
}
// XP2 pending 0x2095530
void GameCore::AI::DiplomaticTransition::Initialize(int transitionIndex, const GameCore::AI::ActionList & actions) {
    /* XP2 assembly
    0x2095530: push   rbp
    0x2095531: push   r15
    0x2095533: push   r14
    0x2095535: push   r13
    0x2095537: push   r12
    0x2095539: push   rbx
    0x209553a: sub    rsp,0x38
    0x209553e: mov    rbp,rdx
    0x2095541: mov    ebx,esi
    0x2095543: mov    r15,rdi
    0x2095546: call   1f800c0 <GameCore::Definitions::GetDiplomaticStateTransitionDefinitions()@plt>
    0x209554b: mov    rdi,rax
    0x209554e: mov    esi,ebx
    0x2095550: call   1e04e30 <GameCore::Definition::DefinitionCollection<GameCore::Definition::DiplomaticStateTransition>::At(unsigned int) const@plt>
    0x2095555: mov    r12,rax
    0x2095558: mov    DWORD PTR [r15+0x10],ebx
    0x209555c: mov    rdi,r12
    0x209555f: call   1f0df00 <GameCore::Definition::DiplomaticStateTransition::GetTransitionState() const@plt>
    0x2095564: lea    rdi,[r15+0x18]
    0x2095568: mov    rsi,rax
    0x209556b: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2095570: mov    rdi,r12
    0x2095573: call   1ec11b0 <GameCore::Definition::DiplomaticStateTransition::GetTransitionStateReference() const@plt>
    0x2095578: mov    rdi,rax
    0x209557b: call   1ec8b40 <GameCore::Definition::DiplomaticState::GetCollectionIndex() const@plt>
    0x2095580: mov    DWORD PTR [r15+0x20],eax
    0x2095584: lea    rbx,[rsp+0x10]
    0x2095589: mov    rdi,rbx
    0x209558c: mov    rsi,r12
    0x209558f: call   1f5e1d0 <GameCore::Definition::DiplomaticStateTransition::GetRequireTransitionMax() const@plt>
    0x2095594: mov    rdi,rbx
    0x2095597: call   1fac600 <GameCore::Optional<int>::IsValid() const@plt>
    0x209559c: mov    BYTE PTR [r15+0x2c],al
    0x20955a0: test   al,al
    0x20955a2: je     20955c2
    0x20955a4: lea    rbx,[rsp+0x10]
    0x20955a9: mov    rdi,rbx
    0x20955ac: mov    rsi,r12
    0x20955af: call   1f5e1d0 <GameCore::Definition::DiplomaticStateTransition::GetRequireTransitionMax() const@plt>
    0x20955b4: mov    rdi,rbx
    0x20955b7: call   1eed380 <GameCore::Optional<int>::Get()@plt>
    0x20955bc: mov    eax,DWORD PTR [rax]
    0x20955be: mov    DWORD PTR [r15+0x30],eax
    0x20955c2: lea    rbx,[rsp+0x10]
    0x20955c7: mov    rdi,rbx
    0x20955ca: mov    rsi,r12
    0x20955cd: call   1e07e00 <GameCore::Definition::DiplomaticStateTransition::GetRequireTransitionMin() const@plt>
    0x20955d2: mov    rdi,rbx
    0x20955d5: call   1fac600 <GameCore::Optional<int>::IsValid() const@plt>
    0x20955da: mov    BYTE PTR [r15+0x24],al
    0x20955de: test   al,al
    0x20955e0: je     2095600
    0x20955e2: lea    rbx,[rsp+0x10]
    0x20955e7: mov    rdi,rbx
    0x20955ea: mov    rsi,r12
    0x20955ed: call   1e07e00 <GameCore::Definition::DiplomaticStateTransition::GetRequireTransitionMin() const@plt>
    0x20955f2: mov    rdi,rbx
    0x20955f5: call   1eed380 <GameCore::Optional<int>::Get()@plt>
    0x20955fa: mov    eax,DWORD PTR [rax]
    0x20955fc: mov    DWORD PTR [r15+0x28],eax
    0x2095600: lea    rbx,[rsp+0x10]
    0x2095605: mov    rdi,rbx
    0x2095608: mov    rsi,r12
    0x209560b: call   1e96a50 <GameCore::Definition::DiplomaticStateTransition::GetAllowTransitionMax() const@plt>
    0x2095610: mov    rdi,rbx
    0x2095613: call   1fac600 <GameCore::Optional<int>::IsValid() const@plt>
    0x2095618: mov    BYTE PTR [r15+0x3c],al
    0x209561c: test   al,al
    0x209561e: je     209563e
    0x2095620: lea    rbx,[rsp+0x10]
    0x2095625: mov    rdi,rbx
    0x2095628: mov    rsi,r12
    0x209562b: call   1e96a50 <GameCore::Definition::DiplomaticStateTransition::GetAllowTransitionMax() const@plt>
    0x2095630: mov    rdi,rbx
    0x2095633: call   1eed380 <GameCore::Optional<int>::Get()@plt>
    0x2095638: mov    eax,DWORD PTR [rax]
    0x209563a: mov    DWORD PTR [r15+0x40],eax
    0x209563e: lea    rbx,[rsp+0x10]
    0x2095643: mov    rdi,rbx
    0x2095646: mov    rsi,r12
    0x2095649: call   1e3fae0 <GameCore::Definition::DiplomaticStateTransition::GetAllowTransitionMin() const@plt>
    0x209564e: mov    rdi,rbx
    0x2095651: call   1fac600 <GameCore::Optional<int>::IsValid() const@plt>
    0x2095656: mov    BYTE PTR [r15+0x34],al
    0x209565a: test   al,al
    0x209565c: je     209567c
    0x209565e: lea    rbx,[rsp+0x10]
    0x2095663: mov    rdi,rbx
    0x2095666: mov    rsi,r12
    0x2095669: call   1e3fae0 <GameCore::Definition::DiplomaticStateTransition::GetAllowTransitionMin() const@plt>
    0x209566e: mov    rdi,rbx
    0x2095671: call   1eed380 <GameCore::Optional<int>::Get()@plt>
    0x2095676: mov    eax,DWORD PTR [rax]
    0x2095678: mov    DWORD PTR [r15+0x38],eax
    0x209567c: mov    rdi,r12
    0x209567f: call   1e4e8d0 <GameCore::Definition::DiplomaticStateTransition::GetThrottleTurns() const@plt>
    0x2095684: mov    DWORD PTR [r15+0x4c],eax
    0x2095688: mov    DWORD PTR [r15+0x50],0xffffffff
    0x2095690: mov    rdi,r12
    0x2095693: call   1e69890 <GameCore::Definition::DiplomaticStateTransition::GetAllowTransitionCheck() const@plt>
    0x2095698: test   rax,rax
    0x209569b: je     20956a9
    0x209569d: mov    rdi,r12
    0x20956a0: call   1e1b420 <GameCore::Definition::DiplomaticStateTransition::GetAllowTransitionCheckHash() const@plt>
    0x20956a5: mov    DWORD PTR [r15+0x50],eax
    0x20956a9: mov    QWORD PTR [rsp+0x30],rbp
    0x20956ae: mov    DWORD PTR [r15+0x54],0xffffffff
    0x20956b6: mov    rdi,r12
    0x20956b9: call   1efafd0 <GameCore::Definition::DiplomaticStateTransition::GetOnTransitionAction() const@plt>
    0x20956be: test   rax,rax
    0x20956c1: je     20956cf
    0x20956c3: mov    rdi,r12
    0x20956c6: call   1ea2be0 <GameCore::Definition::DiplomaticStateTransition::GetOnTransitionActionHash() const@plt>
    0x20956cb: mov    DWORD PTR [r15+0x54],eax
    0x20956cf: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x20956d4: mov    rdi,rax
    0x20956d7: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x20956dc: mov    rdi,rax
    0x20956df: call   1f69d00 <GameCore::AI::GlobalAi::GetDiplomaticSupport() const@plt>
    0x20956e4: mov    rdi,rax
    0x20956e7: mov    rsi,r15
    0x20956ea: call   1f33120 <GameCore::AI::DiplomaticSupport::SetupFunctions(GameCore::AI::DiplomaticTransition&) const@plt>
    0x20956ef: lea    rdi,[rsp+0x10]
    0x20956f4: call   1f3bbf0 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::vector()@plt>
    0x20956f9: mov    rdi,r12
    0x20956fc: call   1ec11b0 <GameCore::Definition::DiplomaticStateTransition::GetTransitionStateReference() const@plt>
    0x2095701: mov    rdi,rax
    0x2095704: call   1e14e50 <GameCore::Definition::DiplomaticState::GetValidActions() const@plt>
    0x2095709: mov    rbp,rax
    0x209570c: mov    rdi,rbp
    0x209570f: call   1fb0c10 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticStateAction>::begin() const@plt>
    0x2095714: mov    rbx,rax
    0x2095717: mov    rdi,rbp
    0x209571a: call   1f03860 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticStateAction>::end() const@plt>
    0x209571f: mov    r13,rax
    0x2095722: cmp    rbx,r13
    0x2095725: je     2095799
    0x2095727: lea    rbp,[rsp+0x10]
    0x209572c: lea    r14,[rsp+0x8]
    0x2095731: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2095740: mov    rdi,QWORD PTR [rbx]
    0x2095743: call   1e81080 <GameCore::Definition::DiplomaticStateAction::GetDiplomaticActionReference() const@plt>
    0x2095748: test   rax,rax
    0x209574b: je     2095790
    0x209574d: mov    rdi,QWORD PTR [rbx]
    0x2095750: call   1f58d50 <GameCore::Definition::DiplomaticStateAction::IsAiAllowed() const@plt>
    0x2095755: test   al,al
    0x2095757: je     2095790
    0x2095759: mov    rdi,QWORD PTR [rbx]
    0x209575c: call   1e7dd20 <GameCore::Definition::DiplomaticStateAction::GetTransitionStateReference() const@plt>
    0x2095761: test   rax,rax
    0x2095764: jne    2095790
    0x2095766: mov    rdi,QWORD PTR [rbx]
    0x2095769: call   1e81080 <GameCore::Definition::DiplomaticStateAction::GetDiplomaticActionReference() const@plt>
    0x209576e: mov    rdi,rax
    0x2095771: call   1f55530 <GameCore::Definition::DiplomaticAction::GetCollectionIndex() const@plt>
    0x2095776: mov    DWORD PTR [rsp+0x8],eax
    0x209577a: mov    rdi,rbp
    0x209577d: mov    rsi,r14
    0x2095780: call   1f632e0 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::push_back(GameCore::AI::DiplomaticActions&&)@plt>
    0x2095785: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2095790: add    rbx,0x8
    0x2095794: cmp    r13,rbx
    0x2095797: jne    2095740
    0x2095799: lea    rbx,[rsp+0x10]
    0x209579e: mov    rdi,rbx
    0x20957a1: call   1e37fe0 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::begin()@plt>
    0x20957a6: mov    rbp,rax
    0x20957a9: mov    rdi,rbx
    0x20957ac: call   1e257e0 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::end()@plt>
    0x20957b1: mov    rdi,rbp
    0x20957b4: mov    rsi,rax
    0x20957b7: call   1f84350 <void ASL::StdLib::Sort::sort<GameCore::AI::DiplomaticActions*>(GameCore::AI::DiplomaticActions*, GameCore::AI::DiplomaticActions*)@plt>
    0x20957bc: mov    r13,QWORD PTR [rsp+0x30]
    0x20957c1: lea    r14,[r15+0x68]
    0x20957c5: mov    rdi,r14
    0x20957c8: call   1ec1080 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::clear()@plt>
    0x20957cd: mov    rdi,r12
    0x20957d0: call   1ec11b0 <GameCore::Definition::DiplomaticStateTransition::GetTransitionStateReference() const@plt>
    0x20957d5: mov    rdi,rax
    0x20957d8: call   1f42730 <GameCore::Definition::DiplomaticState::GetTransitionActionCollection() const@plt>
    0x20957dd: mov    rbx,rax
    0x20957e0: mov    rdi,rbx
    0x20957e3: call   1fb0c10 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticStateAction>::begin() const@plt>
    0x20957e8: mov    rbp,rax
    0x20957eb: mov    rdi,rbx
    0x20957ee: call   1f03860 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticStateAction>::end() const@plt>
    0x20957f3: mov    rbx,rax
    0x20957f6: cmp    rbp,rbx
    0x20957f9: je     209582e
    0x20957fb: lea    r12,[rsp+0x8]
    0x2095800: mov    rdi,QWORD PTR [rbp+0x0]
    0x2095804: test   rdi,rdi
    0x2095807: je     2095825
    0x2095809: call   1e81080 <GameCore::Definition::DiplomaticStateAction::GetDiplomaticActionReference() const@plt>
    0x209580e: mov    rdi,rax
    0x2095811: call   1f55530 <GameCore::Definition::DiplomaticAction::GetCollectionIndex() const@plt>
    0x2095816: mov    DWORD PTR [rsp+0x8],eax
    0x209581a: mov    rdi,r14
    0x209581d: mov    rsi,r12
    0x2095820: call   1f632e0 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::push_back(GameCore::AI::DiplomaticActions&&)@plt>
    0x2095825: add    rbp,0x8
    0x2095829: cmp    rbx,rbp
    0x209582c: jne    2095800
    0x209582e: lea    rbx,[r15+0x88]
    0x2095835: mov    rdi,rbx
    0x2095838: call   1ec1080 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::clear()@plt>
    0x209583d: lea    rbp,[rsp+0x10]
    0x2095842: mov    rdi,rbp
    0x2095845: call   1e37fe0 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::begin()@plt>
    0x209584a: mov    r14,rax
    0x209584d: mov    rdi,rbp
    0x2095850: call   1e257e0 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::end()@plt>
    0x2095855: mov    r12,rax
    0x2095858: mov    rdi,r13
    0x209585b: call   1e57dd0 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::begin() const@plt>
    0x2095860: mov    rbp,rax
    0x2095863: mov    rdi,r13
    0x2095866: call   1ebb940 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::end() const@plt>
    0x209586b: lea    r9,[rsp+0x8]
    0x2095870: mov    rdi,r14
    0x2095873: mov    rsi,r12
    0x2095876: mov    rdx,rbp
    0x2095879: mov    rcx,rax
    0x209587c: mov    r8,rbx
    0x209587f: call   1f53ad0 <std::__1::back_insert_iterator<eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator> > std::__1::__set_difference<std::__1::__less<GameCore::AI::DiplomaticActions, GameCore::AI::DiplomaticActions>&, GameCore::AI::DiplomaticActions*, GameCore::AI::DiplomaticActions const*, std::__1::back_insert_iterator<eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator> > >(GameCore::AI::DiplomaticActions*, GameCore::AI::DiplomaticActions*, GameCore::AI::DiplomaticActions const*, GameCore::AI::DiplomaticActions const*, std::__1::back_insert_iterator<eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator> >, std::__1::__less<GameCore::AI::DiplomaticActions, GameCore::AI::DiplomaticActions>&)@plt>
    0x2095884: add    r15,0xa8
    0x209588b: mov    rdi,r15
    0x209588e: call   1ec1080 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::clear()@plt>
    0x2095893: mov    rdi,r13
    0x2095896: call   1e57dd0 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::begin() const@plt>
    0x209589b: mov    r14,rax
    0x209589e: mov    rdi,r13
    0x20958a1: call   1ebb940 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::end() const@plt>
    0x20958a6: mov    rbp,rax
    0x20958a9: lea    r12,[rsp+0x10]
    0x20958ae: mov    rdi,r12
    0x20958b1: call   1e37fe0 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::begin()@plt>
    0x20958b6: mov    rbx,rax
    0x20958b9: mov    rdi,r12
    0x20958bc: call   1e257e0 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::end()@plt>
    0x20958c1: lea    r9,[rsp+0x8]
    0x20958c6: mov    rdi,r14
    0x20958c9: mov    rsi,rbp
    0x20958cc: mov    rdx,rbx
    0x20958cf: mov    rcx,rax
    0x20958d2: mov    r8,r15
    0x20958d5: call   1e29580 <std::__1::back_insert_iterator<eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator> > std::__1::__set_difference<std::__1::__less<GameCore::AI::DiplomaticActions, GameCore::AI::DiplomaticActions>&, GameCore::AI::DiplomaticActions const*, GameCore::AI::DiplomaticActions*, std::__1::back_insert_iterator<eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator> > >(GameCore::AI::DiplomaticActions const*, GameCore::AI::DiplomaticActions const*, GameCore::AI::DiplomaticActions*, GameCore::AI::DiplomaticActions*, std::__1::back_insert_iterator<eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator> >, std::__1::__less<GameCore::AI::DiplomaticActions, GameCore::AI::DiplomaticActions>&)@plt>
    0x20958da: lea    rdi,[rsp+0x10]
    0x20958df: call   1e5fd90 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::~vector()@plt>
    0x20958e4: add    rsp,0x38
    0x20958e8: pop    rbx
    0x20958e9: pop    r12
    0x20958eb: pop    r13
    0x20958ed: pop    r14
    0x20958ef: pop    r15
    0x20958f1: pop    rbp
    0x20958f2: ret
    0x20958f3: jmp    20958f7
    0x20958f5: jmp    20958f7
    0x20958f7: mov    rbx,rax
    0x20958fa: lea    rdi,[rsp+0x10]
    0x20958ff: call   1e5fd90 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::~vector()@plt>
    0x2095904: mov    rdi,rbx
    0x2095907: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2095530";
}
// XP2 pending 0x2095910
void GameCore::AI::DiplomaticTransition::Setup(const GameCore::AI::Diplomatic * ownerDiplomacy, GameCore::PlayerTypes opponent, GameCore::FixedPoint diploScore) {
    /* XP2 assembly
    0x2095910: mov    QWORD PTR [rdi],rsi
    0x2095913: mov    DWORD PTR [rdi+0x8],edx
    0x2095916: add    rdi,0xc
    0x209591a: mov    rsi,rcx
    0x209591d: jmp    1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    */
    throw "TODO: reconstruct 0x2095910";
}
// XP2 pending 0x2095930
void GameCore::AI::DiplomaticTransition::EvaluateTransition() {
    /* XP2 assembly
    0x2095930: push   rbp
    0x2095931: push   r15
    0x2095933: push   r14
    0x2095935: push   r13
    0x2095937: push   r12
    0x2095939: push   rbx
    0x209593a: sub    rsp,0x38
    0x209593e: mov    rbx,rdi
    0x2095941: lea    r13,[rbx+0x48]
    0x2095945: xor    esi,esi
    0x2095947: mov    rdi,r13
    0x209594a: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x209594f: cmp    DWORD PTR [rbx+0x8],0xffffffff
    0x2095953: je     2095ba5
    0x2095959: cmp    BYTE PTR [rbx+0x2c],0x0
    0x209595d: je     2095978
    0x209595f: lea    r14,[rbx+0x44]
    0x2095963: mov    BYTE PTR [rbx+0x44],0x1
    0x2095967: lea    rdi,[rbx+0xc]
    0x209596b: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2095970: cmp    eax,DWORD PTR [rbx+0x30]
    0x2095973: setge  al
    0x2095976: jmp    20959a4
    0x2095978: mov    al,0x1
    0x209597a: cmp    BYTE PTR [rbx+0x24],0x0
    0x209597e: jne    2095988
    0x2095980: cmp    QWORD PTR [rbx+0x58],0x0
    0x2095985: setne  al
    0x2095988: lea    r14,[rbx+0x44]
    0x209598c: mov    BYTE PTR [rbx+0x44],al
    0x209598f: cmp    BYTE PTR [rbx+0x24],0x0
    0x2095993: je     20959a7
    0x2095995: lea    rdi,[rbx+0xc]
    0x2095999: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x209599e: cmp    eax,DWORD PTR [rbx+0x28]
    0x20959a1: setle  al
    0x20959a4: and    BYTE PTR [r14],al
    0x20959a7: cmp    QWORD PTR [rbx+0x58],0x0
    0x20959ac: je     20959e5
    0x20959ae: mov    rdi,QWORD PTR [rbx]
    0x20959b1: call   1f48050 <GameCore::AI::Diplomatic::GetPlayerId() const@plt>
    0x20959b6: mov    edi,eax
    0x20959b8: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x20959bd: mov    rbp,rax
    0x20959c0: mov    edi,DWORD PTR [rbx+0x8]
    0x20959c3: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x20959c8: mov    rdi,QWORD PTR [rbx+0x58]
    0x20959cc: mov    rsi,rbp
    0x20959cf: mov    rdx,rax
    0x20959d2: call   1ee4140 <std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&)>::operator()(GameCore::Player::Instance const&, GameCore::Player::Instance const&) const@plt>
    0x20959d7: and    BYTE PTR [rbx+0x44],al
    0x20959da: xor    al,0x1
    0x20959dc: test   al,al
    0x20959de: je     20959ef
    0x20959e0: jmp    2095ba5
    0x20959e5: xor    eax,eax
    0x20959e7: test   al,al
    0x20959e9: jne    2095ba5
    0x20959ef: mov    al,BYTE PTR [r14]
    0x20959f2: test   al,al
    0x20959f4: jne    2095ba5
    0x20959fa: cmp    BYTE PTR [rbx+0x3c],0x0
    0x20959fe: je     2095a12
    0x2095a00: lea    rdi,[rbx+0xc]
    0x2095a04: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2095a09: cmp    eax,DWORD PTR [rbx+0x40]
    0x2095a0c: jg     2095ba5
    0x2095a12: cmp    BYTE PTR [rbx+0x34],0x0
    0x2095a16: je     2095a2a
    0x2095a18: lea    rdi,[rbx+0xc]
    0x2095a1c: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2095a21: cmp    eax,DWORD PTR [rbx+0x38]
    0x2095a24: jl     2095ba5
    0x2095a2a: lea    r14,[rbx+0x88]
    0x2095a31: mov    rdi,r14
    0x2095a34: call   1e37fe0 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::begin()@plt>
    0x2095a39: mov    rbp,rax
    0x2095a3c: mov    rdi,r14
    0x2095a3f: call   1e257e0 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::end()@plt>
    0x2095a44: mov    r14,rax
    0x2095a47: cmp    rbp,r14
    0x2095a4a: je     2095a9e
    0x2095a4c: lea    r15,[rsp+0x8]
    0x2095a51: lea    r12,[rsp+0x10]
    0x2095a56: cs nop WORD PTR [rax+rax*1+0x0]
    0x2095a60: mov    rsi,QWORD PTR [rbx]
    0x2095a63: mov    edx,DWORD PTR [rbp+0x0]
    0x2095a66: mov    ecx,DWORD PTR [rbx+0x8]
    0x2095a69: mov    rdi,r15
    0x2095a6c: call   1eb2780 <GameCore::AI::Diplomatic::DealValue(GameCore::AI::DiplomaticActions, GameCore::PlayerTypes) const@plt>
    0x2095a71: xor    esi,esi
    0x2095a73: mov    rdi,r12
    0x2095a76: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2095a7b: mov    rdi,r15
    0x2095a7e: mov    rsi,r12
    0x2095a81: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x2095a86: test   al,al
    0x2095a88: je     2095a95
    0x2095a8a: mov    rdi,r13
    0x2095a8d: mov    rsi,r15
    0x2095a90: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x2095a95: add    rbp,0x4
    0x2095a99: cmp    r14,rbp
    0x2095a9c: jne    2095a60
    0x2095a9e: lea    rbp,[rbx+0xa8]
    0x2095aa5: mov    rdi,rbp
    0x2095aa8: call   1e37fe0 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::begin()@plt>
    0x2095aad: mov    r15,rax
    0x2095ab0: mov    rdi,rbp
    0x2095ab3: call   1e257e0 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::end()@plt>
    0x2095ab8: mov    QWORD PTR [rsp+0x28],rax
    0x2095abd: cmp    r15,rax
    0x2095ac0: je     2095ba5
    0x2095ac6: lea    rax,[rbx+0x68]
    0x2095aca: mov    QWORD PTR [rsp+0x18],rax
    0x2095acf: lea    r14,[rsp+0x10]
    0x2095ad4: lea    r12,[rsp+0x30]
    0x2095ad9: mov    QWORD PTR [rsp+0x20],r13
    0x2095ade: xchg   ax,ax
    0x2095ae0: mov    rsi,QWORD PTR [rbx]
    0x2095ae3: mov    edx,DWORD PTR [r15]
    0x2095ae6: mov    ecx,DWORD PTR [rbx+0x8]
    0x2095ae9: lea    rbp,[rsp+0x8]
    0x2095aee: mov    rdi,rbp
    0x2095af1: call   1eb2780 <GameCore::AI::Diplomatic::DealValue(GameCore::AI::DiplomaticActions, GameCore::PlayerTypes) const@plt>
    0x2095af6: xor    esi,esi
    0x2095af8: mov    rdi,r14
    0x2095afb: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2095b00: mov    rdi,rbp
    0x2095b03: mov    rsi,r14
    0x2095b06: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x2095b0b: test   al,al
    0x2095b0d: je     2095b1c
    0x2095b0f: mov    rdi,r13
    0x2095b12: lea    rsi,[rsp+0x8]
    0x2095b17: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x2095b1c: xor    esi,esi
    0x2095b1e: mov    rdi,r14
    0x2095b21: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2095b26: mov    r13,QWORD PTR [rsp+0x18]
    0x2095b2b: mov    rdi,r13
    0x2095b2e: call   1e37fe0 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::begin()@plt>
    0x2095b33: mov    rbp,rax
    0x2095b36: mov    rdi,r13
    0x2095b39: call   1e257e0 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::end()@plt>
    0x2095b3e: mov    r13,rax
    0x2095b41: cmp    rbp,r13
    0x2095b44: je     2095b86
    0x2095b46: cs nop WORD PTR [rax+rax*1+0x0]
    0x2095b50: mov    rsi,QWORD PTR [rbx]
    0x2095b53: mov    edx,DWORD PTR [rbp+0x0]
    0x2095b56: mov    ecx,DWORD PTR [rbx+0x8]
    0x2095b59: mov    rdi,r12
    0x2095b5c: call   1eb2780 <GameCore::AI::Diplomatic::DealValue(GameCore::AI::DiplomaticActions, GameCore::PlayerTypes) const@plt>
    0x2095b61: mov    rdi,r14
    0x2095b64: mov    rsi,r12
    0x2095b67: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x2095b6c: test   al,al
    0x2095b6e: mov    rsi,r14
    0x2095b71: cmovne rsi,r12
    0x2095b75: mov    rdi,r14
    0x2095b78: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2095b7d: add    rbp,0x4
    0x2095b81: cmp    r13,rbp
    0x2095b84: jne    2095b50
    0x2095b86: mov    r13,QWORD PTR [rsp+0x20]
    0x2095b8b: mov    rdi,r13
    0x2095b8e: mov    rsi,r14
    0x2095b91: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x2095b96: add    r15,0x4
    0x2095b9a: cmp    r15,QWORD PTR [rsp+0x28]
    0x2095b9f: jne    2095ae0
    0x2095ba5: add    rsp,0x38
    0x2095ba9: pop    rbx
    0x2095baa: pop    r12
    0x2095bac: pop    r13
    0x2095bae: pop    r14
    0x2095bb0: pop    r15
    0x2095bb2: pop    rbp
    0x2095bb3: ret
    */
    throw "TODO: reconstruct 0x2095930";
}
// XP2 pending 0x2096ee0
bool GameCore::AI::DiplomaticTransition::MustTransition() const {
    /* XP2 assembly
    0x2096ee0: mov    al,BYTE PTR [rdi+0x44]
    0x2096ee3: ret
    */
    throw "TODO: reconstruct 0x2096ee0";
}
// XP2 pending 0x2096f00
bool GameCore::AI::DiplomaticTransition::WantsTransition() const {
    /* XP2 assembly
    0x2096f00: push   r14
    0x2096f02: push   rbx
    0x2096f03: push   rax
    0x2096f04: mov    rbx,rdi
    0x2096f07: add    rbx,0x48
    0x2096f0b: mov    r14,rsp
    0x2096f0e: xor    esi,esi
    0x2096f10: mov    rdi,r14
    0x2096f13: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2096f18: mov    rdi,rbx
    0x2096f1b: mov    rsi,r14
    0x2096f1e: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x2096f23: add    rsp,0x8
    0x2096f27: pop    rbx
    0x2096f28: pop    r14
    0x2096f2a: ret
    */
    throw "TODO: reconstruct 0x2096f00";
}
// XP2 pending 0x2096f70
GameCore::FixedPoint GameCore::AI::DiplomaticTransition::TransitionScore() const {
    /* XP2 assembly
    0x2096f70: push   rbx
    0x2096f71: mov    rbx,rdi
    0x2096f74: add    rsi,0x48
    0x2096f78: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2096f7d: mov    rax,rbx
    0x2096f80: pop    rbx
    0x2096f81: ret
    */
    throw "TODO: reconstruct 0x2096f70";
}
// XP2 pending 0x2096f60
int GameCore::AI::DiplomaticTransition::GetTransitionIndex() const {
    /* XP2 assembly
    0x2096f60: mov    eax,DWORD PTR [rdi+0x10]
    0x2096f63: ret
    */
    throw "TODO: reconstruct 0x2096f60";
}
// XP2 pending 0x2096ef0
int GameCore::AI::DiplomaticTransition::GetStateIndex() const {
    /* XP2 assembly
    0x2096ef0: mov    eax,DWORD PTR [rdi+0x20]
    0x2096ef3: ret
    */
    throw "TODO: reconstruct 0x2096ef0";
}
// XP2 pending 0x2095bc0
bool GameCore::AI::DiplomaticTransition::RunTransitionScript() {
    /* XP2 assembly
    0x2095bc0: push   r15
    0x2095bc2: push   r14
    0x2095bc4: push   rbx
    0x2095bc5: mov    rbx,rdi
    0x2095bc8: mov    rdi,QWORD PTR [rbx]
    0x2095bcb: test   rdi,rdi
    0x2095bce: je     2095bfd
    0x2095bd0: call   1f48050 <GameCore::AI::Diplomatic::GetPlayerId() const@plt>
    0x2095bd5: mov    edi,eax
    0x2095bd7: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2095bdc: mov    r14,rax
    0x2095bdf: mov    edi,DWORD PTR [rbx+0x8]
    0x2095be2: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2095be7: mov    r15,rax
    0x2095bea: cmp    QWORD PTR [rbx+0x60],0x0
    0x2095bef: je     2095c01
    0x2095bf1: mov    rdi,r14
    0x2095bf4: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x2095bf9: test   al,al
    0x2095bfb: je     2095c09
    0x2095bfd: xor    eax,eax
    0x2095bff: jmp    2095c03
    0x2095c01: mov    al,0x1
    0x2095c03: pop    rbx
    0x2095c04: pop    r14
    0x2095c06: pop    r15
    0x2095c08: ret
    0x2095c09: mov    rdi,QWORD PTR [rbx+0x60]
    0x2095c0d: mov    rsi,r14
    0x2095c10: mov    rdx,r15
    0x2095c13: pop    rbx
    0x2095c14: pop    r14
    0x2095c16: pop    r15
    0x2095c18: jmp    1e95e90 <std::__1::function<bool (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::operator()(GameCore::Player::Instance&, GameCore::Player::Instance const&) const@plt>
    */
    throw "TODO: reconstruct 0x2095bc0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::StateVector
// XP2 pending 0x2076640
GameCore::AI::StateVector::~StateVector() {
    /* XP2 assembly
    0x2076640: push   rbx
    0x2076641: mov    rbx,rdi
    0x2076644: mov    rax,QWORD PTR [rip+0x1a90cdd]        # 3b07328 <vtable for GameCore::AI::StateVector+0xfc1d8>
    0x207664b: add    rax,0x10
    0x207664f: mov    QWORD PTR [rbx],rax
    0x2076652: lea    rdi,[rbx+0x28]
    0x2076656: call   1ece4d0 <Types::Vector<GameCore::AI::DiplomaticState, Types::LinearAlloc::DefaultInline<GameCore::AI::DiplomaticState, 64u, 1u, 0u> >::~Vector()@plt>
    0x207665b: mov    rdi,rbx
    0x207665e: pop    rbx
    0x207665f: jmp    1e147b0 <Platform::Job::~Job()@plt>
    */
    throw "TODO: reconstruct 0x2076640";
}
// XP2 pending 0x20974c0
GameCore::AI::StateVector::~StateVector() {
    /* XP2 assembly
    0x20974c0: push   rbx
    0x20974c1: mov    rbx,rdi
    0x20974c4: call   1f4b0b0 <GameCore::AI::StateVector::~StateVector()@plt>
    0x20974c9: mov    rdi,rbx
    0x20974cc: pop    rbx
    0x20974cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20974c0";
}
// XP2 pending 0x2076720
GameCore::AI::StateVector & GameCore::AI::StateVector::operator=(GameCore::AI::StateVector &&) {
    /* XP2 assembly
    0x2076720: push   r14
    0x2076722: push   rbx
    0x2076723: push   rax
    0x2076724: mov    r14,rsi
    0x2076727: mov    rbx,rdi
    0x207672a: call   1e8ae10 <Platform::Job::operator=(Platform::Job const&)@plt>
    0x207672f: lea    rdi,[rbx+0x28]
    0x2076733: lea    rsi,[r14+0x28]
    0x2076737: call   1e504e0 <Types::Vector<GameCore::AI::DiplomaticState, Types::LinearAlloc::DefaultInline<GameCore::AI::DiplomaticState, 64u, 1u, 0u> >::operator=(Types::Vector<GameCore::AI::DiplomaticState, Types::LinearAlloc::DefaultInline<GameCore::AI::DiplomaticState, 64u, 1u, 0u> >&&)@plt>
    0x207673c: mov    al,BYTE PTR [r14+0x3250]
    0x2076743: mov    BYTE PTR [rbx+0x3250],al
    0x2076749: mov    rax,rbx
    0x207674c: add    rsp,0x8
    0x2076750: pop    rbx
    0x2076751: pop    r14
    0x2076753: ret
    */
    throw "TODO: reconstruct 0x2076720";
}
// XP2 pending 0x2096650
GameCore::AI::StateVector::StateVector() {
    /* XP2 assembly
    0x2096650: push   r14
    0x2096652: push   rbx
    0x2096653: push   rax
    0x2096654: mov    rbx,rdi
    0x2096657: call   1f4b010 <Platform::Job::Job()@plt>
    0x209665c: mov    rax,QWORD PTR [rip+0x1a70cc5]        # 3b07328 <vtable for GameCore::AI::StateVector+0xfc1d8>
    0x2096663: add    rax,0x10
    0x2096667: mov    QWORD PTR [rbx],rax
    0x209666a: lea    rdi,[rbx+0x28]
    0x209666e: call   1e71e40 <Types::Vector<GameCore::AI::DiplomaticState, Types::LinearAlloc::DefaultInline<GameCore::AI::DiplomaticState, 64u, 1u, 0u> >::Vector()@plt>
    0x2096673: mov    BYTE PTR [rbx+0x3250],0x0
    0x209667a: add    rsp,0x8
    0x209667e: pop    rbx
    0x209667f: pop    r14
    0x2096681: ret
    0x2096682: mov    r14,rax
    0x2096685: mov    rdi,rbx
    0x2096688: call   1e147b0 <Platform::Job::~Job()@plt>
    0x209668d: mov    rdi,r14
    0x2096690: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2096650";
}
// XP2 pending 0x20966a0
void GameCore::AI::StateVector::Initialize(int numPlayers) {
    /* XP2 assembly
    0x20966a0: add    rdi,0x28
    0x20966a4: movsxd rsi,esi
    0x20966a7: jmp    1e5c280 <Types::Vector<GameCore::AI::DiplomaticState, Types::LinearAlloc::DefaultInline<GameCore::AI::DiplomaticState, 64u, 1u, 0u> >::resize(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x20966a0";
}
// XP2 pending 0x206d4b0
void GameCore::AI::StateVector::Uninitialize() {
    /* XP2 assembly
    0x206d4b0: push   rbx
    0x206d4b1: mov    rbx,rdi
    0x206d4b4: lea    rdi,[rbx+0x28]
    0x206d4b8: call   1e30820 <Types::Vector<GameCore::AI::DiplomaticState, Types::LinearAlloc::DefaultInline<GameCore::AI::DiplomaticState, 64u, 1u, 0u> >::clear()@plt>
    0x206d4bd: mov    BYTE PTR [rbx+0x3250],0x0
    0x206d4c4: pop    rbx
    0x206d4c5: ret
    */
    throw "TODO: reconstruct 0x206d4b0";
}
// XP2 pending 0x20966b0
void GameCore::AI::StateVector::Execute(const uint32 nThreadID) {
    /* XP2 assembly
    0x20966b0: push   r15
    0x20966b2: push   r14
    0x20966b4: push   r13
    0x20966b6: push   r12
    0x20966b8: push   rbx
    0x20966b9: mov    r14,rdi
    0x20966bc: lea    rbx,[r14+0x28]
    0x20966c0: mov    rdi,rbx
    0x20966c3: call   1e99fd0 <Types::Vector<GameCore::AI::DiplomaticState, Types::LinearAlloc::DefaultInline<GameCore::AI::DiplomaticState, 64u, 1u, 0u> >::begin()@plt>
    0x20966c8: mov    r12,rax
    0x20966cb: mov    rdi,rbx
    0x20966ce: call   1ee72c0 <Types::Vector<GameCore::AI::DiplomaticState, Types::LinearAlloc::DefaultInline<GameCore::AI::DiplomaticState, 64u, 1u, 0u> >::end()@plt>
    0x20966d3: mov    r15,rax
    0x20966d6: cmp    r12,r15
    0x20966d9: jne    20966ec
    0x20966db: jmp    2096746
    0x20966dd: nop    DWORD PTR [rax]
    0x20966e0: add    r12,0xc8
    0x20966e7: cmp    r12,r15
    0x20966ea: je     2096746
    0x20966ec: mov    rdi,r12
    0x20966ef: call   1e95060 <GameCore::AI::DiplomaticState::IsValid() const@plt>
    0x20966f4: test   al,al
    0x20966f6: je     20966e0
    0x20966f8: cmp    DWORD PTR [r12],0xffffffff
    0x20966fd: je     20966e0
    0x20966ff: mov    r13,r12
    0x2096702: sub    r13,0xffffffffffffff80
    0x2096706: mov    rdi,r13
    0x2096709: call   1e78cb0 <eastl::vector<GameCore::AI::DiplomaticTransition, eastl::allocator>::begin()@plt>
    0x209670e: mov    rbx,rax
    0x2096711: mov    rdi,r13
    0x2096714: call   1fb2130 <eastl::vector<GameCore::AI::DiplomaticTransition, eastl::allocator>::end()@plt>
    0x2096719: mov    r13,rax
    0x209671c: cmp    rbx,r13
    0x209671f: je     20966e0
    0x2096721: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2096730: mov    rdi,rbx
    0x2096733: call   1f50ac0 <GameCore::AI::DiplomaticTransition::EvaluateTransition()@plt>
    0x2096738: add    rbx,0xc8
    0x209673f: cmp    r13,rbx
    0x2096742: jne    2096730
    0x2096744: jmp    20966e0
    0x2096746: mov    BYTE PTR [r14+0x3250],0x1
    0x209674e: pop    rbx
    0x209674f: pop    r12
    0x2096751: pop    r13
    0x2096753: pop    r14
    0x2096755: pop    r15
    0x2096757: ret
    */
    throw "TODO: reconstruct 0x20966b0";
}
// XP2 pending 0x2082590
void GameCore::AI::StateVector::ResetTurn() {
    /* XP2 assembly
    0x2082590: mov    BYTE PTR [rdi+0x3250],0x0
    0x2082597: ret
    */
    throw "TODO: reconstruct 0x2082590";
}
// XP2 pending 0x20953b0
AutoVariableString GameCore::AI::StateVector::toString() const {
    /* XP2 assembly
    0x20953b0: push   r14
    0x20953b2: push   rbx
    0x20953b3: push   rax
    0x20953b4: mov    r14,rsi
    0x20953b7: mov    rbx,rdi
    0x20953ba: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x20953bf: mov    esi,0x80
    0x20953c4: mov    rdi,rbx
    0x20953c7: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x20953cc: add    r14,0x28
    0x20953d0: mov    rdi,rbx
    0x20953d3: mov    rsi,r14
    0x20953d6: call   1e61ee0 <AutoVariableString& operator<< <GameCore::AI::DiplomaticState, Types::LinearAlloc::DefaultInline<GameCore::AI::DiplomaticState, 64u, 1u, 0u> >(AutoVariableString&, Types::Vector<GameCore::AI::DiplomaticState, Types::LinearAlloc::DefaultInline<GameCore::AI::DiplomaticState, 64u, 1u, 0u> > const&)@plt>
    0x20953db: mov    rax,rbx
    0x20953de: add    rsp,0x8
    0x20953e2: pop    rbx
    0x20953e3: pop    r14
    0x20953e5: ret
    0x20953e6: mov    r14,rax
    0x20953e9: mov    rdi,rbx
    0x20953ec: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x20953f1: mov    rdi,r14
    0x20953f4: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20953b0";
}
// XP2 pending 0x206c510
GameCore::AI::StateVector::iterator GameCore::AI::StateVector::begin() {
    /* XP2 assembly
    0x206c510: add    rdi,0x28
    0x206c514: jmp    1e99fd0 <Types::Vector<GameCore::AI::DiplomaticState, Types::LinearAlloc::DefaultInline<GameCore::AI::DiplomaticState, 64u, 1u, 0u> >::begin()@plt>
    */
    throw "TODO: reconstruct 0x206c510";
}
// XP2 pending 0x206c520
GameCore::AI::StateVector::iterator GameCore::AI::StateVector::end() {
    /* XP2 assembly
    0x206c520: add    rdi,0x28
    0x206c524: jmp    1ee72c0 <Types::Vector<GameCore::AI::DiplomaticState, Types::LinearAlloc::DefaultInline<GameCore::AI::DiplomaticState, 64u, 1u, 0u> >::end()@plt>
    */
    throw "TODO: reconstruct 0x206c520";
}
// XP2 pending 0x206d450
GameCore::AI::DiplomaticState & GameCore::AI::StateVector::operator[](int i) {
    /* XP2 assembly
    0x206d450: add    rdi,0x28
    0x206d454: movsxd rsi,esi
    0x206d457: jmp    1e6d4c0 <Types::Vector<GameCore::AI::DiplomaticState, Types::LinearAlloc::DefaultInline<GameCore::AI::DiplomaticState, 64u, 1u, 0u> >::operator[](unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x206d450";
}
// XP2 pending 0x206d930
const GameCore::AI::DiplomaticState & GameCore::AI::StateVector::operator[](int i) const {
    /* XP2 assembly
    0x206d930: add    rdi,0x28
    0x206d934: movsxd rsi,esi
    0x206d937: jmp    1f44d10 <Types::Vector<GameCore::AI::DiplomaticState, Types::LinearAlloc::DefaultInline<GameCore::AI::DiplomaticState, 64u, 1u, 0u> >::operator[](unsigned long) const@plt>
    */
    throw "TODO: reconstruct 0x206d930";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::TriggeredTransition
// XP2 pending 0x2098be0
GameCore::AI::TriggeredTransition::~TriggeredTransition() {
    /* XP2 assembly
    0x2098be0: jmp    1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    */
    throw "TODO: reconstruct 0x2098be0";
}
// XP2 pending 0x2098c60
GameCore::AI::TriggeredTransition & GameCore::AI::TriggeredTransition::operator=(const GameCore::AI::TriggeredTransition &) {
    /* XP2 assembly
    0x2098c60: push   r14
    0x2098c62: push   rbx
    0x2098c63: push   rax
    0x2098c64: mov    r14,rsi
    0x2098c67: mov    rbx,rdi
    0x2098c6a: call   1ec8340 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2098c6f: mov    rax,QWORD PTR [r14+0x8]
    0x2098c73: mov    QWORD PTR [rbx+0x8],rax
    0x2098c77: mov    rax,rbx
    0x2098c7a: add    rsp,0x8
    0x2098c7e: pop    rbx
    0x2098c7f: pop    r14
    0x2098c81: ret
    */
    throw "TODO: reconstruct 0x2098c60";
}
// XP2 pending 0x2098d80
GameCore::AI::TriggeredTransition::TriggeredTransition(const GameCore::AI::TriggeredTransition &) {
    /* XP2 assembly
    0x2098d80: push   r14
    0x2098d82: push   rbx
    0x2098d83: push   rax
    0x2098d84: mov    rbx,rsi
    0x2098d87: mov    r14,rdi
    0x2098d8a: call   1f8f2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2098d8f: mov    rax,QWORD PTR [rbx+0x8]
    0x2098d93: mov    QWORD PTR [r14+0x8],rax
    0x2098d97: add    rsp,0x8
    0x2098d9b: pop    rbx
    0x2098d9c: pop    r14
    0x2098d9e: ret
    */
    throw "TODO: reconstruct 0x2098d80";
}
// XP2 pending 0x209a3a0
GameCore::AI::TriggeredTransition & GameCore::AI::TriggeredTransition::operator=(GameCore::AI::TriggeredTransition &&) {
    /* XP2 assembly
    0x209a3a0: push   r14
    0x209a3a2: push   rbx
    0x209a3a3: push   rax
    0x209a3a4: mov    r14,rsi
    0x209a3a7: mov    rbx,rdi
    0x209a3aa: call   1f72b30 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x209a3af: mov    rax,QWORD PTR [r14+0x8]
    0x209a3b3: mov    QWORD PTR [rbx+0x8],rax
    0x209a3b7: mov    rax,rbx
    0x209a3ba: add    rsp,0x8
    0x209a3be: pop    rbx
    0x209a3bf: pop    r14
    0x209a3c1: ret
    */
    throw "TODO: reconstruct 0x209a3a0";
}
// XP2 pending 0x209a470
GameCore::AI::TriggeredTransition::TriggeredTransition(GameCore::AI::TriggeredTransition &&) {
    /* XP2 assembly
    0x209a470: push   r14
    0x209a472: push   rbx
    0x209a473: push   rax
    0x209a474: mov    rbx,rsi
    0x209a477: mov    r14,rdi
    0x209a47a: call   1ebedb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x209a47f: mov    rax,QWORD PTR [rbx+0x8]
    0x209a483: mov    QWORD PTR [r14+0x8],rax
    0x209a487: add    rsp,0x8
    0x209a48b: pop    rbx
    0x209a48c: pop    r14
    0x209a48e: ret
    */
    throw "TODO: reconstruct 0x209a470";
}
// XP2 pending 0x2095c20
GameCore::AI::TriggeredTransition::TriggeredTransition() {
    /* XP2 assembly
    0x2095c20: push   rbx
    0x2095c21: mov    rbx,rdi
    0x2095c24: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2095c29: mov    QWORD PTR [rbx+0x8],0xffffffffffffffff
    0x2095c31: pop    rbx
    0x2095c32: ret
    */
    throw "TODO: reconstruct 0x2095c20";
}
// XP2 pending 0x2095c40
void GameCore::AI::TriggeredTransition::Initialize(const GameCore::Definition::DiplomaticTriggeredTransition * trigger) {
    /* XP2 assembly
    0x2095c40: push   r14
    0x2095c42: push   rbx
    0x2095c43: push   rax
    0x2095c44: mov    rbx,rsi
    0x2095c47: mov    r14,rdi
    0x2095c4a: mov    rdi,rbx
    0x2095c4d: call   1ebcb40 <GameCore::Definition::DiplomaticTriggeredTransition::GetTransitionState() const@plt>
    0x2095c52: mov    rdi,r14
    0x2095c55: mov    rsi,rax
    0x2095c58: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2095c5d: mov    rdi,rbx
    0x2095c60: call   1e25fa0 <GameCore::Definition::DiplomaticTriggeredTransition::GetTransitionStateReference() const@plt>
    0x2095c65: mov    rdi,rax
    0x2095c68: call   1ec8b40 <GameCore::Definition::DiplomaticState::GetCollectionIndex() const@plt>
    0x2095c6d: mov    DWORD PTR [r14+0x8],eax
    0x2095c71: mov    rdi,rbx
    0x2095c74: call   1f2b570 <GameCore::Definition::DiplomaticTriggeredTransition::GetTriggerReference() const@plt>
    0x2095c79: mov    rdi,rax
    0x2095c7c: call   1e5a940 <GameCore::Definition::DiplomaticTrigger::GetCollectionIndex() const@plt>
    0x2095c81: mov    DWORD PTR [r14+0xc],eax
    0x2095c85: add    rsp,0x8
    0x2095c89: pop    rbx
    0x2095c8a: pop    r14
    0x2095c8c: ret
    */
    throw "TODO: reconstruct 0x2095c40";
}
// XP2 pending 0x2096fc0
int GameCore::AI::TriggeredTransition::Next() const {
    /* XP2 assembly
    0x2096fc0: mov    eax,DWORD PTR [rdi+0x8]
    0x2096fc3: ret
    */
    throw "TODO: reconstruct 0x2096fc0";
}
// XP2 pending 0x2096fb0
GameCore::AI::DiplomaticTriggers GameCore::AI::TriggeredTransition::Trigger() const {
    /* XP2 assembly
    0x2096fb0: mov    eax,DWORD PTR [rdi+0xc]
    0x2096fb3: ret
    */
    throw "TODO: reconstruct 0x2096fb0";
}
#endif // XP2 scaffold
