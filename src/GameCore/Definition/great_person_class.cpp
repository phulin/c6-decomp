#include "GameCore/Definition/great_person_class.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fc200
void GreatPersonClass::SetActionIcon(const char* actionIcon) {
    m_ActionIcon = actionIcon ? actionIcon : "";
}

// Linux XP2 RVA 0x21fc220
void GreatPersonClass::SetDistrictType(const char* districtType) {
    m_DistrictType = districtType ? districtType : "";
}

// Linux XP2 RVA 0x21fc240
void GreatPersonClass::SetGreatPersonClassType(const char* greatPersonClassType) {
    m_GreatPersonClassType = greatPersonClassType ? greatPersonClassType : "";
    m_GreatPersonClassTypeHash = greatPersonClassType ? c6::initialization::MakeHash(greatPersonClassType) : 0;
}

// Linux XP2 RVA 0x21fc280
void GreatPersonClass::SetIconString(const char* iconString) {
    m_IconString = iconString ? iconString : "";
}

// Linux XP2 RVA 0x21fc2a0
void GreatPersonClass::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x21fc2c0
void GreatPersonClass::SetPseudoYieldType(const char* pseudoYieldType) {
    if (pseudoYieldType) m_PseudoYieldType = pseudoYieldType;
    else m_PseudoYieldType.reset();
}

// Linux XP2 RVA 0x21fc320
void GreatPersonClass::SetUnitType(const char* unitType) {
    m_UnitType = unitType ? unitType : "";
    m_UnitTypeHash = unitType ? c6::initialization::MakeHash(unitType) : 0;
}

// XP2 pending 0x22376a0
void GreatPersonClass::Construct() {
    /* XP2 assembly
    0x22376a0: push   rbp
    0x22376a1: push   r15
    0x22376a3: push   r14
    0x22376a5: push   r13
    0x22376a7: push   r12
    0x22376a9: push   rbx
    0x22376aa: sub    rsp,0x18
    0x22376ae: mov    rbx,rdi
    0x22376b1: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x22376b6: mov    rax,QWORD PTR [rip+0x18deea3]        # 3b16560 <vtable for GameCore::Definition::GreatPersonClass+0xf0f38>
    0x22376bd: add    rax,0x10
    0x22376c1: mov    QWORD PTR [rbx],rax
    0x22376c4: lea    rdi,[rbx+0x20]
    0x22376c8: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x22376cd: lea    r14,[rbx+0x28]
    0x22376d1: mov    rdi,r14
    0x22376d4: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22376d9: lea    rbp,[rbx+0x30]
    0x22376dd: mov    rdi,rbp
    0x22376e0: mov    QWORD PTR [rsp+0x10],r14
    0x22376e5: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22376ea: lea    r12,[rbx+0x38]
    0x22376ee: mov    rdi,r12
    0x22376f1: mov    QWORD PTR [rsp+0x8],rbp
    0x22376f6: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22376fb: lea    r15,[rbx+0x40]
    0x22376ff: mov    rdi,r15
    0x2237702: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2237707: lea    r13,[rbx+0x48]
    0x223770b: mov    rdi,r13
    0x223770e: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2237713: lea    r14,[rbx+0x50]
    0x2237717: mov    rdi,r14
    0x223771a: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223771f: lea    rdi,[rbx+0x58]
    0x2237723: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2237728: add    rbx,0x78
    0x223772c: mov    rdi,rbx
    0x223772f: add    rsp,0x18
    0x2237733: pop    rbx
    0x2237734: pop    r12
    0x2237736: pop    r13
    0x2237738: pop    r14
    0x223773a: pop    r15
    0x223773c: pop    rbp
    0x223773d: jmp    1e7b980 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ExcludedGreatPersonClass>::DefinitionReferenceCollection()@plt>
    0x2237742: mov    rbp,rax
    0x2237745: mov    rdi,r14
    0x2237748: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223774d: jmp    2237752
    0x223774f: mov    rbp,rax
    0x2237752: mov    rdi,r13
    0x2237755: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223775a: jmp    223775f
    0x223775c: mov    rbp,rax
    0x223775f: mov    rdi,r15
    0x2237762: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2237767: jmp    223776c
    0x2237769: mov    rbp,rax
    0x223776c: mov    rdi,r12
    0x223776f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2237774: jmp    2237779
    0x2237776: mov    rbp,rax
    0x2237779: mov    rdi,QWORD PTR [rsp+0x8]
    0x223777e: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2237783: mov    rdi,QWORD PTR [rsp+0x10]
    0x2237788: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223778d: mov    rdi,rbx
    0x2237790: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2237795: mov    rdi,rbp
    0x2237798: call   1f76d40 <_Unwind_Resume@plt>
    0x223779d: mov    rbp,rax
    0x22377a0: jmp    2237783
    0x22377a2: mov    rbp,rax
    0x22377a5: jmp    223778d
    */
    ::xp2::unimplemented(0x22376a0);
}

// XP2 pending 0x227cb90
// XP2 pending 0x227cc00
void GreatPersonClass::Destruct() {
    /* XP2 assembly
    0x227cb90: push   rbx
    0x227cb91: mov    rbx,rdi
    0x227cb94: mov    rax,QWORD PTR [rip+0x18999c5]        # 3b16560 <vtable for GameCore::Definition::GreatPersonClass+0xf0f38>
    0x227cb9b: add    rax,0x10
    0x227cb9f: mov    QWORD PTR [rbx],rax
    0x227cba2: lea    rdi,[rbx+0x78]
    0x227cba6: call   1f8fd90 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ExcludedGreatPersonClass>::~DefinitionReferenceCollection()@plt>
    0x227cbab: lea    rdi,[rbx+0x58]
    0x227cbaf: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227cbb4: lea    rdi,[rbx+0x50]
    0x227cbb8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227cbbd: lea    rdi,[rbx+0x48]
    0x227cbc1: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227cbc6: lea    rdi,[rbx+0x40]
    0x227cbca: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227cbcf: lea    rdi,[rbx+0x38]
    0x227cbd3: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227cbd8: lea    rdi,[rbx+0x30]
    0x227cbdc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227cbe1: lea    rdi,[rbx+0x28]
    0x227cbe5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227cbea: mov    rdi,rbx
    0x227cbed: pop    rbx
    0x227cbee: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227cc00: push   rbx
    0x227cc01: mov    rbx,rdi
    0x227cc04: call   1f84260 <GameCore::Definition::GreatPersonClass::~GreatPersonClass()@plt>
    0x227cc09: mov    rdi,rbx
    0x227cc0c: pop    rbx
    0x227cc0d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227cb90);
}

// XP2 pending 0x231c6d0
void GreatPersonClass::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231c6d0: push   r14
    0x231c6d2: push   rbx
    0x231c6d3: push   rax
    0x231c6d4: mov    r14,rsi
    0x231c6d7: mov    rbx,rdi
    0x231c6da: call   1e349c0 <GameCore::Definition::GreatPersonClass::GetTypeName() const@plt>
    0x231c6df: mov    rdi,rbx
    0x231c6e2: mov    rsi,r14
    0x231c6e5: mov    rdx,rax
    0x231c6e8: add    rsp,0x8
    0x231c6ec: pop    rbx
    0x231c6ed: pop    r14
    0x231c6ef: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231c6d0);
}

// Linux XP2 RVA 0x2c970d0
const char* GreatPersonClass::GetIconString() const {
    return m_IconString.c_str();
}

} // namespace GameCore::Definition
