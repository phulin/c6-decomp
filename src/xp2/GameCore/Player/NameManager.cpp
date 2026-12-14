#include "xp2/GameCore/Player/NameManager.hpp"

namespace xp2::GameCore::Player {

// XP2 pending 0x2b33f50
NameManager::~NameManager() {
    /* XP2 assembly
    0x2b33f50: push   rbx
    0x2b33f51: mov    rbx,rdi
    0x2b33f54: lea    rdi,[rbx+0xa0]
    0x2b33f5b: call   1f12ec0 <FAutoVariable<Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::NameManager>::~FAutoVariable()@plt>
    0x2b33f60: mov    rdi,rbx
    0x2b33f63: pop    rbx
    0x2b33f64: jmp    1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    */
    xp2::unimplemented(0x2b33f50);
}

} // namespace xp2::GameCore::Player
