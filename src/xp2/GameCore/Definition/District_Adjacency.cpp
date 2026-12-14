#include "xp2/GameCore/Definition/District_Adjacency.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21f5460
void District_Adjacency::SetDistrictType(const char * districtType) {
    /* XP2 assembly
    0x21f5460: add    rdi,0x18
    0x21f5464: test   rsi,rsi
    0x21f5467: je     21f546e
    0x21f5469: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f546e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21f5460);
}

// XP2 pending 0x21f5480
void District_Adjacency::SetYieldChangeId(const char * yieldChangeId) {
    /* XP2 assembly
    0x21f5480: add    rdi,0x20
    0x21f5484: test   rsi,rsi
    0x21f5487: je     21f548e
    0x21f5489: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f548e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21f5480);
}

// XP2 pending 0x2230220
District_Adjacency::District_Adjacency() {
    /* XP2 assembly
    0x2230220: push   r15
    0x2230222: push   r14
    0x2230224: push   rbx
    0x2230225: mov    rbx,rdi
    0x2230228: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223022d: mov    rax,QWORD PTR [rip+0x18eb244]        # 3b1b478 <vtable for GameCore::Definition::District_Adjacency+0xf6bd0>
    0x2230234: add    rax,0x10
    0x2230238: mov    QWORD PTR [rbx],rax
    0x223023b: lea    r14,[rbx+0x18]
    0x223023f: mov    rdi,r14
    0x2230242: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2230247: lea    rdi,[rbx+0x20]
    0x223024b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2230250: pop    rbx
    0x2230251: pop    r14
    0x2230253: pop    r15
    0x2230255: ret
    0x2230256: mov    r15,rax
    0x2230259: mov    rdi,r14
    0x223025c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2230261: jmp    2230266
    0x2230263: mov    r15,rax
    0x2230266: mov    rdi,rbx
    0x2230269: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x223026e: mov    rdi,r15
    0x2230271: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2230220);
}

// XP2 pending 0x2230280
void District_Adjacency::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2230280: mov    DWORD PTR [rdi+0x10],esi
    0x2230283: ret
    */
    xp2::unimplemented(0x2230280);
}

// XP2 pending 0x227b0f0
// XP2 pending 0x227b120
District_Adjacency::~District_Adjacency() {
    /* XP2 assembly
    0x227b0f0: push   rbx
    0x227b0f1: mov    rbx,rdi
    0x227b0f4: mov    rax,QWORD PTR [rip+0x18a037d]        # 3b1b478 <vtable for GameCore::Definition::District_Adjacency+0xf6bd0>
    0x227b0fb: add    rax,0x10
    0x227b0ff: mov    QWORD PTR [rbx],rax
    0x227b102: lea    rdi,[rbx+0x20]
    0x227b106: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227b10b: lea    rdi,[rbx+0x18]
    0x227b10f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227b114: mov    rdi,rbx
    0x227b117: pop    rbx
    0x227b118: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227b120: push   rbx
    0x227b121: mov    rbx,rdi
    0x227b124: call   1edf020 <GameCore::Definition::District_Adjacency::~District_Adjacency()@plt>
    0x227b129: mov    rdi,rbx
    0x227b12c: pop    rbx
    0x227b12d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x227b0f0);
}

// XP2 pending 0x228d610
int32_t District_Adjacency::GetDatabaseRowId() const {
    /* XP2 assembly
    0x228d610: mov    eax,DWORD PTR [rdi+0x10]
    0x228d613: ret
    */
    xp2::unimplemented(0x228d610);
}

// XP2 pending 0x228faa0
void District_Adjacency::SetYieldChangeReference(const GameCore::Definition::Adjacency_YieldChange * yieldChangeReference) {
    /* XP2 assembly
    0x228faa0: mov    QWORD PTR [rdi+0x28],rsi
    0x228faa4: ret
    */
    xp2::unimplemented(0x228faa0);
}

// XP2 pending 0x22c3350
void District_Adjacency::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22c3350: mov    DWORD PTR [rdi+0x14],esi
    0x22c3353: ret
    */
    xp2::unimplemented(0x22c3350);
}

// XP2 pending 0x231ba60
void District_Adjacency::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231ba60: ret
    */
    xp2::unimplemented(0x231ba60);
}

} // namespace xp2::GameCore::Definition
