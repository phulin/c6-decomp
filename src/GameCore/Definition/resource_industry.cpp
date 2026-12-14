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

// Linux XP2 RVA 0x226c420
ResourceIndustry::ResourceIndustry() = default;

// Linux XP2 RVA 0x227fd20
// Linux XP2 RVA 0x227fd60
ResourceIndustry::~ResourceIndustry() = default;

// Linux XP2 RVA 0x231e040
void ResourceIndustry::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231e070
const char* ResourceIndustry::GetTypeName() const {
    return m_ResourceType.c_str();
}

} // namespace GameCore::Definition
