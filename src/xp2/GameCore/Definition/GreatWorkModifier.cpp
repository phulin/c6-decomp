#include "xp2/GameCore/Definition/GreatWorkModifier.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21fd960
void GreatWorkModifier::SetGreatWorkType(const char * greatWorkType) {
    /* XP2 assembly
    0x21fd960: add    rdi,0x18
    0x21fd964: test   rsi,rsi
    0x21fd967: je     21fd96e
    0x21fd969: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fd96e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21fd960);
}

// XP2 pending 0x21fd980
void GreatWorkModifier::SetModifierID(const char * modifierID) {
    /* XP2 assembly
    0x21fd980: add    rdi,0x20
    0x21fd984: test   rsi,rsi
    0x21fd987: je     21fd98e
    0x21fd989: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fd98e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21fd980);
}

// XP2 pending 0x2238f20
GreatWorkModifier::GreatWorkModifier() {
    /* XP2 assembly
    0x2238f20: push   r15
    0x2238f22: push   r14
    0x2238f24: push   rbx
    0x2238f25: mov    rbx,rdi
    0x2238f28: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2238f2d: mov    rax,QWORD PTR [rip+0x18dfc4c]        # 3b18b80 <vtable for GameCore::Definition::GreatWorkModifier+0xf3498>
    0x2238f34: add    rax,0x10
    0x2238f38: mov    QWORD PTR [rbx],rax
    0x2238f3b: lea    r14,[rbx+0x18]
    0x2238f3f: mov    rdi,r14
    0x2238f42: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2238f47: lea    rdi,[rbx+0x20]
    0x2238f4b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2238f50: pop    rbx
    0x2238f51: pop    r14
    0x2238f53: pop    r15
    0x2238f55: ret
    0x2238f56: mov    r15,rax
    0x2238f59: mov    rdi,r14
    0x2238f5c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2238f61: jmp    2238f66
    0x2238f63: mov    r15,rax
    0x2238f66: mov    rdi,rbx
    0x2238f69: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2238f6e: mov    rdi,r15
    0x2238f71: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2238f20);
}

// XP2 pending 0x2238f80
void GreatWorkModifier::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2238f80: mov    DWORD PTR [rdi+0x10],esi
    0x2238f83: ret
    */
    xp2::unimplemented(0x2238f80);
}

// XP2 pending 0x227ce80
// XP2 pending 0x227ceb0
GreatWorkModifier::~GreatWorkModifier() {
    /* XP2 assembly
    0x227ce80: push   rbx
    0x227ce81: mov    rbx,rdi
    0x227ce84: mov    rax,QWORD PTR [rip+0x189bcf5]        # 3b18b80 <vtable for GameCore::Definition::GreatWorkModifier+0xf3498>
    0x227ce8b: add    rax,0x10
    0x227ce8f: mov    QWORD PTR [rbx],rax
    0x227ce92: lea    rdi,[rbx+0x20]
    0x227ce96: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227ce9b: lea    rdi,[rbx+0x18]
    0x227ce9f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227cea4: mov    rdi,rbx
    0x227cea7: pop    rbx
    0x227cea8: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227ceb0: push   rbx
    0x227ceb1: mov    rbx,rdi
    0x227ceb4: call   1f03d00 <GameCore::Definition::GreatWorkModifier::~GreatWorkModifier()@plt>
    0x227ceb9: mov    rdi,rbx
    0x227cebc: pop    rbx
    0x227cebd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x227ce80);
}

// XP2 pending 0x22da6b0
void GreatWorkModifier::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22da6b0: mov    DWORD PTR [rdi+0x14],esi
    0x22da6b3: ret
    */
    xp2::unimplemented(0x22da6b0);
}

// XP2 pending 0x231c880
void GreatWorkModifier::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231c880: ret
    */
    xp2::unimplemented(0x231c880);
}

} // namespace xp2::GameCore::Definition
