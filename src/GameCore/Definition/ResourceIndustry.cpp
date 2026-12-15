#include "GameCore/Definition/ResourceIndustry.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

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
    m_ResourceTypeHash = resourceType ? GameCore::Utilities::MakeHash(resourceType) : 0;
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


namespace GameCore::Definition {

    // Linux XP2 RVA 0x226c4a0
    void ResourceIndustry::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x2300240
    void ResourceIndustry::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2d987a0
    [[nodiscard]] const char* ResourceIndustry::GetResourceEffectTExt() const { return m_ResourceEffectTExt ? m_ResourceEffectTExt->c_str() : nullptr; }

    // Linux XP2 RVA 0x2300770
    [[nodiscard]] std::uint32_t ResourceIndustry::GetTypeHash() const { return m_ResourceTypeHash; }

}
