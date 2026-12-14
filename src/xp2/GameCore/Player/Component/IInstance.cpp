#include "xp2/GameCore/Player/Component/IInstance.hpp"

namespace xp2::GameCore::Player::Component {

// XP2 pending 0x2a65390
IInstance::~IInstance() {
    /* XP2 assembly
    0x2a65390: ud2
    */
    xp2::unimplemented(0x2a65390);
}

} // namespace xp2::GameCore::Player::Component
