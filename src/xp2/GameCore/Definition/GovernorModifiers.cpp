#include "xp2/GameCore/Definition/GovernorModifiers.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21fb840
void GovernorModifiers::SetGovernorType(const char * governorType) {
    /* XP2 assembly
    0x21fb840: add    rdi,0x18
    0x21fb844: test   rsi,rsi
    0x21fb847: je     21fb84e
    0x21fb849: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fb84e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21fb840);
}

// XP2 pending 0x21fb860
void GovernorModifiers::SetModifierId(const char * modifierId) {
    /* XP2 assembly
    0x21fb860: add    rdi,0x20
    0x21fb864: test   rsi,rsi
    0x21fb867: je     21fb86e
    0x21fb869: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fb86e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21fb860);
}

// XP2 pending 0x2236c60
GovernorModifiers::GovernorModifiers() {
    /* XP2 assembly
    0x2236c60: push   r15
    0x2236c62: push   r14
    0x2236c64: push   rbx
    0x2236c65: mov    rbx,rdi
    0x2236c68: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2236c6d: mov    rax,QWORD PTR [rip+0x18e0974]        # 3b175e8 <vtable for GameCore::Definition::GovernorModifiers+0xf21c0>
    0x2236c74: add    rax,0x10
    0x2236c78: mov    QWORD PTR [rbx],rax
    0x2236c7b: lea    r14,[rbx+0x18]
    0x2236c7f: mov    rdi,r14
    0x2236c82: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2236c87: lea    rdi,[rbx+0x20]
    0x2236c8b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2236c90: pop    rbx
    0x2236c91: pop    r14
    0x2236c93: pop    r15
    0x2236c95: ret
    0x2236c96: mov    r15,rax
    0x2236c99: mov    rdi,r14
    0x2236c9c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2236ca1: jmp    2236ca6
    0x2236ca3: mov    r15,rax
    0x2236ca6: mov    rdi,rbx
    0x2236ca9: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2236cae: mov    rdi,r15
    0x2236cb1: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2236c60);
}

// XP2 pending 0x2236cc0
void GovernorModifiers::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2236cc0: mov    DWORD PTR [rdi+0x10],esi
    0x2236cc3: ret
    */
    xp2::unimplemented(0x2236cc0);
}

// XP2 pending 0x227c8a0
// XP2 pending 0x227c8d0
GovernorModifiers::~GovernorModifiers() {
    /* XP2 assembly
    0x227c8a0: push   rbx
    0x227c8a1: mov    rbx,rdi
    0x227c8a4: mov    rax,QWORD PTR [rip+0x189ad3d]        # 3b175e8 <vtable for GameCore::Definition::GovernorModifiers+0xf21c0>
    0x227c8ab: add    rax,0x10
    0x227c8af: mov    QWORD PTR [rbx],rax
    0x227c8b2: lea    rdi,[rbx+0x20]
    0x227c8b6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227c8bb: lea    rdi,[rbx+0x18]
    0x227c8bf: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227c8c4: mov    rdi,rbx
    0x227c8c7: pop    rbx
    0x227c8c8: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227c8d0: push   rbx
    0x227c8d1: mov    rbx,rdi
    0x227c8d4: call   1f68fa0 <GameCore::Definition::GovernorModifiers::~GovernorModifiers()@plt>
    0x227c8d9: mov    rdi,rbx
    0x227c8dc: pop    rbx
    0x227c8dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x227c8a0);
}

// XP2 pending 0x22d58b0
void GovernorModifiers::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22d58b0: mov    DWORD PTR [rdi+0x14],esi
    0x22d58b3: ret
    */
    xp2::unimplemented(0x22d58b0);
}

// XP2 pending 0x231c5c0
void GovernorModifiers::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231c5c0: ret
    */
    xp2::unimplemented(0x231c5c0);
}

} // namespace xp2::GameCore::Definition
