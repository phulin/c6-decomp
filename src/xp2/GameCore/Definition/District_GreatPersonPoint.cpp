#include "xp2/GameCore/Definition/District_GreatPersonPoint.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21f5930
void District_GreatPersonPoint::SetDistrictType(const char * districtType) {
    /* XP2 assembly
    0x21f5930: add    rdi,0x20
    0x21f5934: test   rsi,rsi
    0x21f5937: je     21f593e
    0x21f5939: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f593e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21f5930);
}

// XP2 pending 0x21f5950
void District_GreatPersonPoint::SetGreatPersonClassType(const char * greatPersonClassType) {
    /* XP2 assembly
    0x21f5950: add    rdi,0x28
    0x21f5954: test   rsi,rsi
    0x21f5957: je     21f595e
    0x21f5959: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f595e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21f5950);
}

// XP2 pending 0x2230910
District_GreatPersonPoint::District_GreatPersonPoint() {
    /* XP2 assembly
    0x2230910: push   r15
    0x2230912: push   r14
    0x2230914: push   rbx
    0x2230915: mov    rbx,rdi
    0x2230918: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223091d: mov    rax,QWORD PTR [rip+0x18d8a54]        # 3b09378 <vtable for GameCore::Definition::District_GreatPersonPoint+0xe49d0>
    0x2230924: add    rax,0x10
    0x2230928: mov    QWORD PTR [rbx],rax
    0x223092b: lea    r14,[rbx+0x20]
    0x223092f: mov    rdi,r14
    0x2230932: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2230937: lea    rdi,[rbx+0x28]
    0x223093b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2230940: pop    rbx
    0x2230941: pop    r14
    0x2230943: pop    r15
    0x2230945: ret
    0x2230946: mov    r15,rax
    0x2230949: mov    rdi,r14
    0x223094c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2230951: jmp    2230956
    0x2230953: mov    r15,rax
    0x2230956: mov    rdi,rbx
    0x2230959: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x223095e: mov    rdi,r15
    0x2230961: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2230910);
}

// XP2 pending 0x2230970
void District_GreatPersonPoint::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2230970: mov    DWORD PTR [rdi+0x10],esi
    0x2230973: ret
    */
    xp2::unimplemented(0x2230970);
}

// XP2 pending 0x2230980
void District_GreatPersonPoint::SetPointsPerTurn(int32_t pointsPerTurn) {
    /* XP2 assembly
    0x2230980: mov    DWORD PTR [rdi+0x18],esi
    0x2230983: ret
    */
    xp2::unimplemented(0x2230980);
}

// XP2 pending 0x227b230
// XP2 pending 0x227b260
District_GreatPersonPoint::~District_GreatPersonPoint() {
    /* XP2 assembly
    0x227b230: push   rbx
    0x227b231: mov    rbx,rdi
    0x227b234: mov    rax,QWORD PTR [rip+0x188e13d]        # 3b09378 <vtable for GameCore::Definition::District_GreatPersonPoint+0xe49d0>
    0x227b23b: add    rax,0x10
    0x227b23f: mov    QWORD PTR [rbx],rax
    0x227b242: lea    rdi,[rbx+0x28]
    0x227b246: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227b24b: lea    rdi,[rbx+0x20]
    0x227b24f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227b254: mov    rdi,rbx
    0x227b257: pop    rbx
    0x227b258: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227b260: push   rbx
    0x227b261: mov    rbx,rdi
    0x227b264: call   1f88c80 <GameCore::Definition::District_GreatPersonPoint::~District_GreatPersonPoint()@plt>
    0x227b269: mov    rdi,rbx
    0x227b26c: pop    rbx
    0x227b26d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x227b230);
}

// XP2 pending 0x228e7c0
int32_t District_GreatPersonPoint::GetDatabaseRowId() const {
    /* XP2 assembly
    0x228e7c0: mov    eax,DWORD PTR [rdi+0x10]
    0x228e7c3: ret
    */
    xp2::unimplemented(0x228e7c0);
}

// XP2 pending 0x228fbf0
void District_GreatPersonPoint::SetDistrictReference(const GameCore::Definition::District * districtReference) {
    /* XP2 assembly
    0x228fbf0: mov    QWORD PTR [rdi+0x30],rsi
    0x228fbf4: ret
    */
    xp2::unimplemented(0x228fbf0);
}

// XP2 pending 0x228fc20
void District_GreatPersonPoint::SetGreatPersonClassReference(const GameCore::Definition::GreatPersonClass * greatPersonClassReference) {
    /* XP2 assembly
    0x228fc20: mov    QWORD PTR [rdi+0x38],rsi
    0x228fc24: ret
    */
    xp2::unimplemented(0x228fc20);
}

// XP2 pending 0x22c3f50
void District_GreatPersonPoint::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22c3f50: mov    DWORD PTR [rdi+0x14],esi
    0x22c3f53: ret
    */
    xp2::unimplemented(0x22c3f50);
}

// XP2 pending 0x231bac0
void District_GreatPersonPoint::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231bac0: ret
    */
    xp2::unimplemented(0x231bac0);
}

} // namespace xp2::GameCore::Definition
