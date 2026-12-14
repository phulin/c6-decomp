#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class Improvement_YieldChange : public IProperties {
public:
    std::string m_ImprovementType{};
    std::string m_YieldType{};

    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    const Improvement* m_ImprovementReference{};

    // Linux XP2 RVA 0x22986d0
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x223d690
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22e1420
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x223d6a0
    void SetYieldChange(std::int32_t yieldChange) { m_YieldChange = yieldChange; }
    // Linux XP2 RVA 0x2299000
    void SetImprovementReference(const Improvement* improvementReference) { m_ImprovementReference = improvementReference; }
    // Linux XP2 RVA 0x2299030
    void SetYieldReference(const Yield* yieldReference) { m_YieldReference = yieldReference; }

    const Yield* m_YieldReference{};

    // Linux XP2 RVA 0x21d5db0
    [[nodiscard]] const Yield* GetYieldReference() const { return m_YieldReference; }

    std::int32_t m_YieldChange{};

    // Linux XP2 RVA 0x21d5da0
    [[nodiscard]] std::int32_t GetYieldChange() const { return m_YieldChange; }

    void SetImprovementType(const char * improvementType);
    void SetYieldType(const char * yieldType);
    // XP2 declaration 0x223d630
    static void Construct();
    // XP2 declaration 0x227da20
    // XP2 declaration 0x227da50
    void Destruct();
    // XP2 declaration 0x231cbf0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
