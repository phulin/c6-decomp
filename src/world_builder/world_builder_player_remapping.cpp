
#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Player::Remapping::Entry
// XP2 pending 0x2d6f000
GameCore::WorldBuilder::Player::Remapping::Entry::~Entry() {
    /* XP2 assembly
    0x2d6f000: push   rbx
    0x2d6f001: mov    rbx,rdi
    0x2d6f004: lea    rdi,[rbx+0x18]
    0x2d6f008: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2d6f00d: lea    rdi,[rbx+0x10]
    0x2d6f011: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2d6f016: add    rbx,0x8
    0x2d6f01a: mov    rdi,rbx
    0x2d6f01d: pop    rbx
    0x2d6f01e: jmp    1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    */
    throw "TODO: reconstruct 0x2d6f000";
}
// XP2 pending 0x2d6f0c0
GameCore::WorldBuilder::Player::Remapping::Entry & GameCore::WorldBuilder::Player::Remapping::Entry::operator=(const GameCore::WorldBuilder::Player::Remapping::Entry &) {
    /* XP2 assembly
    0x2d6f0c0: push   r14
    0x2d6f0c2: push   rbx
    0x2d6f0c3: push   rax
    0x2d6f0c4: mov    rbx,rsi
    0x2d6f0c7: mov    r14,rdi
    0x2d6f0ca: mov    rax,QWORD PTR [rbx]
    0x2d6f0cd: mov    QWORD PTR [r14],rax
    0x2d6f0d0: lea    rdi,[r14+0x8]
    0x2d6f0d4: lea    rsi,[rbx+0x8]
    0x2d6f0d8: call   1ec8340 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2d6f0dd: lea    rdi,[r14+0x10]
    0x2d6f0e1: lea    rsi,[rbx+0x10]
    0x2d6f0e5: call   1ec8340 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2d6f0ea: lea    rdi,[r14+0x18]
    0x2d6f0ee: add    rbx,0x18
    0x2d6f0f2: mov    rsi,rbx
    0x2d6f0f5: call   1ec8340 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2d6f0fa: mov    rax,r14
    0x2d6f0fd: add    rsp,0x8
    0x2d6f101: pop    rbx
    0x2d6f102: pop    r14
    0x2d6f104: ret
    */
    throw "TODO: reconstruct 0x2d6f0c0";
}
// XP2 pending 0x2d6f2f0
GameCore::WorldBuilder::Player::Remapping::Entry::Entry(const GameCore::WorldBuilder::Player::Remapping::Entry &) {
    /* XP2 assembly
    0x2d6f2f0: push   r15
    0x2d6f2f2: push   r14
    0x2d6f2f4: push   r12
    0x2d6f2f6: push   rbx
    0x2d6f2f7: push   rax
    0x2d6f2f8: mov    r12,rsi
    0x2d6f2fb: mov    rbx,rdi
    0x2d6f2fe: mov    rax,QWORD PTR [r12]
    0x2d6f302: mov    QWORD PTR [rbx],rax
    0x2d6f305: lea    r14,[rbx+0x8]
    0x2d6f309: lea    rsi,[r12+0x8]
    0x2d6f30e: mov    rdi,r14
    0x2d6f311: call   1f8f2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2d6f316: lea    r15,[rbx+0x10]
    0x2d6f31a: lea    rsi,[r12+0x10]
    0x2d6f31f: mov    rdi,r15
    0x2d6f322: call   1f8f2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2d6f327: add    rbx,0x18
    0x2d6f32b: add    r12,0x18
    0x2d6f32f: mov    rdi,rbx
    0x2d6f332: mov    rsi,r12
    0x2d6f335: call   1f8f2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2d6f33a: add    rsp,0x8
    0x2d6f33e: pop    rbx
    0x2d6f33f: pop    r12
    0x2d6f341: pop    r14
    0x2d6f343: pop    r15
    0x2d6f345: ret
    0x2d6f346: mov    rbx,rax
    0x2d6f349: mov    rdi,r15
    0x2d6f34c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2d6f351: jmp    2d6f356
    0x2d6f353: mov    rbx,rax
    0x2d6f356: mov    rdi,r14
    0x2d6f359: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2d6f35e: mov    rdi,rbx
    0x2d6f361: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d6f2f0";
}
// XP2 pending 0x2d70b80
GameCore::WorldBuilder::Player::Remapping::Entry::Entry() {
    /* XP2 assembly
    0x2d70b80: push   r15
    0x2d70b82: push   r14
    0x2d70b84: push   rbx
    0x2d70b85: mov    rbx,rdi
    0x2d70b88: lea    r14,[rbx+0x8]
    0x2d70b8c: mov    rdi,r14
    0x2d70b8f: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2d70b94: lea    r15,[rbx+0x10]
    0x2d70b98: mov    rdi,r15
    0x2d70b9b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2d70ba0: add    rbx,0x18
    0x2d70ba4: mov    rdi,rbx
    0x2d70ba7: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2d70bac: pop    rbx
    0x2d70bad: pop    r14
    0x2d70baf: pop    r15
    0x2d70bb1: ret
    0x2d70bb2: mov    rbx,rax
    0x2d70bb5: mov    rdi,r15
    0x2d70bb8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2d70bbd: jmp    2d70bc2
    0x2d70bbf: mov    rbx,rax
    0x2d70bc2: mov    rdi,r14
    0x2d70bc5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2d70bca: mov    rdi,rbx
    0x2d70bcd: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d70b80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Player::Remapping::Manager
// XP2 pending 0x2d6ebf0
void GameCore::WorldBuilder::Player::Remapping::Manager::ClearList() {
    /* XP2 assembly
    0x2d6ebf0: lea    rdi,[rip+0xe99071]        # 3c07c68 <GameCore::WorldBuilder::Player::Remapping::ms_kRemapList>
    0x2d6ebf7: jmp    1f0c6c0 <std::__1::__list_imp<GameCore::WorldBuilder::Player::Remapping::Entry, std::__1::allocator<GameCore::WorldBuilder::Player::Remapping::Entry> >::clear()@plt>
    */
    throw "TODO: reconstruct 0x2d6ebf0";
}
// XP2 pending 0x2d6ec00
void GameCore::WorldBuilder::Player::Remapping::Manager::SetList(const GameCore::WorldBuilder::Player::Remapping::RemapList & kList) {
    /* XP2 assembly
    0x2d6ec00: mov    rax,rdi
    0x2d6ec03: lea    rdi,[rip+0xe9905e]        # 3c07c68 <GameCore::WorldBuilder::Player::Remapping::ms_kRemapList>
    0x2d6ec0a: mov    rsi,rax
    0x2d6ec0d: jmp    1e8c7f0 <GameCore::WorldBuilder::Player::Remapping::RemapList::operator=(GameCore::WorldBuilder::Player::Remapping::RemapList const&)@plt>
    */
    throw "TODO: reconstruct 0x2d6ec00";
}
// XP2 pending 0x2d6ec20
const GameCore::WorldBuilder::Player::Remapping::RemapList & GameCore::WorldBuilder::Player::Remapping::Manager::GetList() {
    /* XP2 assembly
    0x2d6ec20: lea    rax,[rip+0xe99041]        # 3c07c68 <GameCore::WorldBuilder::Player::Remapping::ms_kRemapList>
    0x2d6ec27: ret
    */
    throw "TODO: reconstruct 0x2d6ec20";
}
// XP2 pending 0x2d6ec30
GameCore::WorldBuilder::Player::Remapping::RemapList & GameCore::WorldBuilder::Player::Remapping::Manager::EditList() {
    /* XP2 assembly
    0x2d6ec30: lea    rax,[rip+0xe99031]        # 3c07c68 <GameCore::WorldBuilder::Player::Remapping::ms_kRemapList>
    0x2d6ec37: ret
    */
    throw "TODO: reconstruct 0x2d6ec30";
}
// XP2 pending 0x2d6ec40
const GameCore::WorldBuilder::Player::Remapping::Entry * GameCore::WorldBuilder::Player::Remapping::Manager::FindTarget(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x2d6ec40: mov    eax,edi
    0x2d6ec42: lea    rdi,[rip+0xe9901f]        # 3c07c68 <GameCore::WorldBuilder::Player::Remapping::ms_kRemapList>
    0x2d6ec49: mov    esi,eax
    0x2d6ec4b: jmp    1ea44e0 <GameCore::WorldBuilder::Player::Remapping::RemapList::FindTarget(GameCore::PlayerTypes) const@plt>
    */
    throw "TODO: reconstruct 0x2d6ec40";
}
// XP2 pending 0x2d6ec50
const GameCore::WorldBuilder::Player::Remapping::Entry * GameCore::WorldBuilder::Player::Remapping::Manager::FindSource(uint eWBPlayerID) {
    /* XP2 assembly
    0x2d6ec50: mov    eax,edi
    0x2d6ec52: lea    rdi,[rip+0xe9900f]        # 3c07c68 <GameCore::WorldBuilder::Player::Remapping::ms_kRemapList>
    0x2d6ec59: mov    esi,eax
    0x2d6ec5b: jmp    1e57cf0 <GameCore::WorldBuilder::Player::Remapping::RemapList::FindSource(unsigned int) const@plt>
    */
    throw "TODO: reconstruct 0x2d6ec50";
}
// XP2 pending 0x2d6ec60
bool GameCore::WorldBuilder::Player::Remapping::Manager::ReadFromSerializationDatabase(GameCore::WorldBuilder::IDatabasePtr pkDatabase) {
    /* XP2 assembly
    0x2d6ec60: push   rbp
    0x2d6ec61: push   r15
    0x2d6ec63: push   r14
    0x2d6ec65: push   rbx
    0x2d6ec66: push   rax
    0x2d6ec67: mov    rbx,rdi
    0x2d6ec6a: call   1e66080 <GameCore::WorldBuilder::Player::Remapping::Manager::ClearList()@plt>
    0x2d6ec6f: test   rbx,rbx
    0x2d6ec72: je     2d6eca9
    0x2d6ec74: lea    r14,[rip+0xe98fed]        # 3c07c68 <GameCore::WorldBuilder::Player::Remapping::ms_kRemapList>
    0x2d6ec7b: mov    rdi,rbx
    0x2d6ec7e: mov    rsi,r14
    0x2d6ec81: call   1ee1aa0 <GameCore::WorldBuilder::Player::Serializer::GetRemappingList(Database::IDatabaseConnection1*, GameCore::WorldBuilder::Player::Remapping::RemapList&)@plt>
    0x2d6ec86: mov    ebp,eax
    0x2d6ec88: mov    rdi,rbx
    0x2d6ec8b: mov    rsi,r14
    0x2d6ec8e: call   1fb5120 <GameCore::WorldBuilder::City::Serializer::GetRemappingList(Database::IDatabaseConnection1*, GameCore::WorldBuilder::Player::Remapping::RemapList&)@plt>
    0x2d6ec93: mov    r15d,eax
    0x2d6ec96: and    r15b,bpl
    0x2d6ec99: mov    rdi,rbx
    0x2d6ec9c: mov    rsi,r14
    0x2d6ec9f: call   1e42320 <GameCore::WorldBuilder::Unit::Serializer::GetRemappingList(Database::IDatabaseConnection1*, GameCore::WorldBuilder::Player::Remapping::RemapList&)@plt>
    0x2d6eca4: and    al,r15b
    0x2d6eca7: jmp    2d6ecab
    0x2d6eca9: mov    al,0x1
    0x2d6ecab: add    rsp,0x8
    0x2d6ecaf: pop    rbx
    0x2d6ecb0: pop    r14
    0x2d6ecb2: pop    r15
    0x2d6ecb4: pop    rbp
    0x2d6ecb5: ret
    */
    throw "TODO: reconstruct 0x2d6ec60";
}
// XP2 pending 0x2d6ecc0
bool GameCore::WorldBuilder::Player::Remapping::Manager::ResolveRemapping(const GameCore::Configuration::Game::Instance & kConfig) {
    /* XP2 assembly
    0x2d6ecc0: push   rbp
    0x2d6ecc1: push   r15
    0x2d6ecc3: push   r14
    0x2d6ecc5: push   r13
    0x2d6ecc7: push   r12
    0x2d6ecc9: push   rbx
    0x2d6ecca: sub    rsp,0x28
    0x2d6ecce: call   1f7b210 <GameCore::Configuration::Game::Instance::GetPlayers() const@plt>
    0x2d6ecd3: mov    rbp,rax
    0x2d6ecd6: mov    rdi,rbp
    0x2d6ecd9: call   1eb9e20 <eastl::vector<GameCore::Configuration::Player::Instance, eastl::fixed_vector_allocator<32ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x2d6ecde: mov    rbx,rax
    0x2d6ece1: mov    rdi,rbp
    0x2d6ece4: call   1f649f0 <eastl::vector<GameCore::Configuration::Player::Instance, eastl::fixed_vector_allocator<32ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x2d6ece9: mov    QWORD PTR [rsp+0x10],rax
    0x2d6ecee: cmp    rbx,rax
    0x2d6ecf1: je     2d6ee5c
    0x2d6ecf7: lea    r15,[rip+0xe98f6a]        # 3c07c68 <GameCore::WorldBuilder::Player::Remapping::ms_kRemapList>
    0x2d6ecfe: xchg   ax,ax
    0x2d6ed00: mov    QWORD PTR [rsp+0x8],rbx
    0x2d6ed05: mov    rdi,rbx
    0x2d6ed08: call   1f3fa80 <GameCore::Configuration::Player::Instance::IsParticipant() const@plt>
    0x2d6ed0d: test   al,al
    0x2d6ed0f: je     2d6ee48
    0x2d6ed15: xor    esi,esi
    0x2d6ed17: mov    rbx,QWORD PTR [rsp+0x8]
    0x2d6ed1c: mov    rdi,rbx
    0x2d6ed1f: call   1fb8f28 <GameCore::Configuration::Player::Instance::GetCivilizationTypeName(bool) const@plt>
    0x2d6ed24: mov    QWORD PTR [rsp+0x20],rax
    0x2d6ed29: xor    esi,esi
    0x2d6ed2b: mov    rdi,rbx
    0x2d6ed2e: call   1fb94b8 <GameCore::Configuration::Player::Instance::GetLeaderTypeName(bool) const@plt>
    0x2d6ed33: mov    QWORD PTR [rsp+0x18],rax
    0x2d6ed38: mov    r14,QWORD PTR [rip+0xe98f31]        # 3c07c70 <GameCore::WorldBuilder::Player::Remapping::ms_kRemapList+0x8>
    0x2d6ed3f: cmp    r14,r15
    0x2d6ed42: je     2d6ee48
    0x2d6ed48: xor    eax,eax
    0x2d6ed4a: mov    QWORD PTR [rsp],rax
    0x2d6ed4e: mov    r13,r14
    0x2d6ed51: xor    r12d,r12d
    0x2d6ed54: xor    ebx,ebx
    0x2d6ed56: jmp    2d6edf0
    0x2d6ed5b: add    r14,0x10
    0x2d6ed5f: test   rbx,rbx
    0x2d6ed62: je     2d6ed7b
    0x2d6ed64: test   r12b,0x1
    0x2d6ed68: jne    2d6eda8
    0x2d6ed6a: test   eax,eax
    0x2d6ed6c: jne    2d6eda8
    0x2d6ed6e: test   ebp,ebp
    0x2d6ed70: sete   al
    0x2d6ed73: mov    QWORD PTR [rsp],rax
    0x2d6ed77: mov    al,0x1
    0x2d6ed79: jmp    2d6ed89
    0x2d6ed7b: test   eax,eax
    0x2d6ed7d: sete   al
    0x2d6ed80: test   ebp,ebp
    0x2d6ed82: sete   cl
    0x2d6ed85: mov    QWORD PTR [rsp],rcx
    0x2d6ed89: mov    rbx,r14
    0x2d6ed8c: test   rbx,rbx
    0x2d6ed8f: je     2d6ee28
    0x2d6ed95: mov    ecx,eax
    0x2d6ed97: and    cl,BYTE PTR [rsp]
    0x2d6ed9a: and    cl,0x1
    0x2d6ed9d: je     2d6ee28
    0x2d6eda3: jmp    2d6ee3c
    0x2d6eda8: test   BYTE PTR [rsp],0x1
    0x2d6edac: jne    2d6edde
    0x2d6edae: test   ebp,ebp
    0x2d6edb0: jne    2d6edde
    0x2d6edb2: test   r12b,0x1
    0x2d6edb6: sete   cl
    0x2d6edb9: test   eax,eax
    0x2d6edbb: sete   al
    0x2d6edbe: or     cl,al
    0x2d6edc0: test   cl,cl
    0x2d6edc2: cmovne rbx,r14
    0x2d6edc6: jne    2d6edcb
    0x2d6edc8: mov    eax,r12d
    0x2d6edcb: mov    cl,0x1
    0x2d6edcd: jne    2d6edd3
    0x2d6edcf: mov    rcx,QWORD PTR [rsp]
    0x2d6edd3: mov    QWORD PTR [rsp],rcx
    0x2d6edd7: test   rbx,rbx
    0x2d6edda: jne    2d6ed95
    0x2d6eddc: jmp    2d6ee28
    0x2d6edde: mov    eax,r12d
    0x2d6ede1: test   rbx,rbx
    0x2d6ede4: je     2d6ee28
    0x2d6ede6: jmp    2d6ed95
    0x2d6ede8: nop    DWORD PTR [rax+rax*1+0x0]
    0x2d6edf0: cmp    DWORD PTR [r14+0x10],0xffffffff
    0x2d6edf5: jne    2d6ee25
    0x2d6edf7: lea    rdi,[r14+0x18]
    0x2d6edfb: mov    rsi,QWORD PTR [rsp+0x20]
    0x2d6ee00: call   1e91dd0 <String::Base<(String::Encoding)0>::Compare(char const*) const@plt>
    0x2d6ee05: mov    ebp,eax
    0x2d6ee07: lea    rdi,[r14+0x20]
    0x2d6ee0b: mov    rsi,QWORD PTR [rsp+0x18]
    0x2d6ee10: call   1e91dd0 <String::Base<(String::Encoding)0>::Compare(char const*) const@plt>
    0x2d6ee15: test   ebp,ebp
    0x2d6ee17: je     2d6ed5b
    0x2d6ee1d: test   eax,eax
    0x2d6ee1f: je     2d6ed5b
    0x2d6ee25: mov    eax,r12d
    0x2d6ee28: mov    r13,QWORD PTR [r13+0x8]
    0x2d6ee2c: mov    r14,r13
    0x2d6ee2f: mov    r12d,eax
    0x2d6ee32: cmp    r13,r15
    0x2d6ee35: jne    2d6edf0
    0x2d6ee37: test   rbx,rbx
    0x2d6ee3a: je     2d6ee48
    0x2d6ee3c: mov    rdi,QWORD PTR [rsp+0x8]
    0x2d6ee41: call   1eb38b0 <GameCore::Configuration::Player::Instance::GetID() const@plt>
    0x2d6ee46: mov    DWORD PTR [rbx],eax
    0x2d6ee48: mov    rbx,QWORD PTR [rsp+0x8]
    0x2d6ee4d: add    rbx,0x20
    0x2d6ee51: cmp    rbx,QWORD PTR [rsp+0x10]
    0x2d6ee56: jne    2d6ed00
    0x2d6ee5c: lea    rcx,[rip+0xe98e0d]        # 3c07c70 <GameCore::WorldBuilder::Player::Remapping::ms_kRemapList+0x8>
    0x2d6ee63: lea    rax,[rip+0xe98dfe]        # 3c07c68 <GameCore::WorldBuilder::Player::Remapping::ms_kRemapList>
    0x2d6ee6a: nop    WORD PTR [rax+rax*1+0x0]
    0x2d6ee70: mov    rdx,QWORD PTR [rcx]
    0x2d6ee73: lea    rcx,[rdx+0x8]
    0x2d6ee77: cmp    rdx,rax
    0x2d6ee7a: jne    2d6ee70
    0x2d6ee7c: mov    al,0x1
    0x2d6ee7e: add    rsp,0x28
    0x2d6ee82: pop    rbx
    0x2d6ee83: pop    r12
    0x2d6ee85: pop    r13
    0x2d6ee87: pop    r14
    0x2d6ee89: pop    r15
    0x2d6ee8b: pop    rbp
    0x2d6ee8c: ret
    */
    throw "TODO: reconstruct 0x2d6ecc0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Player::Remapping::RemapList
// XP2 pending 0x2d6eea0
GameCore::WorldBuilder::Player::Remapping::RemapList::RemapList() {
    /* XP2 assembly
    0x2d6eea0: mov    QWORD PTR [rdi],rdi
    0x2d6eea3: mov    QWORD PTR [rdi+0x8],rdi
    0x2d6eea7: mov    QWORD PTR [rdi+0x10],0x0
    0x2d6eeaf: ret
    */
    throw "TODO: reconstruct 0x2d6eea0";
}
// XP2 pending 0x2d6ef60
GameCore::WorldBuilder::Player::Remapping::RemapList & GameCore::WorldBuilder::Player::Remapping::RemapList::operator=(const GameCore::WorldBuilder::Player::Remapping::RemapList &) {
    /* XP2 assembly
    0x2d6ef60: push   rbx
    0x2d6ef61: mov    rax,rsi
    0x2d6ef64: mov    rbx,rdi
    0x2d6ef67: cmp    rbx,rax
    0x2d6ef6a: je     2d6ef7d
    0x2d6ef6c: mov    rsi,QWORD PTR [rax+0x8]
    0x2d6ef70: xor    ecx,ecx
    0x2d6ef72: mov    rdi,rbx
    0x2d6ef75: mov    rdx,rax
    0x2d6ef78: call   1e80180 <void std::__1::list<GameCore::WorldBuilder::Player::Remapping::Entry, std::__1::allocator<GameCore::WorldBuilder::Player::Remapping::Entry> >::assign<std::__1::__list_const_iterator<GameCore::WorldBuilder::Player::Remapping::Entry, void*> >(std::__1::__list_const_iterator<GameCore::WorldBuilder::Player::Remapping::Entry, void*>, std::__1::__list_const_iterator<GameCore::WorldBuilder::Player::Remapping::Entry, void*>, std::__1::enable_if<__is_input_iterator<std::__1::__list_const_iterator<GameCore::WorldBuilder::Player::Remapping::Entry, void*> >::value, void>::type*)@plt>
    0x2d6ef7d: mov    rax,rbx
    0x2d6ef80: pop    rbx
    0x2d6ef81: ret
    */
    throw "TODO: reconstruct 0x2d6ef60";
}
// XP2 pending 0x2d6eaf0
bool GameCore::WorldBuilder::Player::Remapping::RemapList::Add(const GameCore::WorldBuilder::Player::Remapping::Entry & kEntry) {
    /* XP2 assembly
    0x2d6eaf0: push   r14
    0x2d6eaf2: push   rbx
    0x2d6eaf3: push   rax
    0x2d6eaf4: mov    r14,rsi
    0x2d6eaf7: mov    rbx,rdi
    0x2d6eafa: mov    esi,DWORD PTR [r14]
    0x2d6eafd: call   1f76240 <GameCore::WorldBuilder::Player::Remapping::RemapList::RemoveTarget(GameCore::PlayerTypes)@plt>
    0x2d6eb02: mov    esi,DWORD PTR [r14+0x4]
    0x2d6eb06: mov    rdi,rbx
    0x2d6eb09: call   1e920c0 <GameCore::WorldBuilder::Player::Remapping::RemapList::RemoveSource(unsigned int)@plt>
    0x2d6eb0e: mov    rdi,rbx
    0x2d6eb11: mov    rsi,r14
    0x2d6eb14: call   1f41260 <std::__1::list<GameCore::WorldBuilder::Player::Remapping::Entry, std::__1::allocator<GameCore::WorldBuilder::Player::Remapping::Entry> >::push_back(GameCore::WorldBuilder::Player::Remapping::Entry const&)@plt>
    0x2d6eb19: mov    al,0x1
    0x2d6eb1b: add    rsp,0x8
    0x2d6eb1f: pop    rbx
    0x2d6eb20: pop    r14
    0x2d6eb22: ret
    */
    throw "TODO: reconstruct 0x2d6eaf0";
}
// XP2 pending 0x2d6eb30
void GameCore::WorldBuilder::Player::Remapping::RemapList::RemoveTarget(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x2d6eb30: mov    eax,esi
    0x2d6eb32: mov    rsi,QWORD PTR [rdi+0x8]
    0x2d6eb36: cmp    rdi,rsi
    0x2d6eb39: jne    2d6eb49
    0x2d6eb3b: ret
    0x2d6eb3c: nop    DWORD PTR [rax+0x0]
    0x2d6eb40: mov    rsi,QWORD PTR [rsi+0x8]
    0x2d6eb44: cmp    rdi,rsi
    0x2d6eb47: je     2d6eb3b
    0x2d6eb49: cmp    DWORD PTR [rsi+0x10],eax
    0x2d6eb4c: jne    2d6eb40
    0x2d6eb4e: jmp    1ef7820 <std::__1::list<GameCore::WorldBuilder::Player::Remapping::Entry, std::__1::allocator<GameCore::WorldBuilder::Player::Remapping::Entry> >::erase(std::__1::__list_const_iterator<GameCore::WorldBuilder::Player::Remapping::Entry, void*>)@plt>
    */
    throw "TODO: reconstruct 0x2d6eb30";
}
// XP2 pending 0x2d6eb60
void GameCore::WorldBuilder::Player::Remapping::RemapList::RemoveSource(uint uiWBPlayerID) {
    /* XP2 assembly
    0x2d6eb60: mov    eax,esi
    0x2d6eb62: mov    rsi,QWORD PTR [rdi+0x8]
    0x2d6eb66: cmp    rdi,rsi
    0x2d6eb69: jne    2d6eb79
    0x2d6eb6b: ret
    0x2d6eb6c: nop    DWORD PTR [rax+0x0]
    0x2d6eb70: mov    rsi,QWORD PTR [rsi+0x8]
    0x2d6eb74: cmp    rdi,rsi
    0x2d6eb77: je     2d6eb6b
    0x2d6eb79: cmp    DWORD PTR [rsi+0x14],eax
    0x2d6eb7c: jne    2d6eb70
    0x2d6eb7e: jmp    1ef7820 <std::__1::list<GameCore::WorldBuilder::Player::Remapping::Entry, std::__1::allocator<GameCore::WorldBuilder::Player::Remapping::Entry> >::erase(std::__1::__list_const_iterator<GameCore::WorldBuilder::Player::Remapping::Entry, void*>)@plt>
    */
    throw "TODO: reconstruct 0x2d6eb60";
}
// XP2 pending 0x2d6eb90
const GameCore::WorldBuilder::Player::Remapping::Entry * GameCore::WorldBuilder::Player::Remapping::RemapList::FindTarget(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x2d6eb90: mov    rcx,QWORD PTR [rdi+0x8]
    0x2d6eb94: xor    eax,eax
    0x2d6eb96: cmp    rdi,rcx
    0x2d6eb99: jne    2d6eba9
    0x2d6eb9b: ret
    0x2d6eb9c: nop    DWORD PTR [rax+0x0]
    0x2d6eba0: mov    rcx,QWORD PTR [rcx+0x8]
    0x2d6eba4: cmp    rdi,rcx
    0x2d6eba7: je     2d6eb9b
    0x2d6eba9: cmp    DWORD PTR [rcx+0x10],esi
    0x2d6ebac: jne    2d6eba0
    0x2d6ebae: add    rcx,0x10
    0x2d6ebb2: mov    rax,rcx
    0x2d6ebb5: ret
    */
    throw "TODO: reconstruct 0x2d6eb90";
}
// XP2 pending 0x2d6ebc0
const GameCore::WorldBuilder::Player::Remapping::Entry * GameCore::WorldBuilder::Player::Remapping::RemapList::FindSource(uint uiWBPlayerID) const {
    /* XP2 assembly
    0x2d6ebc0: mov    rcx,QWORD PTR [rdi+0x8]
    0x2d6ebc4: xor    eax,eax
    0x2d6ebc6: cmp    rdi,rcx
    0x2d6ebc9: jne    2d6ebd9
    0x2d6ebcb: ret
    0x2d6ebcc: nop    DWORD PTR [rax+0x0]
    0x2d6ebd0: mov    rcx,QWORD PTR [rcx+0x8]
    0x2d6ebd4: cmp    rdi,rcx
    0x2d6ebd7: je     2d6ebcb
    0x2d6ebd9: cmp    DWORD PTR [rcx+0x14],esi
    0x2d6ebdc: jne    2d6ebd0
    0x2d6ebde: add    rcx,0x10
    0x2d6ebe2: mov    rax,rcx
    0x2d6ebe5: ret
    */
    throw "TODO: reconstruct 0x2d6ebc0";
}
#endif // XP2 scaffold
