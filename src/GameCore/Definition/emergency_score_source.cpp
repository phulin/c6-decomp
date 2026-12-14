#include "GameCore/Definition/emergency_score_source.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f6ea0
void EmergencyScoreSource::SetDescription(const char* description) {
    if (description) m_Description = description;
    else m_Description.reset();
}

// Linux XP2 RVA 0x21f6f00
void EmergencyScoreSource::SetEmergencyType(const char* emergencyType) {
    m_EmergencyType = emergencyType ? emergencyType : "";
    m_EmergencyTypeHash = emergencyType ? c6::initialization::MakeHash(emergencyType) : 0;
}

// Linux XP2 RVA 0x21f6f40
void EmergencyScoreSource::SetFromBuilding(const char* fromBuilding) {
    if (fromBuilding) m_FromBuilding = fromBuilding;
    else m_FromBuilding.reset();
    m_FromBuildingHash = fromBuilding ? c6::initialization::MakeHash(fromBuilding) : 0;
}

// Linux XP2 RVA 0x21f6fc0
void EmergencyScoreSource::SetFromDistrict(const char* fromDistrict) {
    if (fromDistrict) m_FromDistrict = fromDistrict;
    else m_FromDistrict.reset();
    m_FromDistrictHash = fromDistrict ? c6::initialization::MakeHash(fromDistrict) : 0;
}

// Linux XP2 RVA 0x21f7040
void EmergencyScoreSource::SetFromGreatPerson(const char* fromGreatPerson) {
    if (fromGreatPerson) m_FromGreatPerson = fromGreatPerson;
    else m_FromGreatPerson.reset();
    m_FromGreatPersonHash = fromGreatPerson ? c6::initialization::MakeHash(fromGreatPerson) : 0;
}

// Linux XP2 RVA 0x21f70c0
void EmergencyScoreSource::SetFromProject(const char* fromProject) {
    if (fromProject) m_FromProject = fromProject;
    else m_FromProject.reset();
    m_FromProjectHash = fromProject ? c6::initialization::MakeHash(fromProject) : 0;
}

// Linux XP2 RVA 0x21f7140
void EmergencyScoreSource::SetScoreSourceType(const char* scoreSourceType) {
    if (scoreSourceType) m_ScoreSourceType = scoreSourceType;
    else m_ScoreSourceType.reset();
    m_ScoreSourceTypeHash = scoreSourceType ? c6::initialization::MakeHash(scoreSourceType) : 0;
}

// XP2 pending 0x2231cf0
void EmergencyScoreSource::Construct() {
    /* XP2 assembly
    0x2231cf0: push   rbp
    0x2231cf1: push   r15
    0x2231cf3: push   r14
    0x2231cf5: push   r13
    0x2231cf7: push   r12
    0x2231cf9: push   rbx
    0x2231cfa: sub    rsp,0x18
    0x2231cfe: mov    rbx,rdi
    0x2231d01: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2231d06: mov    rax,QWORD PTR [rip+0x18e208b]        # 3b13d98 <vtable for GameCore::Definition::EmergencyScoreSource+0xef1f0>
    0x2231d0d: add    rax,0x10
    0x2231d11: mov    QWORD PTR [rbx],rax
    0x2231d14: lea    r14,[rbx+0x38]
    0x2231d18: mov    rdi,r14
    0x2231d1b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2231d20: lea    rbp,[rbx+0x40]
    0x2231d24: mov    rdi,rbp
    0x2231d27: mov    QWORD PTR [rsp+0x10],r14
    0x2231d2c: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2231d31: lea    r12,[rbx+0x50]
    0x2231d35: mov    rdi,r12
    0x2231d38: mov    QWORD PTR [rsp+0x8],rbp
    0x2231d3d: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2231d42: lea    r15,[rbx+0x60]
    0x2231d46: mov    rdi,r15
    0x2231d49: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2231d4e: lea    r13,[rbx+0x70]
    0x2231d52: mov    rdi,r13
    0x2231d55: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2231d5a: mov    r14,rbx
    0x2231d5d: sub    r14,0xffffffffffffff80
    0x2231d61: mov    rdi,r14
    0x2231d64: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2231d69: lea    rdi,[rbx+0x90]
    0x2231d70: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2231d75: add    rsp,0x18
    0x2231d79: pop    rbx
    0x2231d7a: pop    r12
    0x2231d7c: pop    r13
    0x2231d7e: pop    r14
    0x2231d80: pop    r15
    0x2231d82: pop    rbp
    0x2231d83: ret
    0x2231d84: mov    rbp,rax
    0x2231d87: mov    rdi,r14
    0x2231d8a: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2231d8f: jmp    2231d94
    0x2231d91: mov    rbp,rax
    0x2231d94: mov    rdi,r13
    0x2231d97: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2231d9c: jmp    2231da1
    0x2231d9e: mov    rbp,rax
    0x2231da1: mov    rdi,r15
    0x2231da4: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2231da9: jmp    2231dae
    0x2231dab: mov    rbp,rax
    0x2231dae: mov    rdi,r12
    0x2231db1: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2231db6: jmp    2231dbb
    0x2231db8: mov    rbp,rax
    0x2231dbb: mov    rdi,QWORD PTR [rsp+0x8]
    0x2231dc0: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2231dc5: mov    rdi,QWORD PTR [rsp+0x10]
    0x2231dca: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2231dcf: mov    rdi,rbx
    0x2231dd2: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2231dd7: mov    rdi,rbp
    0x2231dda: call   1f76d40 <_Unwind_Resume@plt>
    0x2231ddf: mov    rbp,rax
    0x2231de2: jmp    2231dc5
    0x2231de4: mov    rbp,rax
    0x2231de7: jmp    2231dcf
    */
    ::xp2::unimplemented(0x2231cf0);
}

