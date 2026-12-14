#include "xp2/GameCore/WorldBuilder/Mod/LocalizationPair.hpp"

namespace xp2::GameCore::WorldBuilder::Mod {

// XP2 pending 0x2d465f0
const String::BasicU8 & LocalizationPair::GetID() const {
    /* XP2 assembly
    0x2d465f0: mov    rax,rdi
    0x2d465f3: ret
    */
    xp2::unimplemented(0x2d465f0);
}

// XP2 pending 0x2d46600
const String::BasicU8 & LocalizationPair::GetString() const {
    /* XP2 assembly
    0x2d46600: lea    rax,[rdi+0x8]
    0x2d46604: ret
    */
    xp2::unimplemented(0x2d46600);
}

// XP2 pending 0x2d67650
LocalizationPair::LocalizationPair() {
    /* XP2 assembly
    0x2d67650: push   r14
    0x2d67652: push   rbx
    0x2d67653: push   rax
    0x2d67654: mov    rbx,rdi
    0x2d67657: call   1f12bf0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::BasicT()@plt>
    0x2d6765c: lea    rdi,[rbx+0x8]
    0x2d67660: call   1f12bf0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::BasicT()@plt>
    0x2d67665: add    rsp,0x8
    0x2d67669: pop    rbx
    0x2d6766a: pop    r14
    0x2d6766c: ret
    0x2d6766d: mov    r14,rax
    0x2d67670: mov    rdi,rbx
    0x2d67673: call   1e07520 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::~BasicT()@plt>
    0x2d67678: mov    rdi,r14
    0x2d6767b: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d67650);
}

// XP2 pending 0x2d67680
bool LocalizationPair::SetID(const char * pszID) {
    /* XP2 assembly
    0x2d67680: jmp    2d67340 <GameCore::WorldBuilder::Mod::SetStringIfChanged(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>&, char const*)>
    */
    xp2::unimplemented(0x2d67680);
}

// XP2 pending 0x2d67690
bool LocalizationPair::SetString(const char * pszString) {
    /* XP2 assembly
    0x2d67690: add    rdi,0x8
    0x2d67694: jmp    2d67340 <GameCore::WorldBuilder::Mod::SetStringIfChanged(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>&, char const*)>
    */
    xp2::unimplemented(0x2d67690);
}

// XP2 pending 0x2d68230
LocalizationPair::~LocalizationPair() {
    /* XP2 assembly
    0x2d68230: push   rbx
    0x2d68231: mov    rbx,rdi
    0x2d68234: lea    rdi,[rbx+0x8]
    0x2d68238: call   1e07520 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::~BasicT()@plt>
    0x2d6823d: mov    rdi,rbx
    0x2d68240: pop    rbx
    0x2d68241: jmp    1e07520 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::~BasicT()@plt>
    */
    xp2::unimplemented(0x2d68230);
}

// XP2 pending 0x2d68510
LocalizationPair::LocalizationPair(GameCore::WorldBuilder::Mod::LocalizationPair &&) {
    /* XP2 assembly
    0x2d68510: push   r14
    0x2d68512: push   rbx
    0x2d68513: push   rax
    0x2d68514: mov    rbx,rsi
    0x2d68517: mov    r14,rdi
    0x2d6851a: call   1e3a4d0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>&&)@plt>
    0x2d6851f: lea    rdi,[r14+0x8]
    0x2d68523: add    rbx,0x8
    0x2d68527: mov    rsi,rbx
    0x2d6852a: call   1e3a4d0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>&&)@plt>
    0x2d6852f: add    rsp,0x8
    0x2d68533: pop    rbx
    0x2d68534: pop    r14
    0x2d68536: ret
    0x2d68537: mov    rbx,rax
    0x2d6853a: mov    rdi,r14
    0x2d6853d: call   1e07520 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::~BasicT()@plt>
    0x2d68542: mov    rdi,rbx
    0x2d68545: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d68510);
}

} // namespace xp2::GameCore::WorldBuilder::Mod
