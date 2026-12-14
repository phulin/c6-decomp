#include "xp2/GameCore/Definition/NamedDesertCivilization.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2203880
void NamedDesertCivilization::SetCivilizationType(const char * civilizationType) {
    /* XP2 assembly
    0x2203880: add    rdi,0x18
    0x2203884: test   rsi,rsi
    0x2203887: je     220388e
    0x2203889: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220388e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x2203880);
}

// XP2 pending 0x22038a0
void NamedDesertCivilization::SetNamedDesertType(const char * namedDesertType) {
    /* XP2 assembly
    0x22038a0: add    rdi,0x20
    0x22038a4: test   rsi,rsi
    0x22038a7: je     22038ae
    0x22038a9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x22038ae: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x22038a0);
}

// XP2 pending 0x223fb80
NamedDesertCivilization::NamedDesertCivilization() {
    /* XP2 assembly
    0x223fb80: push   r15
    0x223fb82: push   r14
    0x223fb84: push   rbx
    0x223fb85: mov    rbx,rdi
    0x223fb88: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223fb8d: mov    rax,QWORD PTR [rip+0x18cc544]        # 3b0c0d8 <vtable for GameCore::Definition::NamedDesertCivilization+0xe5e70>
    0x223fb94: add    rax,0x10
    0x223fb98: mov    QWORD PTR [rbx],rax
    0x223fb9b: lea    r14,[rbx+0x18]
    0x223fb9f: mov    rdi,r14
    0x223fba2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223fba7: lea    rdi,[rbx+0x20]
    0x223fbab: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223fbb0: pop    rbx
    0x223fbb1: pop    r14
    0x223fbb3: pop    r15
    0x223fbb5: ret
    0x223fbb6: mov    r15,rax
    0x223fbb9: mov    rdi,r14
    0x223fbbc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223fbc1: jmp    223fbc6
    0x223fbc3: mov    r15,rax
    0x223fbc6: mov    rdi,rbx
    0x223fbc9: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x223fbce: mov    rdi,r15
    0x223fbd1: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x223fb80);
}

// XP2 pending 0x223fbe0
void NamedDesertCivilization::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x223fbe0: mov    DWORD PTR [rdi+0x10],esi
    0x223fbe3: ret
    */
    xp2::unimplemented(0x223fbe0);
}

// XP2 pending 0x227e280
// XP2 pending 0x227e2b0
NamedDesertCivilization::~NamedDesertCivilization() {
    /* XP2 assembly
    0x227e280: push   rbx
    0x227e281: mov    rbx,rdi
    0x227e284: mov    rax,QWORD PTR [rip+0x188de4d]        # 3b0c0d8 <vtable for GameCore::Definition::NamedDesertCivilization+0xe5e70>
    0x227e28b: add    rax,0x10
    0x227e28f: mov    QWORD PTR [rbx],rax
    0x227e292: lea    rdi,[rbx+0x20]
    0x227e296: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227e29b: lea    rdi,[rbx+0x18]
    0x227e29f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227e2a4: mov    rdi,rbx
    0x227e2a7: pop    rbx
    0x227e2a8: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227e2b0: push   rbx
    0x227e2b1: mov    rbx,rdi
    0x227e2b4: call   1f99240 <GameCore::Definition::NamedDesertCivilization::~NamedDesertCivilization()@plt>
    0x227e2b9: mov    rdi,rbx
    0x227e2bc: pop    rbx
    0x227e2bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x227e280);
}

// XP2 pending 0x2299f80
int32_t NamedDesertCivilization::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2299f80: mov    eax,DWORD PTR [rdi+0x10]
    0x2299f83: ret
    */
    xp2::unimplemented(0x2299f80);
}

// XP2 pending 0x2299ff0
void NamedDesertCivilization::SetNamedDesertReference(const GameCore::Definition::NamedDesert * namedDesertReference) {
    /* XP2 assembly
    0x2299ff0: mov    QWORD PTR [rdi+0x28],rsi
    0x2299ff4: ret
    */
    xp2::unimplemented(0x2299ff0);
}

// XP2 pending 0x22e9660
void NamedDesertCivilization::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22e9660: mov    DWORD PTR [rdi+0x14],esi
    0x22e9663: ret
    */
    xp2::unimplemented(0x22e9660);
}

// XP2 pending 0x231d130
void NamedDesertCivilization::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231d130: ret
    */
    xp2::unimplemented(0x231d130);
}

} // namespace xp2::GameCore::Definition
