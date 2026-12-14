#include "GameCore/Definition/policy.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2205320
void Policy::SetDescription(const char* description) {
    if (description) m_Description = description;
    else m_Description.reset();
}

// Linux XP2 RVA 0x2205380
void Policy::SetGovernmentSlotType(const char* governmentSlotType) {
    m_GovernmentSlotType = governmentSlotType ? governmentSlotType : "";
}

// Linux XP2 RVA 0x22053a0
void Policy::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x22053c0
void Policy::SetPolicyType(const char* policyType) {
    m_PolicyType = policyType ? policyType : "";
    m_PolicyTypeHash = policyType ? c6::initialization::MakeHash(policyType) : 0;
}

// Linux XP2 RVA 0x2205400
void Policy::SetPrereqCivic(const char* prereqCivic) {
    if (prereqCivic) m_PrereqCivic = prereqCivic;
    else m_PrereqCivic.reset();
}

// Linux XP2 RVA 0x2205460
void Policy::SetPrereqTech(const char* prereqTech) {
    if (prereqTech) m_PrereqTech = prereqTech;
    else m_PrereqTech.reset();
}

// XP2 pending 0x2241660
void Policy::Construct() {
    /* XP2 assembly
    0x2241660: push   rbp
    0x2241661: push   r15
    0x2241663: push   r14
    0x2241665: push   r13
    0x2241667: push   r12
    0x2241669: push   rbx
    0x224166a: push   rax
    0x224166b: mov    rbx,rdi
    0x224166e: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2241673: mov    rax,QWORD PTR [rip+0x18d84b6]        # 3b19b30 <vtable for GameCore::Definition::Policy+0xf3488>
    0x224167a: add    rax,0x10
    0x224167e: mov    QWORD PTR [rbx],rax
    0x2241681: lea    r14,[rbx+0x20]
    0x2241685: mov    rdi,r14
    0x2241688: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x224168d: lea    r15,[rbx+0x28]
    0x2241691: mov    rdi,r15
    0x2241694: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2241699: lea    r12,[rbx+0x30]
    0x224169d: mov    rdi,r12
    0x22416a0: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22416a5: lea    rbp,[rbx+0x38]
    0x22416a9: mov    rdi,rbp
    0x22416ac: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x22416b1: lea    r13,[rbx+0x48]
    0x22416b5: mov    rdi,r13
    0x22416b8: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x22416bd: lea    rdi,[rbx+0x58]
    0x22416c1: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x22416c6: lea    rdi,[rbx+0x69]
    0x22416ca: call   1ea2c90 <GameCore::Optional<bool>::Optional()@plt>
    0x22416cf: add    rbx,0x70
    0x22416d3: mov    rdi,rbx
    0x22416d6: add    rsp,0x8
    0x22416da: pop    rbx
    0x22416db: pop    r12
    0x22416dd: pop    r13
    0x22416df: pop    r14
    0x22416e1: pop    r15
    0x22416e3: pop    rbp
    0x22416e4: jmp    1f8bed0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::PolicyModifier>::DefinitionReferenceCollection()@plt>
    0x22416e9: mov    QWORD PTR [rsp],rax
    0x22416ed: mov    rdi,r13
    0x22416f0: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22416f5: jmp    22416fb
    0x22416f7: mov    QWORD PTR [rsp],rax
    0x22416fb: mov    rdi,rbp
    0x22416fe: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2241703: jmp    2241709
    0x2241705: mov    QWORD PTR [rsp],rax
    0x2241709: mov    rdi,r12
    0x224170c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2241711: jmp    2241717
    0x2241713: mov    QWORD PTR [rsp],rax
    0x2241717: mov    rdi,r15
    0x224171a: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x224171f: jmp    2241725
    0x2241721: mov    QWORD PTR [rsp],rax
    0x2241725: mov    rdi,r14
    0x2241728: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x224172d: mov    rdi,rbx
    0x2241730: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2241735: mov    rdi,QWORD PTR [rsp]
    0x2241739: call   1f76d40 <_Unwind_Resume@plt>
    0x224173e: mov    QWORD PTR [rsp],rax
    0x2241742: jmp    224172d
    */
    ::xp2::unimplemented(0x2241660);
}

// XP2 pending 0x227e890
// XP2 pending 0x227e8f0
void Policy::Destruct() {
    /* XP2 assembly
    0x227e890: push   rbx
    0x227e891: mov    rbx,rdi
    0x227e894: mov    rax,QWORD PTR [rip+0x189b295]        # 3b19b30 <vtable for GameCore::Definition::Policy+0xf3488>
    0x227e89b: add    rax,0x10
    0x227e89f: mov    QWORD PTR [rbx],rax
    0x227e8a2: lea    rdi,[rbx+0x70]
    0x227e8a6: call   1f5c340 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::PolicyModifier>::~DefinitionReferenceCollection()@plt>
    0x227e8ab: lea    rdi,[rbx+0x58]
    0x227e8af: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227e8b4: lea    rdi,[rbx+0x48]
    0x227e8b8: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227e8bd: lea    rdi,[rbx+0x38]
    0x227e8c1: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227e8c6: lea    rdi,[rbx+0x30]
    0x227e8ca: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227e8cf: lea    rdi,[rbx+0x28]
    0x227e8d3: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227e8d8: lea    rdi,[rbx+0x20]
    0x227e8dc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227e8e1: mov    rdi,rbx
    0x227e8e4: pop    rbx
    0x227e8e5: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227e8f0: push   rbx
    0x227e8f1: mov    rbx,rdi
    0x227e8f4: call   1f99ad0 <GameCore::Definition::Policy::~Policy()@plt>
    0x227e8f9: mov    rdi,rbx
    0x227e8fc: pop    rbx
    0x227e8fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227e890);
}

// XP2 pending 0x231d450
void Policy::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231d450: push   r14
    0x231d452: push   rbx
    0x231d453: push   rax
    0x231d454: mov    r14,rsi
    0x231d457: mov    rbx,rdi
    0x231d45a: call   1e18500 <GameCore::Definition::Policy::GetTypeName() const@plt>
    0x231d45f: mov    rdi,rbx
    0x231d462: mov    rsi,r14
    0x231d465: mov    rdx,rax
    0x231d468: add    rsp,0x8
    0x231d46c: pop    rbx
    0x231d46d: pop    r14
    0x231d46f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231d450);
}

// Linux XP2 RVA 0x2849c90
const char* Policy::GetGovernmentSlotType() const {
    return m_GovernmentSlotType.c_str();
}

// Linux XP2 RVA 0x295ba60
const char* Policy::GetName() const {
    return m_Name.c_str();
}

} // namespace GameCore::Definition
