#include "xp2/GameCore/Unit/Manager.hpp"

namespace xp2::GameCore::Unit {

// XP2 pending 0x26aee30
// XP2 pending 0x26aee40
Manager::~Manager() {
    /* XP2 assembly
    0x26aee30: jmp    1e73730 <GameCore::Game::Component::IInstance::~IInstance()@plt>
    */
    /* XP2 assembly
    0x26aee40: push   rbx
    0x26aee41: mov    rbx,rdi
    0x26aee44: call   1f4c800 <GameCore::Unit::Manager::~Manager()@plt>
    0x26aee49: mov    rdi,rbx
    0x26aee4c: pop    rbx
    0x26aee4d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x26aee30);
}

} // namespace xp2::GameCore::Unit
