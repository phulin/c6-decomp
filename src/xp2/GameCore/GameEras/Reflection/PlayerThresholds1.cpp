#include "xp2/GameCore/GameEras/Reflection/PlayerThresholds1.hpp"

namespace xp2::GameCore::GameEras::Reflection {

// XP2 pending 0x274c590
PlayerThresholds1::PlayerThresholds1() {
    /* XP2 assembly
    0x274c590: add    rdi,0x18
    0x274c594: jmp    1f57a50 <eastl::vector<int, eastl::allocator>::vector()@plt>
    */
    xp2::unimplemented(0x274c590);
}

// XP2 pending 0x274c5c0
GameCore::GameEras::Reflection::PlayerThresholds1 & PlayerThresholds1::operator=(const GameCore::GameEras::Reflection::PlayerThresholds1 &) {
    /* XP2 assembly
    0x274c5c0: push   rbx
    0x274c5c1: mov    rbx,rdi
    0x274c5c4: mov    eax,DWORD PTR [rsi+0x10]
    0x274c5c7: mov    DWORD PTR [rbx+0x10],eax
    0x274c5ca: movups xmm0,XMMWORD PTR [rsi]
    0x274c5cd: movups XMMWORD PTR [rbx],xmm0
    0x274c5d0: lea    rdi,[rbx+0x18]
    0x274c5d4: add    rsi,0x18
    0x274c5d8: call   1ea69b0 <eastl::vector<int, eastl::allocator>::operator=(eastl::vector<int, eastl::allocator> const&)@plt>
    0x274c5dd: mov    rax,rbx
    0x274c5e0: pop    rbx
    0x274c5e1: ret
    */
    xp2::unimplemented(0x274c5c0);
}

// XP2 pending 0x274c5f0
PlayerThresholds1::~PlayerThresholds1() {
    /* XP2 assembly
    0x274c5f0: add    rdi,0x18
    0x274c5f4: jmp    1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    */
    xp2::unimplemented(0x274c5f0);
}

// XP2 pending 0x274c620
bool PlayerThresholds1::operator!=(const GameCore::GameEras::Reflection::PlayerThresholds1 & rhs) const {
    /* XP2 assembly
    0x274c620: push   rax
    0x274c621: call   1f32b30 <GameCore::GameEras::Reflection::PlayerThresholds1::operator==(GameCore::GameEras::Reflection::PlayerThresholds1 const&) const@plt>
    0x274c626: xor    al,0x1
    0x274c628: pop    rcx
    0x274c629: ret
    */
    xp2::unimplemented(0x274c620);
}

// XP2 pending 0x274c940
bool PlayerThresholds1::operator==(const GameCore::GameEras::Reflection::PlayerThresholds1 & rhs) const {
    /* XP2 assembly
    0x274c940: push   rbp
    0x274c941: push   r15
    0x274c943: push   r14
    0x274c945: push   r13
    0x274c947: push   r12
    0x274c949: push   rbx
    0x274c94a: push   rax
    0x274c94b: mov    r14,rsi
    0x274c94e: mov    r15,rdi
    0x274c951: lea    r13,[r15+0x18]
    0x274c955: mov    rdi,r13
    0x274c958: call   1ed8bc0 <eastl::vector<int, eastl::allocator>::size() const@plt>
    0x274c95d: mov    ebp,eax
    0x274c95f: lea    r12,[r14+0x18]
    0x274c963: mov    rdi,r12
    0x274c966: call   1ed8bc0 <eastl::vector<int, eastl::allocator>::size() const@plt>
    0x274c96b: cmp    ebp,eax
    0x274c96d: jne    274c9dc
    0x274c96f: mov    rdi,r13
    0x274c972: call   1ed8bc0 <eastl::vector<int, eastl::allocator>::size() const@plt>
    0x274c977: test   eax,eax
    0x274c979: je     274c9a9
    0x274c97b: xor    ebp,ebp
    0x274c97d: nop    DWORD PTR [rax]
    0x274c980: mov    rdi,r13
    0x274c983: mov    esi,ebp
    0x274c985: call   1ec5cc0 <eastl::vector<int, eastl::allocator>::operator[](unsigned int) const@plt>
    0x274c98a: mov    ebx,DWORD PTR [rax]
    0x274c98c: mov    rdi,r12
    0x274c98f: mov    esi,ebp
    0x274c991: call   1ec5cc0 <eastl::vector<int, eastl::allocator>::operator[](unsigned int) const@plt>
    0x274c996: cmp    ebx,DWORD PTR [rax]
    0x274c998: jne    274c9dc
    0x274c99a: add    ebp,0x1
    0x274c99d: mov    rdi,r13
    0x274c9a0: call   1ed8bc0 <eastl::vector<int, eastl::allocator>::size() const@plt>
    0x274c9a5: cmp    ebp,eax
    0x274c9a7: jb     274c980
    0x274c9a9: mov    eax,DWORD PTR [r15]
    0x274c9ac: cmp    eax,DWORD PTR [r14]
    0x274c9af: jne    274c9dc
    0x274c9b1: mov    eax,DWORD PTR [r15+0x4]
    0x274c9b5: cmp    eax,DWORD PTR [r14+0x4]
    0x274c9b9: jne    274c9dc
    0x274c9bb: mov    eax,DWORD PTR [r15+0x8]
    0x274c9bf: cmp    eax,DWORD PTR [r14+0x8]
    0x274c9c3: jne    274c9dc
    0x274c9c5: mov    eax,DWORD PTR [r15+0xc]
    0x274c9c9: cmp    eax,DWORD PTR [r14+0xc]
    0x274c9cd: jne    274c9dc
    0x274c9cf: mov    eax,DWORD PTR [r15+0x10]
    0x274c9d3: cmp    eax,DWORD PTR [r14+0x10]
    0x274c9d7: sete   al
    0x274c9da: jmp    274c9de
    0x274c9dc: xor    eax,eax
    0x274c9de: add    rsp,0x8
    0x274c9e2: pop    rbx
    0x274c9e3: pop    r12
    0x274c9e5: pop    r13
    0x274c9e7: pop    r14
    0x274c9e9: pop    r15
    0x274c9eb: pop    rbp
    0x274c9ec: ret
    */
    xp2::unimplemented(0x274c940);
}

} // namespace xp2::GameCore::GameEras::Reflection
