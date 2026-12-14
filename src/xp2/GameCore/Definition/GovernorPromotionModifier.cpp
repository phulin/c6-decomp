#include "xp2/GameCore/Definition/GovernorPromotionModifier.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21fbcd0
void GovernorPromotionModifier::SetGovernorPromotionType(const char * governorPromotionType) {
    /* XP2 assembly
    0x21fbcd0: add    rdi,0x18
    0x21fbcd4: test   rsi,rsi
    0x21fbcd7: je     21fbcde
    0x21fbcd9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fbcde: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21fbcd0);
}

// XP2 pending 0x21fbcf0
void GovernorPromotionModifier::SetModifierId(const char * modifierId) {
    /* XP2 assembly
    0x21fbcf0: add    rdi,0x20
    0x21fbcf4: test   rsi,rsi
    0x21fbcf7: je     21fbcfe
    0x21fbcf9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fbcfe: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21fbcf0);
}

// XP2 pending 0x2237180
GovernorPromotionModifier::GovernorPromotionModifier() {
    /* XP2 assembly
    0x2237180: push   r15
    0x2237182: push   r14
    0x2237184: push   rbx
    0x2237185: mov    rbx,rdi
    0x2237188: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223718d: mov    rax,QWORD PTR [rip+0x18e4534]        # 3b1b6c8 <vtable for GameCore::Definition::GovernorPromotionModifier+0xf61e0>
    0x2237194: add    rax,0x10
    0x2237198: mov    QWORD PTR [rbx],rax
    0x223719b: lea    r14,[rbx+0x18]
    0x223719f: mov    rdi,r14
    0x22371a2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22371a7: lea    rdi,[rbx+0x20]
    0x22371ab: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22371b0: pop    rbx
    0x22371b1: pop    r14
    0x22371b3: pop    r15
    0x22371b5: ret
    0x22371b6: mov    r15,rax
    0x22371b9: mov    rdi,r14
    0x22371bc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22371c1: jmp    22371c6
    0x22371c3: mov    r15,rax
    0x22371c6: mov    rdi,rbx
    0x22371c9: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x22371ce: mov    rdi,r15
    0x22371d1: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2237180);
}

// XP2 pending 0x22371e0
void GovernorPromotionModifier::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x22371e0: mov    DWORD PTR [rdi+0x10],esi
    0x22371e3: ret
    */
    xp2::unimplemented(0x22371e0);
}

// XP2 pending 0x227c9f0
// XP2 pending 0x227ca20
GovernorPromotionModifier::~GovernorPromotionModifier() {
    /* XP2 assembly
    0x227c9f0: push   rbx
    0x227c9f1: mov    rbx,rdi
    0x227c9f4: mov    rax,QWORD PTR [rip+0x189eccd]        # 3b1b6c8 <vtable for GameCore::Definition::GovernorPromotionModifier+0xf61e0>
    0x227c9fb: add    rax,0x10
    0x227c9ff: mov    QWORD PTR [rbx],rax
    0x227ca02: lea    rdi,[rbx+0x20]
    0x227ca06: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227ca0b: lea    rdi,[rbx+0x18]
    0x227ca0f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227ca14: mov    rdi,rbx
    0x227ca17: pop    rbx
    0x227ca18: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227ca20: push   rbx
    0x227ca21: mov    rbx,rdi
    0x227ca24: call   1e5bcd0 <GameCore::Definition::GovernorPromotionModifier::~GovernorPromotionModifier()@plt>
    0x227ca29: mov    rdi,rbx
    0x227ca2c: pop    rbx
    0x227ca2d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x227c9f0);
}

// XP2 pending 0x2295a80
int32_t GovernorPromotionModifier::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2295a80: mov    eax,DWORD PTR [rdi+0x10]
    0x2295a83: ret
    */
    xp2::unimplemented(0x2295a80);
}

// XP2 pending 0x2295aa0
void GovernorPromotionModifier::SetGovernorPromotionReference(const GameCore::Definition::GovernorPromotion * governorPromotionReference) {
    /* XP2 assembly
    0x2295aa0: mov    QWORD PTR [rdi+0x28],rsi
    0x2295aa4: ret
    */
    xp2::unimplemented(0x2295aa0);
}

// XP2 pending 0x22d6bf0
void GovernorPromotionModifier::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22d6bf0: mov    DWORD PTR [rdi+0x14],esi
    0x22d6bf3: ret
    */
    xp2::unimplemented(0x22d6bf0);
}

// XP2 pending 0x231c650
void GovernorPromotionModifier::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231c650: ret
    */
    xp2::unimplemented(0x231c650);
}

} // namespace xp2::GameCore::Definition
