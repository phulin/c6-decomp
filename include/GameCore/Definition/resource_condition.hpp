#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class Resource_Condition : public IProperties {
public:
    std::string m_ResourceType{};

    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    const Resource* m_ResourceReference{};

    // Linux XP2 RVA 0x2320480
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x226c4f0
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22fd4c0
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x22fd9f0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_ResourceTypeHash; }
    // Linux XP2 RVA 0x226c500
    void SetIsUnlocksFromEffect(bool unlocksFromEffect) { m_UnlocksFromEffect = unlocksFromEffect; }
    // Linux XP2 RVA 0x23204a0
    void SetResourceReference(const Resource* resourceReference) { m_ResourceReference = resourceReference; }

    bool m_UnlocksFromEffect{};

    // Linux XP2 RVA 0x2b74850
    [[nodiscard]] bool IsUnlocksFromEffect() const { return m_UnlocksFromEffect; }

    std::uint32_t m_ResourceTypeHash{};

    // Linux XP2 RVA 0x2b74840
    [[nodiscard]] std::uint32_t GetResourceTypeHash() const { return m_ResourceTypeHash; }

    void SetResourceType(const char * resourceType);
    // XP2 declaration 0x226c4b0
    static void Construct();
    // XP2 declaration 0x227fd80
    // XP2 declaration 0x227fdb0
    void Destruct();
    // XP2 declaration 0x231ddd0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
};
}
