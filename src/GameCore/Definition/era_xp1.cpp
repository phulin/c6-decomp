#include "GameCore/Definition/era_xp1.hpp"

namespace GameCore::Definition {

// XP2 pending 0x21f7f40
void Era_XP1::SetEraType(const char * eraType) {
    /* XP2 assembly
    0x21f7f40: push   r14
    0x21f7f42: push   rbx
    0x21f7f43: push   rax
    0x21f7f44: mov    rbx,rsi
    0x21f7f47: mov    r14,rdi
    0x21f7f4a: lea    rdi,[r14+0x30]
    0x21f7f4e: test   rbx,rbx
    0x21f7f51: je     21f7f65
    0x21f7f53: mov    rsi,rbx
    0x21f7f56: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f7f5b: mov    rdi,rbx
    0x21f7f5e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21f7f63: jmp    21f7f6c
    0x21f7f65: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21f7f6a: xor    eax,eax
    0x21f7f6c: mov    DWORD PTR [r14+0x18],eax
    0x21f7f70: add    rsp,0x8
    0x21f7f74: pop    rbx
    0x21f7f75: pop    r14
    0x21f7f77: ret
    */
    ::xp2::unimplemented(0x21f7f40);
}

// XP2 pending 0x2232e80
void Era_XP1::Construct() {
    /* XP2 assembly
    0x2232e80: push   r14
    0x2232e82: push   rbx
    0x2232e83: push   rax
    0x2232e84: mov    rbx,rdi
    0x2232e87: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2232e8c: mov    rax,QWORD PTR [rip+0x18d677d]        # 3b09610 <vtable for GameCore::Definition::Era_XP1+0xe49a8>
    0x2232e93: add    rax,0x10
    0x2232e97: mov    QWORD PTR [rbx],rax
    0x2232e9a: lea    rdi,[rbx+0x20]
    0x2232e9e: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x2232ea3: lea    rdi,[rbx+0x28]
    0x2232ea7: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x2232eac: lea    rdi,[rbx+0x30]
    0x2232eb0: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2232eb5: add    rsp,0x8
    0x2232eb9: pop    rbx
    0x2232eba: pop    r14
    0x2232ebc: ret
    0x2232ebd: mov    r14,rax
    0x2232ec0: mov    rdi,rbx
    0x2232ec3: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2232ec8: mov    rdi,r14
    0x2232ecb: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2232e80);
}

// XP2 pending 0x2232ed0
void Era_XP1::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2232ed0: mov    DWORD PTR [rdi+0x10],esi
    0x2232ed3: ret
    */
    ::xp2::unimplemented(0x2232ed0);
}

// XP2 pending 0x2232ee0
void Era_XP1::SetGameEraMaximumTurns(const ::xp2::Type<"GameCore::Optional<int>"> & gameEraMaximumTurns) {
    /* XP2 assembly
    0x2232ee0: add    rdi,0x20
    0x2232ee4: jmp    1faccc0 <GameCore::Optional<int>::operator=(GameCore::Optional<int> const&)@plt>
    */
    ::xp2::unimplemented(0x2232ee0);
}

// XP2 pending 0x2232ef0
void Era_XP1::SetGameEraMinimumTurns(const ::xp2::Type<"GameCore::Optional<int>"> & gameEraMinimumTurns) {
    /* XP2 assembly
    0x2232ef0: add    rdi,0x28
    0x2232ef4: jmp    1faccc0 <GameCore::Optional<int>::operator=(GameCore::Optional<int> const&)@plt>
    */
    ::xp2::unimplemented(0x2232ef0);
}

// XP2 pending 0x2232f00
void Era_XP1::SetLiberatedEnvoys(int32_t liberatedEnvoys) {
    /* XP2 assembly
    0x2232f00: mov    DWORD PTR [rdi+0x1c],esi
    0x2232f03: ret
    */
    ::xp2::unimplemented(0x2232f00);
}

// XP2 pending 0x227ba60
// XP2 pending 0x227ba90
void Era_XP1::Destruct() {
    /* XP2 assembly
    0x227ba60: push   rbx
    0x227ba61: mov    rbx,rdi
    0x227ba64: mov    rax,QWORD PTR [rip+0x188dba5]        # 3b09610 <vtable for GameCore::Definition::Era_XP1+0xe49a8>
    0x227ba6b: add    rax,0x10
    0x227ba6f: mov    QWORD PTR [rbx],rax
    0x227ba72: lea    rdi,[rbx+0x30]
    0x227ba76: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227ba7b: mov    rdi,rbx
    0x227ba7e: pop    rbx
    0x227ba7f: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227ba90: push   rbx
    0x227ba91: mov    rbx,rdi
    0x227ba94: call   1ed96b0 <GameCore::Definition::Era_XP1::~Era_XP1()@plt>
    0x227ba99: mov    rdi,rbx
    0x227ba9c: pop    rbx
    0x227ba9d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227ba60);
}

// XP2 pending 0x22c8ca0
void Era_XP1::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22c8ca0: mov    DWORD PTR [rdi+0x14],esi
    0x22c8ca3: ret
    */
    ::xp2::unimplemented(0x22c8ca0);
}

// XP2 pending 0x231bdf0
void Era_XP1::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231bdf0: push   r14
    0x231bdf2: push   rbx
    0x231bdf3: push   rax
    0x231bdf4: mov    r14,rsi
    0x231bdf7: mov    rbx,rdi
    0x231bdfa: call   1ee8650 <GameCore::Definition::Era_XP1::GetTypeName() const@plt>
    0x231bdff: mov    rdi,rbx
    0x231be02: mov    rsi,r14
    0x231be05: mov    rdx,rax
    0x231be08: add    rsp,0x8
    0x231be0c: pop    rbx
    0x231be0d: pop    r14
    0x231be0f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231bdf0);
}

// XP2 pending 0x231be20
const char * Era_XP1::GetTypeName() const {
    /* XP2 assembly
    0x231be20: add    rdi,0x30
    0x231be24: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    ::xp2::unimplemented(0x231be20);
}

} // namespace GameCore::Definition
