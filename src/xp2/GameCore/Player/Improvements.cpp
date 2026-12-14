#include "xp2/GameCore/Player/Improvements.hpp"

namespace xp2::GameCore::Player {

// XP2 pending 0x2b1cf00
Improvements::~Improvements() {
    /* XP2 assembly
    0x2b1cf00: push   rbx
    0x2b1cf01: mov    rbx,rdi
    0x2b1cf04: lea    rdi,[rbx+0xd8]
    0x2b1cf0b: call   1fb8200 <GameCore::ParentPtr<GameCore::Player::Instance>::~ParentPtr()@plt>
    0x2b1cf10: lea    rdi,[rbx+0xc0]
    0x2b1cf17: call   1e6a8f0 <FAutoVariable<unsigned int, GameCore::Player::Improvements>::~FAutoVariable()@plt>
    0x2b1cf1c: lea    rdi,[rbx+0x98]
    0x2b1cf23: call   1e5a870 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Improvements>::~FAutoVariable()@plt>
    0x2b1cf28: mov    rdi,rbx
    0x2b1cf2b: pop    rbx
    0x2b1cf2c: jmp    1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    */
    xp2::unimplemented(0x2b1cf00);
}

} // namespace xp2::GameCore::Player
