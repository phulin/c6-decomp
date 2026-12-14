#include "GameCore/Definition/diplomatic_action.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x206f030
const char* DiplomaticAction::GetDiplomaticActionType() const {
    return m_DiplomaticActionType.c_str();
}

// Linux XP2 RVA 0x21f23a0
void DiplomaticAction::SetCivilopediaKey(const char* civilopediaKey) {
    if (civilopediaKey) m_CivilopediaKey = civilopediaKey;
    else m_CivilopediaKey.reset();
}

// Linux XP2 RVA 0x21f2400
void DiplomaticAction::SetDescription(const char* description) {
    if (description) m_Description = description;
    else m_Description.reset();
}

// Linux XP2 RVA 0x21f2460
void DiplomaticAction::SetDiplomaticActionType(const char* diplomaticActionType) {
    m_DiplomaticActionType = diplomaticActionType ? diplomaticActionType : "";
    m_DiplomaticActionTypeHash = diplomaticActionType ? c6::initialization::MakeHash(diplomaticActionType) : 0;
}

// Linux XP2 RVA 0x21f24a0
void DiplomaticAction::SetInitiatorObsoleteCivic(const char* initiatorObsoleteCivic) {
    if (initiatorObsoleteCivic) m_InitiatorObsoleteCivic = initiatorObsoleteCivic;
    else m_InitiatorObsoleteCivic.reset();
}

// Linux XP2 RVA 0x21f2500
void DiplomaticAction::SetInitiatorPrereqCivic(const char* initiatorPrereqCivic) {
    if (initiatorPrereqCivic) m_InitiatorPrereqCivic = initiatorPrereqCivic;
    else m_InitiatorPrereqCivic.reset();
}

// Linux XP2 RVA 0x21f2560
void DiplomaticAction::SetInitiatorPrereqTech(const char* initiatorPrereqTech) {
    if (initiatorPrereqTech) m_InitiatorPrereqTech = initiatorPrereqTech;
    else m_InitiatorPrereqTech.reset();
}

// Linux XP2 RVA 0x21f25c0
void DiplomaticAction::SetName(const char* name) {
    if (name) m_Name = name;
    else m_Name.reset();
}

// Linux XP2 RVA 0x21f2630
void DiplomaticAction::SetTargetPrereqCivic(const char* targetPrereqCivic) {
    if (targetPrereqCivic) m_TargetPrereqCivic = targetPrereqCivic;
    else m_TargetPrereqCivic.reset();
}

// Linux XP2 RVA 0x21f26a0
void DiplomaticAction::SetTargetPrereqTech(const char* targetPrereqTech) {
    if (targetPrereqTech) m_TargetPrereqTech = targetPrereqTech;
    else m_TargetPrereqTech.reset();
}

// Linux XP2 RVA 0x21f2710
void DiplomaticAction::SetUIGroup(const char* uIGroup) {
    if (uIGroup) m_UIGroup = uIGroup;
    else m_UIGroup.reset();
}

