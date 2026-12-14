#include "GameCore/Definition/diplomatic_action_xp1.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f2d40
void DiplomaticAction_XP1::SetAllianceType(const char* allianceType) {
    if (allianceType) m_AllianceType = allianceType;
    else m_AllianceType.reset();
}

// Linux XP2 RVA 0x21f2da0
void DiplomaticAction_XP1::SetDiplomaticActionType(const char* diplomaticActionType) {
    m_DiplomaticActionType = diplomaticActionType ? diplomaticActionType : "";
    m_DiplomaticActionTypeHash = diplomaticActionType ? c6::initialization::MakeHash(diplomaticActionType) : 0;
}

// Linux XP2 RVA 0x21f2de0
void DiplomaticAction_XP1::SetRequiresGoldenAgeCommemorationType(const char* requiresGoldenAgeCommemorationType) {
    if (requiresGoldenAgeCommemorationType) m_RequiresGoldenAgeCommemorationType = requiresGoldenAgeCommemorationType;
    else m_RequiresGoldenAgeCommemorationType.reset();
}

// XP2 pending 0x222c2c0
void DiplomaticAction_XP1::Construct() {
    /* XP2 assembly
    0x222c2c0: push   r15
    0x222c2c2: push   r14
    0x222c2c4: push   r12
    0x222c2c6: push   rbx
    0x222c2c7: push   rax
    0x222c2c8: mov    rbx,rdi
    0x222c2cb: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x222c2d0: mov    rax,QWORD PTR [rip+0x18e1929]        # 3b0dc00 <vtable for GameCore::Definition::DiplomaticAction_XP1+0xe96d8>
    0x222c2d7: add    rax,0x10
    0x222c2db: mov    QWORD PTR [rbx],rax
    0x222c2de: lea    r14,[rbx+0x20]
    0x222c2e2: mov    rdi,r14
    0x222c2e5: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222c2ea: lea    r12,[rbx+0x28]
    0x222c2ee: mov    rdi,r12
    0x222c2f1: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x222c2f6: lea    rdi,[rbx+0x38]
    0x222c2fa: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x222c2ff: add    rsp,0x8
    0x222c303: pop    rbx
    0x222c304: pop    r12
    0x222c306: pop    r14
    0x222c308: pop    r15
    0x222c30a: ret
    0x222c30b: mov    r15,rax
    0x222c30e: mov    rdi,r12
    0x222c311: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x222c316: jmp    222c31b
    0x222c318: mov    r15,rax
    0x222c31b: mov    rdi,r14
    0x222c31e: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x222c323: jmp    222c328
    0x222c325: mov    r15,rax
    0x222c328: mov    rdi,rbx
    0x222c32b: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x222c330: mov    rdi,r15
    0x222c333: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x222c2c0);
}

// XP2 pending 0x227a720
// XP2 pending 0x227a760
void DiplomaticAction_XP1::Destruct() {
    /* XP2 assembly
    0x227a720: push   rbx
    0x227a721: mov    rbx,rdi
    0x227a724: mov    rax,QWORD PTR [rip+0x18934d5]        # 3b0dc00 <vtable for GameCore::Definition::DiplomaticAction_XP1+0xe96d8>
    0x227a72b: add    rax,0x10
    0x227a72f: mov    QWORD PTR [rbx],rax
    0x227a732: lea    rdi,[rbx+0x38]
    0x227a736: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227a73b: lea    rdi,[rbx+0x28]
    0x227a73f: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227a744: lea    rdi,[rbx+0x20]
    0x227a748: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227a74d: mov    rdi,rbx
    0x227a750: pop    rbx
    0x227a751: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227a760: push   rbx
    0x227a761: mov    rbx,rdi
    0x227a764: call   1f4a980 <GameCore::Definition::DiplomaticAction_XP1::~DiplomaticAction_XP1()@plt>
    0x227a769: mov    rdi,rbx
    0x227a76c: pop    rbx
    0x227a76d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227a720);
}

// XP2 pending 0x231b800
void DiplomaticAction_XP1::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231b800: push   r14
    0x231b802: push   rbx
    0x231b803: push   rax
    0x231b804: mov    r14,rsi
    0x231b807: mov    rbx,rdi
    0x231b80a: call   1f69dc0 <GameCore::Definition::DiplomaticAction_XP1::GetTypeName() const@plt>
    0x231b80f: mov    rdi,rbx
    0x231b812: mov    rsi,r14
    0x231b815: mov    rdx,rax
    0x231b818: add    rsp,0x8
    0x231b81c: pop    rbx
    0x231b81d: pop    r14
    0x231b81f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231b800);
}

// Linux XP2 RVA 0x231b830
const char* DiplomaticAction_XP1::GetTypeName() const {
    return m_DiplomaticActionType.c_str();
}

} // namespace GameCore::Definition
