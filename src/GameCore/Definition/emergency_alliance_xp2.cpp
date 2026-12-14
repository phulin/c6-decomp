#include "GameCore/Definition/emergency_alliance_xp2.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f6270
void EmergencyAlliance_XP2::SetEmergencyType(const char* emergencyType) {
    if (emergencyType) m_EmergencyType = emergencyType;
    else m_EmergencyType.reset();
    m_EmergencyTypeHash = emergencyType ? c6::initialization::MakeHash(emergencyType) : 0;
}

// Linux XP2 RVA 0x21f62f0
void EmergencyAlliance_XP2::SetUIBackgroundPrefix(const char* uIBackgroundPrefix) {
    if (uIBackgroundPrefix) m_UIBackgroundPrefix = uIBackgroundPrefix;
    else m_UIBackgroundPrefix.reset();
}

// Linux XP2 RVA 0x21f6350
void EmergencyAlliance_XP2::SetUIType(const char* uIType) {
    if (uIType) m_UIType = uIType;
    else m_UIType.reset();
    m_UITypeHash = uIType ? c6::initialization::MakeHash(uIType) : 0;
}

// XP2 pending 0x2231550
void EmergencyAlliance_XP2::Construct() {
    /* XP2 assembly
    0x2231550: push   r15
    0x2231552: push   r14
    0x2231554: push   r12
    0x2231556: push   rbx
    0x2231557: push   rax
    0x2231558: mov    rbx,rdi
    0x223155b: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2231560: mov    rax,QWORD PTR [rip+0x18d9951]        # 3b0aeb8 <vtable for GameCore::Definition::EmergencyAlliance_XP2+0xe6410>
    0x2231567: add    rax,0x10
    0x223156b: mov    QWORD PTR [rbx],rax
    0x223156e: lea    r14,[rbx+0x20]
    0x2231572: mov    rdi,r14
    0x2231575: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x223157a: lea    r12,[rbx+0x30]
    0x223157e: mov    rdi,r12
    0x2231581: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2231586: lea    rdi,[rbx+0x40]
    0x223158a: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x223158f: lea    rdi,[rbx+0x58]
    0x2231593: call   1e51d50 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Discussion>::DefinitionReferenceCollection()@plt>
    0x2231598: add    rbx,0x78
    0x223159c: mov    rdi,rbx
    0x223159f: add    rsp,0x8
    0x22315a3: pop    rbx
    0x22315a4: pop    r12
    0x22315a6: pop    r14
    0x22315a8: pop    r15
    0x22315aa: jmp    1f002a0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::EmergencyScoreSource>::DefinitionReferenceCollection()@plt>
    0x22315af: mov    r15,rax
    0x22315b2: mov    rdi,r12
    0x22315b5: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22315ba: jmp    22315bf
    0x22315bc: mov    r15,rax
    0x22315bf: mov    rdi,r14
    0x22315c2: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22315c7: jmp    22315cc
    0x22315c9: mov    r15,rax
    0x22315cc: mov    rdi,rbx
    0x22315cf: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x22315d4: mov    rdi,r15
    0x22315d7: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2231550);
}

// XP2 pending 0x227b460
// XP2 pending 0x227b4b0
void EmergencyAlliance_XP2::Destruct() {
    /* XP2 assembly
    0x227b460: push   rbx
    0x227b461: mov    rbx,rdi
    0x227b464: mov    rax,QWORD PTR [rip+0x188fa4d]        # 3b0aeb8 <vtable for GameCore::Definition::EmergencyAlliance_XP2+0xe6410>
    0x227b46b: add    rax,0x10
    0x227b46f: mov    QWORD PTR [rbx],rax
    0x227b472: lea    rdi,[rbx+0x78]
    0x227b476: call   1eb3180 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::EmergencyScoreSource>::~DefinitionReferenceCollection()@plt>
    0x227b47b: lea    rdi,[rbx+0x58]
    0x227b47f: call   1eac050 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Discussion>::~DefinitionReferenceCollection()@plt>
    0x227b484: lea    rdi,[rbx+0x40]
    0x227b488: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227b48d: lea    rdi,[rbx+0x30]
    0x227b491: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227b496: lea    rdi,[rbx+0x20]
    0x227b49a: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227b49f: mov    rdi,rbx
    0x227b4a2: pop    rbx
    0x227b4a3: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227b4b0: push   rbx
    0x227b4b1: mov    rbx,rdi
    0x227b4b4: call   1ec1e80 <GameCore::Definition::EmergencyAlliance_XP2::~EmergencyAlliance_XP2()@plt>
    0x227b4b9: mov    rdi,rbx
    0x227b4bc: pop    rbx
    0x227b4bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227b460);
}

// XP2 pending 0x231bbc0
void EmergencyAlliance_XP2::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231bbc0: push   r14
    0x231bbc2: push   rbx
    0x231bbc3: push   rax
    0x231bbc4: mov    r14,rsi
    0x231bbc7: mov    rbx,rdi
    0x231bbca: call   1fb3070 <GameCore::Definition::EmergencyAlliance_XP2::GetTypeName() const@plt>
    0x231bbcf: mov    rdi,rbx
    0x231bbd2: mov    rsi,r14
    0x231bbd5: mov    rdx,rax
    0x231bbd8: add    rsp,0x8
    0x231bbdc: pop    rbx
    0x231bbdd: pop    r14
    0x231bbdf: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231bbc0);
}

// Linux XP2 RVA 0x231bbf0
const char* EmergencyAlliance_XP2::GetTypeName() const {
    return m_EmergencyType ? m_EmergencyType->c_str() : nullptr;
}

} // namespace GameCore::Definition
