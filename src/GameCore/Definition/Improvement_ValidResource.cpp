#include "GameCore/Definition/Improvement_ValidResource.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2200b40
void Improvement_ValidResource::SetImprovementType(const char* improvementType) {
    m_ImprovementType = improvementType ? improvementType : "";
}

// Linux XP2 RVA 0x2200b60
void Improvement_ValidResource::SetResourceType(const char* resourceType) {
    m_ResourceType = resourceType ? resourceType : "";
}

// Linux XP2 RVA 0x223ce80
Improvement_ValidResource::Improvement_ValidResource() = default;

// Linux XP2 RVA 0x227d920
// Linux XP2 RVA 0x227d950
Improvement_ValidResource::~Improvement_ValidResource() = default;

// Linux XP2 RVA 0x231cb70
void Improvement_ValidResource::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2298320
    [[nodiscard]] std::int32_t Improvement_ValidResource::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x223cee0
    void Improvement_ValidResource::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22e05f0
    void Improvement_ValidResource::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x223cef0
    void Improvement_ValidResource::SetIsMustRemoveFeature(bool mustRemoveFeature) { m_MustRemoveFeature = mustRemoveFeature; }

    // Linux XP2 RVA 0x2298e90
    void Improvement_ValidResource::SetImprovementReference(const Improvement* improvementReference) { m_ImprovementReference = improvementReference; }

    // Linux XP2 RVA 0x2298ec0
    void Improvement_ValidResource::SetResourceReference(const Resource* resourceReference) { m_ResourceReference = resourceReference; }

    // Linux XP2 RVA 0x2194ca0
    [[nodiscard]] const Improvement* Improvement_ValidResource::GetImprovementReference() const { return m_ImprovementReference; }

    // Linux XP2 RVA 0x21d5f50
    [[nodiscard]] const Resource* Improvement_ValidResource::GetResourceReference() const { return m_ResourceReference; }

    // Linux XP2 RVA 0x21d5f60
    [[nodiscard]] bool Improvement_ValidResource::IsMustRemoveFeature() const { return m_MustRemoveFeature; }

}
