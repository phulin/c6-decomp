#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class GreatWork_YieldChange : public IProperties {
public:
    std::string m_GreatWorkType{};
    std::string m_YieldType{};

    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};

    // Linux XP2 RVA 0x22965a0
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x22396a0
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22da3b0
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x22396b0
    void SetYieldChange(std::int32_t yieldChange) { m_YieldChange = yieldChange; }
    // Linux XP2 RVA 0x2296a30
    void SetYieldReference(const Yield* yieldReference) { m_YieldReference = yieldReference; }

    const Yield* m_YieldReference{};

    // Linux XP2 RVA 0x2059300
    [[nodiscard]] const Yield* GetYieldReference() const { return m_YieldReference; }

    std::int32_t m_YieldChange{};

    // Linux XP2 RVA 0x20592f0
    [[nodiscard]] std::int32_t GetYieldChange() const { return m_YieldChange; }

    void SetGreatWorkType(const char * greatWorkType);
    void SetYieldType(const char * yieldType);
    // XP2 declaration 0x2239640
    static void Construct();
    // XP2 declaration 0x227d090
    // XP2 declaration 0x227d0c0
    void Destruct();
    // XP2 declaration 0x231c850
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
