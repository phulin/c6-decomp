#include "GameCore/Definition/starting_civic.hpp"

namespace GameCore::Definition {

// XP2 pending 0x22189a0
void StartingCivic::SetCivic(const char * civic) {
    /* XP2 assembly
    0x22189a0: add    rdi,0x18
    0x22189a4: test   rsi,rsi
    0x22189a7: je     22189ae
    0x22189a9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x22189ae: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    ::xp2::unimplemented(0x22189a0);
}

// XP2 pending 0x22189c0
void StartingCivic::SetEra(const char * era) {
    /* XP2 assembly
    0x22189c0: add    rdi,0x20
    0x22189c4: test   rsi,rsi
    0x22189c7: je     22189ce
    0x22189c9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x22189ce: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    ::xp2::unimplemented(0x22189c0);
}

// XP2 pending 0x226fa70
void StartingCivic::Construct() {
    /* XP2 assembly
    0x226fa70: push   r15
    0x226fa72: push   r14
    0x226fa74: push   rbx
    0x226fa75: mov    rbx,rdi
    0x226fa78: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x226fa7d: mov    rax,QWORD PTR [rip+0x18aae84]        # 3b1a908 <vtable for GameCore::Definition::StartingCivic+0xf3060>
    0x226fa84: add    rax,0x10
    0x226fa88: mov    QWORD PTR [rbx],rax
    0x226fa8b: lea    r14,[rbx+0x18]
    0x226fa8f: mov    rdi,r14
    0x226fa92: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226fa97: lea    rdi,[rbx+0x20]
    0x226fa9b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226faa0: pop    rbx
    0x226faa1: pop    r14
    0x226faa3: pop    r15
    0x226faa5: ret
    0x226faa6: mov    r15,rax
    0x226faa9: mov    rdi,r14
    0x226faac: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x226fab1: jmp    226fab6
    0x226fab3: mov    r15,rax
    0x226fab6: mov    rdi,rbx
    0x226fab9: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x226fabe: mov    rdi,r15
    0x226fac1: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x226fa70);
}

// XP2 pending 0x226fad0
void StartingCivic::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x226fad0: mov    DWORD PTR [rdi+0x10],esi
    0x226fad3: ret
    */
    ::xp2::unimplemented(0x226fad0);
}

// XP2 pending 0x2280730
// XP2 pending 0x2280760
void StartingCivic::Destruct() {
    /* XP2 assembly
    0x2280730: push   rbx
    0x2280731: mov    rbx,rdi
    0x2280734: mov    rax,QWORD PTR [rip+0x189a1cd]        # 3b1a908 <vtable for GameCore::Definition::StartingCivic+0xf3060>
    0x228073b: add    rax,0x10
    0x228073f: mov    QWORD PTR [rbx],rax
    0x2280742: lea    rdi,[rbx+0x20]
    0x2280746: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x228074b: lea    rdi,[rbx+0x18]
    0x228074f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2280754: mov    rdi,rbx
    0x2280757: pop    rbx
    0x2280758: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x2280760: push   rbx
    0x2280761: mov    rbx,rdi
    0x2280764: call   1e132e0 <GameCore::Definition::StartingCivic::~StartingCivic()@plt>
    0x2280769: mov    rdi,rbx
    0x228076c: pop    rbx
    0x228076d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2280730);
}

// XP2 pending 0x22892e0
int32_t StartingCivic::GetDatabaseRowId() const {
    /* XP2 assembly
    0x22892e0: mov    eax,DWORD PTR [rdi+0x10]
    0x22892e3: ret
    */
    ::xp2::unimplemented(0x22892e0);
}

// XP2 pending 0x2307f30
void StartingCivic::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x2307f30: mov    DWORD PTR [rdi+0x14],esi
    0x2307f33: ret
    */
    ::xp2::unimplemented(0x2307f30);
}

// XP2 pending 0x231e6b0
void StartingCivic::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231e6b0: ret
    */
    ::xp2::unimplemented(0x231e6b0);
}

// XP2 pending 0x2321290
void StartingCivic::SetCivicReference(const GameCore::Definition::Civic * civicReference) {
    /* XP2 assembly
    0x2321290: mov    QWORD PTR [rdi+0x28],rsi
    0x2321294: ret
    */
    ::xp2::unimplemented(0x2321290);
}

// XP2 pending 0x23212c0
void StartingCivic::SetEraReference(const GameCore::Definition::Era * eraReference) {
    /* XP2 assembly
    0x23212c0: mov    QWORD PTR [rdi+0x30],rsi
    0x23212c4: ret
    */
    ::xp2::unimplemented(0x23212c0);
}

} // namespace GameCore::Definition
