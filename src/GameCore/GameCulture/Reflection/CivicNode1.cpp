#include "GameCore/GameCulture/Reflection/CivicNode1.hpp"

namespace GameCore::GameCulture::Reflection {

// XP2 pending 0x2746910
bool CivicNode1::operator==(const GameCore::GameCulture::Reflection::CivicNode1 & rhs) const {
    /* XP2 assembly
    0x2746910: push   r14
    0x2746912: push   rbx
    0x2746913: push   rax
    0x2746914: mov    r14,rsi
    0x2746917: mov    rbx,rdi
    0x274691a: mov    eax,DWORD PTR [rbx]
    0x274691c: cmp    eax,DWORD PTR [r14]
    0x274691f: jne    274694c
    0x2746921: lea    rdi,[rbx+0x4]
    0x2746925: lea    rsi,[r14+0x4]
    0x2746929: call   1f24c70 <FixedPointT<8u>::operator==(FixedPointT<8u> const&) const@plt>
    0x274692e: test   al,al
    0x2746930: je     274694c
    0x2746932: add    rbx,0x8
    0x2746936: add    r14,0x8
    0x274693a: mov    rdi,rbx
    0x274693d: mov    rsi,r14
    0x2746940: add    rsp,0x8
    0x2746944: pop    rbx
    0x2746945: pop    r14
    0x2746947: jmp    1fa6df0 <bool eastl::operator==<GameCore::CivicTypes, eastl::allocator>(eastl::vector<GameCore::CivicTypes, eastl::allocator> const&, eastl::vector<GameCore::CivicTypes, eastl::allocator> const&)@plt>
    0x274694c: xor    eax,eax
    0x274694e: add    rsp,0x8
    0x2746952: pop    rbx
    0x2746953: pop    r14
    0x2746955: ret
    */
    xp2::unimplemented(0x2746910);
}

} // namespace GameCore::GameCulture::Reflection
