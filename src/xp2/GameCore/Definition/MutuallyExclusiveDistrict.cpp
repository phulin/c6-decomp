#include "xp2/GameCore/Definition/MutuallyExclusiveDistrict.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2203620
void MutuallyExclusiveDistrict::SetDistrict(const char * district) {
    /* XP2 assembly
    0x2203620: add    rdi,0x18
    0x2203624: test   rsi,rsi
    0x2203627: je     220362e
    0x2203629: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220362e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x2203620);
}

// XP2 pending 0x2203640
void MutuallyExclusiveDistrict::SetMutuallyExclusiveDistrict(const char * mutuallyExclusiveDistrict) {
    /* XP2 assembly
    0x2203640: add    rdi,0x20
    0x2203644: test   rsi,rsi
    0x2203647: je     220364e
    0x2203649: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220364e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x2203640);
}

// XP2 pending 0x223f760
MutuallyExclusiveDistrict::MutuallyExclusiveDistrict() {
    /* XP2 assembly
    0x223f760: push   r15
    0x223f762: push   r14
    0x223f764: push   rbx
    0x223f765: mov    rbx,rdi
    0x223f768: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223f76d: mov    rax,QWORD PTR [rip+0x18d5cdc]        # 3b15450 <vtable for GameCore::Definition::MutuallyExclusiveDistrict+0xef268>
    0x223f774: add    rax,0x10
    0x223f778: mov    QWORD PTR [rbx],rax
    0x223f77b: lea    r14,[rbx+0x18]
    0x223f77f: mov    rdi,r14
    0x223f782: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223f787: lea    rdi,[rbx+0x20]
    0x223f78b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223f790: pop    rbx
    0x223f791: pop    r14
    0x223f793: pop    r15
    0x223f795: ret
    0x223f796: mov    r15,rax
    0x223f799: mov    rdi,r14
    0x223f79c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223f7a1: jmp    223f7a6
    0x223f7a3: mov    r15,rax
    0x223f7a6: mov    rdi,rbx
    0x223f7a9: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x223f7ae: mov    rdi,r15
    0x223f7b1: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x223f760);
}

// XP2 pending 0x223f7c0
void MutuallyExclusiveDistrict::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x223f7c0: mov    DWORD PTR [rdi+0x10],esi
    0x223f7c3: ret
    */
    xp2::unimplemented(0x223f7c0);
}

// XP2 pending 0x227e1d0
// XP2 pending 0x227e200
MutuallyExclusiveDistrict::~MutuallyExclusiveDistrict() {
    /* XP2 assembly
    0x227e1d0: push   rbx
    0x227e1d1: mov    rbx,rdi
    0x227e1d4: mov    rax,QWORD PTR [rip+0x1897275]        # 3b15450 <vtable for GameCore::Definition::MutuallyExclusiveDistrict+0xef268>
    0x227e1db: add    rax,0x10
    0x227e1df: mov    QWORD PTR [rbx],rax
    0x227e1e2: lea    rdi,[rbx+0x20]
    0x227e1e6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227e1eb: lea    rdi,[rbx+0x18]
    0x227e1ef: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227e1f4: mov    rdi,rbx
    0x227e1f7: pop    rbx
    0x227e1f8: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227e200: push   rbx
    0x227e201: mov    rbx,rdi
    0x227e204: call   1eb8a30 <GameCore::Definition::MutuallyExclusiveDistrict::~MutuallyExclusiveDistrict()@plt>
    0x227e209: mov    rdi,rbx
    0x227e20c: pop    rbx
    0x227e20d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x227e1d0);
}

// XP2 pending 0x228eb40
int32_t MutuallyExclusiveDistrict::GetDatabaseRowId() const {
    /* XP2 assembly
    0x228eb40: mov    eax,DWORD PTR [rdi+0x10]
    0x228eb43: ret
    */
    xp2::unimplemented(0x228eb40);
}

// XP2 pending 0x2299eb0
void MutuallyExclusiveDistrict::SetDistrictReference(const GameCore::Definition::District * districtReference) {
    /* XP2 assembly
    0x2299eb0: mov    QWORD PTR [rdi+0x28],rsi
    0x2299eb4: ret
    */
    xp2::unimplemented(0x2299eb0);
}

// XP2 pending 0x2299ee0
void MutuallyExclusiveDistrict::SetMutuallyExclusiveDistrictReference(const GameCore::Definition::District * mutuallyExclusiveDistrictReference) {
    /* XP2 assembly
    0x2299ee0: mov    QWORD PTR [rdi+0x30],rsi
    0x2299ee4: ret
    */
    xp2::unimplemented(0x2299ee0);
}

// XP2 pending 0x22e8b30
void MutuallyExclusiveDistrict::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22e8b30: mov    DWORD PTR [rdi+0x14],esi
    0x22e8b33: ret
    */
    xp2::unimplemented(0x22e8b30);
}

// XP2 pending 0x231d0e0
void MutuallyExclusiveDistrict::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231d0e0: ret
    */
    xp2::unimplemented(0x231d0e0);
}

} // namespace xp2::GameCore::Definition
