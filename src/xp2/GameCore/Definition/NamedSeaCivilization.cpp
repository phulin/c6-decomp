#include "xp2/GameCore/Definition/NamedSeaCivilization.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2204410
void NamedSeaCivilization::SetCivilizationType(const char * civilizationType) {
    /* XP2 assembly
    0x2204410: add    rdi,0x18
    0x2204414: test   rsi,rsi
    0x2204417: je     220441e
    0x2204419: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220441e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x2204410);
}

// XP2 pending 0x2204430
void NamedSeaCivilization::SetNamedSeaType(const char * namedSeaType) {
    /* XP2 assembly
    0x2204430: add    rdi,0x20
    0x2204434: test   rsi,rsi
    0x2204437: je     220443e
    0x2204439: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220443e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x2204430);
}

// XP2 pending 0x2240b20
NamedSeaCivilization::NamedSeaCivilization() {
    /* XP2 assembly
    0x2240b20: push   r15
    0x2240b22: push   r14
    0x2240b24: push   rbx
    0x2240b25: mov    rbx,rdi
    0x2240b28: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2240b2d: mov    rax,QWORD PTR [rip+0x18cd784]        # 3b0e2b8 <vtable for GameCore::Definition::NamedSeaCivilization+0xe7dd0>
    0x2240b34: add    rax,0x10
    0x2240b38: mov    QWORD PTR [rbx],rax
    0x2240b3b: lea    r14,[rbx+0x18]
    0x2240b3f: mov    rdi,r14
    0x2240b42: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2240b47: lea    rdi,[rbx+0x20]
    0x2240b4b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2240b50: pop    rbx
    0x2240b51: pop    r14
    0x2240b53: pop    r15
    0x2240b55: ret
    0x2240b56: mov    r15,rax
    0x2240b59: mov    rdi,r14
    0x2240b5c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2240b61: jmp    2240b66
    0x2240b63: mov    r15,rax
    0x2240b66: mov    rdi,rbx
    0x2240b69: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2240b6e: mov    rdi,r15
    0x2240b71: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2240b20);
}

// XP2 pending 0x2240b80
void NamedSeaCivilization::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2240b80: mov    DWORD PTR [rdi+0x10],esi
    0x2240b83: ret
    */
    xp2::unimplemented(0x2240b80);
}

// XP2 pending 0x227e5f0
// XP2 pending 0x227e620
NamedSeaCivilization::~NamedSeaCivilization() {
    /* XP2 assembly
    0x227e5f0: push   rbx
    0x227e5f1: mov    rbx,rdi
    0x227e5f4: mov    rax,QWORD PTR [rip+0x188fcbd]        # 3b0e2b8 <vtable for GameCore::Definition::NamedSeaCivilization+0xe7dd0>
    0x227e5fb: add    rax,0x10
    0x227e5ff: mov    QWORD PTR [rbx],rax
    0x227e602: lea    rdi,[rbx+0x20]
    0x227e606: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227e60b: lea    rdi,[rbx+0x18]
    0x227e60f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227e614: mov    rdi,rbx
    0x227e617: pop    rbx
    0x227e618: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227e620: push   rbx
    0x227e621: mov    rbx,rdi
    0x227e624: call   1f8ce40 <GameCore::Definition::NamedSeaCivilization::~NamedSeaCivilization()@plt>
    0x227e629: mov    rdi,rbx
    0x227e62c: pop    rbx
    0x227e62d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x227e5f0);
}

// XP2 pending 0x229a4d0
int32_t NamedSeaCivilization::GetDatabaseRowId() const {
    /* XP2 assembly
    0x229a4d0: mov    eax,DWORD PTR [rdi+0x10]
    0x229a4d3: ret
    */
    xp2::unimplemented(0x229a4d0);
}

// XP2 pending 0x229a540
void NamedSeaCivilization::SetNamedSeaReference(const GameCore::Definition::NamedSea * namedSeaReference) {
    /* XP2 assembly
    0x229a540: mov    QWORD PTR [rdi+0x28],rsi
    0x229a544: ret
    */
    xp2::unimplemented(0x229a540);
}

// XP2 pending 0x22ece50
void NamedSeaCivilization::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22ece50: mov    DWORD PTR [rdi+0x14],esi
    0x22ece53: ret
    */
    xp2::unimplemented(0x22ece50);
}

// XP2 pending 0x231d2c0
void NamedSeaCivilization::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231d2c0: ret
    */
    xp2::unimplemented(0x231d2c0);
}

} // namespace xp2::GameCore::Definition
