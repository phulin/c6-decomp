#include "xp2/GameCore/WorldBuilder/Mod/CommonData.hpp"

namespace xp2::GameCore::WorldBuilder::Mod {

// XP2 pending 0x2d67310
void CommonData::SetString(String::BasicU8 & kDest, const char * pszSource) {
    /* XP2 assembly
    0x2d67310: push   rbx
    0x2d67311: mov    rbx,rdi
    0x2d67314: mov    rdi,rsi
    0x2d67317: mov    rsi,rdx
    0x2d6731a: call   2d67340 <GameCore::WorldBuilder::Mod::SetStringIfChanged(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>&, char const*)>
    0x2d6731f: test   al,al
    0x2d67321: je     2d67331
    0x2d67323: mov    esi,0x1
    0x2d67328: mov    rdi,rbx
    0x2d6732b: pop    rbx
    0x2d6732c: jmp    1eac660 <GameCore::WorldBuilder::Mod::CommonData::SetDirty(bool)@plt>
    0x2d67331: pop    rbx
    0x2d67332: ret
    */
    xp2::unimplemented(0x2d67310);
}

// XP2 pending 0x2d681b0
void CommonData::SetDirty(bool bState) {
    /* XP2 assembly
    0x2d681b0: mov    BYTE PTR [rdi],sil
    0x2d681b3: ret
    */
    xp2::unimplemented(0x2d681b0);
}

// XP2 pending 0x2d681c0
CommonData::CommonData() {
    /* XP2 assembly
    0x2d681c0: mov    BYTE PTR [rdi],0x0
    0x2d681c3: ret
    */
    xp2::unimplemented(0x2d681c0);
}

} // namespace xp2::GameCore::WorldBuilder::Mod
