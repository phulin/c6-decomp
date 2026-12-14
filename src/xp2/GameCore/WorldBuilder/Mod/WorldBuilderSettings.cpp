#include "xp2/GameCore/WorldBuilder/Mod/WorldBuilderSettings.hpp"

namespace xp2::GameCore::WorldBuilder::Mod {

// XP2 pending 0x2d67c70
WorldBuilderSettings::WorldBuilderSettings() {
    /* XP2 assembly
    0x2d67c70: push   rbx
    0x2d67c71: mov    rbx,rdi
    0x2d67c74: call   1f4a720 <GameCore::WorldBuilder::Mod::CommonData::CommonData()@plt>
    0x2d67c79: add    rbx,0x8
    0x2d67c7d: mov    rdi,rbx
    0x2d67c80: pop    rbx
    0x2d67c81: jmp    1f12bf0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::BasicT()@plt>
    */
    xp2::unimplemented(0x2d67c70);
}

// XP2 pending 0x2d67c90
void WorldBuilderSettings::SetID(const char * pszID) {
    /* XP2 assembly
    0x2d67c90: mov    rax,rsi
    0x2d67c93: lea    rsi,[rdi+0x8]
    0x2d67c97: mov    rdx,rax
    0x2d67c9a: jmp    1f14f50 <GameCore::WorldBuilder::Mod::CommonData::SetString(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>&, char const*)@plt>
    */
    xp2::unimplemented(0x2d67c90);
}

// XP2 pending 0x2d68320
WorldBuilderSettings::~WorldBuilderSettings() {
    /* XP2 assembly
    0x2d68320: add    rdi,0x8
    0x2d68324: jmp    1e07520 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::~BasicT()@plt>
    */
    xp2::unimplemented(0x2d68320);
}

// XP2 pending 0x2d69b30
const String::BasicU8 & WorldBuilderSettings::GetID() const {
    /* XP2 assembly
    0x2d69b30: lea    rax,[rdi+0x8]
    0x2d69b34: ret
    */
    xp2::unimplemented(0x2d69b30);
}

} // namespace xp2::GameCore::WorldBuilder::Mod
