#include "GameCore/Definition/unit_replace.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221de70
void UnitReplace::SetCivUniqueUnitType(const char* civUniqueUnitType) {
    m_CivUniqueUnitType = civUniqueUnitType ? civUniqueUnitType : "";
    m_CivUniqueUnitTypeHash = civUniqueUnitType ? c6::initialization::MakeHash(civUniqueUnitType) : 0;
}

// Linux XP2 RVA 0x221deb0
void UnitReplace::SetReplacesUnitType(const char* replacesUnitType) {
    m_ReplacesUnitType = replacesUnitType ? replacesUnitType : "";
}

// XP2 pending 0x2276a30
void UnitReplace::Construct() {
    /* XP2 assembly
    0x2276a30: push   r15
    0x2276a32: push   r14
    0x2276a34: push   rbx
    0x2276a35: mov    rbx,rdi
    0x2276a38: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2276a3d: mov    rax,QWORD PTR [rip+0x189051c]        # 3b06f60 <vtable for GameCore::Definition::UnitReplace+0xdee78>
    0x2276a44: add    rax,0x10
    0x2276a48: mov    QWORD PTR [rbx],rax
    0x2276a4b: lea    r14,[rbx+0x20]
    0x2276a4f: mov    rdi,r14
    0x2276a52: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2276a57: lea    rdi,[rbx+0x28]
    0x2276a5b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2276a60: pop    rbx
    0x2276a61: pop    r14
    0x2276a63: pop    r15
    0x2276a65: ret
    0x2276a66: mov    r15,rax
    0x2276a69: mov    rdi,r14
    0x2276a6c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2276a71: jmp    2276a76
    0x2276a73: mov    r15,rax
    0x2276a76: mov    rdi,rbx
    0x2276a79: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2276a7e: mov    rdi,r15
    0x2276a81: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2276a30);
}

// XP2 pending 0x2281990
// XP2 pending 0x22819c0
void UnitReplace::Destruct() {
    /* XP2 assembly
    0x2281990: push   rbx
    0x2281991: mov    rbx,rdi
    0x2281994: mov    rax,QWORD PTR [rip+0x18855c5]        # 3b06f60 <vtable for GameCore::Definition::UnitReplace+0xdee78>
    0x228199b: add    rax,0x10
    0x228199f: mov    QWORD PTR [rbx],rax
    0x22819a2: lea    rdi,[rbx+0x28]
    0x22819a6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22819ab: lea    rdi,[rbx+0x20]
    0x22819af: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22819b4: mov    rdi,rbx
    0x22819b7: pop    rbx
    0x22819b8: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x22819c0: push   rbx
    0x22819c1: mov    rbx,rdi
    0x22819c4: call   1f277b0 <GameCore::Definition::UnitReplace::~UnitReplace()@plt>
    0x22819c9: mov    rdi,rbx
    0x22819cc: pop    rbx
    0x22819cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2281990);
}

// XP2 pending 0x231f1a0
void UnitReplace::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231f1a0: push   r14
    0x231f1a2: push   rbx
    0x231f1a3: push   rax
    0x231f1a4: mov    r14,rsi
    0x231f1a7: mov    rbx,rdi
    0x231f1aa: call   1ee2630 <GameCore::Definition::UnitReplace::GetTypeName() const@plt>
    0x231f1af: mov    rdi,rbx
    0x231f1b2: mov    rsi,r14
    0x231f1b5: mov    rdx,rax
    0x231f1b8: add    rsp,0x8
    0x231f1bc: pop    rbx
    0x231f1bd: pop    r14
    0x231f1bf: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231f1a0);
}

// Linux XP2 RVA 0x231f1d0
const char* UnitReplace::GetTypeName() const {
    return m_CivUniqueUnitType.c_str();
}

} // namespace GameCore::Definition
