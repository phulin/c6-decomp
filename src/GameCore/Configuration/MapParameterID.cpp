#include "GameCore/Configuration/MapParameterID.hpp"
#include "XP2/Types.hpp"

namespace GameCore::Configuration {

// XP2 pending 0x2d5dcb0
MapParameterID::MapParameterID(unsigned int objectID) {
    /* XP2 assembly
    0x2d5dcb0: mov    eax,esi
    0x2d5dcb2: mov    esi,0xffffffff
    0x2d5dcb7: mov    ecx,0x4b
    0x2d5dcbc: mov    edx,eax
    0x2d5dcbe: jmp    1ed06e0 <GameCore::Player::ComponentID::ComponentID(GameCore::PlayerTypes, unsigned int, GameCore::Player::ComponentID::Type)@plt>
    */
    xp2::unimplemented(0x2d5dcb0);
}

} // namespace GameCore::Configuration
