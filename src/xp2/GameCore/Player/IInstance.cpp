#include "xp2/GameCore/Player/IInstance.hpp"

namespace xp2::GameCore::Player {

// XP2 pending 0x2b1c630
IInstance::~IInstance() {
    /* XP2 assembly
    0x2b1c630: push   rbx
    0x2b1c631: mov    rbx,rdi
    0x2b1c634: call   1ea7c60 <GameCore::Player::IInstance::~IInstance()@plt>
    0x2b1c639: mov    rdi,rbx
    0x2b1c63c: pop    rbx
    0x2b1c63d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2b1c630);
}

} // namespace xp2::GameCore::Player
