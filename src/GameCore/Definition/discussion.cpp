#include "GameCore/Definition/discussion.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f45b0
void Discussion::SetDescription(const char* description) {
    m_Description = description ? description : "";
}

// Linux XP2 RVA 0x21f45d0
void Discussion::SetDiscussionType(const char* discussionType) {
    m_DiscussionType = discussionType ? discussionType : "";
    m_DiscussionTypeHash = discussionType ? c6::initialization::MakeHash(discussionType) : 0;
}

// Linux XP2 RVA 0x21f4610
void Discussion::SetEmergencyType(const char* emergencyType) {
    if (emergencyType) m_EmergencyType = emergencyType;
    else m_EmergencyType.reset();
    m_EmergencyTypeHash = emergencyType ? c6::initialization::MakeHash(emergencyType) : 0;
}

// Linux XP2 RVA 0x21f4690
void Discussion::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x21f46b0
void Discussion::SetProposalType(const char* proposalType) {
    m_ProposalType = proposalType ? proposalType : "";
    m_ProposalTypeHash = proposalType ? c6::initialization::MakeHash(proposalType) : 0;
}

// XP2 pending 0x222e170
void Discussion::Construct() {
    /* XP2 assembly
    0x222e170: push   rbp
    0x222e171: push   r15
    0x222e173: push   r14
    0x222e175: push   r13
    0x222e177: push   r12
    0x222e179: push   rbx
    0x222e17a: push   rax
    0x222e17b: mov    rbx,rdi
    0x222e17e: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x222e183: mov    rax,QWORD PTR [rip+0x18ec3fe]        # 3b1a588 <vtable for GameCore::Definition::Discussion+0xf5da0>
    0x222e18a: add    rax,0x10
    0x222e18e: mov    QWORD PTR [rbx],rax
    0x222e191: lea    r14,[rbx+0x28]
    0x222e195: mov    rdi,r14
    0x222e198: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222e19d: lea    r15,[rbx+0x30]
    0x222e1a1: mov    rdi,r15
    0x222e1a4: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222e1a9: lea    r13,[rbx+0x38]
    0x222e1ad: mov    rdi,r13
    0x222e1b0: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222e1b5: lea    rbp,[rbx+0x40]
    0x222e1b9: mov    rdi,rbp
    0x222e1bc: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222e1c1: lea    rdi,[rbx+0x48]
    0x222e1c5: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x222e1ca: add    rbx,0x58
    0x222e1ce: mov    rdi,rbx
    0x222e1d1: add    rsp,0x8
    0x222e1d5: pop    rbx
    0x222e1d6: pop    r12
    0x222e1d8: pop    r13
    0x222e1da: pop    r14
    0x222e1dc: pop    r15
    0x222e1de: pop    rbp
    0x222e1df: jmp    1e0ac60 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CongressAiChange>::DefinitionReferenceCollection()@plt>
    0x222e1e4: mov    r12,rax
    0x222e1e7: mov    rdi,rbp
    0x222e1ea: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x222e1ef: jmp    222e1f4
    0x222e1f1: mov    r12,rax
    0x222e1f4: mov    rdi,r13
    0x222e1f7: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x222e1fc: jmp    222e201
    0x222e1fe: mov    r12,rax
    0x222e201: mov    rdi,r15
    0x222e204: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x222e209: jmp    222e20e
    0x222e20b: mov    r12,rax
    0x222e20e: mov    rdi,r14
    0x222e211: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x222e216: jmp    222e21b
    0x222e218: mov    r12,rax
    0x222e21b: mov    rdi,rbx
    0x222e21e: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x222e223: mov    rdi,r12
    0x222e226: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x222e170);
}

// XP2 pending 0x227abc0
// XP2 pending 0x227ac20
void Discussion::Destruct() {
    /* XP2 assembly
    0x227abc0: push   rbx
    0x227abc1: mov    rbx,rdi
    0x227abc4: mov    rax,QWORD PTR [rip+0x189f9bd]        # 3b1a588 <vtable for GameCore::Definition::Discussion+0xf5da0>
    0x227abcb: add    rax,0x10
    0x227abcf: mov    QWORD PTR [rbx],rax
    0x227abd2: lea    rdi,[rbx+0x58]
    0x227abd6: call   1f52a00 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CongressAiChange>::~DefinitionReferenceCollection()@plt>
    0x227abdb: lea    rdi,[rbx+0x48]
    0x227abdf: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227abe4: lea    rdi,[rbx+0x40]
    0x227abe8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227abed: lea    rdi,[rbx+0x38]
    0x227abf1: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227abf6: lea    rdi,[rbx+0x30]
    0x227abfa: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227abff: lea    rdi,[rbx+0x28]
    0x227ac03: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227ac08: mov    rdi,rbx
    0x227ac0b: pop    rbx
    0x227ac0c: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227ac20: push   rbx
    0x227ac21: mov    rbx,rdi
    0x227ac24: call   1ea6da0 <GameCore::Definition::Discussion::~Discussion()@plt>
    0x227ac29: mov    rdi,rbx
    0x227ac2c: pop    rbx
    0x227ac2d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227abc0);
}

// XP2 pending 0x231b9f0
void Discussion::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231b9f0: push   r14
    0x231b9f2: push   rbx
    0x231b9f3: push   rax
    0x231b9f4: mov    r14,rsi
    0x231b9f7: mov    rbx,rdi
    0x231b9fa: call   1f62e10 <GameCore::Definition::Discussion::GetTypeName() const@plt>
    0x231b9ff: mov    rdi,rbx
    0x231ba02: mov    rsi,r14
    0x231ba05: mov    rdx,rax
    0x231ba08: add    rsp,0x8
    0x231ba0c: pop    rbx
    0x231ba0d: pop    r14
    0x231ba0f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231b9f0);
}

// Linux XP2 RVA 0x231ba20
const char* Discussion::GetTypeName() const {
    return m_DiscussionType.c_str();
}

// Linux XP2 RVA 0x27ba8b0
const char* Discussion::GetName() const {
    return m_Name.c_str();
}

// Linux XP2 RVA 0x27ba8d0
const char* Discussion::GetDescription() const {
    return m_Description.c_str();
}

// Linux XP2 RVA 0x2c4feb0
const char* Discussion::GetDiscussionType() const {
    return m_DiscussionType.c_str();
}

} // namespace GameCore::Definition
