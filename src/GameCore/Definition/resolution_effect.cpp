#include "GameCore/Definition/resolution_effect.hpp"

namespace GameCore::Definition {

// XP2 pending 0x2215020
void ResolutionEffect::SetModifierId(const char * modifierId) {
    /* XP2 assembly
    0x2215020: add    rdi,0x20
    0x2215024: test   rsi,rsi
    0x2215027: je     221502e
    0x2215029: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221502e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    ::xp2::unimplemented(0x2215020);
}

// XP2 pending 0x2215040
void ResolutionEffect::SetResolutionType(const char * resolutionType) {
    /* XP2 assembly
    0x2215040: add    rdi,0x28
    0x2215044: test   rsi,rsi
    0x2215047: je     221504e
    0x2215049: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221504e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    ::xp2::unimplemented(0x2215040);
}

// XP2 pending 0x226b470
void ResolutionEffect::Construct() {
    /* XP2 assembly
    0x226b470: push   r15
    0x226b472: push   r14
    0x226b474: push   rbx
    0x226b475: mov    rbx,rdi
    0x226b478: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x226b47d: mov    rax,QWORD PTR [rip+0x18a5cdc]        # 3b11160 <vtable for GameCore::Definition::ResolutionEffect+0xea0f8>
    0x226b484: add    rax,0x10
    0x226b488: mov    QWORD PTR [rbx],rax
    0x226b48b: lea    r14,[rbx+0x20]
    0x226b48f: mov    rdi,r14
    0x226b492: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226b497: lea    rdi,[rbx+0x28]
    0x226b49b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226b4a0: pop    rbx
    0x226b4a1: pop    r14
    0x226b4a3: pop    r15
    0x226b4a5: ret
    0x226b4a6: mov    r15,rax
    0x226b4a9: mov    rdi,r14
    0x226b4ac: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x226b4b1: jmp    226b4b6
    0x226b4b3: mov    r15,rax
    0x226b4b6: mov    rdi,rbx
    0x226b4b9: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x226b4be: mov    rdi,r15
    0x226b4c1: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x226b470);
}

// XP2 pending 0x226b4d0
void ResolutionEffect::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x226b4d0: mov    DWORD PTR [rdi+0x10],esi
    0x226b4d3: ret
    */
    ::xp2::unimplemented(0x226b4d0);
}

// XP2 pending 0x226b4e0
void ResolutionEffect::SetResolutionEffectId(int32_t resolutionEffectId) {
    /* XP2 assembly
    0x226b4e0: mov    DWORD PTR [rdi+0x18],esi
    0x226b4e3: ret
    */
    ::xp2::unimplemented(0x226b4e0);
}

// XP2 pending 0x226b4f0
void ResolutionEffect::SetWhichEffect(int32_t whichEffect) {
    /* XP2 assembly
    0x226b4f0: mov    DWORD PTR [rdi+0x1c],esi
    0x226b4f3: ret
    */
    ::xp2::unimplemented(0x226b4f0);
}

// XP2 pending 0x227fad0
// XP2 pending 0x227fb00
void ResolutionEffect::Destruct() {
    /* XP2 assembly
    0x227fad0: push   rbx
    0x227fad1: mov    rbx,rdi
    0x227fad4: mov    rax,QWORD PTR [rip+0x1891685]        # 3b11160 <vtable for GameCore::Definition::ResolutionEffect+0xea0f8>
    0x227fadb: add    rax,0x10
    0x227fadf: mov    QWORD PTR [rbx],rax
    0x227fae2: lea    rdi,[rbx+0x28]
    0x227fae6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227faeb: lea    rdi,[rbx+0x20]
    0x227faef: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227faf4: mov    rdi,rbx
    0x227faf7: pop    rbx
    0x227faf8: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227fb00: push   rbx
    0x227fb01: mov    rbx,rdi
    0x227fb04: call   1f8d550 <GameCore::Definition::ResolutionEffect::~ResolutionEffect()@plt>
    0x227fb09: mov    rdi,rbx
    0x227fb0c: pop    rbx
    0x227fb0d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227fad0);
}

// XP2 pending 0x22fc990
void ResolutionEffect::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22fc990: mov    DWORD PTR [rdi+0x14],esi
    0x22fc993: ret
    */
    ::xp2::unimplemented(0x22fc990);
}

// XP2 pending 0x231dd50
void ResolutionEffect::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231dd50: ret
    */
    ::xp2::unimplemented(0x231dd50);
}

// XP2 pending 0x231f590
int32_t ResolutionEffect::GetDatabaseRowId() const {
    /* XP2 assembly
    0x231f590: mov    eax,DWORD PTR [rdi+0x10]
    0x231f593: ret
    */
    ::xp2::unimplemented(0x231f590);
}

} // namespace GameCore::Definition
