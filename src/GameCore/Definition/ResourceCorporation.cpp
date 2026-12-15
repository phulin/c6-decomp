#include "GameCore/Definition/ResourceCorporation.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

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
    m_ResourceTypeHash = resourceType ? GameCore::Utilities::MakeHash(resourceType) : 0;
}

// Linux XP2 RVA 0x226c390
ResourceCorporation::ResourceCorporation() = default;

// Linux XP2 RVA 0x227fcc0
// Linux XP2 RVA 0x227fd00
ResourceCorporation::~ResourceCorporation() = default;

// Linux XP2 RVA 0x231dfe0
void ResourceCorporation::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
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


namespace GameCore::Definition {

    // Linux XP2 RVA 0x226c410
    void ResourceCorporation::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22ffa10
    void ResourceCorporation::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x22fff40
    [[nodiscard]] std::uint32_t ResourceCorporation::GetTypeHash() const { return m_ResourceTypeHash; }

}
