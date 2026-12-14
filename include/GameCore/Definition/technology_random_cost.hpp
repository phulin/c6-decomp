#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class TechnologyRandomCost : public IProperties {
public:
    std::uint32_t m_CollectionIndex{};

    // Linux XP2 RVA 0x23227f0
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x230b190
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x2322810
    void SetTechnologyReference(const Technology* technologyReference) { m_TechnologyReference = technologyReference; }

    std::string m_TechnologyType{};

    // Linux XP2 RVA 0x22199e0
    void SetTechnologyType(const char* value) {
        m_TechnologyType = value ? value : "";
    }
    // Linux XP2 RVA 0x2271d10
    TechnologyRandomCost() = default;

    const Technology* m_TechnologyReference{};

    // Linux XP2 RVA 0x2a2e550
    [[nodiscard]] const Technology* GetTechnologyReference() const { return m_TechnologyReference; }

    std::int32_t m_DatabaseRowId{};
    std::int32_t m_Cost{};

    // Linux XP2 RVA 0x2a2e570
    [[nodiscard]] std::int32_t GetCost() const { return m_Cost; }
    // Linux XP2 RVA 0x2271d60
    void SetCost(std::int32_t value) { m_Cost = value; }
    // Linux XP2 RVA 0x2271d50
    void SetDatabaseRowId(std::int32_t value) { m_DatabaseRowId = value; }

    // XP2 declaration 0x2280c30
    // XP2 declaration 0x2280c60
    void Destruct();
    // XP2 declaration 0x231e950
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
