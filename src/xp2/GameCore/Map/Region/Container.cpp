#include "xp2/GameCore/Map/Region/Container.hpp"

namespace xp2::GameCore::Map::Region {

// XP2 pending 0x2127a30
xp2::Type<"GameCore::Map::Region::Container::const_iterator"> Container::begin() const {
    /* XP2 assembly
    0x2127a30: add    rdi,0x8
    0x2127a34: jmp    1f8d100 <RecycledIDContainer<GameCore::Map::Region::Instance, 8u, 16u>::Begin() const@plt>
    */
    xp2::unimplemented(0x2127a30);
}

// XP2 pending 0x2127a40
xp2::Type<"GameCore::Map::Region::Container::const_iterator"> Container::end() const {
    /* XP2 assembly
    0x2127a40: add    rdi,0x8
    0x2127a44: jmp    1ebee50 <RecycledIDContainer<GameCore::Map::Region::Instance, 8u, 16u>::End() const@plt>
    */
    xp2::unimplemented(0x2127a40);
}

// XP2 pending 0x2d06470
xp2::Type<"GameCore::Map::Region::Container::iterator"> Container::begin() {
    /* XP2 assembly
    0x2d06470: add    rdi,0x8
    0x2d06474: jmp    1ee0cd0 <RecycledIDContainer<GameCore::Map::Region::Instance, 8u, 16u>::Begin()@plt>
    */
    xp2::unimplemented(0x2d06470);
}

// XP2 pending 0x2d06480
xp2::Type<"GameCore::Map::Region::Container::iterator"> Container::end() {
    /* XP2 assembly
    0x2d06480: add    rdi,0x8
    0x2d06484: jmp    1f5db30 <RecycledIDContainer<GameCore::Map::Region::Instance, 8u, 16u>::End()@plt>
    */
    xp2::unimplemented(0x2d06480);
}

// XP2 pending 0x2d09920
Container::~Container() {
    /* XP2 assembly
    0x2d09920: push   rbx
    0x2d09921: mov    rbx,rdi
    0x2d09924: lea    rdi,[rbx+0x50]
    0x2d09928: call   1e56ae0 <RecycledIDContainer<GameCore::Map::Region::Chokepoint, 8u, 16u>::~RecycledIDContainer()@plt>
    0x2d0992d: add    rbx,0x8
    0x2d09931: mov    rdi,rbx
    0x2d09934: pop    rbx
    0x2d09935: jmp    1eafe30 <RecycledIDContainer<GameCore::Map::Region::Instance, 8u, 16u>::~RecycledIDContainer()@plt>
    */
    xp2::unimplemented(0x2d09920);
}

} // namespace xp2::GameCore::Map::Region
