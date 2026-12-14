#include "xp2/GameCore/Map/Region/Instance.hpp"

namespace xp2::GameCore::Map::Region {

// XP2 pending 0x2127e90
xp2::Type<"GameCore::Map::Region::Instance::const_iterator"> Instance::begin() const {
    /* XP2 assembly
    0x2127e90: add    rdi,0x10
    0x2127e94: jmp    1e683b0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    */
    xp2::unimplemented(0x2127e90);
}

// XP2 pending 0x2127ea0
xp2::Type<"GameCore::Map::Region::Instance::const_iterator"> Instance::end() const {
    /* XP2 assembly
    0x2127ea0: add    rdi,0x10
    0x2127ea4: jmp    1e07690 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    */
    xp2::unimplemented(0x2127ea0);
}

// XP2 pending 0x2d02890
void Instance::Reset() {
    /* XP2 assembly
    0x2d02890: ret
    */
    xp2::unimplemented(0x2d02890);
}

// XP2 pending 0x2d029e0
Instance::~Instance() {
    /* XP2 assembly
    0x2d029e0: add    rdi,0x10
    0x2d029e4: jmp    1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x2d029e0);
}

// XP2 pending 0x2d0a2f0
Instance::Instance(const GameCore::Map::Region::Instance &) {
    /* XP2 assembly
    0x2d0a2f0: push   r14
    0x2d0a2f2: push   rbx
    0x2d0a2f3: push   rax
    0x2d0a2f4: mov    rbx,rsi
    0x2d0a2f7: mov    r14,rdi
    0x2d0a2fa: movups xmm0,XMMWORD PTR [rbx]
    0x2d0a2fd: movups XMMWORD PTR [r14],xmm0
    0x2d0a301: lea    rdi,[r14+0x10]
    0x2d0a305: lea    rsi,[rbx+0x10]
    0x2d0a309: call   1e357a0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2d0a30e: mov    eax,DWORD PTR [rbx+0x28]
    0x2d0a311: mov    DWORD PTR [r14+0x28],eax
    0x2d0a315: add    rsp,0x8
    0x2d0a319: pop    rbx
    0x2d0a31a: pop    r14
    0x2d0a31c: ret
    */
    xp2::unimplemented(0x2d0a2f0);
}

} // namespace xp2::GameCore::Map::Region
