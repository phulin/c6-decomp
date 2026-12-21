#include "String/BasicT.inl"
#include "GameCore/Definition/Improvement_ValidAdjacentResource.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Resource.hpp"

// Linux XP2 RVA 0x223c4d0
void GameCore::Definition::Improvement_ValidAdjacentResource::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2297870
int32 GameCore::Definition::Improvement_ValidAdjacentResource::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22df9f0
void GameCore::Definition::Improvement_ValidAdjacentResource::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x2a3e430
uint32 GameCore::Definition::Improvement_ValidAdjacentResource::GetCollectionIndex() const {
    return m_CollectionIndex;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x2200540
void Improvement_ValidAdjacentResource::SetImprovementType(const char * improvementType) {
    if (improvementType) {
        m_ImprovementType = improvementType;
    } else {
        m_ImprovementType.Empty();
    }
}

// Linux XP2 RVA 0x2200560
void Improvement_ValidAdjacentResource::SetResourceType(const char * resourceType) {
    if (resourceType) {
        m_ResourceType = resourceType;
    } else {
        m_ResourceType.Empty();
    }
}

// Linux XP2 RVA 0x2298c80
void Improvement_ValidAdjacentResource::SetImprovementReference(const GameCore::Definition::Improvement * improvementReference) { m_ImprovementReference = improvementReference; }

// Linux XP2 RVA 0x2298cb0
void Improvement_ValidAdjacentResource::SetResourceReference(const GameCore::Definition::Resource * resourceReference) { m_ResourceReference = resourceReference; }

// Linux XP2 RVA 0x231cb30
void Improvement_ValidAdjacentResource::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x223c470
Improvement_ValidAdjacentResource::Improvement_ValidAdjacentResource() = default;

// Linux XP2 RVA 0x227d7d0
// Linux XP2 RVA 0x227d800
Improvement_ValidAdjacentResource::~Improvement_ValidAdjacentResource() = default;

} // namespace GameCore::Definition
