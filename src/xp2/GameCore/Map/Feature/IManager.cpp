#include "xp2/GameCore/Map/Feature/IManager.hpp"

namespace xp2::GameCore::Map::Feature {

// XP2 pending 0x28150b0
IManager::IManager() {
    /* XP2 assembly
    0x28150b0: mov    rax,QWORD PTR [rip+0x12f5099]        # 3b0a150 <vtable for GameCore::Map::Feature::IManager+0x51008>
    0x28150b7: add    rax,0x10
    0x28150bb: mov    QWORD PTR [rdi],rax
    0x28150be: ret
    */
    xp2::unimplemented(0x28150b0);
}

} // namespace xp2::GameCore::Map::Feature
