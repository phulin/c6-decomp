#include "GameCore/Definition/ResourceCorporation.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2215540
void ResourceCorporation::SetResourceEffect(const char* resourceEffect) {
    if (resourceEffect) m_ResourceEffect = resourceEffect;
    else m_ResourceEffect.reset();
}

// Linux XP2 RVA 0x22155a0
void ResourceCorporation::SetResourceEffectTExt(const char* resourceEffectTExt) {
    if (resourceEffectTExt) m_ResourceEffectTExt = resourceEffectTExt;
    else m_ResourceEffectTExt.reset();
}

// Linux XP2 RVA 0x2215600
void ResourceCorporation::SetResourceType(const char* resourceType) {
    m_ResourceType = resourceType ? resourceType : "";
    m_ResourceTypeHash = resourceType ? c6::initialization::MakeHash(resourceType) : 0;
}

// Linux XP2 RVA 0x226c390
ResourceCorporation::ResourceCorporation() = default;

// Linux XP2 RVA 0x227fcc0
// Linux XP2 RVA 0x227fd00
ResourceCorporation::~ResourceCorporation() = default;

// XP2 pending 0x231dfe0
void ResourceCorporation::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231dfe0: push   r14
    0x231dfe2: push   rbx
    0x231dfe3: push   rax
    0x231dfe4: mov    r14,rsi
    0x231dfe7: mov    rbx,rdi
    0x231dfea: call   1f764f0 <GameCore::Definition::ResourceCorporation::GetTypeName() const@plt>
    0x231dfef: mov    rdi,rbx
    0x231dff2: mov    rsi,r14
    0x231dff5: mov    rdx,rax
    0x231dff8: add    rsp,0x8
    0x231dffc: pop    rbx
    0x231dffd: pop    r14
    0x231dfff: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    xp2::unimplemented(0x231dfe0);
}

// Linux XP2 RVA 0x231e010
const char* ResourceCorporation::GetTypeName() const {
    return m_ResourceType.c_str();
}

// Linux XP2 RVA 0x2d98840
const char* ResourceCorporation::GetResourceEffectTExt() const {
    return m_ResourceEffectTExt ? m_ResourceEffectTExt->c_str() : nullptr;
}

} // namespace GameCore::Definition
