#include "xp2/GameCore/Definition/GovernorPromotionSet.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21fbee0
void GovernorPromotionSet::SetGovernorPromotion(const char * governorPromotion) {
    /* XP2 assembly
    0x21fbee0: add    rdi,0x18
    0x21fbee4: test   rsi,rsi
    0x21fbee7: je     21fbeee
    0x21fbee9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fbeee: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21fbee0);
}

// XP2 pending 0x21fbf00
void GovernorPromotionSet::SetGovernorType(const char * governorType) {
    /* XP2 assembly
    0x21fbf00: add    rdi,0x20
    0x21fbf04: test   rsi,rsi
    0x21fbf07: je     21fbf0e
    0x21fbf09: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fbf0e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21fbf00);
}

// XP2 pending 0x2237360
GovernorPromotionSet::GovernorPromotionSet() {
    /* XP2 assembly
    0x2237360: push   r15
    0x2237362: push   r14
    0x2237364: push   rbx
    0x2237365: mov    rbx,rdi
    0x2237368: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223736d: mov    rax,QWORD PTR [rip+0x18dd734]        # 3b14aa8 <vtable for GameCore::Definition::GovernorPromotionSet+0xef540>
    0x2237374: add    rax,0x10
    0x2237378: mov    QWORD PTR [rbx],rax
    0x223737b: lea    r14,[rbx+0x18]
    0x223737f: mov    rdi,r14
    0x2237382: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2237387: lea    rdi,[rbx+0x20]
    0x223738b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2237390: pop    rbx
    0x2237391: pop    r14
    0x2237393: pop    r15
    0x2237395: ret
    0x2237396: mov    r15,rax
    0x2237399: mov    rdi,r14
    0x223739c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22373a1: jmp    22373a6
    0x22373a3: mov    r15,rax
    0x22373a6: mov    rdi,rbx
    0x22373a9: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x22373ae: mov    rdi,r15
    0x22373b1: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2237360);
}

// XP2 pending 0x22373c0
void GovernorPromotionSet::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x22373c0: mov    DWORD PTR [rdi+0x10],esi
    0x22373c3: ret
    */
    xp2::unimplemented(0x22373c0);
}

// XP2 pending 0x227ca90
// XP2 pending 0x227cac0
GovernorPromotionSet::~GovernorPromotionSet() {
    /* XP2 assembly
    0x227ca90: push   rbx
    0x227ca91: mov    rbx,rdi
    0x227ca94: mov    rax,QWORD PTR [rip+0x189800d]        # 3b14aa8 <vtable for GameCore::Definition::GovernorPromotionSet+0xef540>
    0x227ca9b: add    rax,0x10
    0x227ca9f: mov    QWORD PTR [rbx],rax
    0x227caa2: lea    rdi,[rbx+0x20]
    0x227caa6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227caab: lea    rdi,[rbx+0x18]
    0x227caaf: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227cab4: mov    rdi,rbx
    0x227cab7: pop    rbx
    0x227cab8: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227cac0: push   rbx
    0x227cac1: mov    rbx,rdi
    0x227cac4: call   1f79c50 <GameCore::Definition::GovernorPromotionSet::~GovernorPromotionSet()@plt>
    0x227cac9: mov    rdi,rbx
    0x227cacc: pop    rbx
    0x227cacd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x227ca90);
}

// XP2 pending 0x22d71f0
void GovernorPromotionSet::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22d71f0: mov    DWORD PTR [rdi+0x14],esi
    0x22d71f3: ret
    */
    xp2::unimplemented(0x22d71f0);
}

// XP2 pending 0x231c6b0
void GovernorPromotionSet::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231c6b0: ret
    */
    xp2::unimplemented(0x231c6b0);
}

} // namespace xp2::GameCore::Definition
