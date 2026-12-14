#include "xp2/GameCore/Map/Area/Instance.hpp"

namespace xp2::GameCore::Map::Area {

// XP2 pending 0x2d01420
Instance::~Instance() {
    /* XP2 assembly
    0x2d01420: push   r14
    0x2d01422: push   rbx
    0x2d01423: push   rax
    0x2d01424: mov    r14,rdi
    0x2d01427: lea    rdi,[r14+0xd50]
    0x2d0142e: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x2d01433: lea    rdi,[r14+0xd30]
    0x2d0143a: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x2d0143f: add    r14,0xd10
    0x2d01446: mov    rbx,0xfffffffffffff800
    0x2d0144d: nop    DWORD PTR [rax]
    0x2d01450: mov    rdi,r14
    0x2d01453: call   1eced80 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::~IndexList()@plt>
    0x2d01458: add    r14,0xffffffffffffffe0
    0x2d0145c: add    rbx,0x20
    0x2d01460: jne    2d01450
    0x2d01462: add    rsp,0x8
    0x2d01466: pop    rbx
    0x2d01467: pop    r14
    0x2d01469: ret
    */
    xp2::unimplemented(0x2d01420);
}

} // namespace xp2::GameCore::Map::Area
