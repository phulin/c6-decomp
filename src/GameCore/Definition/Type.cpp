#include "GameCore/Definition/Type.hpp"

namespace GameCore::Definition {

// XP2 pending 0x221ae00
void Type::SetKind(const char * kind) {
    /* XP2 assembly
    0x221ae00: add    rdi,0x20
    0x221ae04: test   rsi,rsi
    0x221ae07: je     221ae0e
    0x221ae09: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221ae0e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x221ae00);
}

// XP2 pending 0x221ae20
void Type::SetType(const char * type) {
    /* XP2 assembly
    0x221ae20: push   r14
    0x221ae22: push   rbx
    0x221ae23: push   rax
    0x221ae24: mov    rbx,rsi
    0x221ae27: mov    r14,rdi
    0x221ae2a: lea    rdi,[r14+0x28]
    0x221ae2e: test   rbx,rbx
    0x221ae31: je     221ae45
    0x221ae33: mov    rsi,rbx
    0x221ae36: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221ae3b: mov    rdi,rbx
    0x221ae3e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x221ae43: jmp    221ae4c
    0x221ae45: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x221ae4a: xor    eax,eax
    0x221ae4c: mov    DWORD PTR [r14+0x18],eax
    0x221ae50: add    rsp,0x8
    0x221ae54: pop    rbx
    0x221ae55: pop    r14
    0x221ae57: ret
    */
    xp2::unimplemented(0x221ae20);
}

// Linux XP2 RVA 0x22732b0
Type::Type() = default;

// XP2 pending 0x2273310
void Type::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2273310: mov    DWORD PTR [rdi+0x10],esi
    0x2273313: ret
    */
    xp2::unimplemented(0x2273310);
}

// XP2 pending 0x2273320
void Type::SetHash(int32_t hash) {
    /* XP2 assembly
    0x2273320: mov    DWORD PTR [rdi+0x1c],esi
    0x2273323: ret
    */
    xp2::unimplemented(0x2273320);
}

// Linux XP2 RVA 0x2281140
// Linux XP2 RVA 0x2281170
Type::~Type() = default;

// XP2 pending 0x230eeb0
void Type::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x230eeb0: mov    DWORD PTR [rdi+0x14],esi
    0x230eeb3: ret
    */
    xp2::unimplemented(0x230eeb0);
}

// XP2 pending 0x230f3e0
uint32_t Type::GetTypeHash() const {
    /* XP2 assembly
    0x230f3e0: mov    eax,DWORD PTR [rdi+0x18]
    0x230f3e3: ret
    */
    xp2::unimplemented(0x230f3e0);
}

// XP2 pending 0x231ec40
void Type::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231ec40: push   r14
    0x231ec42: push   rbx
    0x231ec43: push   rax
    0x231ec44: mov    r14,rsi
    0x231ec47: mov    rbx,rdi
    0x231ec4a: call   1e79b10 <GameCore::Definition::Type::GetTypeName() const@plt>
    0x231ec4f: mov    rdi,rbx
    0x231ec52: mov    rsi,r14
    0x231ec55: mov    rdx,rax
    0x231ec58: add    rsp,0x8
    0x231ec5c: pop    rbx
    0x231ec5d: pop    r14
    0x231ec5f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    xp2::unimplemented(0x231ec40);
}

// XP2 pending 0x231ec70
const char * Type::GetTypeName() const {
    /* XP2 assembly
    0x231ec70: add    rdi,0x28
    0x231ec74: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x231ec70);
}

} // namespace GameCore::Definition
