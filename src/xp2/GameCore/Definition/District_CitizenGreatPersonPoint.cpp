#include "xp2/GameCore/Definition/District_CitizenGreatPersonPoint.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21f5690
void District_CitizenGreatPersonPoint::SetDistrictType(const char * districtType) {
    /* XP2 assembly
    0x21f5690: add    rdi,0x20
    0x21f5694: test   rsi,rsi
    0x21f5697: je     21f569e
    0x21f5699: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f569e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21f5690);
}

// XP2 pending 0x21f56b0
void District_CitizenGreatPersonPoint::SetGreatPersonClassType(const char * greatPersonClassType) {
    /* XP2 assembly
    0x21f56b0: add    rdi,0x28
    0x21f56b4: test   rsi,rsi
    0x21f56b7: je     21f56be
    0x21f56b9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f56be: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21f56b0);
}

// XP2 pending 0x2230410
District_CitizenGreatPersonPoint::District_CitizenGreatPersonPoint() {
    /* XP2 assembly
    0x2230410: push   r15
    0x2230412: push   r14
    0x2230414: push   rbx
    0x2230415: mov    rbx,rdi
    0x2230418: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223041d: mov    rax,QWORD PTR [rip+0x18d5bf4]        # 3b06018 <vtable for GameCore::Definition::District_CitizenGreatPersonPoint+0xe16f0>
    0x2230424: add    rax,0x10
    0x2230428: mov    QWORD PTR [rbx],rax
    0x223042b: lea    r14,[rbx+0x20]
    0x223042f: mov    rdi,r14
    0x2230432: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2230437: lea    rdi,[rbx+0x28]
    0x223043b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2230440: pop    rbx
    0x2230441: pop    r14
    0x2230443: pop    r15
    0x2230445: ret
    0x2230446: mov    r15,rax
    0x2230449: mov    rdi,r14
    0x223044c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2230451: jmp    2230456
    0x2230453: mov    r15,rax
    0x2230456: mov    rdi,rbx
    0x2230459: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x223045e: mov    rdi,r15
    0x2230461: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2230410);
}

// XP2 pending 0x2230470
void District_CitizenGreatPersonPoint::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2230470: mov    DWORD PTR [rdi+0x10],esi
    0x2230473: ret
    */
    xp2::unimplemented(0x2230470);
}

// XP2 pending 0x2230480
void District_CitizenGreatPersonPoint::SetPointsPerTurn(int32_t pointsPerTurn) {
    /* XP2 assembly
    0x2230480: mov    DWORD PTR [rdi+0x18],esi
    0x2230483: ret
    */
    xp2::unimplemented(0x2230480);
}

// XP2 pending 0x227b190
// XP2 pending 0x227b1c0
District_CitizenGreatPersonPoint::~District_CitizenGreatPersonPoint() {
    /* XP2 assembly
    0x227b190: push   rbx
    0x227b191: mov    rbx,rdi
    0x227b194: mov    rax,QWORD PTR [rip+0x188ae7d]        # 3b06018 <vtable for GameCore::Definition::District_CitizenGreatPersonPoint+0xe16f0>
    0x227b19b: add    rax,0x10
    0x227b19f: mov    QWORD PTR [rbx],rax
    0x227b1a2: lea    rdi,[rbx+0x28]
    0x227b1a6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227b1ab: lea    rdi,[rbx+0x20]
    0x227b1af: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227b1b4: mov    rdi,rbx
    0x227b1b7: pop    rbx
    0x227b1b8: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227b1c0: push   rbx
    0x227b1c1: mov    rbx,rdi
    0x227b1c4: call   1f34cd0 <GameCore::Definition::District_CitizenGreatPersonPoint::~District_CitizenGreatPersonPoint()@plt>
    0x227b1c9: mov    rdi,rbx
    0x227b1cc: pop    rbx
    0x227b1cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x227b190);
}

// XP2 pending 0x228dd40
int32_t District_CitizenGreatPersonPoint::GetDatabaseRowId() const {
    /* XP2 assembly
    0x228dd40: mov    eax,DWORD PTR [rdi+0x10]
    0x228dd43: ret
    */
    xp2::unimplemented(0x228dd40);
}

// XP2 pending 0x228faf0
void District_CitizenGreatPersonPoint::SetDistrictReference(const GameCore::Definition::District * districtReference) {
    /* XP2 assembly
    0x228faf0: mov    QWORD PTR [rdi+0x30],rsi
    0x228faf4: ret
    */
    xp2::unimplemented(0x228faf0);
}

// XP2 pending 0x228fb20
void District_CitizenGreatPersonPoint::SetGreatPersonClassReference(const GameCore::Definition::GreatPersonClass * greatPersonClassReference) {
    /* XP2 assembly
    0x228fb20: mov    QWORD PTR [rdi+0x38],rsi
    0x228fb24: ret
    */
    xp2::unimplemented(0x228fb20);
}

// XP2 pending 0x22c3950
void District_CitizenGreatPersonPoint::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22c3950: mov    DWORD PTR [rdi+0x14],esi
    0x22c3953: ret
    */
    xp2::unimplemented(0x22c3950);
}

// XP2 pending 0x231baa0
void District_CitizenGreatPersonPoint::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231baa0: ret
    */
    xp2::unimplemented(0x231baa0);
}

} // namespace xp2::GameCore::Definition