// XP2 pending 0x227b670
// XP2 pending 0x227b6d0
void EmergencyScoreSource::Destruct() {
    /* XP2 assembly
    0x227b670: push   rbx
    0x227b671: mov    rbx,rdi
    0x227b674: mov    rax,QWORD PTR [rip+0x189871d]        # 3b13d98 <vtable for GameCore::Definition::EmergencyScoreSource+0xef1f0>
    0x227b67b: add    rax,0x10
    0x227b67f: mov    QWORD PTR [rbx],rax
    0x227b682: lea    rdi,[rbx+0x90]
    0x227b689: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227b68e: mov    rdi,rbx
    0x227b691: sub    rdi,0xffffffffffffff80
    0x227b695: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227b69a: lea    rdi,[rbx+0x70]
    0x227b69e: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227b6a3: lea    rdi,[rbx+0x60]
    0x227b6a7: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227b6ac: lea    rdi,[rbx+0x50]
    0x227b6b0: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227b6b5: lea    rdi,[rbx+0x40]
    0x227b6b9: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227b6be: lea    rdi,[rbx+0x38]
    0x227b6c2: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227b6c7: mov    rdi,rbx
    0x227b6ca: pop    rbx
    0x227b6cb: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227b6d0: push   rbx
    0x227b6d1: mov    rbx,rdi
    0x227b6d4: call   1e1f600 <GameCore::Definition::EmergencyScoreSource::~EmergencyScoreSource()@plt>
    0x227b6d9: mov    rdi,rbx
    0x227b6dc: pop    rbx
    0x227b6dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227b670);
}

// XP2 pending 0x231bce0
void EmergencyScoreSource::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231bce0: push   r14
    0x231bce2: push   rbx
    0x231bce3: push   rax
    0x231bce4: mov    r14,rsi
    0x231bce7: mov    rbx,rdi
    0x231bcea: call   1ee37d0 <GameCore::Definition::EmergencyScoreSource::GetTypeName() const@plt>
    0x231bcef: mov    rdi,rbx
    0x231bcf2: mov    rsi,r14
    0x231bcf5: mov    rdx,rax
    0x231bcf8: add    rsp,0x8
    0x231bcfc: pop    rbx
    0x231bcfd: pop    r14
    0x231bcff: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231bce0);
}

// Linux XP2 RVA 0x231bd10
const char* EmergencyScoreSource::GetTypeName() const {
    return m_ScoreSourceType ? m_ScoreSourceType->c_str() : nullptr;
}

// Linux XP2 RVA 0x272e9f0
const char* EmergencyScoreSource::GetDescription() const {
    return m_Description ? m_Description->c_str() : nullptr;
}

} // namespace GameCore::Definition
