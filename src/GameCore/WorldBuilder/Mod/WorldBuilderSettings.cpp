#include "GameCore/WorldBuilder/Mod/WorldBuilderSettings.hpp"

namespace GameCore::WorldBuilder::Mod {

// Linux XP2 RVA 0x2d67c70
WorldBuilderSettings::WorldBuilderSettings() = default;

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

// Linux XP2 RVA 0x2d68320
WorldBuilderSettings::~WorldBuilderSettings() = default;

// XP2 pending 0x2d69b30
const String::BasicU8 & WorldBuilderSettings::GetID() const {
    /* XP2 assembly
    0x2d69b30: lea    rax,[rdi+0x8]
    0x2d69b34: ret
    */
    xp2::unimplemented(0x2d69b30);
}

} // namespace GameCore::WorldBuilder::Mod
