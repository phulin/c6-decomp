#include "xp2/GameCore/Definition/TraitModifier.hpp"

namespace xp2::GameCore::Definition {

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

// XP2 pending 0x2272b40
TraitModifier::TraitModifier() {
    /* XP2 assembly
    0x2272b40: push   r15
    0x2272b42: push   r14
    0x2272b44: push   rbx
    0x2272b45: mov    rbx,rdi
    0x2272b48: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2272b4d: mov    rax,QWORD PTR [rip+0x18a3e14]        # 3b16968 <vtable for GameCore::Definition::TraitModifier+0xeed00>
    0x2272b54: add    rax,0x10
    0x2272b58: mov    QWORD PTR [rbx],rax
    0x2272b5b: lea    r14,[rbx+0x20]
    0x2272b5f: mov    rdi,r14
    0x2272b62: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2272b67: lea    rdi,[rbx+0x28]
    0x2272b6b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2272b70: pop    rbx
    0x2272b71: pop    r14
    0x2272b73: pop    r15
    0x2272b75: ret
    0x2272b76: mov    r15,rax
    0x2272b79: mov    rdi,r14
    0x2272b7c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2272b81: jmp    2272b86
    0x2272b83: mov    r15,rax
    0x2272b86: mov    rdi,rbx
    0x2272b89: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2272b8e: mov    rdi,r15
    0x2272b91: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2272b40);
}

// XP2 pending 0x2272ba0
void TraitModifier::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2272ba0: mov    DWORD PTR [rdi+0x10],esi
    0x2272ba3: ret
    */
    xp2::unimplemented(0x2272ba0);
}

// XP2 pending 0x2280f70
// XP2 pending 0x2280fa0
TraitModifier::~TraitModifier() {
    /* XP2 assembly
    0x2280f70: push   rbx
    0x2280f71: mov    rbx,rdi
    0x2280f74: mov    rax,QWORD PTR [rip+0x18959ed]        # 3b16968 <vtable for GameCore::Definition::TraitModifier+0xeed00>
    0x2280f7b: add    rax,0x10
    0x2280f7f: mov    QWORD PTR [rbx],rax
    0x2280f82: lea    rdi,[rbx+0x28]
    0x2280f86: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2280f8b: lea    rdi,[rbx+0x20]
    0x2280f8f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2280f94: mov    rdi,rbx
    0x2280f97: pop    rbx
    0x2280f98: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x2280fa0: push   rbx
    0x2280fa1: mov    rbx,rdi
    0x2280fa4: call   1f346c0 <GameCore::Definition::TraitModifier::~TraitModifier()@plt>
    0x2280fa9: mov    rdi,rbx
    0x2280fac: pop    rbx
    0x2280fad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2280f70);
}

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

} // namespace xp2::GameCore::Definition
