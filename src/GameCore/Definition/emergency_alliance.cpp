#include "GameCore/Definition/emergency_alliance.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f5d50
void EmergencyAlliance::SetEmergencyText(const char* emergencyText) {
    m_EmergencyText = emergencyText ? emergencyText : "";
    m_EmergencyTextHash = emergencyText ? c6::initialization::MakeHash(emergencyText) : 0;
}

// Linux XP2 RVA 0x21f5d90
void EmergencyAlliance::SetEmergencyType(const char* emergencyType) {
    m_EmergencyType = emergencyType ? emergencyType : "";
    m_EmergencyTypeHash = emergencyType ? c6::initialization::MakeHash(emergencyType) : 0;
}

// Linux XP2 RVA 0x21f5dd0
void EmergencyAlliance::SetGoalText(const char* goalText) {
    m_GoalText = goalText ? goalText : "";
    m_GoalTextHash = goalText ? c6::initialization::MakeHash(goalText) : 0;
}

// Linux XP2 RVA 0x21f5e10
void EmergencyAlliance::SetGoalTrigger(const char* goalTrigger) {
    m_GoalTrigger = goalTrigger ? goalTrigger : "";
    m_GoalTriggerHash = goalTrigger ? c6::initialization::MakeHash(goalTrigger) : 0;
}

// Linux XP2 RVA 0x21f5e50
void EmergencyAlliance::SetMemberRequirementSet(const char* memberRequirementSet) {
    if (memberRequirementSet) m_MemberRequirementSet = memberRequirementSet;
    else m_MemberRequirementSet.reset();
}

// Linux XP2 RVA 0x21f5eb0
void EmergencyAlliance::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x21f5ed0
void EmergencyAlliance::SetTargetRequirementSet(const char* targetRequirementSet) {
    if (targetRequirementSet) m_TargetRequirementSet = targetRequirementSet;
    else m_TargetRequirementSet.reset();
}

// Linux XP2 RVA 0x21f5f30
void EmergencyAlliance::SetTrigger(const char* trigger) {
    m_Trigger = trigger ? trigger : "";
    m_TriggerHash = trigger ? c6::initialization::MakeHash(trigger) : 0;
}

// XP2 pending 0x2230ed0
void EmergencyAlliance::Construct() {
    /* XP2 assembly
    0x2230ed0: push   rbp
    0x2230ed1: push   r15
    0x2230ed3: push   r14
    0x2230ed5: push   r13
    0x2230ed7: push   r12
    0x2230ed9: push   rbx
    0x2230eda: sub    rsp,0x18
    0x2230ede: mov    rbx,rdi
    0x2230ee1: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2230ee6: mov    rax,QWORD PTR [rip+0x18e917b]        # 3b1a068 <vtable for GameCore::Definition::EmergencyAlliance+0xf5600>
    0x2230eed: add    rax,0x10
    0x2230ef1: mov    QWORD PTR [rbx],rax
    0x2230ef4: lea    r14,[rbx+0x38]
    0x2230ef8: mov    rdi,r14
    0x2230efb: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2230f00: lea    rbp,[rbx+0x40]
    0x2230f04: mov    rdi,rbp
    0x2230f07: mov    QWORD PTR [rsp+0x10],r14
    0x2230f0c: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2230f11: lea    r12,[rbx+0x48]
    0x2230f15: mov    rdi,r12
    0x2230f18: mov    QWORD PTR [rsp+0x8],rbp
    0x2230f1d: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2230f22: lea    r13,[rbx+0x50]
    0x2230f26: mov    rdi,r13
    0x2230f29: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2230f2e: lea    rbp,[rbx+0x58]
    0x2230f32: mov    rdi,rbp
    0x2230f35: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2230f3a: lea    r14,[rbx+0x60]
    0x2230f3e: mov    rdi,r14
    0x2230f41: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2230f46: lea    r15,[rbx+0x68]
    0x2230f4a: mov    rdi,r15
    0x2230f4d: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2230f52: lea    rdi,[rbx+0x78]
    0x2230f56: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2230f5b: lea    rdi,[rbx+0x90]
    0x2230f62: call   1f78f20 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::EmergencyBuff>::DefinitionReferenceCollection()@plt>
    0x2230f67: add    rbx,0xb8
    0x2230f6e: mov    rdi,rbx
    0x2230f71: add    rsp,0x18
    0x2230f75: pop    rbx
    0x2230f76: pop    r12
    0x2230f78: pop    r13
    0x2230f7a: pop    r14
    0x2230f7c: pop    r15
    0x2230f7e: pop    rbp
    0x2230f7f: jmp    1f086f0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::EmergencyReward>::DefinitionReferenceCollection()@plt>
    0x2230f84: mov    QWORD PTR [rsp],rax
    0x2230f88: mov    rdi,r15
    0x2230f8b: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2230f90: jmp    2230f96
    0x2230f92: mov    QWORD PTR [rsp],rax
    0x2230f96: mov    rdi,r14
    0x2230f99: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2230f9e: jmp    2230fa4
    0x2230fa0: mov    QWORD PTR [rsp],rax
    0x2230fa4: mov    rdi,rbp
    0x2230fa7: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2230fac: jmp    2230fb2
    0x2230fae: mov    QWORD PTR [rsp],rax
    0x2230fb2: mov    rdi,r13
    0x2230fb5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2230fba: jmp    2230fc0
    0x2230fbc: mov    QWORD PTR [rsp],rax
    0x2230fc0: mov    rdi,r12
    0x2230fc3: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2230fc8: mov    rdi,QWORD PTR [rsp+0x8]
    0x2230fcd: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2230fd2: mov    rdi,QWORD PTR [rsp+0x10]
    0x2230fd7: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2230fdc: mov    rdi,rbx
    0x2230fdf: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2230fe4: mov    rdi,QWORD PTR [rsp]
    0x2230fe8: call   1f76d40 <_Unwind_Resume@plt>
    0x2230fed: mov    QWORD PTR [rsp],rax
    0x2230ff1: jmp    2230fc8
    0x2230ff3: mov    QWORD PTR [rsp],rax
    0x2230ff7: jmp    2230fd2
    0x2230ff9: mov    QWORD PTR [rsp],rax
    0x2230ffd: jmp    2230fdc
    */
    ::xp2::unimplemented(0x2230ed0);
}

