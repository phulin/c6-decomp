#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Project_MODE : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};

    // Linux XP2 RVA 0x2243580
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22f1f60
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    std::uint32_t m_ProjectTypeHash{};
    std::uint32_t m_ResourceTypeHash{};

    // Linux XP2 RVA 0x285fe30
    [[nodiscard]] std::uint32_t GetResourceTypeHash() const { return m_ResourceTypeHash; }
    // Linux XP2 RVA 0x22f2490
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_ProjectTypeHash; }

    // XP2 declaration 0x2206b60
    void SetPrereqImprovement(const char * prereqImprovement);
    // XP2 declaration 0x2206be0
    void SetProjectType(const char * projectType);
    // XP2 declaration 0x2206c20
    void SetResourceType(const char * resourceType);
    // XP2 declaration 0x2243500
    static void Construct();
    // XP2 declaration 0x227ed50
    // XP2 declaration 0x227ed90
    void Destruct();
    // XP2 declaration 0x231d5d0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231d600
    const char * GetTypeName() const;
};
}
