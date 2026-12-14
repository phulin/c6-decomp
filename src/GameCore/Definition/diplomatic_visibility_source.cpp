#include "GameCore/Definition/diplomatic_visibility_source.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f3fc0
void DiplomaticVisibilitySource::SetActionDescription(const char* actionDescription) {
    m_ActionDescription = actionDescription ? actionDescription : "";
}

// Linux XP2 RVA 0x21f3fe0
void DiplomaticVisibilitySource::SetDescription(const char* description) {
    m_Description = description ? description : "";
}

// Linux XP2 RVA 0x21f4000
void DiplomaticVisibilitySource::SetGossipString(const char* gossipString) {
    m_GossipString = gossipString ? gossipString : "";
}

// Linux XP2 RVA 0x21f4020
void DiplomaticVisibilitySource::SetGreatPersonIndividualType(const char* greatPersonIndividualType) {
    if (greatPersonIndividualType) m_GreatPersonIndividualType = greatPersonIndividualType;
    else m_GreatPersonIndividualType.reset();
}

// Linux XP2 RVA 0x21f4080
void DiplomaticVisibilitySource::SetPrereqTech(const char* prereqTech) {
    if (prereqTech) m_PrereqTech = prereqTech;
    else m_PrereqTech.reset();
}

// Linux XP2 RVA 0x21f40e0
void DiplomaticVisibilitySource::SetTraitType(const char* traitType) {
    if (traitType) m_TraitType = traitType;
    else m_TraitType.reset();
}

// Linux XP2 RVA 0x21f4140
void DiplomaticVisibilitySource::SetVisibilitySourceType(const char* visibilitySourceType) {
    m_VisibilitySourceType = visibilitySourceType ? visibilitySourceType : "";
    m_VisibilitySourceTypeHash = visibilitySourceType ? c6::initialization::MakeHash(visibilitySourceType) : 0;
}

// XP2 pending 0x222db90
void DiplomaticVisibilitySource::Construct() {
    /* XP2 assembly
    0x222db90: push   rbp
    0x222db91: push   r15
    0x222db93: push   r14
    0x222db95: push   r13
    0x222db97: push   r12
    0x222db99: push   rbx
    0x222db9a: sub    rsp,0x18
    0x222db9e: mov    rbx,rdi
    0x222dba1: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x222dba6: mov    rax,QWORD PTR [rip+0x18f30f3]        # 3b20ca0 <vtable for GameCore::Definition::DiplomaticVisibilitySource+0xfc538>
    0x222dbad: add    rax,0x10
    0x222dbb1: mov    QWORD PTR [rbx],rax
    0x222dbb4: lea    r14,[rbx+0x20]
    0x222dbb8: mov    rdi,r14
    0x222dbbb: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222dbc0: lea    rbp,[rbx+0x28]
    0x222dbc4: mov    rdi,rbp
    0x222dbc7: mov    QWORD PTR [rsp+0x10],r14
    0x222dbcc: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222dbd1: lea    r12,[rbx+0x30]
    0x222dbd5: mov    rdi,r12
    0x222dbd8: mov    QWORD PTR [rsp+0x8],rbp
    0x222dbdd: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222dbe2: lea    r15,[rbx+0x38]
    0x222dbe6: mov    rdi,r15
    0x222dbe9: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222dbee: lea    r13,[rbx+0x40]
    0x222dbf2: mov    rdi,r13
    0x222dbf5: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x222dbfa: lea    r14,[rbx+0x50]
    0x222dbfe: mov    rdi,r14
    0x222dc01: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x222dc06: lea    rdi,[rbx+0x60]
    0x222dc0a: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x222dc0f: add    rsp,0x18
    0x222dc13: pop    rbx
    0x222dc14: pop    r12
    0x222dc16: pop    r13
    0x222dc18: pop    r14
    0x222dc1a: pop    r15
    0x222dc1c: pop    rbp
    0x222dc1d: ret
    0x222dc1e: mov    rbp,rax
    0x222dc21: mov    rdi,r14
    0x222dc24: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x222dc29: jmp    222dc2e
    0x222dc2b: mov    rbp,rax
    0x222dc2e: mov    rdi,r13
    0x222dc31: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x222dc36: jmp    222dc3b
    0x222dc38: mov    rbp,rax
    0x222dc3b: mov    rdi,r15
    0x222dc3e: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x222dc43: jmp    222dc48
    0x222dc45: mov    rbp,rax
    0x222dc48: mov    rdi,r12
    0x222dc4b: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x222dc50: jmp    222dc55
    0x222dc52: mov    rbp,rax
    0x222dc55: mov    rdi,QWORD PTR [rsp+0x8]
    0x222dc5a: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x222dc5f: mov    rdi,QWORD PTR [rsp+0x10]
    0x222dc64: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x222dc69: mov    rdi,rbx
    0x222dc6c: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x222dc71: mov    rdi,rbp
    0x222dc74: call   1f76d40 <_Unwind_Resume@plt>
    0x222dc79: mov    rbp,rax
    0x222dc7c: jmp    222dc5f
    0x222dc7e: mov    rbp,rax
    0x222dc81: jmp    222dc69
    */
    ::xp2::unimplemented(0x222db90);
}

// XP2 pending 0x227aae0
// XP2 pending 0x227ab40
void DiplomaticVisibilitySource::Destruct() {
    /* XP2 assembly
    0x227aae0: push   rbx
    0x227aae1: mov    rbx,rdi
    0x227aae4: mov    rax,QWORD PTR [rip+0x18a61b5]        # 3b20ca0 <vtable for GameCore::Definition::DiplomaticVisibilitySource+0xfc538>
    0x227aaeb: add    rax,0x10
    0x227aaef: mov    QWORD PTR [rbx],rax
    0x227aaf2: lea    rdi,[rbx+0x60]
    0x227aaf6: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227aafb: lea    rdi,[rbx+0x50]
    0x227aaff: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227ab04: lea    rdi,[rbx+0x40]
    0x227ab08: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227ab0d: lea    rdi,[rbx+0x38]
    0x227ab11: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227ab16: lea    rdi,[rbx+0x30]
    0x227ab1a: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227ab1f: lea    rdi,[rbx+0x28]
    0x227ab23: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227ab28: lea    rdi,[rbx+0x20]
    0x227ab2c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227ab31: mov    rdi,rbx
    0x227ab34: pop    rbx
    0x227ab35: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227ab40: push   rbx
    0x227ab41: mov    rbx,rdi
    0x227ab44: call   1e2e640 <GameCore::Definition::DiplomaticVisibilitySource::~DiplomaticVisibilitySource()@plt>
    0x227ab49: mov    rdi,rbx
    0x227ab4c: pop    rbx
    0x227ab4d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227aae0);
}

// XP2 pending 0x231b970
void DiplomaticVisibilitySource::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231b970: push   r14
    0x231b972: push   rbx
    0x231b973: push   rax
    0x231b974: mov    r14,rsi
    0x231b977: mov    rbx,rdi
    0x231b97a: call   1f9fa40 <GameCore::Definition::DiplomaticVisibilitySource::GetTypeName() const@plt>
    0x231b97f: mov    rdi,rbx
    0x231b982: mov    rsi,r14
    0x231b985: mov    rdx,rax
    0x231b988: add    rsp,0x8
    0x231b98c: pop    rbx
    0x231b98d: pop    r14
    0x231b98f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231b970);
}

// Linux XP2 RVA 0x29b36c0
const char* DiplomaticVisibilitySource::GetGossipString() const {
    return m_GossipString.c_str();
}

} // namespace GameCore::Definition
