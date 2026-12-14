#include "xp2/GameCore/Definition/NamedVolcanoCivilization.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2204660
void NamedVolcanoCivilization::SetCivilizationType(const char * civilizationType) {
    /* XP2 assembly
    0x2204660: add    rdi,0x18
    0x2204664: test   rsi,rsi
    0x2204667: je     220466e
    0x2204669: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220466e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x2204660);
}

// XP2 pending 0x2204680
void NamedVolcanoCivilization::SetNamedVolcanoType(const char * namedVolcanoType) {
    /* XP2 assembly
    0x2204680: add    rdi,0x20
    0x2204684: test   rsi,rsi
    0x2204687: je     220468e
    0x2204689: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220468e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x2204680);
}

// XP2 pending 0x2240e40
NamedVolcanoCivilization::NamedVolcanoCivilization() {
    /* XP2 assembly
    0x2240e40: push   r15
    0x2240e42: push   r14
    0x2240e44: push   rbx
    0x2240e45: mov    rbx,rdi
    0x2240e48: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2240e4d: mov    rax,QWORD PTR [rip+0x18e0e5c]        # 3b21cb0 <vtable for GameCore::Definition::NamedVolcanoCivilization+0xfb748>
    0x2240e54: add    rax,0x10
    0x2240e58: mov    QWORD PTR [rbx],rax
    0x2240e5b: lea    r14,[rbx+0x18]
    0x2240e5f: mov    rdi,r14
    0x2240e62: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2240e67: lea    rdi,[rbx+0x20]
    0x2240e6b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2240e70: pop    rbx
    0x2240e71: pop    r14
    0x2240e73: pop    r15
    0x2240e75: ret
    0x2240e76: mov    r15,rax
    0x2240e79: mov    rdi,r14
    0x2240e7c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2240e81: jmp    2240e86
    0x2240e83: mov    r15,rax
    0x2240e86: mov    rdi,rbx
    0x2240e89: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2240e8e: mov    rdi,r15
    0x2240e91: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2240e40);
}

// XP2 pending 0x2240ea0
void NamedVolcanoCivilization::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2240ea0: mov    DWORD PTR [rdi+0x10],esi
    0x2240ea3: ret
    */
    xp2::unimplemented(0x2240ea0);
}

// XP2 pending 0x227e6a0
// XP2 pending 0x227e6d0
NamedVolcanoCivilization::~NamedVolcanoCivilization() {
    /* XP2 assembly
    0x227e6a0: push   rbx
    0x227e6a1: mov    rbx,rdi
    0x227e6a4: mov    rax,QWORD PTR [rip+0x18a3605]        # 3b21cb0 <vtable for GameCore::Definition::NamedVolcanoCivilization+0xfb748>
    0x227e6ab: add    rax,0x10
    0x227e6af: mov    QWORD PTR [rbx],rax
    0x227e6b2: lea    rdi,[rbx+0x20]
    0x227e6b6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227e6bb: lea    rdi,[rbx+0x18]
    0x227e6bf: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227e6c4: mov    rdi,rbx
    0x227e6c7: pop    rbx
    0x227e6c8: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227e6d0: push   rbx
    0x227e6d1: mov    rbx,rdi
    0x227e6d4: call   1ee7c30 <GameCore::Definition::NamedVolcanoCivilization::~NamedVolcanoCivilization()@plt>
    0x227e6d9: mov    rdi,rbx
    0x227e6dc: pop    rbx
    0x227e6dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x227e6a0);
}

// XP2 pending 0x229a5e0
int32_t NamedVolcanoCivilization::GetDatabaseRowId() const {
    /* XP2 assembly
    0x229a5e0: mov    eax,DWORD PTR [rdi+0x10]
    0x229a5e3: ret
    */
    xp2::unimplemented(0x229a5e0);
}

// XP2 pending 0x229a650
void NamedVolcanoCivilization::SetNamedVolcanoReference(const GameCore::Definition::NamedVolcano * namedVolcanoReference) {
    /* XP2 assembly
    0x229a650: mov    QWORD PTR [rdi+0x28],rsi
    0x229a654: ret
    */
    xp2::unimplemented(0x229a650);
}

// XP2 pending 0x22ed980
void NamedVolcanoCivilization::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22ed980: mov    DWORD PTR [rdi+0x14],esi
    0x22ed983: ret
    */
    xp2::unimplemented(0x22ed980);
}

// XP2 pending 0x231d310
void NamedVolcanoCivilization::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231d310: ret
    */
    xp2::unimplemented(0x231d310);
}

} // namespace xp2::GameCore::Definition
