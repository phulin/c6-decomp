#include "xp2/GameCore/Definition/DiplomaticAction_XP2.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21f2fe0
void DiplomaticAction_XP2::SetDiplomaticActionType(const char * diplomaticActionType) {
    /* XP2 assembly
    0x21f2fe0: push   r14
    0x21f2fe2: push   rbx
    0x21f2fe3: push   rax
    0x21f2fe4: mov    rbx,rsi
    0x21f2fe7: mov    r14,rdi
    0x21f2fea: lea    rdi,[r14+0x38]
    0x21f2fee: test   rbx,rbx
    0x21f2ff1: je     21f3005
    0x21f2ff3: mov    rsi,rbx
    0x21f2ff6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f2ffb: mov    rdi,rbx
    0x21f2ffe: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21f3003: jmp    21f300c
    0x21f3005: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21f300a: xor    eax,eax
    0x21f300c: mov    DWORD PTR [r14+0x18],eax
    0x21f3010: add    rsp,0x8
    0x21f3014: pop    rbx
    0x21f3015: pop    r14
    0x21f3017: ret
    */
    xp2::unimplemented(0x21f2fe0);
}

// XP2 pending 0x21f3020
void DiplomaticAction_XP2::SetPromiseType(const char * promiseType) {
    /* XP2 assembly
    0x21f3020: push   r15
    0x21f3022: push   r14
    0x21f3024: push   rbx
    0x21f3025: sub    rsp,0x10
    0x21f3029: mov    rbx,rsi
    0x21f302c: mov    r14,rdi
    0x21f302f: test   rbx,rbx
    0x21f3032: je     21f3064
    0x21f3034: lea    r15,[rsp+0x8]
    0x21f3039: mov    rdi,r15
    0x21f303c: mov    rsi,rbx
    0x21f303f: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21f3044: lea    rdi,[r14+0x40]
    0x21f3048: mov    rsi,r15
    0x21f304b: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21f3050: lea    rdi,[rsp+0x8]
    0x21f3055: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f305a: mov    rdi,rbx
    0x21f305d: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21f3062: jmp    21f306f
    0x21f3064: lea    rdi,[r14+0x40]
    0x21f3068: call   1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21f306d: xor    eax,eax
    0x21f306f: mov    DWORD PTR [r14+0x1c],eax
    0x21f3073: add    rsp,0x10
    0x21f3077: pop    rbx
    0x21f3078: pop    r14
    0x21f307a: pop    r15
    0x21f307c: ret
    0x21f307d: mov    rbx,rax
    0x21f3080: lea    rdi,[rsp+0x8]
    0x21f3085: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f308a: mov    rdi,rbx
    0x21f308d: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21f3020);
}

// XP2 pending 0x21f30a0
void DiplomaticAction_XP2::SetRequiredPromise(const char * requiredPromise) {
    /* XP2 assembly
    0x21f30a0: push   r15
    0x21f30a2: push   r14
    0x21f30a4: push   rbx
    0x21f30a5: sub    rsp,0x10
    0x21f30a9: mov    rbx,rsi
    0x21f30ac: mov    r14,rdi
    0x21f30af: test   rbx,rbx
    0x21f30b2: je     21f30e4
    0x21f30b4: lea    r15,[rsp+0x8]
    0x21f30b9: mov    rdi,r15
    0x21f30bc: mov    rsi,rbx
    0x21f30bf: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21f30c4: lea    rdi,[r14+0x50]
    0x21f30c8: mov    rsi,r15
    0x21f30cb: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21f30d0: lea    rdi,[rsp+0x8]
    0x21f30d5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f30da: mov    rdi,rbx
    0x21f30dd: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21f30e2: jmp    21f30ef
    0x21f30e4: lea    rdi,[r14+0x50]
    0x21f30e8: call   1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21f30ed: xor    eax,eax
    0x21f30ef: mov    DWORD PTR [r14+0x20],eax
    0x21f30f3: add    rsp,0x10
    0x21f30f7: pop    rbx
    0x21f30f8: pop    r14
    0x21f30fa: pop    r15
    0x21f30fc: ret
    0x21f30fd: mov    rbx,rax
    0x21f3100: lea    rdi,[rsp+0x8]
    0x21f3105: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f310a: mov    rdi,rbx
    0x21f310d: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21f30a0);
}

// XP2 pending 0x222c580
DiplomaticAction_XP2::DiplomaticAction_XP2() {
    /* XP2 assembly
    0x222c580: push   r15
    0x222c582: push   r14
    0x222c584: push   r12
    0x222c586: push   rbx
    0x222c587: push   rax
    0x222c588: mov    rbx,rdi
    0x222c58b: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x222c590: mov    rax,QWORD PTR [rip+0x18ec2f9]        # 3b18890 <vtable for GameCore::Definition::DiplomaticAction_XP2+0xf4328>
    0x222c597: add    rax,0x10
    0x222c59b: mov    QWORD PTR [rbx],rax
    0x222c59e: lea    r14,[rbx+0x38]
    0x222c5a2: mov    rdi,r14
    0x222c5a5: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222c5aa: lea    r12,[rbx+0x40]
    0x222c5ae: mov    rdi,r12
    0x222c5b1: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x222c5b6: lea    rdi,[rbx+0x50]
    0x222c5ba: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x222c5bf: add    rsp,0x8
    0x222c5c3: pop    rbx
    0x222c5c4: pop    r12
    0x222c5c6: pop    r14
    0x222c5c8: pop    r15
    0x222c5ca: ret
    0x222c5cb: mov    r15,rax
    0x222c5ce: mov    rdi,r12
    0x222c5d1: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x222c5d6: jmp    222c5db
    0x222c5d8: mov    r15,rax
    0x222c5db: mov    rdi,r14
    0x222c5de: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x222c5e3: jmp    222c5e8
    0x222c5e5: mov    r15,rax
    0x222c5e8: mov    rdi,rbx
    0x222c5eb: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x222c5f0: mov    rdi,r15
    0x222c5f3: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x222c580);
}

// XP2 pending 0x222c600
void DiplomaticAction_XP2::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x222c600: mov    DWORD PTR [rdi+0x10],esi
    0x222c603: ret
    */
    xp2::unimplemented(0x222c600);
}

