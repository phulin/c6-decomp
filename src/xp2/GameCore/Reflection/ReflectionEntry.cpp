#include "xp2/GameCore/Reflection/ReflectionEntry.hpp"

namespace xp2::GameCore::Reflection {

// XP2 pending 0x290dd80
ReflectionEntry::~ReflectionEntry() {
    /* XP2 assembly
    0x290dd80: add    rdi,0x20
    0x290dd84: jmp    1e89350 <eastl::vector<GameCore::Reflection::ReflectionFieldEntry, eastl::allocator>::~vector()@plt>
    */
    xp2::unimplemented(0x290dd80);
}

} // namespace xp2::GameCore::Reflection
