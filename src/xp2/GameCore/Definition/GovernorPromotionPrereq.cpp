#include "xp2/GameCore/Definition/GovernorPromotionPrereq.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21fbde0
void GovernorPromotionPrereq::SetGovernorPromotionType(const char * governorPromotionType) {
    /* XP2 assembly
    0x21fbde0: add    rdi,0x18
    0x21fbde4: test   rsi,rsi
    0x21fbde7: je     21fbdee
    0x21fbde9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fbdee: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21fbde0);
}

// XP2 pending 0x21fbe00
void GovernorPromotionPrereq::SetPrereqGovernorPromotion(const char * prereqGovernorPromotion) {
    /* XP2 assembly
    0x21fbe00: add    rdi,0x20
    0x21fbe04: test   rsi,rsi
    0x21fbe07: je     21fbe0e
    0x21fbe09: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fbe0e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21fbe00);
}

// XP2 pending 0x22372f0
GovernorPromotionPrereq::GovernorPromotionPrereq() {
    /* XP2 assembly
    0x22372f0: push   r15
    0x22372f2: push   r14
    0x22372f4: push   rbx
    0x22372f5: mov    rbx,rdi
    0x22372f8: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x22372fd: mov    rax,QWORD PTR [rip+0x18cf774]        # 3b06a78 <vtable for GameCore::Definition::GovernorPromotionPrereq+0xe1550>
    0x2237304: add    rax,0x10
    0x2237308: mov    QWORD PTR [rbx],rax
    0x223730b: lea    r14,[rbx+0x18]
    0x223730f: mov    rdi,r14
    0x2237312: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2237317: lea    rdi,[rbx+0x20]
    0x223731b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2237320: pop    rbx
    0x2237321: pop    r14
    0x2237323: pop    r15
    0x2237325: ret
    0x2237326: mov    r15,rax
    0x2237329: mov    rdi,r14
    0x223732c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2237331: jmp    2237336
    0x2237333: mov    r15,rax
    0x2237336: mov    rdi,rbx
    0x2237339: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x223733e: mov    rdi,r15
    0x2237341: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x22372f0);
}

// XP2 pending 0x2237350
void GovernorPromotionPrereq::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2237350: mov    DWORD PTR [rdi+0x10],esi
    0x2237353: ret
    */
    xp2::unimplemented(0x2237350);
}

// XP2 pending 0x227ca40
// XP2 pending 0x227ca70
GovernorPromotionPrereq::~GovernorPromotionPrereq() {
    /* XP2 assembly
    0x227ca40: push   rbx
    0x227ca41: mov    rbx,rdi
    0x227ca44: mov    rax,QWORD PTR [rip+0x188a02d]        # 3b06a78 <vtable for GameCore::Definition::GovernorPromotionPrereq+0xe1550>
    0x227ca4b: add    rax,0x10
    0x227ca4f: mov    QWORD PTR [rbx],rax
    0x227ca52: lea    rdi,[rbx+0x20]
    0x227ca56: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227ca5b: lea    rdi,[rbx+0x18]
    0x227ca5f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227ca64: mov    rdi,rbx
    0x227ca67: pop    rbx
    0x227ca68: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227ca70: push   rbx
    0x227ca71: mov    rbx,rdi
    0x227ca74: call   1fb2f00 <GameCore::Definition::GovernorPromotionPrereq::~GovernorPromotionPrereq()@plt>
    0x227ca79: mov    rdi,rbx
    0x227ca7c: pop    rbx
    0x227ca7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x227ca40);
}

// XP2 pending 0x22d6ef0
void GovernorPromotionPrereq::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22d6ef0: mov    DWORD PTR [rdi+0x14],esi
    0x22d6ef3: ret
    */
    xp2::unimplemented(0x22d6ef0);
}

// XP2 pending 0x231c680
void GovernorPromotionPrereq::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231c680: ret
    */
    xp2::unimplemented(0x231c680);
}

} // namespace xp2::GameCore::Definition
