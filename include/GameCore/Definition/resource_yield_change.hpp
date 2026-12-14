#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class Resource_YieldChange : public IProperties {
public:
    std::string m_ResourceType{};
    std::string m_YieldType{};

    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};

    // Linux XP2 RVA 0x2320190
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x226cff0
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22ff6f0
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x226d000
    void SetYieldChange(std::int32_t yieldChange) { m_YieldChange = yieldChange; }
    // Linux XP2 RVA 0x23205d0
    void SetYieldReference(const Yield* yieldReference) { m_YieldReference = yieldReference; }

    const Yield* m_YieldReference{};

    // Linux XP2 RVA 0x21d6860
    [[nodiscard]] const Yield* GetYieldReference() const { return m_YieldReference; }

    std::int32_t m_YieldChange{};

    // Linux XP2 RVA 0x21d6850
    [[nodiscard]] std::int32_t GetYieldChange() const { return m_YieldChange; }

    void SetResourceType(const char * resourceType);
    void SetYieldType(const char * yieldType);
    // XP2 declaration 0x226cf90
    static void Construct();
    // XP2 declaration 0x227ff80
    // XP2 declaration 0x227ffb0
    void Destruct();
    // XP2 declaration 0x231dfb0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
