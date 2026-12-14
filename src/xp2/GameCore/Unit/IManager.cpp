#include "xp2/GameCore/Unit/IManager.hpp"

namespace xp2::GameCore::Unit {

// XP2 pending 0x26b11f0
IManager::IManager() {
    /* XP2 assembly
    0x26b11f0: push   rbx
    0x26b11f1: mov    rbx,rdi
    0x26b11f4: call   1f9d0c0 <GameCore::Game::Component::IInstance::IInstance()@plt>
    0x26b11f9: mov    rax,QWORD PTR [rip+0x1465d48]        # 3b16f48 <vtable for GameCore::Unit::IManager+0x63c40>
    0x26b1200: add    rax,0x10
    0x26b1204: mov    QWORD PTR [rbx],rax
    0x26b1207: pop    rbx
    0x26b1208: ret
    */
    xp2::unimplemented(0x26b11f0);
}

// XP2 pending 0x26b1220
IManager::~IManager() {
    /* XP2 assembly
    0x26b1220: ud2
    */
    xp2::unimplemented(0x26b1220);
}

} // namespace xp2::GameCore::Unit