// XP2 pending 0x222b850
void DiplomaticAction::Construct() {
    /* XP2 assembly
    0x222b850: push   rbp
    0x222b851: push   r15
    0x222b853: push   r14
    0x222b855: push   r13
    0x222b857: push   r12
    0x222b859: push   rbx
    0x222b85a: sub    rsp,0x28
    0x222b85e: mov    rbx,rdi
    0x222b861: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x222b866: mov    rax,QWORD PTR [rip+0x18ddb23]        # 3b09390 <vtable for GameCore::Definition::DiplomaticAction+0xe4ea8>
    0x222b86d: add    rax,0x10
    0x222b871: mov    QWORD PTR [rbx],rax
    0x222b874: lea    r14,[rbx+0x38]
    0x222b878: mov    rdi,r14
    0x222b87b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222b880: lea    rbp,[rbx+0x40]
    0x222b884: mov    rdi,rbp
    0x222b887: mov    QWORD PTR [rsp+0x20],r14
    0x222b88c: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x222b891: lea    r15,[rbx+0x50]
    0x222b895: mov    rdi,r15
    0x222b898: mov    QWORD PTR [rsp+0x18],rbp
    0x222b89d: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x222b8a2: lea    r12,[rbx+0x60]
    0x222b8a6: mov    rdi,r12
    0x222b8a9: mov    QWORD PTR [rsp+0x10],r15
    0x222b8ae: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x222b8b3: lea    rbp,[rbx+0x70]
    0x222b8b7: mov    rdi,rbp
    0x222b8ba: mov    QWORD PTR [rsp+0x8],r12
    0x222b8bf: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x222b8c4: mov    r14,rbx
    0x222b8c7: sub    r14,0xffffffffffffff80
    0x222b8cb: mov    rdi,r14
    0x222b8ce: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x222b8d3: lea    r15,[rbx+0x90]
    0x222b8da: mov    rdi,r15
    0x222b8dd: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x222b8e2: lea    r12,[rbx+0xa0]
    0x222b8e9: mov    rdi,r12
    0x222b8ec: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x222b8f1: lea    r13,[rbx+0xb0]
    0x222b8f8: mov    rdi,r13
    0x222b8fb: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x222b900: lea    rdi,[rbx+0xc0]
    0x222b907: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x222b90c: add    rbx,0x100
    0x222b913: mov    rdi,rbx
    0x222b916: add    rsp,0x28
    0x222b91a: pop    rbx
    0x222b91b: pop    r12
    0x222b91d: pop    r13
    0x222b91f: pop    r14
    0x222b921: pop    r15
    0x222b923: pop    rbp
    0x222b924: jmp    1e2ce10 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticState>::DefinitionReferenceCollection()@plt>
    0x222b929: mov    QWORD PTR [rsp],rax
    0x222b92d: mov    rdi,r13
    0x222b930: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x222b935: jmp    222b93b
    0x222b937: mov    QWORD PTR [rsp],rax
    0x222b93b: mov    rdi,r12
    0x222b93e: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x222b943: jmp    222b949
    0x222b945: mov    QWORD PTR [rsp],rax
    0x222b949: mov    rdi,r15
    0x222b94c: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x222b951: jmp    222b957
    0x222b953: mov    QWORD PTR [rsp],rax
    0x222b957: mov    rdi,r14
    0x222b95a: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x222b95f: jmp    222b965
    0x222b961: mov    QWORD PTR [rsp],rax
    0x222b965: mov    rdi,rbp
    0x222b968: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x222b96d: mov    rdi,QWORD PTR [rsp+0x8]
    0x222b972: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x222b977: mov    rdi,QWORD PTR [rsp+0x10]
    0x222b97c: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x222b981: mov    rdi,QWORD PTR [rsp+0x18]
    0x222b986: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x222b98b: mov    rdi,QWORD PTR [rsp+0x20]
    0x222b990: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x222b995: mov    rdi,rbx
    0x222b998: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x222b99d: mov    rdi,QWORD PTR [rsp]
    0x222b9a1: call   1f76d40 <_Unwind_Resume@plt>
    0x222b9a6: mov    QWORD PTR [rsp],rax
    0x222b9aa: jmp    222b96d
    0x222b9ac: mov    QWORD PTR [rsp],rax
    0x222b9b0: jmp    222b977
    0x222b9b2: mov    QWORD PTR [rsp],rax
    0x222b9b6: jmp    222b981
    0x222b9b8: mov    QWORD PTR [rsp],rax
    0x222b9bc: jmp    222b98b
    0x222b9be: mov    QWORD PTR [rsp],rax
    0x222b9c2: jmp    222b995
    */
    ::xp2::unimplemented(0x222b850);
}

// XP2 pending 0x227a640
// XP2 pending 0x227a6d0
void DiplomaticAction::Destruct() {
    /* XP2 assembly
    0x227a640: push   rbx
    0x227a641: mov    rbx,rdi
    0x227a644: mov    rax,QWORD PTR [rip+0x188ed45]        # 3b09390 <vtable for GameCore::Definition::DiplomaticAction+0xe4ea8>
    0x227a64b: add    rax,0x10
    0x227a64f: mov    QWORD PTR [rbx],rax
    0x227a652: lea    rdi,[rbx+0x100]
    0x227a659: call   1f192e0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticState>::~DefinitionReferenceCollection()@plt>
    0x227a65e: lea    rdi,[rbx+0xc0]
    0x227a665: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227a66a: lea    rdi,[rbx+0xb0]
    0x227a671: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227a676: lea    rdi,[rbx+0xa0]
    0x227a67d: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227a682: lea    rdi,[rbx+0x90]
    0x227a689: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227a68e: mov    rdi,rbx
    0x227a691: sub    rdi,0xffffffffffffff80
    0x227a695: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227a69a: lea    rdi,[rbx+0x70]
    0x227a69e: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227a6a3: lea    rdi,[rbx+0x60]
    0x227a6a7: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227a6ac: lea    rdi,[rbx+0x50]
    0x227a6b0: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227a6b5: lea    rdi,[rbx+0x40]
    0x227a6b9: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227a6be: lea    rdi,[rbx+0x38]
    0x227a6c2: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227a6c7: mov    rdi,rbx
    0x227a6ca: pop    rbx
    0x227a6cb: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227a6d0: push   rbx
    0x227a6d1: mov    rbx,rdi
    0x227a6d4: call   1ec0fb0 <GameCore::Definition::DiplomaticAction::~DiplomaticAction()@plt>
    0x227a6d9: mov    rdi,rbx
    0x227a6dc: pop    rbx
    0x227a6dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227a640);
}

// XP2 pending 0x231b7c0
void DiplomaticAction::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231b7c0: push   r14
    0x231b7c2: push   rbx
    0x231b7c3: push   rax
    0x231b7c4: mov    r14,rsi
    0x231b7c7: mov    rbx,rdi
    0x231b7ca: call   1e85fe0 <GameCore::Definition::DiplomaticAction::GetTypeName() const@plt>
    0x231b7cf: mov    rdi,rbx
    0x231b7d2: mov    rsi,r14
    0x231b7d5: mov    rdx,rax
    0x231b7d8: add    rsp,0x8
    0x231b7dc: pop    rbx
    0x231b7dd: pop    r14
    0x231b7df: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231b7c0);
}

} // namespace GameCore::Definition