// XP2 pending 0x222c610
void DiplomaticAction_XP2::SetFavorCost(int32_t favorCost) {
    /* XP2 assembly
    0x222c610: mov    DWORD PTR [rdi+0x24],esi
    0x222c613: ret
    */
    xp2::unimplemented(0x222c610);
}

// XP2 pending 0x222c620
void DiplomaticAction_XP2::SetGrievanceCost(int32_t grievanceCost) {
    /* XP2 assembly
    0x222c620: mov    DWORD PTR [rdi+0x28],esi
    0x222c623: ret
    */
    xp2::unimplemented(0x222c620);
}

// XP2 pending 0x222c630
void DiplomaticAction_XP2::SetGrievancesForRefusal(int32_t grievancesForRefusal) {
    /* XP2 assembly
    0x222c630: mov    DWORD PTR [rdi+0x2c],esi
    0x222c633: ret
    */
    xp2::unimplemented(0x222c630);
}

// XP2 pending 0x222c640
void DiplomaticAction_XP2::SetGrievancesPerIncursion(int32_t grievancesPerIncursion) {
    /* XP2 assembly
    0x222c640: mov    DWORD PTR [rdi+0x30],esi
    0x222c643: ret
    */
    xp2::unimplemented(0x222c640);
}

// XP2 pending 0x227a780
// XP2 pending 0x227a7c0
DiplomaticAction_XP2::~DiplomaticAction_XP2() {
    /* XP2 assembly
    0x227a780: push   rbx
    0x227a781: mov    rbx,rdi
    0x227a784: mov    rax,QWORD PTR [rip+0x189e105]        # 3b18890 <vtable for GameCore::Definition::DiplomaticAction_XP2+0xf4328>
    0x227a78b: add    rax,0x10
    0x227a78f: mov    QWORD PTR [rbx],rax
    0x227a792: lea    rdi,[rbx+0x50]
    0x227a796: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227a79b: lea    rdi,[rbx+0x40]
    0x227a79f: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227a7a4: lea    rdi,[rbx+0x38]
    0x227a7a8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227a7ad: mov    rdi,rbx
    0x227a7b0: pop    rbx
    0x227a7b1: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227a7c0: push   rbx
    0x227a7c1: mov    rbx,rdi
    0x227a7c4: call   1f0cd50 <GameCore::Definition::DiplomaticAction_XP2::~DiplomaticAction_XP2()@plt>
    0x227a7c9: mov    rdi,rbx
    0x227a7cc: pop    rbx
    0x227a7cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x227a780);
}

// XP2 pending 0x22bebc0
void DiplomaticAction_XP2::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22bebc0: mov    DWORD PTR [rdi+0x14],esi
    0x22bebc3: ret
    */
    xp2::unimplemented(0x22bebc0);
}

// XP2 pending 0x231b860
void DiplomaticAction_XP2::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231b860: push   r14
    0x231b862: push   rbx
    0x231b863: push   rax
    0x231b864: mov    r14,rsi
    0x231b867: mov    rbx,rdi
    0x231b86a: call   1f3fcf0 <GameCore::Definition::DiplomaticAction_XP2::GetTypeName() const@plt>
    0x231b86f: mov    rdi,rbx
    0x231b872: mov    rsi,r14
    0x231b875: mov    rdx,rax
    0x231b878: add    rsp,0x8
    0x231b87c: pop    rbx
    0x231b87d: pop    r14
    0x231b87f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    xp2::unimplemented(0x231b860);
}

// XP2 pending 0x231b890
const char * DiplomaticAction_XP2::GetTypeName() const {
    /* XP2 assembly
    0x231b890: add    rdi,0x38
    0x231b894: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x231b890);
}

} // namespace xp2::GameCore::Definition
