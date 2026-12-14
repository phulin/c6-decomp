#include "xp2/GameCore/Map/Area/Container.hpp"

namespace xp2::GameCore::Map::Area {

// XP2 pending 0x2cec5b0
Container::~Container() {
    /* XP2 assembly
    0x2cec5b0: add    rdi,0x8
    0x2cec5b4: jmp    1eac380 <RecycledIDContainer<GameCore::Map::Area::Instance, 8u, 16u>::~RecycledIDContainer()@plt>
    */
    xp2::unimplemented(0x2cec5b0);
}

} // namespace xp2::GameCore::Map::Area
