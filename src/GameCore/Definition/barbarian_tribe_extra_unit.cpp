#include "GameCore/Definition/barbarian_tribe_extra_unit.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ea630
void BarbarianTribe_ExtraUnit::SetTribeType(const char* tribeType) {
    m_TribeType = tribeType ? tribeType : "";
    m_TribeTypeHash = tribeType ? c6::initialization::MakeHash(tribeType) : 0;
}

// Linux XP2 RVA 0x21ea670
void BarbarianTribe_ExtraUnit::SetUnitType(const char* unitType) {
    m_UnitType = unitType ? unitType : "";
    m_UnitTypeHash = unitType ? c6::initialization::MakeHash(unitType) : 0;
}

// XP2 pending 0x2222910
void BarbarianTribe_ExtraUnit::Construct() {
    /* XP2 assembly
    0x2222910: push   r15
    0x2222912: push   r14
    0x2222914: push   rbx
    0x2222915: mov    rbx,rdi
    0x2222918: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x222291d: mov    rax,QWORD PTR [rip+0x18f2a64]        # 3b15388 <vtable for GameCore::Definition::BarbarianTribe_ExtraUnit+0xf1b20>
    0x2222924: add    rax,0x10
    0x2222928: mov    QWORD PTR [rbx],rax
    0x222292b: lea    r14,[rbx+0x28]
    0x222292f: mov    rdi,r14
    0x2222932: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2222937: lea    rdi,[rbx+0x30]
    0x222293b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2222940: pop    rbx
    0x2222941: pop    r14
    0x2222943: pop    r15
    0x2222945: ret
    0x2222946: mov    r15,rax
    0x2222949: mov    rdi,r14
    0x222294c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2222951: jmp    2222956
    0x2222953: mov    r15,rax
    0x2222956: mov    rdi,rbx
    0x2222959: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x222295e: mov    rdi,r15
    0x2222961: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2222910);
}

// XP2 pending 0x22789c0
// XP2 pending 0x22789f0
void BarbarianTribe_ExtraUnit::Destruct() {
    /* XP2 assembly
    0x22789c0: push   rbx
    0x22789c1: mov    rbx,rdi
    0x22789c4: mov    rax,QWORD PTR [rip+0x189c9bd]        # 3b15388 <vtable for GameCore::Definition::BarbarianTribe_ExtraUnit+0xf1b20>
    0x22789cb: add    rax,0x10
    0x22789cf: mov    QWORD PTR [rbx],rax
    0x22789d2: lea    rdi,[rbx+0x30]
    0x22789d6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22789db: lea    rdi,[rbx+0x28]
    0x22789df: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22789e4: mov    rdi,rbx
    0x22789e7: pop    rbx
    0x22789e8: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x22789f0: push   rbx
    0x22789f1: mov    rbx,rdi
    0x22789f4: call   1f65e30 <GameCore::Definition::BarbarianTribe_ExtraUnit::~BarbarianTribe_ExtraUnit()@plt>
    0x22789f9: mov    rdi,rbx
    0x22789fc: pop    rbx
    0x22789fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x22789c0);
}

// XP2 pending 0x231ad60
void BarbarianTribe_ExtraUnit::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231ad60: ret
    */
    ::xp2::unimplemented(0x231ad60);
}

} // namespace GameCore::Definition
