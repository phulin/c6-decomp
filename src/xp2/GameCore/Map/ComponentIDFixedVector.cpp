#include "xp2/GameCore/Map/ComponentIDFixedVector.hpp"

namespace xp2::GameCore::Map {

// XP2 pending 0x24272d0
ComponentIDFixedVector::ComponentIDFixedVector(const GameCore::Map::ComponentIDFixedVector &) {
    /* XP2 assembly
    0x24272d0: jmp    1e1d570 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::Vector(Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> > const&)@plt>
    */
    xp2::unimplemented(0x24272d0);
}

// XP2 pending 0x27c4560
GameCore::Map::ComponentIDFixedVector & ComponentIDFixedVector::operator=(const GameCore::Map::ComponentIDFixedVector &) {
    /* XP2 assembly
    0x27c4560: push   rbx
    0x27c4561: mov    rbx,rdi
    0x27c4564: call   1eba0d0 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::operator=(Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> > const&)@plt>
    0x27c4569: mov    rax,rbx
    0x27c456c: pop    rbx
    0x27c456d: ret
    */
    xp2::unimplemented(0x27c4560);
}

// XP2 pending 0x2a4eec0
ComponentIDFixedVector::ComponentIDFixedVector() {
    /* XP2 assembly
    0x2a4eec0: jmp    1f6c0b0 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::Vector()@plt>
    */
    xp2::unimplemented(0x2a4eec0);
}

} // namespace xp2::GameCore::Map
