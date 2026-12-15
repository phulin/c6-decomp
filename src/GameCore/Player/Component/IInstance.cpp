#include "GameCore/Player/Component/IInstance.hpp"
#include "XP2/Types.hpp"

namespace GameCore::Player::Component {

// XP2 pending 0x2a65390
void IInstance::Destruct() {
    /* XP2 assembly
    0x2a65390: ud2
    */
    ::xp2::unimplemented(0x2a65390);
}

} // namespace GameCore::Player::Component
