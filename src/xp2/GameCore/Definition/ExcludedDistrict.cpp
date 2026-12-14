#include "xp2/GameCore/Definition/ExcludedDistrict.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21f8400
void ExcludedDistrict::SetDistrictType(const char * districtType) {
    /* XP2 assembly
    0x21f8400: add    rdi,0x18
    0x21f8404: test   rsi,rsi
    0x21f8407: je     21f840e
    0x21f8409: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f840e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21f8400);
}

// XP2 pending 0x21f8420
void ExcludedDistrict::SetTraitType(const char * traitType) {
    /* XP2 assembly
    0x21f8420: add    rdi,0x20
    0x21f8424: test   rsi,rsi
    0x21f8427: je     21f842e
    0x21f8429: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f842e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21f8420);
}

// XP2 pending 0x2233120
ExcludedDistrict::ExcludedDistrict() {
    /* XP2 assembly
    0x2233120: push   r15
    0x2233122: push   r14
    0x2233124: push   rbx
    0x2233125: mov    rbx,rdi
    0x2233128: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223312d: mov    rax,QWORD PTR [rip+0x18e1dac]        # 3b14ee0 <vtable for GameCore::Definition::ExcludedDistrict+0xf01b8>
    0x2233134: add    rax,0x10
    0x2233138: mov    QWORD PTR [rbx],rax
    0x223313b: lea    r14,[rbx+0x18]
    0x223313f: mov    rdi,r14
    0x2233142: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2233147: lea    rdi,[rbx+0x20]
    0x223314b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2233150: pop    rbx
    0x2233151: pop    r14
    0x2233153: pop    r15
    0x2233155: ret
    0x2233156: mov    r15,rax
    0x2233159: mov    rdi,r14
    0x223315c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2233161: jmp    2233166
    0x2233163: mov    r15,rax
    0x2233166: mov    rdi,rbx
    0x2233169: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x223316e: mov    rdi,r15
    0x2233171: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2233120);
}

// XP2 pending 0x2233180
void ExcludedDistrict::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2233180: mov    DWORD PTR [rdi+0x10],esi
    0x2233183: ret
    */
    xp2::unimplemented(0x2233180);
}

// XP2 pending 0x227bb50
// XP2 pending 0x227bb80
ExcludedDistrict::~ExcludedDistrict() {
    /* XP2 assembly
    0x227bb50: push   rbx
    0x227bb51: mov    rbx,rdi
    0x227bb54: mov    rax,QWORD PTR [rip+0x1899385]        # 3b14ee0 <vtable for GameCore::Definition::ExcludedDistrict+0xf01b8>
    0x227bb5b: add    rax,0x10
    0x227bb5f: mov    QWORD PTR [rbx],rax
    0x227bb62: lea    rdi,[rbx+0x20]
    0x227bb66: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227bb6b: lea    rdi,[rbx+0x18]
    0x227bb6f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227bb74: mov    rdi,rbx
    0x227bb77: pop    rbx
    0x227bb78: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227bb80: push   rbx
    0x227bb81: mov    rbx,rdi
    0x227bb84: call   1f3d540 <GameCore::Definition::ExcludedDistrict::~ExcludedDistrict()@plt>
    0x227bb89: mov    rdi,rbx
    0x227bb8c: pop    rbx
    0x227bb8d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x227bb50);
}

// XP2 pending 0x228e440
int32_t ExcludedDistrict::GetDatabaseRowId() const {
    /* XP2 assembly
    0x228e440: mov    eax,DWORD PTR [rdi+0x10]
    0x228e443: ret
    */
    xp2::unimplemented(0x228e440);
}

// XP2 pending 0x2292890
void ExcludedDistrict::SetTraitReference(const GameCore::Definition::Trait * traitReference) {
    /* XP2 assembly
    0x2292890: mov    QWORD PTR [rdi+0x28],rsi
    0x2292894: ret
    */
    xp2::unimplemented(0x2292890);
}

// XP2 pending 0x22c9fe0
void ExcludedDistrict::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22c9fe0: mov    DWORD PTR [rdi+0x14],esi
    0x22c9fe3: ret
    */
    xp2::unimplemented(0x22c9fe0);
}

// XP2 pending 0x231bea0
void ExcludedDistrict::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231bea0: ret
    */
    xp2::unimplemented(0x231bea0);
}

} // namespace xp2::GameCore::Definition
