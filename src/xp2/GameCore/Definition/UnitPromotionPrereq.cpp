#include "xp2/GameCore/Definition/UnitPromotionPrereq.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x221dd70
void UnitPromotionPrereq::SetPrereqUnitPromotion(const char * prereqUnitPromotion) {
    /* XP2 assembly
    0x221dd70: add    rdi,0x18
    0x221dd74: test   rsi,rsi
    0x221dd77: je     221dd7e
    0x221dd79: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221dd7e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x221dd70);
}

// XP2 pending 0x221dd90
void UnitPromotionPrereq::SetUnitPromotion(const char * unitPromotion) {
    /* XP2 assembly
    0x221dd90: add    rdi,0x20
    0x221dd94: test   rsi,rsi
    0x221dd97: je     221dd9e
    0x221dd99: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221dd9e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x221dd90);
}

// XP2 pending 0x22767c0
UnitPromotionPrereq::UnitPromotionPrereq() {
    /* XP2 assembly
    0x22767c0: push   r15
    0x22767c2: push   r14
    0x22767c4: push   rbx
    0x22767c5: mov    rbx,rdi
    0x22767c8: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x22767cd: mov    rax,QWORD PTR [rip+0x18a10c4]        # 3b17898 <vtable for GameCore::Definition::UnitPromotionPrereq+0xef7f0>
    0x22767d4: add    rax,0x10
    0x22767d8: mov    QWORD PTR [rbx],rax
    0x22767db: lea    r14,[rbx+0x18]
    0x22767df: mov    rdi,r14
    0x22767e2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22767e7: lea    rdi,[rbx+0x20]
    0x22767eb: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22767f0: pop    rbx
    0x22767f1: pop    r14
    0x22767f3: pop    r15
    0x22767f5: ret
    0x22767f6: mov    r15,rax
    0x22767f9: mov    rdi,r14
    0x22767fc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2276801: jmp    2276806
    0x2276803: mov    r15,rax
    0x2276806: mov    rdi,rbx
    0x2276809: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x227680e: mov    rdi,r15
    0x2276811: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x22767c0);
}

// XP2 pending 0x2276820
void UnitPromotionPrereq::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2276820: mov    DWORD PTR [rdi+0x10],esi
    0x2276823: ret
    */
    xp2::unimplemented(0x2276820);
}

// XP2 pending 0x2281940
// XP2 pending 0x2281970
UnitPromotionPrereq::~UnitPromotionPrereq() {
    /* XP2 assembly
    0x2281940: push   rbx
    0x2281941: mov    rbx,rdi
    0x2281944: mov    rax,QWORD PTR [rip+0x1895f4d]        # 3b17898 <vtable for GameCore::Definition::UnitPromotionPrereq+0xef7f0>
    0x228194b: add    rax,0x10
    0x228194f: mov    QWORD PTR [rbx],rax
    0x2281952: lea    rdi,[rbx+0x20]
    0x2281956: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x228195b: lea    rdi,[rbx+0x18]
    0x228195f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2281964: mov    rdi,rbx
    0x2281967: pop    rbx
    0x2281968: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x2281970: push   rbx
    0x2281971: mov    rbx,rdi
    0x2281974: call   1ebe940 <GameCore::Definition::UnitPromotionPrereq::~UnitPromotionPrereq()@plt>
    0x2281979: mov    rdi,rbx
    0x228197c: pop    rbx
    0x228197d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2281940);
}

// XP2 pending 0x2315f30
void UnitPromotionPrereq::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x2315f30: mov    DWORD PTR [rdi+0x14],esi
    0x2315f33: ret
    */
    xp2::unimplemented(0x2315f30);
}

// XP2 pending 0x231f170
void UnitPromotionPrereq::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231f170: ret
    */
    xp2::unimplemented(0x231f170);
}

// XP2 pending 0x2324f90
int32_t UnitPromotionPrereq::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2324f90: mov    eax,DWORD PTR [rdi+0x10]
    0x2324f93: ret
    */
    xp2::unimplemented(0x2324f90);
}

// XP2 pending 0x2325660
void UnitPromotionPrereq::SetPrereqUnitPromotionReference(const GameCore::Definition::UnitPromotion * prereqUnitPromotionReference) {
    /* XP2 assembly
    0x2325660: mov    QWORD PTR [rdi+0x28],rsi
    0x2325664: ret
    */
    xp2::unimplemented(0x2325660);
}

// XP2 pending 0x2325690
void UnitPromotionPrereq::SetUnitPromotionReference(const GameCore::Definition::UnitPromotion * unitPromotionReference) {
    /* XP2 assembly
    0x2325690: mov    QWORD PTR [rdi+0x30],rsi
    0x2325694: ret
    */
    xp2::unimplemented(0x2325690);
}

} // namespace xp2::GameCore::Definition
