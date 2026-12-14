#include "xp2/GameCore/Map/Region/Chokepoint.hpp"

namespace xp2::GameCore::Map::Region {

// XP2 pending 0x2d02bd0
Chokepoint::~Chokepoint() {
    /* XP2 assembly
    0x2d02bd0: push   rbx
    0x2d02bd1: mov    rbx,rdi
    0x2d02bd4: lea    rdi,[rbx+0x58]
    0x2d02bd8: call   1ee0510 <Types::Vector<unsigned int, Types::LinearAlloc::DefaultInline<unsigned int, 2u, 1u, 0u> >::~Vector()@plt>
    0x2d02bdd: lea    rdi,[rbx+0x40]
    0x2d02be1: call   1f47f30 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2d02be6: add    rbx,0x8
    0x2d02bea: mov    rdi,rbx
    0x2d02bed: pop    rbx
    0x2d02bee: jmp    1eab7f0 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::DefaultInline<GameCore::PlotCoord, 2u, 1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x2d02bd0);
}

} // namespace xp2::GameCore::Map::Region
