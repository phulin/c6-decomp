#include "GameCore/Definition/VotingBlocker.hpp"

namespace GameCore::Definition {

// XP2 pending 0x221f210
void VotingBlocker::SetDescription(const char * description) {
    /* XP2 assembly
    0x221f210: add    rdi,0x20
    0x221f214: test   rsi,rsi
    0x221f217: je     221f21e
    0x221f219: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221f21e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x221f210);
}

// XP2 pending 0x221f230
void VotingBlocker::SetVotingBlockerType(const char * votingBlockerType) {
    /* XP2 assembly
    0x221f230: push   r14
    0x221f232: push   rbx
    0x221f233: push   rax
    0x221f234: mov    rbx,rsi
    0x221f237: mov    r14,rdi
    0x221f23a: lea    rdi,[r14+0x28]
    0x221f23e: test   rbx,rbx
    0x221f241: je     221f255
    0x221f243: mov    rsi,rbx
    0x221f246: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221f24b: mov    rdi,rbx
    0x221f24e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x221f253: jmp    221f25c
    0x221f255: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x221f25a: xor    eax,eax
    0x221f25c: mov    DWORD PTR [r14+0x18],eax
    0x221f260: add    rsp,0x8
    0x221f264: pop    rbx
    0x221f265: pop    r14
    0x221f267: ret
    */
    xp2::unimplemented(0x221f230);
}

// Linux XP2 RVA 0x2277840
VotingBlocker::VotingBlocker() = default;

// Linux XP2 RVA 0x2281d50
// Linux XP2 RVA 0x2281d80
VotingBlocker::~VotingBlocker() = default;

// XP2 pending 0x231f380
void VotingBlocker::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231f380: push   r14
    0x231f382: push   rbx
    0x231f383: push   rax
    0x231f384: mov    r14,rsi
    0x231f387: mov    rbx,rdi
    0x231f38a: call   1f861b0 <GameCore::Definition::VotingBlocker::GetTypeName() const@plt>
    0x231f38f: mov    rdi,rbx
    0x231f392: mov    rsi,r14
    0x231f395: mov    rdx,rax
    0x231f398: add    rsp,0x8
    0x231f39c: pop    rbx
    0x231f39d: pop    r14
    0x231f39f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    xp2::unimplemented(0x231f380);
}

// XP2 pending 0x231f3b0
const char * VotingBlocker::GetTypeName() const {
    /* XP2 assembly
    0x231f3b0: add    rdi,0x28
    0x231f3b4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x231f3b0);
}

} // namespace GameCore::Definition
