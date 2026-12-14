#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {

class GreatWork_ImprovementType : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21fdd20
    void SetGreatWorkType(const char * greatWorkType);
    // XP2 declaration 0x21fdd60
    void SetImprovementType(const char * improvementType);
    // XP2 declaration 0x21fdde0
    void SetResourceType(const char * resourceType);
    // XP2 declaration 0x22392d0
    GreatWork_ImprovementType();
    // XP2 declaration 0x2239350
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227cf90
    // XP2 declaration 0x227cfd0
    virtual ~GreatWork_ImprovementType();
    // XP2 declaration 0x22d9070
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x22d95a0
    uint32_t GetTypeHash() const;
    // XP2 declaration 0x231c7a0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231c7d0
    const char * GetTypeName() const;
    // XP2 declaration 0x264cd90
    uint32_t GetResourceTypeHash() const;

private:
    // Offsets refer to Linux XP2. The simulator uses standard library value types.
    std::int32_t m_DatabaseRowId;  // 0x10
    std::uint32_t m_CollectionIndex;  // 0x14
    std::uint32_t m_GreatWorkTypeHash;  // 0x18
    std::uint32_t m_ImprovementTypeHash;  // 0x1c
    std::uint32_t m_ResourceTypeHash;  // 0x20
    std::string m_GreatWorkType;  // 0x28
    std::optional<std::string> m_ImprovementType;  // 0x30
    std::optional<std::string> m_ResourceType;  // 0x40
};

} // namespace GameCore::Definition
