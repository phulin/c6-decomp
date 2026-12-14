#include "GameCore/Definition/emergency_buff.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f65b0
void EmergencyBuff::SetDescription(const char* description) {
    if (description) m_Description = description;
    else m_Description.reset();
}

// Linux XP2 RVA 0x21f6610
void EmergencyBuff::SetEmergencyType(const char* emergencyType) {
    m_EmergencyType = emergencyType ? emergencyType : "";
    m_EmergencyTypeHash = emergencyType ? c6::initialization::MakeHash(emergencyType) : 0;
}

// Linux XP2 RVA 0x21f6650
void EmergencyBuff::SetModifierID(const char* modifierID) {
    m_ModifierID = modifierID ? modifierID : "";
    m_ModifierIDHash = modifierID ? c6::initialization::MakeHash(modifierID) : 0;
}

// XP2 pending 0x2231980
void EmergencyBuff::Construct() {
    /* XP2 assembly
    0x2231980: push   r15
    0x2231982: push   r14
    0x2231984: push   r12
    0x2231986: push   rbx
    0x2231987: push   rax
    0x2231988: mov    rbx,rdi
    0x223198b: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2231990: mov    rax,QWORD PTR [rip+0x18e3c21]        # 3b155b8 <vtable for GameCore::Definition::EmergencyBuff+0xf0ad0>
    0x2231997: add    rax,0x10
    0x223199b: mov    QWORD PTR [rbx],rax
    0x223199e: lea    r14,[rbx+0x20]
    0x22319a2: mov    rdi,r14
    0x22319a5: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22319aa: lea    r12,[rbx+0x28]
    0x22319ae: mov    rdi,r12
    0x22319b1: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22319b6: lea    rdi,[rbx+0x30]
    0x22319ba: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x22319bf: add    rsp,0x8
    0x22319c3: pop    rbx
    0x22319c4: pop    r12
    0x22319c6: pop    r14
    0x22319c8: pop    r15
    0x22319ca: ret
    0x22319cb: mov    r15,rax
    0x22319ce: mov    rdi,r12
    0x22319d1: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22319d6: jmp    22319db
    0x22319d8: mov    r15,rax
    0x22319db: mov    rdi,r14
    0x22319de: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22319e3: jmp    22319e8
    0x22319e5: mov    r15,rax
    0x22319e8: mov    rdi,rbx
    0x22319eb: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x22319f0: mov    rdi,r15
    0x22319f3: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2231980);
}

// XP2 pending 0x227b530
// XP2 pending 0x227b570
void EmergencyBuff::Destruct() {
    /* XP2 assembly
    0x227b530: push   rbx
    0x227b531: mov    rbx,rdi
    0x227b534: mov    rax,QWORD PTR [rip+0x189a07d]        # 3b155b8 <vtable for GameCore::Definition::EmergencyBuff+0xf0ad0>
    0x227b53b: add    rax,0x10
    0x227b53f: mov    QWORD PTR [rbx],rax
    0x227b542: lea    rdi,[rbx+0x30]
    0x227b546: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227b54b: lea    rdi,[rbx+0x28]
    0x227b54f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227b554: lea    rdi,[rbx+0x20]
    0x227b558: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227b55d: mov    rdi,rbx
    0x227b560: pop    rbx
    0x227b561: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227b570: push   rbx
    0x227b571: mov    rbx,rdi
    0x227b574: call   1f4ae80 <GameCore::Definition::EmergencyBuff::~EmergencyBuff()@plt>
    0x227b579: mov    rdi,rbx
    0x227b57c: pop    rbx
    0x227b57d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227b530);
}

// XP2 pending 0x231bc20
void EmergencyBuff::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231bc20: ret
    */
    ::xp2::unimplemented(0x231bc20);
}

// Linux XP2 RVA 0x272e920
const char* EmergencyBuff::GetDescription() const {
    return m_Description ? m_Description->c_str() : nullptr;
}

} // namespace GameCore::Definition
