#include "GameCore/WorldBuilder/Mod/MapSettings.hpp"

namespace GameCore::WorldBuilder::Mod {

// Linux XP2 RVA 0x2d67590
MapSettings::MapSettings() = default;

// XP2 pending 0x2d675f0
void MapSettings::SetID(const char * pszID) {
    /* XP2 assembly
    0x2d675f0: mov    rax,rsi
    0x2d675f3: lea    rsi,[rdi+0x8]
    0x2d675f7: mov    rdx,rax
    0x2d675fa: jmp    1f14f50 <GameCore::WorldBuilder::Mod::CommonData::SetString(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>&, char const*)@plt>
    */
    xp2::unimplemented(0x2d675f0);
}

// XP2 pending 0x2d67600
void MapSettings::SetName(const char * pszName) {
    /* XP2 assembly
    0x2d67600: mov    rax,rsi
    0x2d67603: lea    rsi,[rdi+0x10]
    0x2d67607: mov    rdx,rax
    0x2d6760a: jmp    1f14f50 <GameCore::WorldBuilder::Mod::CommonData::SetString(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>&, char const*)@plt>
    */
    xp2::unimplemented(0x2d67600);
}

// XP2 pending 0x2d67610
void MapSettings::SetDescription(const char * pszDescription) {
    /* XP2 assembly
    0x2d67610: mov    rax,rsi
    0x2d67613: lea    rsi,[rdi+0x18]
    0x2d67617: mov    rdx,rax
    0x2d6761a: jmp    1f14f50 <GameCore::WorldBuilder::Mod::CommonData::SetString(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>&, char const*)@plt>
    */
    xp2::unimplemented(0x2d67610);
}

// XP2 pending 0x2d67620
void MapSettings::Clear() {
    /* XP2 assembly
    0x2d67620: push   rbx
    0x2d67621: mov    rbx,rdi
    0x2d67624: lea    rdi,[rbx+0x8]
    0x2d67628: call   1e44cf0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::Empty()@plt>
    0x2d6762d: lea    rdi,[rbx+0x10]
    0x2d67631: call   1e44cf0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::Empty()@plt>
    0x2d67636: add    rbx,0x18
    0x2d6763a: mov    rdi,rbx
    0x2d6763d: pop    rbx
    0x2d6763e: jmp    1e44cf0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::Empty()@plt>
    */
    xp2::unimplemented(0x2d67620);
}

// Linux XP2 RVA 0x2d68330
MapSettings::~MapSettings() = default;

// XP2 pending 0x2d69b40
const String::BasicU8 & MapSettings::GetName() const {
    /* XP2 assembly
    0x2d69b40: lea    rax,[rdi+0x10]
    0x2d69b44: ret
    */
    xp2::unimplemented(0x2d69b40);
}

// XP2 pending 0x2d69b50
const String::BasicU8 & MapSettings::GetDescription() const {
    /* XP2 assembly
    0x2d69b50: lea    rax,[rdi+0x18]
    0x2d69b54: ret
    */
    xp2::unimplemented(0x2d69b50);
}

// XP2 pending 0x2d69b60
const String::BasicU8 & MapSettings::GetID() const {
    /* XP2 assembly
    0x2d69b60: lea    rax,[rdi+0x8]
    0x2d69b64: ret
    */
    xp2::unimplemented(0x2d69b60);
}

} // namespace GameCore::WorldBuilder::Mod
