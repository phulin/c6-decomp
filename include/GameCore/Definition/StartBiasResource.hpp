#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <string>

namespace GameCore::Definition {

class StartBiasResource : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2217d40
    void SetCivilizationType(const char * civilizationType);
    // XP2 declaration 0x2217d80
    void SetResourceType(const char * resourceType);
    // XP2 declaration 0x226e790
    StartBiasResource();
    // XP2 declaration 0x226e7f0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x226e800
    void SetTier(int32_t tier);
    // XP2 declaration 0x22804a0
    // XP2 declaration 0x22804d0
    virtual ~StartBiasResource();
    // XP2 declaration 0x228a5a0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x23057a0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231e480
    void ResolveProperties(Database::IDatabaseQuery1 * db);
    // XP2 declaration 0x2320ff0
    void SetCivilizationReference(const GameCore::Definition::Civilization * civilizationReference);
    // XP2 declaration 0x2321020
    void SetResourceReference(const GameCore::Definition::Resource * resourceReference);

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
