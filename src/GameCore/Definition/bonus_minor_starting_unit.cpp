#include "GameCore/Definition/bonus_minor_starting_unit.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21eb310
void BonusMinorStartingUnit::SetDistrict(const char* district) {
    m_District = district ? district : "";
    m_DistrictHash = district ? c6::initialization::MakeHash(district) : 0;
}

// Linux XP2 RVA 0x21eb350
void BonusMinorStartingUnit::SetEra(const char* era) {
    m_Era = era ? era : "";
}

// Linux XP2 RVA 0x21eb370
void BonusMinorStartingUnit::SetMinDifficulty(const char* minDifficulty) {
    if (minDifficulty) m_MinDifficulty = minDifficulty;
    else m_MinDifficulty.reset();
}

// Linux XP2 RVA 0x21eb3d0
void BonusMinorStartingUnit::SetUnit(const char* unit) {
    m_Unit = unit ? unit : "";
}

// XP2 pending 0x2223150
void BonusMinorStartingUnit::Construct() {
    /* XP2 assembly
    0x2223150: push   r15
    0x2223152: push   r14
    0x2223154: push   r13
    0x2223156: push   r12
    0x2223158: push   rbx
    0x2223159: mov    rbx,rdi
    0x222315c: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2223161: mov    rax,QWORD PTR [rip+0x18e3be8]        # 3b06d50 <vtable for GameCore::Definition::BonusMinorStartingUnit+0xe3328>
    0x2223168: add    rax,0x10
    0x222316c: mov    QWORD PTR [rbx],rax
    0x222316f: lea    r14,[rbx+0x28]
    0x2223173: mov    rdi,r14
    0x2223176: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222317b: lea    r15,[rbx+0x30]
    0x222317f: mov    rdi,r15
    0x2223182: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2223187: lea    r13,[rbx+0x38]
    0x222318b: mov    rdi,r13
    0x222318e: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2223193: lea    rdi,[rbx+0x40]
    0x2223197: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x222319c: pop    rbx
    0x222319d: pop    r12
    0x222319f: pop    r13
    0x22231a1: pop    r14
    0x22231a3: pop    r15
    0x22231a5: ret
    0x22231a6: mov    r12,rax
    0x22231a9: mov    rdi,r13
    0x22231ac: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22231b1: jmp    22231b6
    0x22231b3: mov    r12,rax
    0x22231b6: mov    rdi,r15
    0x22231b9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22231be: jmp    22231c3
    0x22231c0: mov    r12,rax
    0x22231c3: mov    rdi,r14
    0x22231c6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22231cb: jmp    22231d0
    0x22231cd: mov    r12,rax
    0x22231d0: mov    rdi,rbx
    0x22231d3: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x22231d8: mov    rdi,r12
    0x22231db: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2223150);
}

// XP2 pending 0x2278c70
// XP2 pending 0x2278cb0
void BonusMinorStartingUnit::Destruct() {
    /* XP2 assembly
    0x2278c70: push   rbx
    0x2278c71: mov    rbx,rdi
    0x2278c74: mov    rax,QWORD PTR [rip+0x188e0d5]        # 3b06d50 <vtable for GameCore::Definition::BonusMinorStartingUnit+0xe3328>
    0x2278c7b: add    rax,0x10
    0x2278c7f: mov    QWORD PTR [rbx],rax
    0x2278c82: lea    rdi,[rbx+0x40]
    0x2278c86: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2278c8b: lea    rdi,[rbx+0x38]
    0x2278c8f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2278c94: lea    rdi,[rbx+0x30]
    0x2278c98: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2278c9d: lea    rdi,[rbx+0x28]
    0x2278ca1: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2278ca6: mov    rdi,rbx
    0x2278ca9: pop    rbx
    0x2278caa: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x2278cb0: push   rbx
    0x2278cb1: mov    rbx,rdi
    0x2278cb4: call   1ef5900 <GameCore::Definition::BonusMinorStartingUnit::~BonusMinorStartingUnit()@plt>
    0x2278cb9: mov    rdi,rbx
    0x2278cbc: pop    rbx
    0x2278cbd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2278c70);
}

// XP2 pending 0x231af10
void BonusMinorStartingUnit::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231af10: ret
    */
    ::xp2::unimplemented(0x231af10);
}

} // namespace GameCore::Definition
