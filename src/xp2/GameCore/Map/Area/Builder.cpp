#include "xp2/GameCore/Map/Area/Builder.hpp"

namespace xp2::GameCore::Map::Area {

// XP2 pending 0x2cebd50
Builder::~Builder() {
    /* XP2 assembly
    0x2cebd50: mov    rdi,QWORD PTR [rdi+0x10]
    0x2cebd54: test   rdi,rdi
    0x2cebd57: je     2cebd5f
    0x2cebd59: mov    rax,QWORD PTR [rdi]
    0x2cebd5c: jmp    QWORD PTR [rax+0x8]
    0x2cebd5f: ret
    */
    xp2::unimplemented(0x2cebd50);
}

} // namespace xp2::GameCore::Map::Area
