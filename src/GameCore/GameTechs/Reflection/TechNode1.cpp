#include "GameCore/GameTechs/Reflection/TechNode1.hpp"

namespace GameCore::GameTechs::Reflection {

// XP2 pending 0x276a420
bool TechNode1::operator==(const GameCore::GameTechs::Reflection::TechNode1 & rhs) const {
    /* XP2 assembly
    0x276a420: push   r14
    0x276a422: push   rbx
    0x276a423: push   rax
    0x276a424: mov    r14,rsi
    0x276a427: mov    rbx,rdi
    0x276a42a: mov    eax,DWORD PTR [rbx]
    0x276a42c: cmp    eax,DWORD PTR [r14]
    0x276a42f: jne    276a45c
    0x276a431: lea    rdi,[rbx+0x4]
    0x276a435: lea    rsi,[r14+0x4]
    0x276a439: call   1f24c70 <FixedPointT<8u>::operator==(FixedPointT<8u> const&) const@plt>
    0x276a43e: test   al,al
    0x276a440: je     276a45c
    0x276a442: add    rbx,0x8
    0x276a446: add    r14,0x8
    0x276a44a: mov    rdi,rbx
    0x276a44d: mov    rsi,r14
    0x276a450: add    rsp,0x8
    0x276a454: pop    rbx
    0x276a455: pop    r14
    0x276a457: jmp    1f32870 <bool eastl::operator==<GameCore::TechTypes, eastl::allocator>(eastl::vector<GameCore::TechTypes, eastl::allocator> const&, eastl::vector<GameCore::TechTypes, eastl::allocator> const&)@plt>
    0x276a45c: xor    eax,eax
    0x276a45e: add    rsp,0x8
    0x276a462: pop    rbx
    0x276a463: pop    r14
    0x276a465: ret
    */
    xp2::unimplemented(0x276a420);
}

} // namespace GameCore::GameTechs::Reflection
