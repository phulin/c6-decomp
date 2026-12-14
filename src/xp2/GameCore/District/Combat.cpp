#include "xp2/GameCore/District/Combat.hpp"

namespace xp2::GameCore::District {

// XP2 pending 0x2921270
Combat::Combat() {
    /* XP2 assembly
    0x2921270: jmp    1e2a1f0 <GameCore::ParentPtr<GameCore::District::Instance>::ParentPtr()@plt>
    */
    xp2::unimplemented(0x2921270);
}

// XP2 pending 0x2921280
Combat::~Combat() {
    /* XP2 assembly
    0x2921280: jmp    1ebb4b0 <GameCore::ParentPtr<GameCore::District::Instance>::~ParentPtr()@plt>
    */
    xp2::unimplemented(0x2921280);
}

} // namespace xp2::GameCore::District
