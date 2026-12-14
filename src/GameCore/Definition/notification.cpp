#include "GameCore/Definition/notification.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22048d0
void Notification::SetGroupType(const char* groupType) {
    if (groupType) m_GroupType = groupType;
    else m_GroupType.reset();
    m_GroupTypeHash = groupType ? c6::initialization::MakeHash(groupType) : 0;
}

// Linux XP2 RVA 0x2204950
void Notification::SetIcon(const char* icon) {
    if (icon) m_Icon = icon;
    else m_Icon.reset();
}

// Linux XP2 RVA 0x22049b0
void Notification::SetMessage(const char* message) {
    if (message) m_Message = message;
    else m_Message.reset();
}

// Linux XP2 RVA 0x2204a10
void Notification::SetNotificationType(const char* notificationType) {
    m_NotificationType = notificationType ? notificationType : "";
    m_NotificationTypeHash = notificationType ? c6::initialization::MakeHash(notificationType) : 0;
}

// Linux XP2 RVA 0x2204a50
void Notification::SetSeverityType(const char* severityType) {
    if (severityType) m_SeverityType = severityType;
    else m_SeverityType.reset();
    m_SeverityTypeHash = severityType ? c6::initialization::MakeHash(severityType) : 0;
}

// Linux XP2 RVA 0x2204ad0
void Notification::SetSubType(const char* subType) {
    if (subType) m_SubType = subType;
    else m_SubType.reset();
    m_SubTypeHash = subType ? c6::initialization::MakeHash(subType) : 0;
}

// Linux XP2 RVA 0x2204b50
void Notification::SetSummary(const char* summary) {
    if (summary) m_Summary = summary;
    else m_Summary.reset();
}

// XP2 pending 0x2241040
void Notification::Construct() {
    /* XP2 assembly
    0x2241040: push   rbp
    0x2241041: push   r15
    0x2241043: push   r14
    0x2241045: push   r13
    0x2241047: push   r12
    0x2241049: push   rbx
    0x224104a: sub    rsp,0x18
    0x224104e: mov    rbx,rdi
    0x2241051: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2241056: mov    rax,QWORD PTR [rip+0x18ddcb3]        # 3b1ed10 <vtable for GameCore::Definition::Notification+0xf8728>
    0x224105d: add    rax,0x10
    0x2241061: mov    QWORD PTR [rbx],rax
    0x2241064: lea    r14,[rbx+0x28]
    0x2241068: mov    rdi,r14
    0x224106b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2241070: lea    rbp,[rbx+0x30]
    0x2241074: mov    rdi,rbp
    0x2241077: mov    QWORD PTR [rsp+0x10],r14
    0x224107c: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2241081: lea    r12,[rbx+0x40]
    0x2241085: mov    rdi,r12
    0x2241088: mov    QWORD PTR [rsp+0x8],rbp
    0x224108d: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2241092: lea    r15,[rbx+0x50]
    0x2241096: mov    rdi,r15
    0x2241099: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x224109e: lea    r13,[rbx+0x60]
    0x22410a2: mov    rdi,r13
    0x22410a5: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x22410aa: lea    r14,[rbx+0x70]
    0x22410ae: mov    rdi,r14
    0x22410b1: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x22410b6: mov    rdi,rbx
    0x22410b9: sub    rdi,0xffffffffffffff80
    0x22410bd: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x22410c2: add    rsp,0x18
    0x22410c6: pop    rbx
    0x22410c7: pop    r12
    0x22410c9: pop    r13
    0x22410cb: pop    r14
    0x22410cd: pop    r15
    0x22410cf: pop    rbp
    0x22410d0: ret
    0x22410d1: mov    rbp,rax
    0x22410d4: mov    rdi,r14
    0x22410d7: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22410dc: jmp    22410e1
    0x22410de: mov    rbp,rax
    0x22410e1: mov    rdi,r13
    0x22410e4: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22410e9: jmp    22410ee
    0x22410eb: mov    rbp,rax
    0x22410ee: mov    rdi,r15
    0x22410f1: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22410f6: jmp    22410fb
    0x22410f8: mov    rbp,rax
    0x22410fb: mov    rdi,r12
    0x22410fe: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2241103: jmp    2241108
    0x2241105: mov    rbp,rax
    0x2241108: mov    rdi,QWORD PTR [rsp+0x8]
    0x224110d: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2241112: mov    rdi,QWORD PTR [rsp+0x10]
    0x2241117: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x224111c: mov    rdi,rbx
    0x224111f: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2241124: mov    rdi,rbp
    0x2241127: call   1f76d40 <_Unwind_Resume@plt>
    0x224112c: mov    rbp,rax
    0x224112f: jmp    2241112
    0x2241131: mov    rbp,rax
    0x2241134: jmp    224111c
    */
    ::xp2::unimplemented(0x2241040);
}

// XP2 pending 0x227e740
// XP2 pending 0x227e7a0
void Notification::Destruct() {
    /* XP2 assembly
    0x227e740: push   rbx
    0x227e741: mov    rbx,rdi
    0x227e744: mov    rax,QWORD PTR [rip+0x18a05c5]        # 3b1ed10 <vtable for GameCore::Definition::Notification+0xf8728>
    0x227e74b: add    rax,0x10
    0x227e74f: mov    QWORD PTR [rbx],rax
    0x227e752: sub    rdi,0xffffffffffffff80
    0x227e756: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227e75b: lea    rdi,[rbx+0x70]
    0x227e75f: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227e764: lea    rdi,[rbx+0x60]
    0x227e768: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227e76d: lea    rdi,[rbx+0x50]
    0x227e771: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227e776: lea    rdi,[rbx+0x40]
    0x227e77a: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227e77f: lea    rdi,[rbx+0x30]
    0x227e783: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227e788: lea    rdi,[rbx+0x28]
    0x227e78c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227e791: mov    rdi,rbx
    0x227e794: pop    rbx
    0x227e795: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227e7a0: push   rbx
    0x227e7a1: mov    rbx,rdi
    0x227e7a4: call   1ecc650 <GameCore::Definition::Notification::~Notification()@plt>
    0x227e7a9: mov    rdi,rbx
    0x227e7ac: pop    rbx
    0x227e7ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227e740);
}

// XP2 pending 0x231d3a0
void Notification::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231d3a0: push   r14
    0x231d3a2: push   rbx
    0x231d3a3: push   rax
    0x231d3a4: mov    r14,rsi
    0x231d3a7: mov    rbx,rdi
    0x231d3aa: call   1f65e50 <GameCore::Definition::Notification::GetTypeName() const@plt>
    0x231d3af: mov    rdi,rbx
    0x231d3b2: mov    rsi,r14
    0x231d3b5: mov    rdx,rax
    0x231d3b8: add    rsp,0x8
    0x231d3bc: pop    rbx
    0x231d3bd: pop    r14
    0x231d3bf: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231d3a0);
}

// Linux XP2 RVA 0x231d3d0
const char* Notification::GetTypeName() const {
    return m_NotificationType.c_str();
}

// Linux XP2 RVA 0x2cd0340
const char* Notification::GetIcon() const {
    return m_Icon ? m_Icon->c_str() : nullptr;
}

} // namespace GameCore::Definition
