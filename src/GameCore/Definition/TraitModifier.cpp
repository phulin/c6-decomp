#include "GameCore/Definition/TraitModifier.hpp"

namespace GameCore::Definition {

// XP2 pending 0x221a380
void TraitModifier::SetModifierId(const char * modifierId) {
    /* XP2 assembly
    0x221a380: push   r14
    0x221a382: push   rbx
    0x221a383: push   rax
    0x221a384: mov    rbx,rsi
    0x221a387: mov    r14,rdi
    0x221a38a: lea    rdi,[r14+0x20]
    0x221a38e: test   rbx,rbx
    0x221a391: je     221a3a5
    0x221a393: mov    rsi,rbx
    0x221a396: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221a39b: mov    rdi,rbx
    0x221a39e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x221a3a3: jmp    221a3ac
    0x221a3a5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x221a3aa: xor    eax,eax
    0x221a3ac: mov    DWORD PTR [r14+0x18],eax
    0x221a3b0: add    rsp,0x8
    0x221a3b4: pop    rbx
    0x221a3b5: pop    r14
    0x221a3b7: ret
    */
    xp2::unimplemented(0x221a380);
}

// XP2 pending 0x221a3c0
void TraitModifier::SetTraitType(const char * traitType) {
    /* XP2 assembly
    0x221a3c0: add    rdi,0x28
    0x221a3c4: test   rsi,rsi
    0x221a3c7: je     221a3ce
    0x221a3c9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221a3ce: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x221a3c0);
}

// Linux XP2 RVA 0x2272b40
TraitModifier::TraitModifier() = default;

// XP2 pending 0x2272ba0
void TraitModifier::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2272ba0: mov    DWORD PTR [rdi+0x10],esi
    0x2272ba3: ret
    */
    xp2::unimplemented(0x2272ba0);
}

// Linux XP2 RVA 0x2280f70
// Linux XP2 RVA 0x2280fa0
TraitModifier::~TraitModifier() = default;

// XP2 pending 0x230d000
void TraitModifier::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x230d000: mov    DWORD PTR [rdi+0x14],esi
    0x230d003: ret
    */
    xp2::unimplemented(0x230d000);
}

// XP2 pending 0x231eac0
void TraitModifier::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231eac0: ret
    */
    xp2::unimplemented(0x231eac0);
}

// XP2 pending 0x23233a0
int32_t TraitModifier::GetDatabaseRowId() const {
    /* XP2 assembly
    0x23233a0: mov    eax,DWORD PTR [rdi+0x10]
    0x23233a3: ret
    */
    xp2::unimplemented(0x23233a0);
}

// XP2 pending 0x29156b0
uint32_t TraitModifier::GetModifierIdHash() const {
    /* XP2 assembly
    0x29156b0: mov    eax,DWORD PTR [rdi+0x18]
    0x29156b3: ret
    */
    xp2::unimplemented(0x29156b0);
}

} // namespace GameCore::Definition
