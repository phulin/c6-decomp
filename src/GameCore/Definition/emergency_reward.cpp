#include "GameCore/Definition/emergency_reward.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f6c40
void EmergencyReward::SetDescription(const char* description) {
    if (description) m_Description = description;
    else m_Description.reset();
}

// Linux XP2 RVA 0x21f6ca0
void EmergencyReward::SetEmergencyType(const char* emergencyType) {
    m_EmergencyType = emergencyType ? emergencyType : "";
    m_EmergencyTypeHash = emergencyType ? c6::initialization::MakeHash(emergencyType) : 0;
}

// Linux XP2 RVA 0x21f6ce0
void EmergencyReward::SetModifierID(const char* modifierID) {
    m_ModifierID = modifierID ? modifierID : "";
    m_ModifierIDHash = modifierID ? c6::initialization::MakeHash(modifierID) : 0;
}

// XP2 pending 0x2231c20
void EmergencyReward::Construct() {
    /* XP2 assembly
    0x2231c20: push   r15
    0x2231c22: push   r14
    0x2231c24: push   r12
    0x2231c26: push   rbx
    0x2231c27: push   rax
    0x2231c28: mov    rbx,rdi
    0x2231c2b: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2231c30: mov    rax,QWORD PTR [rip+0x18ef641]        # 3b21278 <vtable for GameCore::Definition::EmergencyReward+0xfc710>
    0x2231c37: add    rax,0x10
    0x2231c3b: mov    QWORD PTR [rbx],rax
    0x2231c3e: lea    r14,[rbx+0x20]
    0x2231c42: mov    rdi,r14
    0x2231c45: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2231c4a: lea    r12,[rbx+0x28]
    0x2231c4e: mov    rdi,r12
    0x2231c51: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2231c56: lea    rdi,[rbx+0x30]
    0x2231c5a: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2231c5f: add    rsp,0x8
    0x2231c63: pop    rbx
    0x2231c64: pop    r12
    0x2231c66: pop    r14
    0x2231c68: pop    r15
    0x2231c6a: ret
    0x2231c6b: mov    r15,rax
    0x2231c6e: mov    rdi,r12
    0x2231c71: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2231c76: jmp    2231c7b
    0x2231c78: mov    r15,rax
    0x2231c7b: mov    rdi,r14
    0x2231c7e: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2231c83: jmp    2231c88
    0x2231c85: mov    r15,rax
    0x2231c88: mov    rdi,rbx
    0x2231c8b: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2231c90: mov    rdi,r15
    0x2231c93: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2231c20);
}

// XP2 pending 0x227b610
// XP2 pending 0x227b650
void EmergencyReward::Destruct() {
    /* XP2 assembly
    0x227b610: push   rbx
    0x227b611: mov    rbx,rdi
    0x227b614: mov    rax,QWORD PTR [rip+0x18a5c5d]        # 3b21278 <vtable for GameCore::Definition::EmergencyReward+0xfc710>
    0x227b61b: add    rax,0x10
    0x227b61f: mov    QWORD PTR [rbx],rax
    0x227b622: lea    rdi,[rbx+0x30]
    0x227b626: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227b62b: lea    rdi,[rbx+0x28]
    0x227b62f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227b634: lea    rdi,[rbx+0x20]
    0x227b638: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227b63d: mov    rdi,rbx
    0x227b640: pop    rbx
    0x227b641: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227b650: push   rbx
    0x227b651: mov    rbx,rdi
    0x227b654: call   1f09dd0 <GameCore::Definition::EmergencyReward::~EmergencyReward()@plt>
    0x227b659: mov    rdi,rbx
    0x227b65c: pop    rbx
    0x227b65d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227b610);
}

// XP2 pending 0x231bcb0
void EmergencyReward::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231bcb0: ret
    */
    ::xp2::unimplemented(0x231bcb0);
}

// Linux XP2 RVA 0x272e980
const char* EmergencyReward::GetDescription() const {
    return m_Description ? m_Description->c_str() : nullptr;
}

} // namespace GameCore::Definition
