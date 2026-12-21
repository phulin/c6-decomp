#include "String/BasicT.inl"
#include "GameCore/Definition/Improvement_ValidResource.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Resource.hpp"

// Linux XP2 RVA 0x21d5f60
bool GameCore::Definition::Improvement_ValidResource::IsMustRemoveFeature() const {
    return m_MustRemoveFeature;
}

// Linux XP2 RVA 0x223cee0
void GameCore::Definition::Improvement_ValidResource::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x223cef0
void GameCore::Definition::Improvement_ValidResource::SetIsMustRemoveFeature(bool mustRemoveFeature) {
    this->m_MustRemoveFeature = mustRemoveFeature;
}

// Linux XP2 RVA 0x2298320
int32 GameCore::Definition::Improvement_ValidResource::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22e05f0
void GameCore::Definition::Improvement_ValidResource::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x2194ca0
const GameCore::Definition::Improvement * Improvement_ValidResource::GetImprovementReference() const { return m_ImprovementReference; }

// Linux XP2 RVA 0x21d5f50
const GameCore::Definition::Resource * Improvement_ValidResource::GetResourceReference() const { return m_ResourceReference; }

// Linux XP2 RVA 0x2200b40
void Improvement_ValidResource::SetImprovementType(const char * improvementType) {
    if (improvementType) {
        m_ImprovementType = improvementType;
    } else {
        m_ImprovementType.Empty();
    }
}

// Linux XP2 RVA 0x2200b60
void Improvement_ValidResource::SetResourceType(const char * resourceType) {
    if (resourceType) {
        m_ResourceType = resourceType;
    } else {
        m_ResourceType.Empty();
    }
}

// Linux XP2 RVA 0x2298e90
void Improvement_ValidResource::SetImprovementReference(const GameCore::Definition::Improvement * improvementReference) { m_ImprovementReference = improvementReference; }

// Linux XP2 RVA 0x2298ec0
void Improvement_ValidResource::SetResourceReference(const GameCore::Definition::Resource * resourceReference) { m_ResourceReference = resourceReference; }

// Linux XP2 RVA 0x231cb70
void Improvement_ValidResource::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x223ce80
Improvement_ValidResource::Improvement_ValidResource() = default;

// Linux XP2 RVA 0x227d920
// Linux XP2 RVA 0x227d950
Improvement_ValidResource::~Improvement_ValidResource() = default;

} // namespace GameCore::Definition
