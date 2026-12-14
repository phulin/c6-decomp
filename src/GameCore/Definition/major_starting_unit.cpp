#include "GameCore/Definition/major_starting_unit.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2201b90
void MajorStartingUnit::SetDistrict(const char* district) {
    m_District = district ? district : "";
    m_DistrictHash = district ? c6::initialization::MakeHash(district) : 0;
}

// Linux XP2 RVA 0x2201bd0
void MajorStartingUnit::SetEra(const char* era) {
    m_Era = era ? era : "";
}

// Linux XP2 RVA 0x2201bf0
void MajorStartingUnit::SetMinDifficulty(const char* minDifficulty) {
    if (minDifficulty) m_MinDifficulty = minDifficulty;
    else m_MinDifficulty.reset();
}

// Linux XP2 RVA 0x2201c50
void MajorStartingUnit::SetUnit(const char* unit) {
    m_Unit = unit ? unit : "";
}

// XP2 pending 0x223e210
void MajorStartingUnit::Construct() {
    /* XP2 assembly
    0x223e210: push   r15
    0x223e212: push   r14
    0x223e214: push   r13
    0x223e216: push   r12
    0x223e218: push   rbx
    0x223e219: mov    rbx,rdi
    0x223e21c: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223e221: mov    rax,QWORD PTR [rip+0x18c8050]        # 3b06278 <vtable for GameCore::Definition::MajorStartingUnit+0xe0390>
    0x223e228: add    rax,0x10
    0x223e22c: mov    QWORD PTR [rbx],rax
    0x223e22f: lea    r14,[rbx+0x28]
    0x223e233: mov    rdi,r14
    0x223e236: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223e23b: lea    r15,[rbx+0x30]
    0x223e23f: mov    rdi,r15
    0x223e242: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223e247: lea    r13,[rbx+0x38]
    0x223e24b: mov    rdi,r13
    0x223e24e: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223e253: lea    rdi,[rbx+0x40]
    0x223e257: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x223e25c: pop    rbx
    0x223e25d: pop    r12
    0x223e25f: pop    r13
    0x223e261: pop    r14
    0x223e263: pop    r15
    0x223e265: ret
    0x223e266: mov    r12,rax
    0x223e269: mov    rdi,r13
    0x223e26c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223e271: jmp    223e276
    0x223e273: mov    r12,rax
    0x223e276: mov    rdi,r15
    0x223e279: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223e27e: jmp    223e283
    0x223e280: mov    r12,rax
    0x223e283: mov    rdi,r14
    0x223e286: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223e28b: jmp    223e290
    0x223e28d: mov    r12,rax
    0x223e290: mov    rdi,rbx
    0x223e293: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x223e298: mov    rdi,r12
    0x223e29b: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x223e210);
}

// XP2 pending 0x227dd30
// XP2 pending 0x227dd70
void MajorStartingUnit::Destruct() {
    /* XP2 assembly
    0x227dd30: push   rbx
    0x227dd31: mov    rbx,rdi
    0x227dd34: mov    rax,QWORD PTR [rip+0x188853d]        # 3b06278 <vtable for GameCore::Definition::MajorStartingUnit+0xe0390>
    0x227dd3b: add    rax,0x10
    0x227dd3f: mov    QWORD PTR [rbx],rax
    0x227dd42: lea    rdi,[rbx+0x40]
    0x227dd46: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227dd4b: lea    rdi,[rbx+0x38]
    0x227dd4f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227dd54: lea    rdi,[rbx+0x30]
    0x227dd58: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227dd5d: lea    rdi,[rbx+0x28]
    0x227dd61: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227dd66: mov    rdi,rbx
    0x227dd69: pop    rbx
    0x227dd6a: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227dd70: push   rbx
    0x227dd71: mov    rbx,rdi
    0x227dd74: call   1eb23b0 <GameCore::Definition::MajorStartingUnit::~MajorStartingUnit()@plt>
    0x227dd79: mov    rdi,rbx
    0x227dd7c: pop    rbx
    0x227dd7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227dd30);
}

// XP2 pending 0x231cdc0
void MajorStartingUnit::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231cdc0: ret
    */
    ::xp2::unimplemented(0x231cdc0);
}

} // namespace GameCore::Definition
