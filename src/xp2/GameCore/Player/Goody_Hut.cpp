#include "xp2/GameCore/Player/Goody_Hut.hpp"

namespace xp2::GameCore::Player {

// XP2 pending 0x2b06290
Goody_Hut::~Goody_Hut() {
    /* XP2 assembly
    0x2b06290: push   rbx
    0x2b06291: mov    rbx,rdi
    0x2b06294: lea    rdi,[rbx+0xa8]
    0x2b0629b: call   1f30b40 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Goody_Hut>::~FAutoVariable()@plt>
    0x2b062a0: mov    rdi,rbx
    0x2b062a3: pop    rbx
    0x2b062a4: jmp    1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    */
    xp2::unimplemented(0x2b06290);
}

} // namespace xp2::GameCore::Player
