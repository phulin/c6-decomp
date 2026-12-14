#include "xp2/GameCore/Cache/ObjectPairing/EventStream/Entry.hpp"

namespace xp2::GameCore::Cache::ObjectPairing::EventStream {

// XP2 pending 0x27c5050
Entry::Entry() {
    /* XP2 assembly
    0x27c5050: push   rbx
    0x27c5051: mov    rbx,rdi
    0x27c5054: lea    rdi,[rbx+0x8]
    0x27c5058: call   1ec5980 <GameCore::Player::ComponentID::ComponentID()@plt>
    0x27c505d: add    rbx,0x10
    0x27c5061: mov    rdi,rbx
    0x27c5064: pop    rbx
    0x27c5065: jmp    1ec5980 <GameCore::Player::ComponentID::ComponentID()@plt>
    */
    xp2::unimplemented(0x27c5050);
}

// XP2 pending 0x27c55e0
Entry::Entry(GameCore::Cache::ObjectPairing::EventStream::Entry &&) {
    /* XP2 assembly
    0x27c55e0: push   r14
    0x27c55e2: push   rbx
    0x27c55e3: push   rax
    0x27c55e4: mov    r14,rsi
    0x27c55e7: mov    rbx,rdi
    0x27c55ea: mov    eax,DWORD PTR [r14]
    0x27c55ed: mov    DWORD PTR [rbx],eax
    0x27c55ef: lea    rdi,[rbx+0x8]
    0x27c55f3: lea    rsi,[r14+0x8]
    0x27c55f7: call   1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    0x27c55fc: add    rbx,0x10
    0x27c5600: add    r14,0x10
    0x27c5604: mov    rdi,rbx
    0x27c5607: mov    rsi,r14
    0x27c560a: add    rsp,0x8
    0x27c560e: pop    rbx
    0x27c560f: pop    r14
    0x27c5611: jmp    1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    */
    xp2::unimplemented(0x27c55e0);
}

// XP2 pending 0x27c5be0
Entry::Entry(const GameCore::Cache::ObjectPairing::EventStream::Entry &) {
    /* XP2 assembly
    0x27c5be0: push   r14
    0x27c5be2: push   rbx
    0x27c5be3: push   rax
    0x27c5be4: mov    r14,rsi
    0x27c5be7: mov    rbx,rdi
    0x27c5bea: mov    eax,DWORD PTR [r14]
    0x27c5bed: mov    DWORD PTR [rbx],eax
    0x27c5bef: lea    rdi,[rbx+0x8]
    0x27c5bf3: lea    rsi,[r14+0x8]
    0x27c5bf7: call   1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    0x27c5bfc: add    rbx,0x10
    0x27c5c00: add    r14,0x10
    0x27c5c04: mov    rdi,rbx
    0x27c5c07: mov    rsi,r14
    0x27c5c0a: add    rsp,0x8
    0x27c5c0e: pop    rbx
    0x27c5c0f: pop    r14
    0x27c5c11: jmp    1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    */
    xp2::unimplemented(0x27c5be0);
}

} // namespace xp2::GameCore::Cache::ObjectPairing::EventStream
