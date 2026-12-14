#include "xp2/GameCore/Map/Feature/IVolcano.hpp"

namespace xp2::GameCore::Map::Feature {

// XP2 pending 0x2dd9be0
IVolcano::IVolcano() {
    /* XP2 assembly
    0x2dd9be0: mov    rax,QWORD PTR [rip+0xd3ab69]        # 3b14750 <vtable for GameCore::Map::Feature::IVolcano+0xf9a8>
    0x2dd9be7: add    rax,0x10
    0x2dd9beb: mov    QWORD PTR [rdi],rax
    0x2dd9bee: ret
    */
    xp2::unimplemented(0x2dd9be0);
}

// XP2 pending 0x2dd9c20
// XP2 pending 0x2dd9c30
IVolcano::~IVolcano() {
    /* XP2 assembly
    0x2dd9c20: ret
    */
    /* XP2 assembly
    0x2dd9c30: ud2
    */
    xp2::unimplemented(0x2dd9c20);
}

// XP2 pending 0x2ddce30
IVolcano::IVolcano(const GameCore::Map::Feature::IVolcano &) {
    /* XP2 assembly
    0x2ddce30: mov    rax,QWORD PTR [rip+0xd37919]        # 3b14750 <vtable for GameCore::Map::Feature::IVolcano+0xf9a8>
    0x2ddce37: add    rax,0x10
    0x2ddce3b: mov    QWORD PTR [rdi],rax
    0x2ddce3e: ret
    */
    xp2::unimplemented(0x2ddce30);
}

// XP2 pending 0x2ddd2b0
GameCore::Map::Feature::IVolcano & IVolcano::operator=(const GameCore::Map::Feature::IVolcano &) {
    /* XP2 assembly
    0x2ddd2b0: mov    rax,rdi
    0x2ddd2b3: ret
    */
    xp2::unimplemented(0x2ddd2b0);
}

} // namespace xp2::GameCore::Map::Feature
