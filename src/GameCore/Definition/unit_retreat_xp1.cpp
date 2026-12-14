#include "GameCore/Definition/unit_retreat_xp1.hpp"

namespace GameCore::Definition {

// XP2 pending 0x221df90
void UnitRetreat_XP1::SetBuildingType(const char * buildingType) {
    /* XP2 assembly
    0x221df90: push   r15
    0x221df92: push   r14
    0x221df94: push   rbx
    0x221df95: sub    rsp,0x10
    0x221df99: mov    rbx,rsi
    0x221df9c: mov    r14,rdi
    0x221df9f: test   rbx,rbx
    0x221dfa2: je     221dfd4
    0x221dfa4: lea    r15,[rsp+0x8]
    0x221dfa9: mov    rdi,r15
    0x221dfac: mov    rsi,rbx
    0x221dfaf: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x221dfb4: lea    rdi,[r14+0x38]
    0x221dfb8: mov    rsi,r15
    0x221dfbb: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x221dfc0: lea    rdi,[rsp+0x8]
    0x221dfc5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221dfca: mov    rdi,rbx
    0x221dfcd: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x221dfd2: jmp    221dfdf
    0x221dfd4: lea    rdi,[r14+0x38]
    0x221dfd8: call   1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x221dfdd: xor    eax,eax
    0x221dfdf: mov    DWORD PTR [r14+0x20],eax
    0x221dfe3: add    rsp,0x10
    0x221dfe7: pop    rbx
    0x221dfe8: pop    r14
    0x221dfea: pop    r15
    0x221dfec: ret
    0x221dfed: mov    rbx,rax
    0x221dff0: lea    rdi,[rsp+0x8]
    0x221dff5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221dffa: mov    rdi,rbx
    0x221dffd: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x221df90);
}

// XP2 pending 0x221e010
void UnitRetreat_XP1::SetImprovementType(const char * improvementType) {
    /* XP2 assembly
    0x221e010: push   r15
    0x221e012: push   r14
    0x221e014: push   rbx
    0x221e015: sub    rsp,0x10
    0x221e019: mov    rbx,rsi
    0x221e01c: mov    r14,rdi
    0x221e01f: test   rbx,rbx
    0x221e022: je     221e054
    0x221e024: lea    r15,[rsp+0x8]
    0x221e029: mov    rdi,r15
    0x221e02c: mov    rsi,rbx
    0x221e02f: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x221e034: lea    rdi,[r14+0x48]
    0x221e038: mov    rsi,r15
    0x221e03b: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x221e040: lea    rdi,[rsp+0x8]
    0x221e045: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221e04a: mov    rdi,rbx
    0x221e04d: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x221e052: jmp    221e05f
    0x221e054: lea    rdi,[r14+0x48]
    0x221e058: call   1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x221e05d: xor    eax,eax
    0x221e05f: mov    DWORD PTR [r14+0x24],eax
    0x221e063: add    rsp,0x10
    0x221e067: pop    rbx
    0x221e068: pop    r14
    0x221e06a: pop    r15
    0x221e06c: ret
    0x221e06d: mov    rbx,rax
    0x221e070: lea    rdi,[rsp+0x8]
    0x221e075: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221e07a: mov    rdi,rbx
    0x221e07d: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x221e010);
}

// XP2 pending 0x221e090
void UnitRetreat_XP1::SetUnitRetreatType(const char * unitRetreatType) {
    /* XP2 assembly
    0x221e090: push   r14
    0x221e092: push   rbx
    0x221e093: push   rax
    0x221e094: mov    rbx,rsi
    0x221e097: mov    r14,rdi
    0x221e09a: lea    rdi,[r14+0x28]
    0x221e09e: test   rbx,rbx
    0x221e0a1: je     221e0b5
    0x221e0a3: mov    rsi,rbx
    0x221e0a6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221e0ab: mov    rdi,rbx
    0x221e0ae: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x221e0b3: jmp    221e0bc
    0x221e0b5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x221e0ba: xor    eax,eax
    0x221e0bc: mov    DWORD PTR [r14+0x18],eax
    0x221e0c0: add    rsp,0x8
    0x221e0c4: pop    rbx
    0x221e0c5: pop    r14
    0x221e0c7: ret
    */
    ::xp2::unimplemented(0x221e090);
}

// XP2 pending 0x221e0d0
void UnitRetreat_XP1::SetUnitType(const char * unitType) {
    /* XP2 assembly
    0x221e0d0: push   r14
    0x221e0d2: push   rbx
    0x221e0d3: push   rax
    0x221e0d4: mov    rbx,rsi
    0x221e0d7: mov    r14,rdi
    0x221e0da: lea    rdi,[r14+0x30]
    0x221e0de: test   rbx,rbx
    0x221e0e1: je     221e0f5
    0x221e0e3: mov    rsi,rbx
    0x221e0e6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221e0eb: mov    rdi,rbx
    0x221e0ee: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x221e0f3: jmp    221e0fc
    0x221e0f5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x221e0fa: xor    eax,eax
    0x221e0fc: mov    DWORD PTR [r14+0x1c],eax
    0x221e100: add    rsp,0x8
    0x221e104: pop    rbx
    0x221e105: pop    r14
    0x221e107: ret
    */
    ::xp2::unimplemented(0x221e0d0);
}

// XP2 pending 0x2276ca0
void UnitRetreat_XP1::Construct() {
    /* XP2 assembly
    0x2276ca0: push   r15
    0x2276ca2: push   r14
    0x2276ca4: push   r13
    0x2276ca6: push   r12
    0x2276ca8: push   rbx
    0x2276ca9: mov    rbx,rdi
    0x2276cac: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2276cb1: mov    rax,QWORD PTR [rip+0x18a26b0]        # 3b19368 <vtable for GameCore::Definition::UnitRetreat_XP1+0xf1240>
    0x2276cb8: add    rax,0x10
    0x2276cbc: mov    QWORD PTR [rbx],rax
    0x2276cbf: lea    r14,[rbx+0x28]
    0x2276cc3: mov    rdi,r14
    0x2276cc6: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2276ccb: lea    r15,[rbx+0x30]
    0x2276ccf: mov    rdi,r15
    0x2276cd2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2276cd7: lea    r13,[rbx+0x38]
    0x2276cdb: mov    rdi,r13
    0x2276cde: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2276ce3: lea    rdi,[rbx+0x48]
    0x2276ce7: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2276cec: pop    rbx
    0x2276ced: pop    r12
    0x2276cef: pop    r13
    0x2276cf1: pop    r14
    0x2276cf3: pop    r15
    0x2276cf5: ret
    0x2276cf6: mov    r12,rax
    0x2276cf9: mov    rdi,r13
    0x2276cfc: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2276d01: jmp    2276d06
    0x2276d03: mov    r12,rax
    0x2276d06: mov    rdi,r15
    0x2276d09: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2276d0e: jmp    2276d13
    0x2276d10: mov    r12,rax
    0x2276d13: mov    rdi,r14
    0x2276d16: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2276d1b: jmp    2276d20
    0x2276d1d: mov    r12,rax
    0x2276d20: mov    rdi,rbx
    0x2276d23: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2276d28: mov    rdi,r12
    0x2276d2b: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2276ca0);
}

// XP2 pending 0x2276d30
void UnitRetreat_XP1::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2276d30: mov    DWORD PTR [rdi+0x10],esi
    0x2276d33: ret
    */
    ::xp2::unimplemented(0x2276d30);
}

// XP2 pending 0x22819e0
// XP2 pending 0x2281a20
void UnitRetreat_XP1::Destruct() {
    /* XP2 assembly
    0x22819e0: push   rbx
    0x22819e1: mov    rbx,rdi
    0x22819e4: mov    rax,QWORD PTR [rip+0x189797d]        # 3b19368 <vtable for GameCore::Definition::UnitRetreat_XP1+0xf1240>
    0x22819eb: add    rax,0x10
    0x22819ef: mov    QWORD PTR [rbx],rax
    0x22819f2: lea    rdi,[rbx+0x48]
    0x22819f6: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22819fb: lea    rdi,[rbx+0x38]
    0x22819ff: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2281a04: lea    rdi,[rbx+0x30]
    0x2281a08: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2281a0d: lea    rdi,[rbx+0x28]
    0x2281a11: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2281a16: mov    rdi,rbx
    0x2281a19: pop    rbx
    0x2281a1a: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x2281a20: push   rbx
    0x2281a21: mov    rbx,rdi
    0x2281a24: call   1f90950 <GameCore::Definition::UnitRetreat_XP1::~UnitRetreat_XP1()@plt>
    0x2281a29: mov    rdi,rbx
    0x2281a2c: pop    rbx
    0x2281a2d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x22819e0);
}

// XP2 pending 0x2316a60
void UnitRetreat_XP1::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x2316a60: mov    DWORD PTR [rdi+0x14],esi
    0x2316a63: ret
    */
    ::xp2::unimplemented(0x2316a60);
}

// XP2 pending 0x231f200
void UnitRetreat_XP1::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231f200: ret
    */
    ::xp2::unimplemented(0x231f200);
}

} // namespace GameCore::Definition
