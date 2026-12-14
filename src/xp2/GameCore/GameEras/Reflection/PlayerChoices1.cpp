#include "xp2/GameCore/GameEras/Reflection/PlayerChoices1.hpp"

namespace xp2::GameCore::GameEras::Reflection {

// XP2 pending 0x274c4a0
PlayerChoices1::PlayerChoices1() {
    /* XP2 assembly
    0x274c4a0: push   r15
    0x274c4a2: push   r14
    0x274c4a4: push   rbx
    0x274c4a5: mov    rbx,rdi
    0x274c4a8: call   1ed3c10 <eastl::vector<GameCore::CommemorationTypes, eastl::allocator>::vector()@plt>
    0x274c4ad: lea    r14,[rbx+0x20]
    0x274c4b1: mov    rdi,r14
    0x274c4b4: call   1f57a50 <eastl::vector<int, eastl::allocator>::vector()@plt>
    0x274c4b9: lea    rdi,[rbx+0x40]
    0x274c4bd: call   1ed3c10 <eastl::vector<GameCore::CommemorationTypes, eastl::allocator>::vector()@plt>
    0x274c4c2: pop    rbx
    0x274c4c3: pop    r14
    0x274c4c5: pop    r15
    0x274c4c7: ret
    0x274c4c8: mov    r15,rax
    0x274c4cb: mov    rdi,r14
    0x274c4ce: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x274c4d3: jmp    274c4d8
    0x274c4d5: mov    r15,rax
    0x274c4d8: mov    rdi,rbx
    0x274c4db: call   1e87fd0 <eastl::vector<GameCore::CommemorationTypes, eastl::allocator>::~vector()@plt>
    0x274c4e0: mov    rdi,r15
    0x274c4e3: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x274c4a0);
}

// XP2 pending 0x274c510
GameCore::GameEras::Reflection::PlayerChoices1 & PlayerChoices1::operator=(const GameCore::GameEras::Reflection::PlayerChoices1 &) {
    /* XP2 assembly
    0x274c510: push   r14
    0x274c512: push   rbx
    0x274c513: push   rax
    0x274c514: mov    r14,rsi
    0x274c517: mov    rbx,rdi
    0x274c51a: call   1ef39d0 <eastl::vector<GameCore::CommemorationTypes, eastl::allocator>::operator=(eastl::vector<GameCore::CommemorationTypes, eastl::allocator> const&)@plt>
    0x274c51f: lea    rdi,[rbx+0x20]
    0x274c523: lea    rsi,[r14+0x20]
    0x274c527: call   1ea69b0 <eastl::vector<int, eastl::allocator>::operator=(eastl::vector<int, eastl::allocator> const&)@plt>
    0x274c52c: lea    rdi,[rbx+0x40]
    0x274c530: lea    rsi,[r14+0x40]
    0x274c534: call   1ef39d0 <eastl::vector<GameCore::CommemorationTypes, eastl::allocator>::operator=(eastl::vector<GameCore::CommemorationTypes, eastl::allocator> const&)@plt>
    0x274c539: mov    eax,DWORD PTR [r14+0x60]
    0x274c53d: mov    DWORD PTR [rbx+0x60],eax
    0x274c540: mov    rax,rbx
    0x274c543: add    rsp,0x8
    0x274c547: pop    rbx
    0x274c548: pop    r14
    0x274c54a: ret
    */
    xp2::unimplemented(0x274c510);
}

// XP2 pending 0x274c550
PlayerChoices1::~PlayerChoices1() {
    /* XP2 assembly
    0x274c550: push   rbx
    0x274c551: mov    rbx,rdi
    0x274c554: lea    rdi,[rbx+0x40]
    0x274c558: call   1e87fd0 <eastl::vector<GameCore::CommemorationTypes, eastl::allocator>::~vector()@plt>
    0x274c55d: lea    rdi,[rbx+0x20]
    0x274c561: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x274c566: mov    rdi,rbx
    0x274c569: pop    rbx
    0x274c56a: jmp    1e87fd0 <eastl::vector<GameCore::CommemorationTypes, eastl::allocator>::~vector()@plt>
    */
    xp2::unimplemented(0x274c550);
}

// XP2 pending 0x274c610
bool PlayerChoices1::operator!=(const GameCore::GameEras::Reflection::PlayerChoices1 & rhs) const {
    /* XP2 assembly
    0x274c610: push   rax
    0x274c611: call   1ee15c0 <GameCore::GameEras::Reflection::PlayerChoices1::operator==(GameCore::GameEras::Reflection::PlayerChoices1 const&) const@plt>
    0x274c616: xor    al,0x1
    0x274c618: pop    rcx
    0x274c619: ret
    */
    xp2::unimplemented(0x274c610);
}

// XP2 pending 0x274c7a0
bool PlayerChoices1::operator==(const GameCore::GameEras::Reflection::PlayerChoices1 & rhs) const {
    /* XP2 assembly
    0x274c7a0: push   r14
    0x274c7a2: push   rbx
    0x274c7a3: push   rax
    0x274c7a4: mov    r14,rsi
    0x274c7a7: mov    rbx,rdi
    0x274c7aa: call   1ec98e0 <bool eastl::operator==<GameCore::CommemorationTypes, eastl::allocator>(eastl::vector<GameCore::CommemorationTypes, eastl::allocator> const&, eastl::vector<GameCore::CommemorationTypes, eastl::allocator> const&)@plt>
    0x274c7af: test   al,al
    0x274c7b1: je     274c7e1
    0x274c7b3: lea    rdi,[rbx+0x20]
    0x274c7b7: lea    rsi,[r14+0x20]
    0x274c7bb: call   1f872d0 <bool eastl::operator==<int, eastl::allocator>(eastl::vector<int, eastl::allocator> const&, eastl::vector<int, eastl::allocator> const&)@plt>
    0x274c7c0: test   al,al
    0x274c7c2: je     274c7e1
    0x274c7c4: lea    rdi,[rbx+0x40]
    0x274c7c8: lea    rsi,[r14+0x40]
    0x274c7cc: call   1ec98e0 <bool eastl::operator==<GameCore::CommemorationTypes, eastl::allocator>(eastl::vector<GameCore::CommemorationTypes, eastl::allocator> const&, eastl::vector<GameCore::CommemorationTypes, eastl::allocator> const&)@plt>
    0x274c7d1: test   al,al
    0x274c7d3: je     274c7e1
    0x274c7d5: mov    eax,DWORD PTR [rbx+0x60]
    0x274c7d8: cmp    eax,DWORD PTR [r14+0x60]
    0x274c7dc: sete   al
    0x274c7df: jmp    274c7e3
    0x274c7e1: xor    eax,eax
    0x274c7e3: add    rsp,0x8
    0x274c7e7: pop    rbx
    0x274c7e8: pop    r14
    0x274c7ea: ret
    */
    xp2::unimplemented(0x274c7a0);
}

} // namespace xp2::GameCore::GameEras::Reflection
