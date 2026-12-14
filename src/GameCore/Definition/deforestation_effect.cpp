#include "GameCore/Definition/deforestation_effect.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f1f20
void DeforestationEffect::SetDeforestationEffectType(const char* deforestationEffectType) {
    m_DeforestationEffectType = deforestationEffectType ? deforestationEffectType : "";
    m_DeforestationEffectTypeHash = deforestationEffectType ? c6::initialization::MakeHash(deforestationEffectType) : 0;
}

// Linux XP2 RVA 0x21f1f60
void DeforestationEffect::SetName(const char* name) {
    if (name) m_Name = name;
    else m_Name.reset();
}

// XP2 pending 0x222b6a0
void DeforestationEffect::Construct() {
    /* XP2 assembly
    0x222b6a0: push   r15
    0x222b6a2: push   r14
    0x222b6a4: push   rbx
    0x222b6a5: mov    rbx,rdi
    0x222b6a8: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x222b6ad: mov    rax,QWORD PTR [rip+0x18f650c]        # 3b21bc0 <vtable for GameCore::Definition::DeforestationEffect+0xfd798>
    0x222b6b4: add    rax,0x10
    0x222b6b8: mov    QWORD PTR [rbx],rax
    0x222b6bb: lea    r14,[rbx+0x28]
    0x222b6bf: mov    rdi,r14
    0x222b6c2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222b6c7: lea    rdi,[rbx+0x30]
    0x222b6cb: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x222b6d0: pop    rbx
    0x222b6d1: pop    r14
    0x222b6d3: pop    r15
    0x222b6d5: ret
    0x222b6d6: mov    r15,rax
    0x222b6d9: mov    rdi,r14
    0x222b6dc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x222b6e1: jmp    222b6e6
    0x222b6e3: mov    r15,rax
    0x222b6e6: mov    rdi,rbx
    0x222b6e9: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x222b6ee: mov    rdi,r15
    0x222b6f1: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x222b6a0);
}

// XP2 pending 0x227a530
// XP2 pending 0x227a560
void DeforestationEffect::Destruct() {
    /* XP2 assembly
    0x227a530: push   rbx
    0x227a531: mov    rbx,rdi
    0x227a534: mov    rax,QWORD PTR [rip+0x18a7685]        # 3b21bc0 <vtable for GameCore::Definition::DeforestationEffect+0xfd798>
    0x227a53b: add    rax,0x10
    0x227a53f: mov    QWORD PTR [rbx],rax
    0x227a542: lea    rdi,[rbx+0x30]
    0x227a546: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227a54b: lea    rdi,[rbx+0x28]
    0x227a54f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227a554: mov    rdi,rbx
    0x227a557: pop    rbx
    0x227a558: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227a560: push   rbx
    0x227a561: mov    rbx,rdi
    0x227a564: call   1f6e6f0 <GameCore::Definition::DeforestationEffect::~DeforestationEffect()@plt>
    0x227a569: mov    rdi,rbx
    0x227a56c: pop    rbx
    0x227a56d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227a530);
}

// XP2 pending 0x231b6c0
void DeforestationEffect::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231b6c0: push   r14
    0x231b6c2: push   rbx
    0x231b6c3: push   rax
    0x231b6c4: mov    r14,rsi
    0x231b6c7: mov    rbx,rdi
    0x231b6ca: call   1e58870 <GameCore::Definition::DeforestationEffect::GetTypeName() const@plt>
    0x231b6cf: mov    rdi,rbx
    0x231b6d2: mov    rsi,r14
    0x231b6d5: mov    rdx,rax
    0x231b6d8: add    rsp,0x8
    0x231b6dc: pop    rbx
    0x231b6dd: pop    r14
    0x231b6df: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231b6c0);
}

// Linux XP2 RVA 0x231b6f0
const char* DeforestationEffect::GetTypeName() const {
    return m_DeforestationEffectType.c_str();
}

// Linux XP2 RVA 0x295e7b0
const char* DeforestationEffect::GetName() const {
    return m_Name ? m_Name->c_str() : nullptr;
}

} // namespace GameCore::Definition
