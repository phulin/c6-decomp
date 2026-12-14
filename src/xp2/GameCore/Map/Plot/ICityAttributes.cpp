#include "xp2/GameCore/Map/Plot/ICityAttributes.hpp"

namespace xp2::GameCore::Map::Plot {

// XP2 pending 0x243be60
ICityAttributes::ICityAttributes(const GameCore::Map::Plot::ICityAttributes &) {
    /* XP2 assembly
    0x243be60: mov    rax,QWORD PTR [rip+0x16d29f9]        # 3b0e860 <vtable for GameCore::Map::Plot::ICityAttributes+0x9de50>
    0x243be67: add    rax,0x10
    0x243be6b: mov    QWORD PTR [rdi],rax
    0x243be6e: ret
    */
    xp2::unimplemented(0x243be60);
}

// XP2 pending 0x27bbb20
ICityAttributes::ICityAttributes(GameCore::Map::Plot::ICityAttributes &&) {
    /* XP2 assembly
    0x27bbb20: mov    rax,QWORD PTR [rip+0x1352d39]        # 3b0e860 <vtable for GameCore::Map::Plot::ICityAttributes+0x9de50>
    0x27bbb27: add    rax,0x10
    0x27bbb2b: mov    QWORD PTR [rdi],rax
    0x27bbb2e: ret
    */
    xp2::unimplemented(0x27bbb20);
}

// XP2 pending 0x27bbc10
ICityAttributes::ICityAttributes() {
    /* XP2 assembly
    0x27bbc10: mov    rax,QWORD PTR [rip+0x1352c49]        # 3b0e860 <vtable for GameCore::Map::Plot::ICityAttributes+0x9de50>
    0x27bbc17: add    rax,0x10
    0x27bbc1b: mov    QWORD PTR [rdi],rax
    0x27bbc1e: ret
    */
    xp2::unimplemented(0x27bbc10);
}

} // namespace xp2::GameCore::Map::Plot
