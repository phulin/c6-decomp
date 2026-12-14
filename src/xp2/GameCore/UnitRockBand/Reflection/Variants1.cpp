#include "xp2/GameCore/UnitRockBand/Reflection/Variants1.hpp"

namespace xp2::GameCore::UnitRockBand::Reflection {

// XP2 pending 0x2808180
Variants1::Variants1() {
    /* XP2 assembly
    0x2808180: mov    QWORD PTR [rdi],0x1
    0x2808187: mov    WORD PTR [rdi+0x8],0x0
    0x280818d: ret
    */
    xp2::unimplemented(0x2808180);
}

} // namespace xp2::GameCore::UnitRockBand::Reflection
