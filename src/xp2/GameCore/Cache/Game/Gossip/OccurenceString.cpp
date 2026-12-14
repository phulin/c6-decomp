#include "xp2/GameCore/Cache/Game/Gossip/OccurenceString.hpp"

namespace xp2::GameCore::Cache::Game::Gossip {

// XP2 pending 0x2757170
OccurenceString::OccurenceString() {
    /* XP2 assembly
    0x2757170: jmp    1eeb740 <Localization::String::String()@plt>
    */
    xp2::unimplemented(0x2757170);
}

// XP2 pending 0x2757180
OccurenceString::~OccurenceString() {
    /* XP2 assembly
    0x2757180: jmp    1e2f960 <Localization::String::~String()@plt>
    */
    xp2::unimplemented(0x2757180);
}

// XP2 pending 0x2757b70
OccurenceString::OccurenceString(const GameCore::Cache::Game::Gossip::OccurenceString &) {
    /* XP2 assembly
    0x2757b70: push   r14
    0x2757b72: push   rbx
    0x2757b73: push   rax
    0x2757b74: mov    rbx,rsi
    0x2757b77: mov    r14,rdi
    0x2757b7a: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x2757b7f: mov    eax,DWORD PTR [rbx+0x88]
    0x2757b85: mov    DWORD PTR [r14+0x88],eax
    0x2757b8c: mov    rax,QWORD PTR [rbx+0x80]
    0x2757b93: mov    QWORD PTR [r14+0x80],rax
    0x2757b9a: add    rsp,0x8
    0x2757b9e: pop    rbx
    0x2757b9f: pop    r14
    0x2757ba1: ret
    */
    xp2::unimplemented(0x2757b70);
}

// XP2 pending 0x278efa0
unsigned int OccurenceString::GetTurn() const {
    /* XP2 assembly
    0x278efa0: mov    eax,DWORD PTR [rdi+0x80]
    0x278efa6: ret
    */
    xp2::unimplemented(0x278efa0);
}

// XP2 pending 0x278efb0
xp2::Type<"Localization::String"> & OccurenceString::GetShort() {
    /* XP2 assembly
    0x278efb0: mov    rax,rdi
    0x278efb3: ret
    */
    xp2::unimplemented(0x278efb0);
}

// XP2 pending 0x278efc0
int32_t OccurenceString::GetType() {
    /* XP2 assembly
    0x278efc0: mov    eax,DWORD PTR [rdi+0x88]
    0x278efc6: ret
    */
    xp2::unimplemented(0x278efc0);
}

} // namespace xp2::GameCore::Cache::Game::Gossip
