#include "GameCore/Definition/StartBiasResource.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2217d40
void StartBiasResource::SetCivilizationType(const char* civilizationType) {
    m_CivilizationType = civilizationType ? civilizationType : "";
    m_CivilizationTypeHash = civilizationType ? GameCore::Utilities::MakeHash(civilizationType) : 0;
}

// Linux XP2 RVA 0x2217d80
void StartBiasResource::SetResourceType(const char* resourceType) {
    m_ResourceType = resourceType ? resourceType : "";
}

// Linux XP2 RVA 0x226e790
StartBiasResource::StartBiasResource() = default;

// Linux XP2 RVA 0x22804a0
// Linux XP2 RVA 0x22804d0
StartBiasResource::~StartBiasResource() = default;

// Linux XP2 RVA 0x231e480
void StartBiasResource::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x228a5a0
    [[nodiscard]] std::int32_t StartBiasResource::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x226e7f0
    void StartBiasResource::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x23057a0
    void StartBiasResource::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x226e800
    void StartBiasResource::SetTier(std::int32_t tier) { m_Tier = tier; }

    // Linux XP2 RVA 0x2320ff0
    void StartBiasResource::SetCivilizationReference(const Civilization* civilizationReference) { m_CivilizationReference = civilizationReference; }

    // Linux XP2 RVA 0x2321020
    void StartBiasResource::SetResourceReference(const Resource* resourceReference) { m_ResourceReference = resourceReference; }

    [[nodiscard]] const Civilization* StartBiasResource::civilization_reference() const { return m_CivilizationReference; }

    [[nodiscard]] const Resource* StartBiasResource::resource_reference() const { return m_ResourceReference; }

}
