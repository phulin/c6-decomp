#include "GameCore/Definition/unit_xp2.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221e960
void Unit_XP2::SetResourceMaintenanceType(const char* resourceMaintenanceType) {
    if (resourceMaintenanceType) m_ResourceMaintenanceType = resourceMaintenanceType;
    else m_ResourceMaintenanceType.reset();
    m_ResourceMaintenanceTypeHash = resourceMaintenanceType ? c6::initialization::MakeHash(resourceMaintenanceType) : 0;
}

// Linux XP2 RVA 0x221e9e0
void Unit_XP2::SetUnitType(const char* unitType) {
    m_UnitType = unitType ? unitType : "";
    m_UnitTypeHash = unitType ? c6::initialization::MakeHash(unitType) : 0;
}

// XP2 pending 0x2277420
void Unit_XP2::Construct() {
    /* XP2 assembly
    0x2277420: push   r15
    0x2277422: push   r14
    0x2277424: push   rbx
    0x2277425: mov    rbx,rdi
    0x2277428: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x227742d: mov    rax,QWORD PTR [rip+0x18a3ed4]        # 3b1b308 <vtable for GameCore::Definition::Unit_XP2+0xf3060>
    0x2277434: add    rax,0x10
    0x2277438: mov    QWORD PTR [rbx],rax
    0x227743b: lea    r14,[rbx+0x30]
    0x227743f: mov    rdi,r14
    0x2277442: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2277447: lea    rdi,[rbx+0x38]
    0x227744b: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2277450: pop    rbx
    0x2277451: pop    r14
    0x2277453: pop    r15
    0x2277455: ret
    0x2277456: mov    r15,rax
    0x2277459: mov    rdi,r14
    0x227745c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2277461: jmp    2277466
    0x2277463: mov    r15,rax
    0x2277466: mov    rdi,rbx
    0x2277469: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x227746e: mov    rdi,r15
    0x2277471: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2277420);
}

// XP2 pending 0x2281be0
// XP2 pending 0x2281c10
void Unit_XP2::Destruct() {
    /* XP2 assembly
    0x2281be0: push   rbx
    0x2281be1: mov    rbx,rdi
    0x2281be4: mov    rax,QWORD PTR [rip+0x189971d]        # 3b1b308 <vtable for GameCore::Definition::Unit_XP2+0xf3060>
    0x2281beb: add    rax,0x10
    0x2281bef: mov    QWORD PTR [rbx],rax
    0x2281bf2: lea    rdi,[rbx+0x38]
    0x2281bf6: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2281bfb: lea    rdi,[rbx+0x30]
    0x2281bff: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2281c04: mov    rdi,rbx
    0x2281c07: pop    rbx
    0x2281c08: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x2281c10: push   rbx
    0x2281c11: mov    rbx,rdi
    0x2281c14: call   1eb4dd0 <GameCore::Definition::Unit_XP2::~Unit_XP2()@plt>
    0x2281c19: mov    rdi,rbx
    0x2281c1c: pop    rbx
    0x2281c1d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2281be0);
}

// XP2 pending 0x231ee10
void Unit_XP2::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231ee10: push   r14
    0x231ee12: push   rbx
    0x231ee13: push   rax
    0x231ee14: mov    r14,rsi
    0x231ee17: mov    rbx,rdi
    0x231ee1a: call   1e24bc0 <GameCore::Definition::Unit_XP2::GetTypeName() const@plt>
    0x231ee1f: mov    rdi,rbx
    0x231ee22: mov    rsi,r14
    0x231ee25: mov    rdx,rax
    0x231ee28: add    rsp,0x8
    0x231ee2c: pop    rbx
    0x231ee2d: pop    r14
    0x231ee2f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231ee10);
}

// Linux XP2 RVA 0x231ee40
const char* Unit_XP2::GetTypeName() const {
    return m_UnitType.c_str();
}

} // namespace GameCore::Definition
