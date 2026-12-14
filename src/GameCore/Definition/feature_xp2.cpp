#include "GameCore/Definition/feature_xp2.hpp"

namespace GameCore::Definition {

// XP2 pending 0x21f9690
void Feature_XP2::SetFeatureType(const char * featureType) {
    /* XP2 assembly
    0x21f9690: push   r14
    0x21f9692: push   rbx
    0x21f9693: push   rax
    0x21f9694: mov    rbx,rsi
    0x21f9697: mov    r14,rdi
    0x21f969a: lea    rdi,[r14+0x20]
    0x21f969e: test   rbx,rbx
    0x21f96a1: je     21f96b5
    0x21f96a3: mov    rsi,rbx
    0x21f96a6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f96ab: mov    rdi,rbx
    0x21f96ae: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21f96b3: jmp    21f96bc
    0x21f96b5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21f96ba: xor    eax,eax
    0x21f96bc: mov    DWORD PTR [r14+0x18],eax
    0x21f96c0: add    rsp,0x8
    0x21f96c4: pop    rbx
    0x21f96c5: pop    r14
    0x21f96c7: ret
    */
    ::xp2::unimplemented(0x21f9690);
}

// XP2 pending 0x2234e30
void Feature_XP2::Construct() {
    /* XP2 assembly
    0x2234e30: push   r14
    0x2234e32: push   rbx
    0x2234e33: push   rax
    0x2234e34: mov    rbx,rdi
    0x2234e37: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2234e3c: mov    rax,QWORD PTR [rip+0x18d8ecd]        # 3b0dd10 <vtable for GameCore::Definition::Feature_XP2+0xe8da8>
    0x2234e43: add    rax,0x10
    0x2234e47: mov    QWORD PTR [rbx],rax
    0x2234e4a: lea    rdi,[rbx+0x20]
    0x2234e4e: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2234e53: add    rsp,0x8
    0x2234e57: pop    rbx
    0x2234e58: pop    r14
    0x2234e5a: ret
    0x2234e5b: mov    r14,rax
    0x2234e5e: mov    rdi,rbx
    0x2234e61: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2234e66: mov    rdi,r14
    0x2234e69: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2234e30);
}

// XP2 pending 0x2234e70
void Feature_XP2::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2234e70: mov    DWORD PTR [rdi+0x10],esi
    0x2234e73: ret
    */
    ::xp2::unimplemented(0x2234e70);
}

// XP2 pending 0x2234e80
void Feature_XP2::SetIsEruptable(bool eruptable) {
    /* XP2 assembly
    0x2234e80: mov    al,BYTE PTR [rdi+0x28]
    0x2234e83: and    al,0xfe
    0x2234e85: or     al,sil
    0x2234e88: mov    BYTE PTR [rdi+0x28],al
    0x2234e8b: ret
    */
    ::xp2::unimplemented(0x2234e80);
}

// XP2 pending 0x2234e90
void Feature_XP2::SetIsValidDistrictPlacement(bool validDistrictPlacement) {
    /* XP2 assembly
    0x2234e90: mov    al,BYTE PTR [rdi+0x28]
    0x2234e93: add    sil,sil
    0x2234e96: and    al,0xfd
    0x2234e98: or     al,sil
    0x2234e9b: mov    BYTE PTR [rdi+0x28],al
    0x2234e9e: ret
    */
    ::xp2::unimplemented(0x2234e90);
}

// XP2 pending 0x2234ea0
void Feature_XP2::SetIsValidForReplacement(bool validForReplacement) {
    /* XP2 assembly
    0x2234ea0: mov    al,BYTE PTR [rdi+0x28]
    0x2234ea3: shl    sil,0x2
    0x2234ea7: and    al,0xfb
    0x2234ea9: or     al,sil
    0x2234eac: mov    BYTE PTR [rdi+0x28],al
    0x2234eaf: ret
    */
    ::xp2::unimplemented(0x2234ea0);
}

// XP2 pending 0x2234eb0
void Feature_XP2::SetIsValidWonderPlacement(bool validWonderPlacement) {
    /* XP2 assembly
    0x2234eb0: mov    al,BYTE PTR [rdi+0x28]
    0x2234eb3: shl    sil,0x3
    0x2234eb7: and    al,0xf7
    0x2234eb9: or     al,sil
    0x2234ebc: mov    BYTE PTR [rdi+0x28],al
    0x2234ebf: ret
    */
    ::xp2::unimplemented(0x2234eb0);
}

// XP2 pending 0x2234ec0
void Feature_XP2::SetIsVolcano(bool volcano) {
    /* XP2 assembly
    0x2234ec0: mov    al,BYTE PTR [rdi+0x28]
    0x2234ec3: shl    sil,0x4
    0x2234ec7: and    al,0xef
    0x2234ec9: or     al,sil
    0x2234ecc: mov    BYTE PTR [rdi+0x28],al
    0x2234ecf: ret
    */
    ::xp2::unimplemented(0x2234ec0);
}

// XP2 pending 0x227bff0
// XP2 pending 0x227c020
void Feature_XP2::Destruct() {
    /* XP2 assembly
    0x227bff0: push   rbx
    0x227bff1: mov    rbx,rdi
    0x227bff4: mov    rax,QWORD PTR [rip+0x1891d15]        # 3b0dd10 <vtable for GameCore::Definition::Feature_XP2+0xe8da8>
    0x227bffb: add    rax,0x10
    0x227bfff: mov    QWORD PTR [rbx],rax
    0x227c002: lea    rdi,[rbx+0x20]
    0x227c006: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227c00b: mov    rdi,rbx
    0x227c00e: pop    rbx
    0x227c00f: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227c020: push   rbx
    0x227c021: mov    rbx,rdi
    0x227c024: call   1f728d0 <GameCore::Definition::Feature_XP2::~Feature_XP2()@plt>
    0x227c029: mov    rdi,rbx
    0x227c02c: pop    rbx
    0x227c02d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227bff0);
}

// XP2 pending 0x22cca70
void Feature_XP2::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22cca70: mov    DWORD PTR [rdi+0x14],esi
    0x22cca73: ret
    */
    ::xp2::unimplemented(0x22cca70);
}

// XP2 pending 0x231c030
void Feature_XP2::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231c030: push   r14
    0x231c032: push   rbx
    0x231c033: push   rax
    0x231c034: mov    r14,rsi
    0x231c037: mov    rbx,rdi
    0x231c03a: call   1e00d10 <GameCore::Definition::Feature_XP2::GetTypeName() const@plt>
    0x231c03f: mov    rdi,rbx
    0x231c042: mov    rsi,r14
    0x231c045: mov    rdx,rax
    0x231c048: add    rsp,0x8
    0x231c04c: pop    rbx
    0x231c04d: pop    r14
    0x231c04f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231c030);
}

// XP2 pending 0x231c060
const char * Feature_XP2::GetTypeName() const {
    /* XP2 assembly
    0x231c060: add    rdi,0x20
    0x231c064: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    ::xp2::unimplemented(0x231c060);
}

} // namespace GameCore::Definition
