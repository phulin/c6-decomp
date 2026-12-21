#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/ResourceCorporation.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x226c410
void GameCore::Definition::ResourceCorporation::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x22ffa10
void GameCore::Definition::ResourceCorporation::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x22fff40
uint32 GameCore::Definition::ResourceCorporation::GetTypeHash() const {
    return m_ResourceTypeHash;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x2215540
void ResourceCorporation::SetResourceEffect(const char * resourceEffect) {
    if (resourceEffect) m_ResourceEffect = resourceEffect;
    else m_ResourceEffect.Clear();
}

// Linux XP2 RVA 0x22155a0
void ResourceCorporation::SetResourceEffectTExt(const char * resourceEffectTExt) {
    if (resourceEffectTExt) m_ResourceEffectTExt = resourceEffectTExt;
    else m_ResourceEffectTExt.Clear();
}

// Linux XP2 RVA 0x2215600
void ResourceCorporation::SetResourceType(const char * resourceType) {
    if (resourceType) {
        m_ResourceType = resourceType;
        m_ResourceTypeHash = GameCore::Utilities::MakeHash(resourceType);
    } else {
        m_ResourceType.Empty();
        m_ResourceTypeHash = 0;
    }
}

// Linux XP2 RVA 0x231dfe0
void ResourceCorporation::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231e010
const char * ResourceCorporation::GetTypeName() const {
    return m_ResourceType.c_str();
}

// Linux XP2 RVA 0x2d98840
const char * ResourceCorporation::GetResourceEffectTExt() const {
    return m_ResourceEffectTExt.IsValid() ? m_ResourceEffectTExt.Get().c_str() : nullptr;
}

// Linux XP2 RVA 0x226c390
ResourceCorporation::ResourceCorporation() = default;

// Linux XP2 RVA 0x227fcc0
// Linux XP2 RVA 0x227fd00
ResourceCorporation::~ResourceCorporation() = default;

} // namespace GameCore::Definition
