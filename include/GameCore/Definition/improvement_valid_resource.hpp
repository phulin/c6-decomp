#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class Improvement_ValidResource : public IProperties {
public:
    std::string m_ImprovementType{};
    std::string m_ResourceType{};

    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};

    // Linux XP2 RVA 0x2298320
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x223cee0
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22e05f0
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x223cef0
    void SetIsMustRemoveFeature(bool mustRemoveFeature) { m_MustRemoveFeature = mustRemoveFeature; }
    // Linux XP2 RVA 0x2298e90
    void SetImprovementReference(const Improvement* improvementReference) { m_ImprovementReference = improvementReference; }
    // Linux XP2 RVA 0x2298ec0
    void SetResourceReference(const Resource* resourceReference) { m_ResourceReference = resourceReference; }

    bool m_MustRemoveFeature{};
    const Improvement* m_ImprovementReference{};
    const Resource* m_ResourceReference{};

    // Linux XP2 RVA 0x2194ca0
    [[nodiscard]] const Improvement* GetImprovementReference() const { return m_ImprovementReference; }
    // Linux XP2 RVA 0x21d5f50
    [[nodiscard]] const Resource* GetResourceReference() const { return m_ResourceReference; }
    // Linux XP2 RVA 0x21d5f60
    [[nodiscard]] bool IsMustRemoveFeature() const { return m_MustRemoveFeature; }

    void SetImprovementType(const char * improvementType);
    void SetResourceType(const char * resourceType);
    // XP2 declaration 0x223ce80
    static void Construct();
    // XP2 declaration 0x227d920
    // XP2 declaration 0x227d950
    void Destruct();
    // XP2 declaration 0x231cb70
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
