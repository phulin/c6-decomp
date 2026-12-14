#include "GameCore/Definition/Visibility_XP2.hpp"

namespace GameCore::Definition {

// XP2 pending 0x221f0f0
void Visibility_XP2::SetVisibilityType(const char * visibilityType) {
    /* XP2 assembly
    0x221f0f0: push   r14
    0x221f0f2: push   rbx
    0x221f0f3: push   rax
    0x221f0f4: mov    rbx,rsi
    0x221f0f7: mov    r14,rdi
    0x221f0fa: lea    rdi,[r14+0x20]
    0x221f0fe: test   rbx,rbx
    0x221f101: je     221f115
    0x221f103: mov    rsi,rbx
    0x221f106: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221f10b: mov    rdi,rbx
    0x221f10e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x221f113: jmp    221f11c
    0x221f115: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x221f11a: xor    eax,eax
    0x221f11c: mov    DWORD PTR [r14+0x18],eax
    0x221f120: add    rsp,0x8
    0x221f124: pop    rbx
    0x221f125: pop    r14
    0x221f127: ret
    */
    xp2::unimplemented(0x221f0f0);
}

// Linux XP2 RVA 0x22777d0
Visibility_XP2::Visibility_XP2() = default;

// Linux XP2 RVA 0x2281d00
// Linux XP2 RVA 0x2281d30
Visibility_XP2::~Visibility_XP2() = default;

// XP2 pending 0x231f320
void Visibility_XP2::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231f320: push   r14
    0x231f322: push   rbx
    0x231f323: push   rax
    0x231f324: mov    r14,rsi
    0x231f327: mov    rbx,rdi
    0x231f32a: call   1e6bc90 <GameCore::Definition::Visibility_XP2::GetTypeName() const@plt>
    0x231f32f: mov    rdi,rbx
    0x231f332: mov    rsi,r14
    0x231f335: mov    rdx,rax
    0x231f338: add    rsp,0x8
    0x231f33c: pop    rbx
    0x231f33d: pop    r14
    0x231f33f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    xp2::unimplemented(0x231f320);
}

// XP2 pending 0x231f350
const char * Visibility_XP2::GetTypeName() const {
    /* XP2 assembly
    0x231f350: add    rdi,0x20
    0x231f354: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x231f350);
}

} // namespace GameCore::Definition
