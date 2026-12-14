#include "xp2/GameCore/Map/Plot/IInstance.hpp"

namespace xp2::GameCore::Map::Plot {

// XP2 pending 0x2a49e70
IInstance::IInstance(const GameCore::Map::Plot::IInstance &) {
    /* XP2 assembly
    0x2a49e70: mov    rax,QWORD PTR [rip+0x10c3651]        # 3b0d4c8 <vtable for GameCore::Map::Plot::IInstance+0x37fe0>
    0x2a49e77: add    rax,0x10
    0x2a49e7b: mov    QWORD PTR [rdi],rax
    0x2a49e7e: ret
    */
    xp2::unimplemented(0x2a49e70);
}

// XP2 pending 0x2a49e80
// XP2 pending 0x2a49e90
IInstance::~IInstance() {
    /* XP2 assembly
    0x2a49e80: ret
    */
    /* XP2 assembly
    0x2a49e90: ud2
    */
    xp2::unimplemented(0x2a49e80);
}

// XP2 pending 0x2a4a070
GameCore::Map::Plot::IInstance & IInstance::operator=(const GameCore::Map::Plot::IInstance &) {
    /* XP2 assembly
    0x2a4a070: mov    rax,rdi
    0x2a4a073: ret
    */
    xp2::unimplemented(0x2a4a070);
}

// XP2 pending 0x2bcaaf0
IInstance::IInstance() {
    /* XP2 assembly
    0x2bcaaf0: mov    rax,QWORD PTR [rip+0xf429d1]        # 3b0d4c8 <vtable for GameCore::Map::Plot::IInstance+0x37fe0>
    0x2bcaaf7: add    rax,0x10
    0x2bcaafb: mov    QWORD PTR [rdi],rax
    0x2bcaafe: ret
    */
    xp2::unimplemented(0x2bcaaf0);
}

} // namespace xp2::GameCore::Map::Plot
