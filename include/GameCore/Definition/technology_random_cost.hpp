#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class TechnologyRandomCost : public IProperties {
public:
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

public:
    // XP2 declaration 0x2280c30
    // XP2 declaration 0x2280c60
    void Destruct();
    // XP2 declaration 0x230b190
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231e950
    void ResolveProperties(Database::IDatabaseQuery1 * db);
    // XP2 declaration 0x23227f0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2322810
    void SetTechnologyReference(const GameCore::Definition::Technology * technologyReference);
};
}
