#include "xp2/GameCore/Definition/Building_GreatPersonPoint.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21edcf0
void Building_GreatPersonPoint::SetBuildingType(const char * buildingType) {
    /* XP2 assembly
    0x21edcf0: add    rdi,0x20
    0x21edcf4: test   rsi,rsi
    0x21edcf7: je     21edcfe
    0x21edcf9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21edcfe: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21edcf0);
}

// XP2 pending 0x21edd10
void Building_GreatPersonPoint::SetGreatPersonClassType(const char * greatPersonClassType) {
    /* XP2 assembly
    0x21edd10: add    rdi,0x28
    0x21edd14: test   rsi,rsi
    0x21edd17: je     21edd1e
    0x21edd19: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21edd1e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21edd10);
}

// XP2 pending 0x22270b0
Building_GreatPersonPoint::Building_GreatPersonPoint() {
    /* XP2 assembly
    0x22270b0: push   r15
    0x22270b2: push   r14
    0x22270b4: push   rbx
    0x22270b5: mov    rbx,rdi
    0x22270b8: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x22270bd: mov    rax,QWORD PTR [rip+0x18e4e3c]        # 3b0bf00 <vtable for GameCore::Definition::Building_GreatPersonPoint+0xe8258>
    0x22270c4: add    rax,0x10
    0x22270c8: mov    QWORD PTR [rbx],rax
    0x22270cb: lea    r14,[rbx+0x20]
    0x22270cf: mov    rdi,r14
    0x22270d2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22270d7: lea    rdi,[rbx+0x28]
    0x22270db: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22270e0: pop    rbx
    0x22270e1: pop    r14
    0x22270e3: pop    r15
    0x22270e5: ret
    0x22270e6: mov    r15,rax
    0x22270e9: mov    rdi,r14
    0x22270ec: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22270f1: jmp    22270f6
    0x22270f3: mov    r15,rax
    0x22270f6: mov    rdi,rbx
    0x22270f9: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x22270fe: mov    rdi,r15
    0x2227101: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x22270b0);
}

// XP2 pending 0x2227110
void Building_GreatPersonPoint::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2227110: mov    DWORD PTR [rdi+0x10],esi
    0x2227113: ret
    */
    xp2::unimplemented(0x2227110);
}

// XP2 pending 0x2227120
void Building_GreatPersonPoint::SetPointsPerTurn(int32_t pointsPerTurn) {
    /* XP2 assembly
    0x2227120: mov    DWORD PTR [rdi+0x18],esi
    0x2227123: ret
    */
    xp2::unimplemented(0x2227120);
}

// XP2 pending 0x2279540
// XP2 pending 0x2279570
Building_GreatPersonPoint::~Building_GreatPersonPoint() {
    /* XP2 assembly
    0x2279540: push   rbx
    0x2279541: mov    rbx,rdi
    0x2279544: mov    rax,QWORD PTR [rip+0x18929b5]        # 3b0bf00 <vtable for GameCore::Definition::Building_GreatPersonPoint+0xe8258>
    0x227954b: add    rax,0x10
    0x227954f: mov    QWORD PTR [rbx],rax
    0x2279552: lea    rdi,[rbx+0x28]
    0x2279556: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227955b: lea    rdi,[rbx+0x20]
    0x227955f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2279564: mov    rdi,rbx
    0x2279567: pop    rbx
    0x2279568: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x2279570: push   rbx
    0x2279571: mov    rbx,rdi
    0x2279574: call   1ec3ca0 <GameCore::Definition::Building_GreatPersonPoint::~Building_GreatPersonPoint()@plt>
    0x2279579: mov    rdi,rbx
    0x227957c: pop    rbx
    0x227957d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2279540);
}

// XP2 pending 0x2284dd0
int32_t Building_GreatPersonPoint::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2284dd0: mov    eax,DWORD PTR [rdi+0x10]
    0x2284dd3: ret
    */
    xp2::unimplemented(0x2284dd0);
}

// XP2 pending 0x2287610
void Building_GreatPersonPoint::SetBuildingReference(const GameCore::Definition::Building * buildingReference) {
    /* XP2 assembly
    0x2287610: mov    QWORD PTR [rdi+0x30],rsi
    0x2287614: ret
    */
    xp2::unimplemented(0x2287610);
}

// XP2 pending 0x22876a0
void Building_GreatPersonPoint::SetGreatPersonClassReference(const GameCore::Definition::GreatPersonClass * greatPersonClassReference) {
    /* XP2 assembly
    0x22876a0: mov    QWORD PTR [rdi+0x38],rsi
    0x22876a4: ret
    */
    xp2::unimplemented(0x22876a0);
}

// XP2 pending 0x22b17d0
void Building_GreatPersonPoint::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22b17d0: mov    DWORD PTR [rdi+0x14],esi
    0x22b17d3: ret
    */
    xp2::unimplemented(0x22b17d0);
}

// XP2 pending 0x231b010
void Building_GreatPersonPoint::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231b010: ret
    */
    xp2::unimplemented(0x231b010);
}

} // namespace xp2::GameCore::Definition
