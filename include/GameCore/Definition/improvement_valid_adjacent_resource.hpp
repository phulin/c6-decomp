#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class Improvement_ValidAdjacentResource : public IProperties {
public:
    std::string m_ImprovementType{};
    std::string m_ResourceType{};

    std::int32_t m_DatabaseRowId{};
    const Improvement* m_ImprovementReference{};
    const Resource* m_ResourceReference{};

    // Linux XP2 RVA 0x2297870
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x223c4d0
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22df9f0
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x2298c80
    void SetImprovementReference(const Improvement* improvementReference) { m_ImprovementReference = improvementReference; }
    // Linux XP2 RVA 0x2298cb0
    void SetResourceReference(const Resource* resourceReference) { m_ResourceReference = resourceReference; }

    std::uint32_t m_CollectionIndex{};

    // Linux XP2 RVA 0x2a3e430
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }

    void SetImprovementType(const char * improvementType);
    void SetResourceType(const char * resourceType);
    // XP2 declaration 0x223c470
    static void Construct();
    // XP2 declaration 0x227d7d0
    // XP2 declaration 0x227d800
    void Destruct();
    // XP2 declaration 0x231cb30
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
