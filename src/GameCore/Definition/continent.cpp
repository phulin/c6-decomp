#include "GameCore/Definition/continent.hpp"

namespace GameCore::Definition {

// XP2 pending 0x21f0ef0
void Continent::SetContinentType(const char * continentType) {
    /* XP2 assembly
    0x21f0ef0: push   r14
    0x21f0ef2: push   rbx
    0x21f0ef3: push   rax
    0x21f0ef4: mov    rbx,rsi
    0x21f0ef7: mov    r14,rdi
    0x21f0efa: lea    rdi,[r14+0x20]
    0x21f0efe: test   rbx,rbx
    0x21f0f01: je     21f0f15
    0x21f0f03: mov    rsi,rbx
    0x21f0f06: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f0f0b: mov    rdi,rbx
    0x21f0f0e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21f0f13: jmp    21f0f1c
    0x21f0f15: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21f0f1a: xor    eax,eax
    0x21f0f1c: mov    DWORD PTR [r14+0x18],eax
    0x21f0f20: add    rsp,0x8
    0x21f0f24: pop    rbx
    0x21f0f25: pop    r14
    0x21f0f27: ret
    */
    ::xp2::unimplemented(0x21f0ef0);
}

// XP2 pending 0x21f0f30
void Continent::SetDescription(const char * description) {
    /* XP2 assembly
    0x21f0f30: push   r14
    0x21f0f32: push   rbx
    0x21f0f33: push   rax
    0x21f0f34: mov    rbx,rdi
    0x21f0f37: test   rsi,rsi
    0x21f0f3a: je     21f0f66
    0x21f0f3c: mov    r14,rsp
    0x21f0f3f: mov    rdi,r14
    0x21f0f42: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21f0f47: add    rbx,0x28
    0x21f0f4b: mov    rdi,rbx
    0x21f0f4e: mov    rsi,r14
    0x21f0f51: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21f0f56: mov    rdi,rsp
    0x21f0f59: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f0f5e: add    rsp,0x8
    0x21f0f62: pop    rbx
    0x21f0f63: pop    r14
    0x21f0f65: ret
    0x21f0f66: add    rbx,0x28
    0x21f0f6a: mov    rdi,rbx
    0x21f0f6d: add    rsp,0x8
    0x21f0f71: pop    rbx
    0x21f0f72: pop    r14
    0x21f0f74: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21f0f79: mov    rbx,rax
    0x21f0f7c: mov    rdi,rsp
    0x21f0f7f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f0f84: mov    rdi,rbx
    0x21f0f87: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x21f0f30);
}

// XP2 pending 0x222b430
void Continent::Construct() {
    /* XP2 assembly
    0x222b430: push   r15
    0x222b432: push   r14
    0x222b434: push   rbx
    0x222b435: mov    rbx,rdi
    0x222b438: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x222b43d: mov    rax,QWORD PTR [rip+0x18f078c]        # 3b1bbd0 <vtable for GameCore::Definition::Continent+0xf78a8>
    0x222b444: add    rax,0x10
    0x222b448: mov    QWORD PTR [rbx],rax
    0x222b44b: lea    r14,[rbx+0x20]
    0x222b44f: mov    rdi,r14
    0x222b452: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222b457: lea    rdi,[rbx+0x28]
    0x222b45b: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x222b460: pop    rbx
    0x222b461: pop    r14
    0x222b463: pop    r15
    0x222b465: ret
    0x222b466: mov    r15,rax
    0x222b469: mov    rdi,r14
    0x222b46c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x222b471: jmp    222b476
    0x222b473: mov    r15,rax
    0x222b476: mov    rdi,rbx
    0x222b479: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x222b47e: mov    rdi,r15
    0x222b481: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x222b430);
}

// XP2 pending 0x222b490
void Continent::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x222b490: mov    DWORD PTR [rdi+0x10],esi
    0x222b493: ret
    */
    ::xp2::unimplemented(0x222b490);
}

// XP2 pending 0x227a3d0
// XP2 pending 0x227a400
void Continent::Destruct() {
    /* XP2 assembly
    0x227a3d0: push   rbx
    0x227a3d1: mov    rbx,rdi
    0x227a3d4: mov    rax,QWORD PTR [rip+0x18a17f5]        # 3b1bbd0 <vtable for GameCore::Definition::Continent+0xf78a8>
    0x227a3db: add    rax,0x10
    0x227a3df: mov    QWORD PTR [rbx],rax
    0x227a3e2: lea    rdi,[rbx+0x28]
    0x227a3e6: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227a3eb: lea    rdi,[rbx+0x20]
    0x227a3ef: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227a3f4: mov    rdi,rbx
    0x227a3f7: pop    rbx
    0x227a3f8: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227a400: push   rbx
    0x227a401: mov    rbx,rdi
    0x227a404: call   1ecafc0 <GameCore::Definition::Continent::~Continent()@plt>
    0x227a409: mov    rdi,rbx
    0x227a40c: pop    rbx
    0x227a40d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227a3d0);
}

// XP2 pending 0x22ba790
void Continent::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22ba790: mov    DWORD PTR [rdi+0x14],esi
    0x22ba793: ret
    */
    ::xp2::unimplemented(0x22ba790);
}

// XP2 pending 0x231b570
void Continent::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231b570: push   r14
    0x231b572: push   rbx
    0x231b573: push   rax
    0x231b574: mov    r14,rsi
    0x231b577: mov    rbx,rdi
    0x231b57a: call   1ed6470 <GameCore::Definition::Continent::GetTypeName() const@plt>
    0x231b57f: mov    rdi,rbx
    0x231b582: mov    rsi,r14
    0x231b585: mov    rdx,rax
    0x231b588: add    rsp,0x8
    0x231b58c: pop    rbx
    0x231b58d: pop    r14
    0x231b58f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231b570);
}

// XP2 pending 0x231b5a0
const char * Continent::GetTypeName() const {
    /* XP2 assembly
    0x231b5a0: add    rdi,0x20
    0x231b5a4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    ::xp2::unimplemented(0x231b5a0);
}

} // namespace GameCore::Definition
