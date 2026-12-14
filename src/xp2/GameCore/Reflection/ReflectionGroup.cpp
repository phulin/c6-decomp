#include "xp2/GameCore/Reflection/ReflectionGroup.hpp"

namespace xp2::GameCore::Reflection {

// XP2 pending 0x290dcf0
ReflectionGroup::~ReflectionGroup() {
    /* XP2 assembly
    0x290dcf0: add    rdi,0x8
    0x290dcf4: jmp    1e896a0 <eastl::vector<GameCore::Reflection::ReflectionEntry, eastl::allocator>::~vector()@plt>
    */
    xp2::unimplemented(0x290dcf0);
}

} // namespace xp2::GameCore::Reflection
