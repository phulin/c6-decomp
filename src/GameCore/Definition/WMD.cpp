#include "GameCore/Definition/WMD.hpp"

namespace GameCore::Definition {

// XP2 pending 0x20e3270
const char * WMD::GetTypeName() const {
    /* XP2 assembly
    0x20e3270: add    rdi,0x38
    0x20e3274: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x20e3270);
}

// XP2 pending 0x221f370
void WMD::SetName(const char * name) {
    /* XP2 assembly
    0x221f370: add    rdi,0x30
    0x221f374: test   rsi,rsi
    0x221f377: je     221f37e
    0x221f379: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221f37e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x221f370);
}

// XP2 pending 0x221f390
void WMD::SetWeaponType(const char * weaponType) {
    /* XP2 assembly
    0x221f390: push   r14
    0x221f392: push   rbx
    0x221f393: push   rax
    0x221f394: mov    rbx,rsi
    0x221f397: mov    r14,rdi
    0x221f39a: lea    rdi,[r14+0x38]
    0x221f39e: test   rbx,rbx
    0x221f3a1: je     221f3b5
    0x221f3a3: mov    rsi,rbx
    0x221f3a6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221f3ab: mov    rdi,rbx
    0x221f3ae: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x221f3b3: jmp    221f3bc
    0x221f3b5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x221f3ba: xor    eax,eax
    0x221f3bc: mov    DWORD PTR [r14+0x18],eax
    0x221f3c0: add    rsp,0x8
    0x221f3c4: pop    rbx
    0x221f3c5: pop    r14
    0x221f3c7: ret
    */
    xp2::unimplemented(0x221f390);
}

// Linux XP2 RVA 0x22778d0
WMD::WMD() = default;

// Linux XP2 RVA 0x2281da0
// Linux XP2 RVA 0x2281dd0
WMD::~WMD() = default;

// XP2 pending 0x231f440
void WMD::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231f440: push   r14
    0x231f442: push   rbx
    0x231f443: push   rax
    0x231f444: mov    r14,rsi
    0x231f447: mov    rbx,rdi
    0x231f44a: call   1f2ecd0 <GameCore::Definition::WMD::GetTypeName() const@plt>
    0x231f44f: mov    rdi,rbx
    0x231f452: mov    rsi,r14
    0x231f455: mov    rdx,rax
    0x231f458: add    rsp,0x8
    0x231f45c: pop    rbx
    0x231f45d: pop    r14
    0x231f45f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    xp2::unimplemented(0x231f440);
}

// XP2 pending 0x295c090
const char * WMD::GetName() const {
    /* XP2 assembly
    0x295c090: add    rdi,0x30
    0x295c094: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x295c090);
}

} // namespace GameCore::Definition
