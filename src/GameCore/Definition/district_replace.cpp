#include "GameCore/Definition/district_replace.hpp"

namespace GameCore::Definition {

// XP2 pending 0x21f5320
void DistrictReplace::SetCivUniqueDistrictType(const char * civUniqueDistrictType) {
    /* XP2 assembly
    0x21f5320: push   r14
    0x21f5322: push   rbx
    0x21f5323: push   rax
    0x21f5324: mov    rbx,rsi
    0x21f5327: mov    r14,rdi
    0x21f532a: lea    rdi,[r14+0x20]
    0x21f532e: test   rbx,rbx
    0x21f5331: je     21f5345
    0x21f5333: mov    rsi,rbx
    0x21f5336: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f533b: mov    rdi,rbx
    0x21f533e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21f5343: jmp    21f534c
    0x21f5345: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21f534a: xor    eax,eax
    0x21f534c: mov    DWORD PTR [r14+0x18],eax
    0x21f5350: add    rsp,0x8
    0x21f5354: pop    rbx
    0x21f5355: pop    r14
    0x21f5357: ret
    */
    ::xp2::unimplemented(0x21f5320);
}

// XP2 pending 0x21f5360
void DistrictReplace::SetReplacesDistrictType(const char * replacesDistrictType) {
    /* XP2 assembly
    0x21f5360: add    rdi,0x28
    0x21f5364: test   rsi,rsi
    0x21f5367: je     21f536e
    0x21f5369: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f536e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    ::xp2::unimplemented(0x21f5360);
}

// XP2 pending 0x222ffb0
void DistrictReplace::Construct() {
    /* XP2 assembly
    0x222ffb0: push   r15
    0x222ffb2: push   r14
    0x222ffb4: push   rbx
    0x222ffb5: mov    rbx,rdi
    0x222ffb8: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x222ffbd: mov    rax,QWORD PTR [rip+0x18e7dd4]        # 3b17d98 <vtable for GameCore::Definition::DistrictReplace+0xf3530>
    0x222ffc4: add    rax,0x10
    0x222ffc8: mov    QWORD PTR [rbx],rax
    0x222ffcb: lea    r14,[rbx+0x20]
    0x222ffcf: mov    rdi,r14
    0x222ffd2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222ffd7: lea    rdi,[rbx+0x28]
    0x222ffdb: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222ffe0: pop    rbx
    0x222ffe1: pop    r14
    0x222ffe3: pop    r15
    0x222ffe5: ret
    0x222ffe6: mov    r15,rax
    0x222ffe9: mov    rdi,r14
    0x222ffec: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x222fff1: jmp    222fff6
    0x222fff3: mov    r15,rax
    0x222fff6: mov    rdi,rbx
    0x222fff9: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x222fffe: mov    rdi,r15
    0x2230001: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x222ffb0);
}

// XP2 pending 0x2230010
void DistrictReplace::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2230010: mov    DWORD PTR [rdi+0x10],esi
    0x2230013: ret
    */
    ::xp2::unimplemented(0x2230010);
}

// XP2 pending 0x227b0a0
// XP2 pending 0x227b0d0
void DistrictReplace::Destruct() {
    /* XP2 assembly
    0x227b0a0: push   rbx
    0x227b0a1: mov    rbx,rdi
    0x227b0a4: mov    rax,QWORD PTR [rip+0x189cced]        # 3b17d98 <vtable for GameCore::Definition::DistrictReplace+0xf3530>
    0x227b0ab: add    rax,0x10
    0x227b0af: mov    QWORD PTR [rbx],rax
    0x227b0b2: lea    rdi,[rbx+0x28]
    0x227b0b6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227b0bb: lea    rdi,[rbx+0x20]
    0x227b0bf: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227b0c4: mov    rdi,rbx
    0x227b0c7: pop    rbx
    0x227b0c8: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227b0d0: push   rbx
    0x227b0d1: mov    rbx,rdi
    0x227b0d4: call   1e51b30 <GameCore::Definition::DistrictReplace::~DistrictReplace()@plt>
    0x227b0d9: mov    rdi,rbx
    0x227b0dc: pop    rbx
    0x227b0dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227b0a0);
}

// XP2 pending 0x228f240
int32_t DistrictReplace::GetDatabaseRowId() const {
    /* XP2 assembly
    0x228f240: mov    eax,DWORD PTR [rdi+0x10]
    0x228f243: ret
    */
    ::xp2::unimplemented(0x228f240);
}

// XP2 pending 0x228f9d0
void DistrictReplace::SetBaseDistrictReference(const GameCore::Definition::District * baseDistrictReference) {
    /* XP2 assembly
    0x228f9d0: mov    QWORD PTR [rdi+0x30],rsi
    0x228f9d4: ret
    */
    ::xp2::unimplemented(0x228f9d0);
}

// XP2 pending 0x228fa00
void DistrictReplace::SetReplacementDistrictReference(const GameCore::Definition::District * replacementDistrictReference) {
    /* XP2 assembly
    0x228fa00: mov    QWORD PTR [rdi+0x38],rsi
    0x228fa04: ret
    */
    ::xp2::unimplemented(0x228fa00);
}

// XP2 pending 0x22c4d90
void DistrictReplace::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22c4d90: mov    DWORD PTR [rdi+0x14],esi
    0x22c4d93: ret
    */
    ::xp2::unimplemented(0x22c4d90);
}

// XP2 pending 0x231bb40
void DistrictReplace::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231bb40: push   r14
    0x231bb42: push   rbx
    0x231bb43: push   rax
    0x231bb44: mov    r14,rsi
    0x231bb47: mov    rbx,rdi
    0x231bb4a: call   1f32cd0 <GameCore::Definition::DistrictReplace::GetTypeName() const@plt>
    0x231bb4f: mov    rdi,rbx
    0x231bb52: mov    rsi,r14
    0x231bb55: mov    rdx,rax
    0x231bb58: add    rsp,0x8
    0x231bb5c: pop    rbx
    0x231bb5d: pop    r14
    0x231bb5f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231bb40);
}

// XP2 pending 0x231bb70
const char * DistrictReplace::GetTypeName() const {
    /* XP2 assembly
    0x231bb70: add    rdi,0x20
    0x231bb74: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    ::xp2::unimplemented(0x231bb70);
}

} // namespace GameCore::Definition
