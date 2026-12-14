#include "GameCore/Definition/starting_building.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2218740
void StartingBuilding::SetBuilding(const char* building) {
    m_Building = building ? building : "";
}

// Linux XP2 RVA 0x2218760
void StartingBuilding::SetDistrict(const char* district) {
    if (district) m_District = district;
    else m_District.reset();
}

// Linux XP2 RVA 0x22187c0
void StartingBuilding::SetEra(const char* era) {
    m_Era = era ? era : "";
}

// Linux XP2 RVA 0x22187e0
void StartingBuilding::SetMinDifficulty(const char* minDifficulty) {
    if (minDifficulty) m_MinDifficulty = minDifficulty;
    else m_MinDifficulty.reset();
}

// XP2 pending 0x226f5c0
void StartingBuilding::Construct() {
    /* XP2 assembly
    0x226f5c0: push   r15
    0x226f5c2: push   r14
    0x226f5c4: push   r13
    0x226f5c6: push   r12
    0x226f5c8: push   rbx
    0x226f5c9: mov    rbx,rdi
    0x226f5cc: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x226f5d1: mov    rax,QWORD PTR [rip+0x18a1038]        # 3b10610 <vtable for GameCore::Definition::StartingBuilding+0xe8da8>
    0x226f5d8: add    rax,0x10
    0x226f5dc: mov    QWORD PTR [rbx],rax
    0x226f5df: lea    r14,[rbx+0x18]
    0x226f5e3: mov    rdi,r14
    0x226f5e6: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226f5eb: lea    r15,[rbx+0x20]
    0x226f5ef: mov    rdi,r15
    0x226f5f2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226f5f7: lea    r13,[rbx+0x28]
    0x226f5fb: mov    rdi,r13
    0x226f5fe: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x226f603: lea    rdi,[rbx+0x38]
    0x226f607: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x226f60c: pop    rbx
    0x226f60d: pop    r12
    0x226f60f: pop    r13
    0x226f611: pop    r14
    0x226f613: pop    r15
    0x226f615: ret
    0x226f616: mov    r12,rax
    0x226f619: mov    rdi,r13
    0x226f61c: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x226f621: jmp    226f626
    0x226f623: mov    r12,rax
    0x226f626: mov    rdi,r15
    0x226f629: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x226f62e: jmp    226f633
    0x226f630: mov    r12,rax
    0x226f633: mov    rdi,r14
    0x226f636: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x226f63b: jmp    226f640
    0x226f63d: mov    r12,rax
    0x226f640: mov    rdi,rbx
    0x226f643: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x226f648: mov    rdi,r12
    0x226f64b: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x226f5c0);
}

// XP2 pending 0x22806d0
// XP2 pending 0x2280710
void StartingBuilding::Destruct() {
    /* XP2 assembly
    0x22806d0: push   rbx
    0x22806d1: mov    rbx,rdi
    0x22806d4: mov    rax,QWORD PTR [rip+0x188ff35]        # 3b10610 <vtable for GameCore::Definition::StartingBuilding+0xe8da8>
    0x22806db: add    rax,0x10
    0x22806df: mov    QWORD PTR [rbx],rax
    0x22806e2: lea    rdi,[rbx+0x38]
    0x22806e6: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22806eb: lea    rdi,[rbx+0x28]
    0x22806ef: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22806f4: lea    rdi,[rbx+0x20]
    0x22806f8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22806fd: lea    rdi,[rbx+0x18]
    0x2280701: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2280706: mov    rdi,rbx
    0x2280709: pop    rbx
    0x228070a: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x2280710: push   rbx
    0x2280711: mov    rbx,rdi
    0x2280714: call   1e356c0 <GameCore::Definition::StartingBuilding::~StartingBuilding()@plt>
    0x2280719: mov    rdi,rbx
    0x228071c: pop    rbx
    0x228071d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x22806d0);
}

// XP2 pending 0x231e680
void StartingBuilding::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231e680: ret
    */
    ::xp2::unimplemented(0x231e680);
}

} // namespace GameCore::Definition
