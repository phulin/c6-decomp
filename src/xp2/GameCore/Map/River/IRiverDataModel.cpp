#include "xp2/GameCore/Map/River/IRiverDataModel.hpp"

namespace xp2::GameCore::Map::River {

// XP2 pending 0x28156e0
// XP2 pending 0x2815760
IRiverDataModel::~IRiverDataModel() {
    /* XP2 assembly
    0x28156e0: ret
    */
    /* XP2 assembly
    0x2815760: ud2
    */
    xp2::unimplemented(0x28156e0);
}

// XP2 pending 0x2815750
IRiverDataModel::IRiverDataModel() {
    /* XP2 assembly
    0x2815750: mov    rax,QWORD PTR [rip+0x1303829]        # 3b18f80 <vtable for GameCore::Map::River::IRiverDataModel+0x5fbe8>
    0x2815757: add    rax,0x10
    0x281575b: mov    QWORD PTR [rdi],rax
    0x281575e: ret
    */
    xp2::unimplemented(0x2815750);
}

} // namespace xp2::GameCore::Map::River