// XP2 pending 0x227b340
// XP2 pending 0x227b3c0
void EmergencyAlliance::Destruct() {
    /* XP2 assembly
    0x227b340: push   rbx
    0x227b341: mov    rbx,rdi
    0x227b344: mov    rax,QWORD PTR [rip+0x189ed1d]        # 3b1a068 <vtable for GameCore::Definition::EmergencyAlliance+0xf5600>
    0x227b34b: add    rax,0x10
    0x227b34f: mov    QWORD PTR [rbx],rax
    0x227b352: lea    rdi,[rbx+0xb8]
    0x227b359: call   1f2bf10 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::EmergencyReward>::~DefinitionReferenceCollection()@plt>
    0x227b35e: lea    rdi,[rbx+0x90]
    0x227b365: call   1f7f2f0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::EmergencyBuff>::~DefinitionReferenceCollection()@plt>
    0x227b36a: lea    rdi,[rbx+0x78]
    0x227b36e: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227b373: lea    rdi,[rbx+0x68]
    0x227b377: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227b37c: lea    rdi,[rbx+0x60]
    0x227b380: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227b385: lea    rdi,[rbx+0x58]
    0x227b389: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227b38e: lea    rdi,[rbx+0x50]
    0x227b392: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227b397: lea    rdi,[rbx+0x48]
    0x227b39b: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227b3a0: lea    rdi,[rbx+0x40]
    0x227b3a4: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227b3a9: lea    rdi,[rbx+0x38]
    0x227b3ad: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227b3b2: mov    rdi,rbx
    0x227b3b5: pop    rbx
    0x227b3b6: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227b3c0: push   rbx
    0x227b3c1: mov    rbx,rdi
    0x227b3c4: call   1fabf40 <GameCore::Definition::EmergencyAlliance::~EmergencyAlliance()@plt>
    0x227b3c9: mov    rdi,rbx
    0x227b3cc: pop    rbx
    0x227b3cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227b340);
}

// XP2 pending 0x231bb80
void EmergencyAlliance::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231bb80: push   r14
    0x231bb82: push   rbx
    0x231bb83: push   rax
    0x231bb84: mov    r14,rsi
    0x231bb87: mov    rbx,rdi
    0x231bb8a: call   1eb2900 <GameCore::Definition::EmergencyAlliance::GetTypeName() const@plt>
    0x231bb8f: mov    rdi,rbx
    0x231bb92: mov    rsi,r14
    0x231bb95: mov    rdx,rax
    0x231bb98: add    rsp,0x8
    0x231bb9c: pop    rbx
    0x231bb9d: pop    r14
    0x231bb9f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231bb80);
}

} // namespace GameCore::Definition
