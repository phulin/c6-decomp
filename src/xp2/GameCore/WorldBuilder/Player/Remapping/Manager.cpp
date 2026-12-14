#include "xp2/GameCore/WorldBuilder/Player/Remapping/Manager.hpp"

namespace xp2::GameCore::WorldBuilder::Player::Remapping {

// XP2 pending 0x2d6ebf0
void Manager::ClearList() {
    /* XP2 assembly
    0x2d6ebf0: lea    rdi,[rip+0xe99071]        # 3c07c68 <GameCore::WorldBuilder::Player::Remapping::ms_kRemapList>
    0x2d6ebf7: jmp    1f0c6c0 <std::__1::__list_imp<GameCore::WorldBuilder::Player::Remapping::Entry, std::__1::allocator<GameCore::WorldBuilder::Player::Remapping::Entry> >::clear()@plt>
    */
    xp2::unimplemented(0x2d6ebf0);
}

// XP2 pending 0x2d6ec00
void Manager::SetList(const GameCore::WorldBuilder::Player::Remapping::RemapList & kList) {
    /* XP2 assembly
    0x2d6ec00: mov    rax,rdi
    0x2d6ec03: lea    rdi,[rip+0xe9905e]        # 3c07c68 <GameCore::WorldBuilder::Player::Remapping::ms_kRemapList>
    0x2d6ec0a: mov    rsi,rax
    0x2d6ec0d: jmp    1e8c7f0 <GameCore::WorldBuilder::Player::Remapping::RemapList::operator=(GameCore::WorldBuilder::Player::Remapping::RemapList const&)@plt>
    */
    xp2::unimplemented(0x2d6ec00);
}

// XP2 pending 0x2d6ec20
const GameCore::WorldBuilder::Player::Remapping::RemapList & Manager::GetList() {
    /* XP2 assembly
    0x2d6ec20: lea    rax,[rip+0xe99041]        # 3c07c68 <GameCore::WorldBuilder::Player::Remapping::ms_kRemapList>
    0x2d6ec27: ret
    */
    xp2::unimplemented(0x2d6ec20);
}

// XP2 pending 0x2d6ec30
GameCore::WorldBuilder::Player::Remapping::RemapList & Manager::EditList() {
    /* XP2 assembly
    0x2d6ec30: lea    rax,[rip+0xe99031]        # 3c07c68 <GameCore::WorldBuilder::Player::Remapping::ms_kRemapList>
    0x2d6ec37: ret
    */
    xp2::unimplemented(0x2d6ec30);
}

// XP2 pending 0x2d6ec40
const GameCore::WorldBuilder::Player::Remapping::Entry * Manager::FindTarget(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x2d6ec40: mov    eax,edi
    0x2d6ec42: lea    rdi,[rip+0xe9901f]        # 3c07c68 <GameCore::WorldBuilder::Player::Remapping::ms_kRemapList>
    0x2d6ec49: mov    esi,eax
    0x2d6ec4b: jmp    1ea44e0 <GameCore::WorldBuilder::Player::Remapping::RemapList::FindTarget(GameCore::PlayerTypes) const@plt>
    */
    xp2::unimplemented(0x2d6ec40);
}

// XP2 pending 0x2d6ec50
const GameCore::WorldBuilder::Player::Remapping::Entry * Manager::FindSource(unsigned int eWBPlayerID) {
    /* XP2 assembly
    0x2d6ec50: mov    eax,edi
    0x2d6ec52: lea    rdi,[rip+0xe9900f]        # 3c07c68 <GameCore::WorldBuilder::Player::Remapping::ms_kRemapList>
    0x2d6ec59: mov    esi,eax
    0x2d6ec5b: jmp    1e57cf0 <GameCore::WorldBuilder::Player::Remapping::RemapList::FindSource(unsigned int) const@plt>
    */
    xp2::unimplemented(0x2d6ec50);
}

// XP2 pending 0x2d6ec60
bool Manager::ReadFromSerializationDatabase(GameCore::WorldBuilder::IDatabasePtr pkDatabase) {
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
    xp2::unimplemented(0x2d6ec60);
}

// XP2 pending 0x2d6ecc0
bool Manager::ResolveRemapping(const GameCore::Configuration::Game::Instance & kConfig) {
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
    xp2::unimplemented(0x2d6ecc0);
}

} // namespace xp2::GameCore::WorldBuilder::Player::Remapping
