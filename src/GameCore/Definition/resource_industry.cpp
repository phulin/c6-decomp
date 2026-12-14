#include "GameCore/Definition/resource_industry.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2215760
void ResourceIndustry::SetResourceEffect(const char* resourceEffect) {
    if (resourceEffect) m_ResourceEffect = resourceEffect;
    else m_ResourceEffect.reset();
}

// Linux XP2 RVA 0x22157c0
void ResourceIndustry::SetResourceEffectTExt(const char* resourceEffectTExt) {
    if (resourceEffectTExt) m_ResourceEffectTExt = resourceEffectTExt;
    else m_ResourceEffectTExt.reset();
}

// Linux XP2 RVA 0x2215820
void ResourceIndustry::SetResourceType(const char* resourceType) {
    m_ResourceType = resourceType ? resourceType : "";
    m_ResourceTypeHash = resourceType ? c6::initialization::MakeHash(resourceType) : 0;
}

// XP2 pending 0x226c420
void ResourceIndustry::Construct() {
    /* XP2 assembly
    0x226c420: push   r15
    0x226c422: push   r14
    0x226c424: push   r12
    0x226c426: push   rbx
    0x226c427: push   rax
    0x226c428: mov    rbx,rdi
    0x226c42b: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x226c430: mov    rax,QWORD PTR [rip+0x18b40a1]        # 3b204d8 <vtable for GameCore::Definition::ResourceIndustry+0xf93b0>
    0x226c437: add    rax,0x10
    0x226c43b: mov    QWORD PTR [rbx],rax
    0x226c43e: lea    r14,[rbx+0x20]
    0x226c442: mov    rdi,r14
    0x226c445: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226c44a: lea    r12,[rbx+0x28]
    0x226c44e: mov    rdi,r12
    0x226c451: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x226c456: lea    rdi,[rbx+0x38]
    0x226c45a: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x226c45f: add    rsp,0x8
    0x226c463: pop    rbx
    0x226c464: pop    r12
    0x226c466: pop    r14
    0x226c468: pop    r15
    0x226c46a: ret
    0x226c46b: mov    r15,rax
    0x226c46e: mov    rdi,r12
    0x226c471: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x226c476: jmp    226c47b
    0x226c478: mov    r15,rax
    0x226c47b: mov    rdi,r14
    0x226c47e: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x226c483: jmp    226c488
    0x226c485: mov    r15,rax
    0x226c488: mov    rdi,rbx
    0x226c48b: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x226c490: mov    rdi,r15
    0x226c493: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x226c420);
}

// XP2 pending 0x227fd20
// XP2 pending 0x227fd60
void ResourceIndustry::Destruct() {
    /* XP2 assembly
    0x227fd20: push   rbx
    0x227fd21: mov    rbx,rdi
    0x227fd24: mov    rax,QWORD PTR [rip+0x18a07ad]        # 3b204d8 <vtable for GameCore::Definition::ResourceIndustry+0xf93b0>
    0x227fd2b: add    rax,0x10
    0x227fd2f: mov    QWORD PTR [rbx],rax
    0x227fd32: lea    rdi,[rbx+0x38]
    0x227fd36: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227fd3b: lea    rdi,[rbx+0x28]
    0x227fd3f: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227fd44: lea    rdi,[rbx+0x20]
    0x227fd48: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227fd4d: mov    rdi,rbx
    0x227fd50: pop    rbx
    0x227fd51: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227fd60: push   rbx
    0x227fd61: mov    rbx,rdi
    0x227fd64: call   1f5cb60 <GameCore::Definition::ResourceIndustry::~ResourceIndustry()@plt>
    0x227fd69: mov    rdi,rbx
    0x227fd6c: pop    rbx
    0x227fd6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227fd20);
}

// XP2 pending 0x231e040
void ResourceIndustry::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231e040: push   r14
    0x231e042: push   rbx
    0x231e043: push   rax
    0x231e044: mov    r14,rsi
    0x231e047: mov    rbx,rdi
    0x231e04a: call   1e24140 <GameCore::Definition::ResourceIndustry::GetTypeName() const@plt>
    0x231e04f: mov    rdi,rbx
    0x231e052: mov    rsi,r14
    0x231e055: mov    rdx,rax
    0x231e058: add    rsp,0x8
    0x231e05c: pop    rbx
    0x231e05d: pop    r14
    0x231e05f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231e040);
}

// Linux XP2 RVA 0x231e070
const char* ResourceIndustry::GetTypeName() const {
    return m_ResourceType.c_str();
}

} // namespace GameCore::Definition
