#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <string>

namespace GameCore::Definition {

class StartBiasResource : public GameCore::Definition::IProperties {
public:
    // Linux XP2 RVA 0x228a5a0
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x226e7f0
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x23057a0
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x226e800
    void SetTier(std::int32_t tier) { m_Tier = tier; }
    // Linux XP2 RVA 0x2320ff0
    void SetCivilizationReference(const Civilization* civilizationReference) { m_CivilizationReference = civilizationReference; }
    // Linux XP2 RVA 0x2321020
    void SetResourceReference(const Resource* resourceReference) { m_ResourceReference = resourceReference; }

    void SetCivilizationType(const char * civilizationType);
    void SetResourceType(const char * resourceType);
    StartBiasResource();
    virtual ~StartBiasResource();
    void ResolveProperties(Database::IDatabaseQuery1 * db);

    [[nodiscard]] const Civilization* civilization_reference() const { return m_CivilizationReference; }
    [[nodiscard]] const Resource* resource_reference() const { return m_ResourceReference; }
private:
    // Offsets refer to Linux XP2. The simulator uses standard library value types.
    std::int32_t m_DatabaseRowId;  // 0x10
    std::uint32_t m_CollectionIndex;  // 0x14
    std::uint32_t m_CivilizationTypeHash;  // 0x18
    std::int32_t m_Tier;  // 0x1c
    std::string m_CivilizationType;  // 0x20
    std::string m_ResourceType;  // 0x28
    const Civilization* m_CivilizationReference;  // 0x30
    const Resource* m_ResourceReference;  // 0x38
};

} // namespace GameCore::Definition
