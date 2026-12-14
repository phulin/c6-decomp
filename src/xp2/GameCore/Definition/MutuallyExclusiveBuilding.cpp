#include "xp2/GameCore/Definition/MutuallyExclusiveBuilding.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2203500
void MutuallyExclusiveBuilding::SetBuilding(const char * building) {
    /* XP2 assembly
    0x2203500: add    rdi,0x18
    0x2203504: test   rsi,rsi
    0x2203507: je     220350e
    0x2203509: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220350e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x2203500);
}

// XP2 pending 0x2203520
void MutuallyExclusiveBuilding::SetMutuallyExclusiveBuilding(const char * mutuallyExclusiveBuilding) {
    /* XP2 assembly
    0x2203520: add    rdi,0x20
    0x2203524: test   rsi,rsi
    0x2203527: je     220352e
    0x2203529: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220352e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x2203520);
}

// XP2 pending 0x223f4f0
MutuallyExclusiveBuilding::MutuallyExclusiveBuilding() {
    /* XP2 assembly
    0x223f4f0: push   r15
    0x223f4f2: push   r14
    0x223f4f4: push   rbx
    0x223f4f5: mov    rbx,rdi
    0x223f4f8: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223f4fd: mov    rax,QWORD PTR [rip+0x18dd78c]        # 3b1cc90 <vtable for GameCore::Definition::MutuallyExclusiveBuilding+0xf6ae8>
    0x223f504: add    rax,0x10
    0x223f508: mov    QWORD PTR [rbx],rax
    0x223f50b: lea    r14,[rbx+0x18]
    0x223f50f: mov    rdi,r14
    0x223f512: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223f517: lea    rdi,[rbx+0x20]
    0x223f51b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223f520: pop    rbx
    0x223f521: pop    r14
    0x223f523: pop    r15
    0x223f525: ret
    0x223f526: mov    r15,rax
    0x223f529: mov    rdi,r14
    0x223f52c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223f531: jmp    223f536
    0x223f533: mov    r15,rax
    0x223f536: mov    rdi,rbx
    0x223f539: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x223f53e: mov    rdi,r15
    0x223f541: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x223f4f0);
}

// XP2 pending 0x223f550
void MutuallyExclusiveBuilding::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x223f550: mov    DWORD PTR [rdi+0x10],esi
    0x223f553: ret
    */
    xp2::unimplemented(0x223f550);
}

// XP2 pending 0x227e180
// XP2 pending 0x227e1b0
MutuallyExclusiveBuilding::~MutuallyExclusiveBuilding() {
    /* XP2 assembly
    0x227e180: push   rbx
    0x227e181: mov    rbx,rdi
    0x227e184: mov    rax,QWORD PTR [rip+0x189eb05]        # 3b1cc90 <vtable for GameCore::Definition::MutuallyExclusiveBuilding+0xf6ae8>
    0x227e18b: add    rax,0x10
    0x227e18f: mov    QWORD PTR [rbx],rax
    0x227e192: lea    rdi,[rbx+0x20]
    0x227e196: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227e19b: lea    rdi,[rbx+0x18]
    0x227e19f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227e1a4: mov    rdi,rbx
    0x227e1a7: pop    rbx
    0x227e1a8: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227e1b0: push   rbx
    0x227e1b1: mov    rbx,rdi
    0x227e1b4: call   1f0ad70 <GameCore::Definition::MutuallyExclusiveBuilding::~MutuallyExclusiveBuilding()@plt>
    0x227e1b9: mov    rdi,rbx
    0x227e1bc: pop    rbx
    0x227e1bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x227e180);
}

// XP2 pending 0x22854d0
int32_t MutuallyExclusiveBuilding::GetDatabaseRowId() const {
    /* XP2 assembly
    0x22854d0: mov    eax,DWORD PTR [rdi+0x10]
    0x22854d3: ret
    */
    xp2::unimplemented(0x22854d0);
}

// XP2 pending 0x2299e30
void MutuallyExclusiveBuilding::SetBuildingReference(const GameCore::Definition::Building * buildingReference) {
    /* XP2 assembly
    0x2299e30: mov    QWORD PTR [rdi+0x28],rsi
    0x2299e34: ret
    */
    xp2::unimplemented(0x2299e30);
}

// XP2 pending 0x2299e60
void MutuallyExclusiveBuilding::SetMutuallyExclusiveBuildingReference(const GameCore::Definition::Building * mutuallyExclusiveBuildingReference) {
    /* XP2 assembly
    0x2299e60: mov    QWORD PTR [rdi+0x30],rsi
    0x2299e64: ret
    */
    xp2::unimplemented(0x2299e60);
}

// XP2 pending 0x22e8830
void MutuallyExclusiveBuilding::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22e8830: mov    DWORD PTR [rdi+0x14],esi
    0x22e8833: ret
    */
    xp2::unimplemented(0x22e8830);
}

// XP2 pending 0x231d0d0
void MutuallyExclusiveBuilding::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231d0d0: ret
    */
    xp2::unimplemented(0x231d0d0);
}

} // namespace xp2::GameCore::Definition
