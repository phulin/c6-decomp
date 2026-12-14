#include "xp2/GameCore/Cache/Player/EventStream/PlayerEntry.hpp"

namespace xp2::GameCore::Cache::Player::EventStream {

// XP2 pending 0x27d2e40
PlayerEntry::PlayerEntry() {
    /* XP2 assembly
    0x27d2e40: push   r14
    0x27d2e42: push   rbx
    0x27d2e43: push   rax
    0x27d2e44: mov    rbx,rdi
    0x27d2e47: lea    r14,[rbx+0x8]
    0x27d2e4b: mov    rdi,r14
    0x27d2e4e: call   1e6c480 <GameCore::Player::Reflection::Variants1::Variants1()@plt>
    0x27d2e53: add    rbx,0x50
    0x27d2e57: mov    rdi,rbx
    0x27d2e5a: call   1f9be20 <Data::TypedVariantMap::TypedVariantMap()@plt>
    0x27d2e5f: add    rsp,0x8
    0x27d2e63: pop    rbx
    0x27d2e64: pop    r14
    0x27d2e66: ret
    0x27d2e67: mov    rbx,rax
    0x27d2e6a: mov    rdi,r14
    0x27d2e6d: call   1e582d0 <GameCore::Player::Reflection::Variants1::~Variants1()@plt>
    0x27d2e72: mov    rdi,rbx
    0x27d2e75: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x27d2e40);
}

// XP2 pending 0x27d2ef0
PlayerEntry::~PlayerEntry() {
    /* XP2 assembly
    0x27d2ef0: push   rbx
    0x27d2ef1: mov    rbx,rdi
    0x27d2ef4: lea    rdi,[rbx+0x50]
    0x27d2ef8: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x27d2efd: add    rbx,0x8
    0x27d2f01: mov    rdi,rbx
    0x27d2f04: pop    rbx
    0x27d2f05: jmp    1e582d0 <GameCore::Player::Reflection::Variants1::~Variants1()@plt>
    */
    xp2::unimplemented(0x27d2ef0);
}

// XP2 pending 0x27d3c30
PlayerEntry::PlayerEntry(GameCore::Cache::Player::EventStream::PlayerEntry &&) {
    /* XP2 assembly
    0x27d3c30: push   r15
    0x27d3c32: push   r14
    0x27d3c34: push   rbx
    0x27d3c35: mov    r15,rsi
    0x27d3c38: mov    rbx,rdi
    0x27d3c3b: mov    eax,DWORD PTR [r15]
    0x27d3c3e: mov    DWORD PTR [rbx],eax
    0x27d3c40: lea    r14,[rbx+0x8]
    0x27d3c44: lea    rsi,[r15+0x8]
    0x27d3c48: mov    rdi,r14
    0x27d3c4b: call   1e3f730 <GameCore::Player::Reflection::Variants1::Variants1(GameCore::Player::Reflection::Variants1&&)@plt>
    0x27d3c50: add    rbx,0x50
    0x27d3c54: add    r15,0x50
    0x27d3c58: mov    rdi,rbx
    0x27d3c5b: mov    rsi,r15
    0x27d3c5e: call   1e5fb10 <Data::TypedVariantMap::TypedVariantMap(Data::TypedVariantMap&&)@plt>
    0x27d3c63: pop    rbx
    0x27d3c64: pop    r14
    0x27d3c66: pop    r15
    0x27d3c68: ret
    0x27d3c69: mov    rbx,rax
    0x27d3c6c: mov    rdi,r14
    0x27d3c6f: call   1e582d0 <GameCore::Player::Reflection::Variants1::~Variants1()@plt>
    0x27d3c74: mov    rdi,rbx
    0x27d3c77: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x27d3c30);
}

// XP2 pending 0x27d4770
PlayerEntry::PlayerEntry(const GameCore::Cache::Player::EventStream::PlayerEntry &) {
    /* XP2 assembly
    0x27d4770: push   r15
    0x27d4772: push   r14
    0x27d4774: push   rbx
    0x27d4775: mov    r15,rsi
    0x27d4778: mov    rbx,rdi
    0x27d477b: mov    eax,DWORD PTR [r15]
    0x27d477e: mov    DWORD PTR [rbx],eax
    0x27d4780: lea    r14,[rbx+0x8]
    0x27d4784: lea    rsi,[r15+0x8]
    0x27d4788: mov    rdi,r14
    0x27d478b: call   1ea1960 <GameCore::Player::Reflection::Variants1::Variants1(GameCore::Player::Reflection::Variants1 const&)@plt>
    0x27d4790: add    rbx,0x50
    0x27d4794: add    r15,0x50
    0x27d4798: mov    rdi,rbx
    0x27d479b: mov    rsi,r15
    0x27d479e: call   1f01330 <Data::TypedVariantMap::TypedVariantMap(Data::TypedVariantMap const&)@plt>
    0x27d47a3: pop    rbx
    0x27d47a4: pop    r14
    0x27d47a6: pop    r15
    0x27d47a8: ret
    0x27d47a9: mov    rbx,rax
    0x27d47ac: mov    rdi,r14
    0x27d47af: call   1e582d0 <GameCore::Player::Reflection::Variants1::~Variants1()@plt>
    0x27d47b4: mov    rdi,rbx
    0x27d47b7: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x27d4770);
}

} // namespace xp2::GameCore::Cache::Player::EventStream
