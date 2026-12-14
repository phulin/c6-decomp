#include "xp2/GameCore/Map/FeatureLayout.hpp"

namespace xp2::GameCore::Map {

// XP2 pending 0x2a44120
FeatureLayout::~FeatureLayout() {
    /* XP2 assembly
    0x2a44120: add    rdi,0x8
    0x2a44124: jmp    1e00dc0 <eastl::vector<unsigned short, eastl::allocator>::~vector()@plt>
    */
    xp2::unimplemented(0x2a44120);
}

// XP2 pending 0x2a44220
FeatureLayout::FeatureLayout() {
    /* XP2 assembly
    0x2a44220: add    rdi,0x8
    0x2a44224: jmp    1e5b880 <eastl::vector<unsigned short, eastl::allocator>::vector()@plt>
    */
    xp2::unimplemented(0x2a44220);
}

} // namespace xp2::GameCore::Map
