#include "xp2/GameCore/Definition/RandomAgendaEraTag.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2207fb0
void RandomAgendaEraTag::SetAgendaTag(const char * agendaTag) {
    /* XP2 assembly
    0x2207fb0: add    rdi,0x18
    0x2207fb4: test   rsi,rsi
    0x2207fb7: je     2207fbe
    0x2207fb9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2207fbe: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x2207fb0);
}

// XP2 pending 0x2207fd0
void RandomAgendaEraTag::SetEraType(const char * eraType) {
    /* XP2 assembly
    0x2207fd0: add    rdi,0x20
    0x2207fd4: test   rsi,rsi
    0x2207fd7: je     2207fde
    0x2207fd9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2207fde: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x2207fd0);
}

// XP2 pending 0x2244650
RandomAgendaEraTag::RandomAgendaEraTag() {
    /* XP2 assembly
    0x2244650: push   r15
    0x2244652: push   r14
    0x2244654: push   rbx
    0x2244655: mov    rbx,rdi
    0x2244658: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x224465d: mov    rax,QWORD PTR [rip+0x18d3494]        # 3b17af8 <vtable for GameCore::Definition::RandomAgendaEraTag+0xf0f50>
    0x2244664: add    rax,0x10
    0x2244668: mov    QWORD PTR [rbx],rax
    0x224466b: lea    r14,[rbx+0x18]
    0x224466f: mov    rdi,r14
    0x2244672: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2244677: lea    rdi,[rbx+0x20]
    0x224467b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2244680: pop    rbx
    0x2244681: pop    r14
    0x2244683: pop    r15
    0x2244685: ret
    0x2244686: mov    r15,rax
    0x2244689: mov    rdi,r14
    0x224468c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2244691: jmp    2244696
    0x2244693: mov    r15,rax
    0x2244696: mov    rdi,rbx
    0x2244699: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x224469e: mov    rdi,r15
    0x22446a1: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2244650);
}

// XP2 pending 0x22446b0
void RandomAgendaEraTag::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x22446b0: mov    DWORD PTR [rdi+0x10],esi
    0x22446b3: ret
    */
    xp2::unimplemented(0x22446b0);
}

// XP2 pending 0x227f1c0
// XP2 pending 0x227f1f0
RandomAgendaEraTag::~RandomAgendaEraTag() {
    /* XP2 assembly
    0x227f1c0: push   rbx
    0x227f1c1: mov    rbx,rdi
    0x227f1c4: mov    rax,QWORD PTR [rip+0x189892d]        # 3b17af8 <vtable for GameCore::Definition::RandomAgendaEraTag+0xf0f50>
    0x227f1cb: add    rax,0x10
    0x227f1cf: mov    QWORD PTR [rbx],rax
    0x227f1d2: lea    rdi,[rbx+0x20]
    0x227f1d6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227f1db: lea    rdi,[rbx+0x18]
    0x227f1df: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227f1e4: mov    rdi,rbx
    0x227f1e7: pop    rbx
    0x227f1e8: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227f1f0: push   rbx
    0x227f1f1: mov    rbx,rdi
    0x227f1f4: call   1eca7e0 <GameCore::Definition::RandomAgendaEraTag::~RandomAgendaEraTag()@plt>
    0x227f1f9: mov    rdi,rbx
    0x227f1fc: pop    rbx
    0x227f1fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x227f1c0);
}

// XP2 pending 0x22f74b0
void RandomAgendaEraTag::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22f74b0: mov    DWORD PTR [rdi+0x14],esi
    0x22f74b3: ret
    */
    xp2::unimplemented(0x22f74b0);
}

// XP2 pending 0x231d950
void RandomAgendaEraTag::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231d950: ret
    */
    xp2::unimplemented(0x231d950);
}

} // namespace xp2::GameCore::Definition
