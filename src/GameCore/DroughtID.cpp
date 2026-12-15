#include "GameCore/DroughtID.hpp"
#include "XP2/Types.hpp"

namespace GameCore {

// Linux XP2 RVA 0x27306a0
DroughtID::DroughtID(unsigned int objectID) : Player::ComponentID{-1, 0x53, objectID} {}

// XP2 pending 0x273bb30
GameCore::DroughtID & DroughtID::operator=(const GameCore::DroughtID &) {
    /* XP2 assembly
    0x273bb30: push   rbx
    0x273bb31: mov    rbx,rdi
    0x273bb34: call   1faf400 <GameCore::Player::ComponentID::operator=(GameCore::Player::ComponentID const&)@plt>
    0x273bb39: mov    rax,rbx
    0x273bb3c: pop    rbx
    0x273bb3d: ret
    */
    xp2::unimplemented(0x273bb30);
}

// Linux XP2 RVA 0x273bc30
DroughtID::DroughtID(const DroughtID&) = default;

// XP2 pending 0x273c5e0
DroughtID::DroughtID(GameCore::DroughtID &&) {
    /* XP2 assembly
    0x273c5e0: jmp    1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    */
    xp2::unimplemented(0x273c5e0);
}

// XP2 pending 0x273c710
GameCore::DroughtID & DroughtID::operator=(GameCore::DroughtID &&) {
    /* XP2 assembly
    0x273c710: push   rbx
    0x273c711: mov    rbx,rdi
    0x273c714: call   1faf400 <GameCore::Player::ComponentID::operator=(GameCore::Player::ComponentID const&)@plt>
    0x273c719: mov    rax,rbx
    0x273c71c: pop    rbx
    0x273c71d: ret
    */
    xp2::unimplemented(0x273c710);
}

// XP2 pending 0x2973ff0
DroughtID::DroughtID() {
    /* XP2 assembly
    0x2973ff0: push   rbx
    0x2973ff1: mov    rbx,rdi
    0x2973ff4: call   1ec5980 <GameCore::Player::ComponentID::ComponentID()@plt>
    0x2973ff9: mov    WORD PTR [rbx+0x2],0x53
    0x2973fff: pop    rbx
    0x2974000: ret
    */
    xp2::unimplemented(0x2973ff0);
}

} // namespace GameCore
