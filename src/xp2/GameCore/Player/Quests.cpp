#include "xp2/GameCore/Player/Quests.hpp"

namespace xp2::GameCore::Player {

// XP2 pending 0x2b341c0
Quests::~Quests() {
    /* XP2 assembly
    0x2b341c0: push   rbx
    0x2b341c1: mov    rbx,rdi
    0x2b341c4: lea    rdi,[rbx+0x98]
    0x2b341cb: call   1fb8200 <GameCore::ParentPtr<GameCore::Player::Instance>::~ParentPtr()@plt>
    0x2b341d0: mov    rdi,rbx
    0x2b341d3: pop    rbx
    0x2b341d4: jmp    1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    */
    xp2::unimplemented(0x2b341c0);
}

} // namespace xp2::GameCore::Player
