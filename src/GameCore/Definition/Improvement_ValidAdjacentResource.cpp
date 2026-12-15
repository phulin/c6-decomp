#include "GameCore/Definition/Improvement_ValidAdjacentResource.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2200540
void Improvement_ValidAdjacentResource::SetImprovementType(const char* improvementType) {
    m_ImprovementType = improvementType ? improvementType : "";
}

// Linux XP2 RVA 0x2200560
void Improvement_ValidAdjacentResource::SetResourceType(const char* resourceType) {
    m_ResourceType = resourceType ? resourceType : "";
}

// Linux XP2 RVA 0x223c470
Improvement_ValidAdjacentResource::Improvement_ValidAdjacentResource() = default;

// Linux XP2 RVA 0x227d7d0
// Linux XP2 RVA 0x227d800
Improvement_ValidAdjacentResource::~Improvement_ValidAdjacentResource() = default;

// Linux XP2 RVA 0x231cb30
void Improvement_ValidAdjacentResource::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2297870
    [[nodiscard]] std::int32_t Improvement_ValidAdjacentResource::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x223c4d0
    void Improvement_ValidAdjacentResource::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22df9f0
    void Improvement_ValidAdjacentResource::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2298c80
    void Improvement_ValidAdjacentResource::SetImprovementReference(const Improvement* improvementReference) { m_ImprovementReference = improvementReference; }

    // Linux XP2 RVA 0x2298cb0
    void Improvement_ValidAdjacentResource::SetResourceReference(const Resource* resourceReference) { m_ResourceReference = resourceReference; }

    // Linux XP2 RVA 0x2a3e430
    [[nodiscard]] std::uint32_t Improvement_ValidAdjacentResource::GetCollectionIndex() const { return m_CollectionIndex; }

}
