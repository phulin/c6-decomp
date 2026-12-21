#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/ResourceIndustry.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x226c4a0
void GameCore::Definition::ResourceIndustry::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2300240
void GameCore::Definition::ResourceIndustry::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x2300770
uint32 GameCore::Definition::ResourceIndustry::GetTypeHash() const {
    return m_ResourceTypeHash;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x2215760
void ResourceIndustry::SetResourceEffect(const char * resourceEffect) {
    if (resourceEffect) m_ResourceEffect = resourceEffect;
    else m_ResourceEffect.Clear();
}

// Linux XP2 RVA 0x22157c0
void ResourceIndustry::SetResourceEffectTExt(const char * resourceEffectTExt) {
    if (resourceEffectTExt) m_ResourceEffectTExt = resourceEffectTExt;
    else m_ResourceEffectTExt.Clear();
}

// Linux XP2 RVA 0x2215820
void ResourceIndustry::SetResourceType(const char * resourceType) {
    if (resourceType) {
        m_ResourceType = resourceType;
        m_ResourceTypeHash = GameCore::Utilities::MakeHash(resourceType);
    } else {
        m_ResourceType.Empty();
        m_ResourceTypeHash = 0;
    }
}

// Linux XP2 RVA 0x231e040
void ResourceIndustry::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231e070
const char * ResourceIndustry::GetTypeName() const {
    return m_ResourceType.c_str();
}

// Linux XP2 RVA 0x2d987a0
const char * ResourceIndustry::GetResourceEffectTExt() const { return m_ResourceEffectTExt.IsValid() ? m_ResourceEffectTExt.Get().c_str() : nullptr; }

// Linux XP2 RVA 0x226c420
ResourceIndustry::ResourceIndustry() = default;

// Linux XP2 RVA 0x227fd20
// Linux XP2 RVA 0x227fd60
ResourceIndustry::~ResourceIndustry() = default;

} // namespace GameCore::Definition
