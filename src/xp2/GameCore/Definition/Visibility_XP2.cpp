#include "xp2/GameCore/Definition/Visibility_XP2.hpp"

namespace xp2::GameCore::Definition {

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

// XP2 pending 0x22777d0
Visibility_XP2::Visibility_XP2() {
    /* XP2 assembly
    0x22777d0: push   r14
    0x22777d2: push   rbx
    0x22777d3: push   rax
    0x22777d4: mov    rbx,rdi
    0x22777d7: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x22777dc: mov    rax,QWORD PTR [rip+0x1896075]        # 3b0d858 <vtable for GameCore::Definition::Visibility_XP2+0xe54f0>
    0x22777e3: add    rax,0x10
    0x22777e7: mov    QWORD PTR [rbx],rax
    0x22777ea: lea    rdi,[rbx+0x20]
    0x22777ee: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22777f3: add    rsp,0x8
    0x22777f7: pop    rbx
    0x22777f8: pop    r14
    0x22777fa: ret
    0x22777fb: mov    r14,rax
    0x22777fe: mov    rdi,rbx
    0x2277801: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2277806: mov    rdi,r14
    0x2277809: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x22777d0);
}

// XP2 pending 0x2277810
void Visibility_XP2::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2277810: mov    DWORD PTR [rdi+0x10],esi
    0x2277813: ret
    */
    xp2::unimplemented(0x2277810);
}

// XP2 pending 0x2277820
void Visibility_XP2::SetIsEspionageViewAll(bool espionageViewAll) {
    /* XP2 assembly
    0x2277820: mov    al,BYTE PTR [rdi+0x28]
    0x2277823: and    al,0xfe
    0x2277825: or     al,sil
    0x2277828: mov    BYTE PTR [rdi+0x28],al
    0x227782b: ret
    */
    xp2::unimplemented(0x2277820);
}

// XP2 pending 0x2277830
void Visibility_XP2::SetIsEspionageViewCapital(bool espionageViewCapital) {
    /* XP2 assembly
    0x2277830: mov    al,BYTE PTR [rdi+0x28]
    0x2277833: add    sil,sil
    0x2277836: and    al,0xfd
    0x2277838: or     al,sil
    0x227783b: mov    BYTE PTR [rdi+0x28],al
    0x227783e: ret
    */
    xp2::unimplemented(0x2277830);
}

// XP2 pending 0x2281d00
// XP2 pending 0x2281d30
Visibility_XP2::~Visibility_XP2() {
    /* XP2 assembly
    0x2281d00: push   rbx
    0x2281d01: mov    rbx,rdi
    0x2281d04: mov    rax,QWORD PTR [rip+0x188bb4d]        # 3b0d858 <vtable for GameCore::Definition::Visibility_XP2+0xe54f0>
    0x2281d0b: add    rax,0x10
    0x2281d0f: mov    QWORD PTR [rbx],rax
    0x2281d12: lea    rdi,[rbx+0x20]
    0x2281d16: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2281d1b: mov    rdi,rbx
    0x2281d1e: pop    rbx
    0x2281d1f: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x2281d30: push   rbx
    0x2281d31: mov    rbx,rdi
    0x2281d34: call   1eb2190 <GameCore::Definition::Visibility_XP2::~Visibility_XP2()@plt>
    0x2281d39: mov    rdi,rbx
    0x2281d3c: pop    rbx
    0x2281d3d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2281d00);
}

// XP2 pending 0x23180e0
void Visibility_XP2::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x23180e0: mov    DWORD PTR [rdi+0x14],esi
    0x23180e3: ret
    */
    xp2::unimplemented(0x23180e0);
}

// XP2 pending 0x2318610
uint32_t Visibility_XP2::GetTypeHash() const {
    /* XP2 assembly
    0x2318610: mov    eax,DWORD PTR [rdi+0x18]
    0x2318613: ret
    */
    xp2::unimplemented(0x2318610);
}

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

} // namespace xp2::GameCore::Definition
