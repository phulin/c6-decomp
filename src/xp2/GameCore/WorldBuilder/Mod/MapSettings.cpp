#include "xp2/GameCore/WorldBuilder/Mod/MapSettings.hpp"

namespace xp2::GameCore::WorldBuilder::Mod {

// XP2 pending 0x2d67590
MapSettings::MapSettings() {
    /* XP2 assembly
    0x2d67590: push   r15
    0x2d67592: push   r14
    0x2d67594: push   rbx
    0x2d67595: mov    rbx,rdi
    0x2d67598: call   1f4a720 <GameCore::WorldBuilder::Mod::CommonData::CommonData()@plt>
    0x2d6759d: lea    r14,[rbx+0x8]
    0x2d675a1: mov    rdi,r14
    0x2d675a4: call   1f12bf0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::BasicT()@plt>
    0x2d675a9: lea    r15,[rbx+0x10]
    0x2d675ad: mov    rdi,r15
    0x2d675b0: call   1f12bf0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::BasicT()@plt>
    0x2d675b5: add    rbx,0x18
    0x2d675b9: mov    rdi,rbx
    0x2d675bc: call   1f12bf0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::BasicT()@plt>
    0x2d675c1: pop    rbx
    0x2d675c2: pop    r14
    0x2d675c4: pop    r15
    0x2d675c6: ret
    0x2d675c7: mov    rbx,rax
    0x2d675ca: mov    rdi,r15
    0x2d675cd: call   1e07520 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::~BasicT()@plt>
    0x2d675d2: jmp    2d675d7
    0x2d675d4: mov    rbx,rax
    0x2d675d7: mov    rdi,r14
    0x2d675da: call   1e07520 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::~BasicT()@plt>
    0x2d675df: mov    rdi,rbx
    0x2d675e2: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d67590);
}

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

// XP2 pending 0x2d68330
MapSettings::~MapSettings() {
    /* XP2 assembly
    0x2d68330: push   rbx
    0x2d68331: mov    rbx,rdi
    0x2d68334: lea    rdi,[rbx+0x18]
    0x2d68338: call   1e07520 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::~BasicT()@plt>
    0x2d6833d: lea    rdi,[rbx+0x10]
    0x2d68341: call   1e07520 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::~BasicT()@plt>
    0x2d68346: add    rbx,0x8
    0x2d6834a: mov    rdi,rbx
    0x2d6834d: pop    rbx
    0x2d6834e: jmp    1e07520 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::~BasicT()@plt>
    */
    xp2::unimplemented(0x2d68330);
}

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

} // namespace xp2::GameCore::WorldBuilder::Mod
