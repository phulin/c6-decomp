#include "xp2/GameCore/Definition/Improvement_YieldChange.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2201050
void Improvement_YieldChange::SetImprovementType(const char * improvementType) {
    /* XP2 assembly
    0x2201050: add    rdi,0x20
    0x2201054: test   rsi,rsi
    0x2201057: je     220105e
    0x2201059: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220105e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x2201050);
}

// XP2 pending 0x2201070
void Improvement_YieldChange::SetYieldType(const char * yieldType) {
    /* XP2 assembly
    0x2201070: add    rdi,0x28
    0x2201074: test   rsi,rsi
    0x2201077: je     220107e
    0x2201079: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220107e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x2201070);
}

// XP2 pending 0x223d630
Improvement_YieldChange::Improvement_YieldChange() {
    /* XP2 assembly
    0x223d630: push   r15
    0x223d632: push   r14
    0x223d634: push   rbx
    0x223d635: mov    rbx,rdi
    0x223d638: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223d63d: mov    rax,QWORD PTR [rip+0x18c9a9c]        # 3b070e0 <vtable for GameCore::Definition::Improvement_YieldChange+0xe13b8>
    0x223d644: add    rax,0x10
    0x223d648: mov    QWORD PTR [rbx],rax
    0x223d64b: lea    r14,[rbx+0x20]
    0x223d64f: mov    rdi,r14
    0x223d652: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223d657: lea    rdi,[rbx+0x28]
    0x223d65b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223d660: pop    rbx
    0x223d661: pop    r14
    0x223d663: pop    r15
    0x223d665: ret
    0x223d666: mov    r15,rax
    0x223d669: mov    rdi,r14
    0x223d66c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223d671: jmp    223d676
    0x223d673: mov    r15,rax
    0x223d676: mov    rdi,rbx
    0x223d679: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x223d67e: mov    rdi,r15
    0x223d681: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x223d630);
}

// XP2 pending 0x223d690
void Improvement_YieldChange::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x223d690: mov    DWORD PTR [rdi+0x10],esi
    0x223d693: ret
    */
    xp2::unimplemented(0x223d690);
}

// XP2 pending 0x223d6a0
void Improvement_YieldChange::SetYieldChange(int32_t yieldChange) {
    /* XP2 assembly
    0x223d6a0: mov    DWORD PTR [rdi+0x18],esi
    0x223d6a3: ret
    */
    xp2::unimplemented(0x223d6a0);
}

// XP2 pending 0x227da20
// XP2 pending 0x227da50
Improvement_YieldChange::~Improvement_YieldChange() {
    /* XP2 assembly
    0x227da20: push   rbx
    0x227da21: mov    rbx,rdi
    0x227da24: mov    rax,QWORD PTR [rip+0x18896b5]        # 3b070e0 <vtable for GameCore::Definition::Improvement_YieldChange+0xe13b8>
    0x227da2b: add    rax,0x10
    0x227da2f: mov    QWORD PTR [rbx],rax
    0x227da32: lea    rdi,[rbx+0x28]
    0x227da36: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227da3b: lea    rdi,[rbx+0x20]
    0x227da3f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227da44: mov    rdi,rbx
    0x227da47: pop    rbx
    0x227da48: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227da50: push   rbx
    0x227da51: mov    rbx,rdi
    0x227da54: call   1f7caf0 <GameCore::Definition::Improvement_YieldChange::~Improvement_YieldChange()@plt>
    0x227da59: mov    rdi,rbx
    0x227da5c: pop    rbx
    0x227da5d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x227da20);
}

// XP2 pending 0x22986d0
int32_t Improvement_YieldChange::GetDatabaseRowId() const {
    /* XP2 assembly
    0x22986d0: mov    eax,DWORD PTR [rdi+0x10]
    0x22986d3: ret
    */
    xp2::unimplemented(0x22986d0);
}

// XP2 pending 0x2299000
void Improvement_YieldChange::SetImprovementReference(const GameCore::Definition::Improvement * improvementReference) {
    /* XP2 assembly
    0x2299000: mov    QWORD PTR [rdi+0x30],rsi
    0x2299004: ret
    */
    xp2::unimplemented(0x2299000);
}

// XP2 pending 0x2299030
void Improvement_YieldChange::SetYieldReference(const GameCore::Definition::Yield * yieldReference) {
    /* XP2 assembly
    0x2299030: mov    QWORD PTR [rdi+0x38],rsi
    0x2299034: ret
    */
    xp2::unimplemented(0x2299030);
}

// XP2 pending 0x22e1420
void Improvement_YieldChange::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22e1420: mov    DWORD PTR [rdi+0x14],esi
    0x22e1423: ret
    */
    xp2::unimplemented(0x22e1420);
}

// XP2 pending 0x231cbf0
void Improvement_YieldChange::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231cbf0: ret
    */
    xp2::unimplemented(0x231cbf0);
}

} // namespace xp2::GameCore::Definition
