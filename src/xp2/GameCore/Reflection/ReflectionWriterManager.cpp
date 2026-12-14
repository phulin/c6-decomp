#include "xp2/GameCore/Reflection/ReflectionWriterManager.hpp"

namespace xp2::GameCore::Reflection {

// XP2 pending 0x290d850
ReflectionWriterManager::ReflectionWriterManager() {
    /* XP2 assembly
    0x290d850: jmp    1f1b9e0 <String::PaletteMap<GameCore::Reflection::ReflectionWriterType, String::PaletteAllocator<128u, Platform::StaticHeapAllocator<5, 0> > >::PaletteMap()@plt>
    */
    xp2::unimplemented(0x290d850);
}

// XP2 pending 0x290d860
ReflectionWriterManager::~ReflectionWriterManager() {
    /* XP2 assembly
    0x290d860: jmp    1e0f7e0 <String::PaletteT<String::PaletteAllocator<128u, Platform::StaticHeapAllocator<5, 0> >, GameCore::Reflection::ReflectionWriterType>::~PaletteT()@plt>
    */
    xp2::unimplemented(0x290d860);
}

} // namespace xp2::GameCore::Reflection
