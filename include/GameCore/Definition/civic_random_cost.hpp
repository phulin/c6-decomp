#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class CivicRandomCost : public IProperties {
public:
    std::string m_CivicType{};

    // Linux XP2 RVA 0x21ef720
    void SetCivicType(const char* value) {
        m_CivicType = value ? value : "";
    }
    // Linux XP2 RVA 0x2229780
    CivicRandomCost() = default;

    const Civic* m_CivicReference{};

    // Linux XP2 RVA 0x297acc0
    [[nodiscard]] const Civic* GetCivicReference() const { return m_CivicReference; }

    std::int32_t m_DatabaseRowId{};
    std::int32_t m_Cost{};

    // Linux XP2 RVA 0x297ace0
    [[nodiscard]] std::int32_t GetCost() const { return m_Cost; }
    // Linux XP2 RVA 0x22297d0
    void SetCost(std::int32_t value) { m_Cost = value; }
    // Linux XP2 RVA 0x22297c0
    void SetDatabaseRowId(std::int32_t value) { m_DatabaseRowId = value; }

public:
    // XP2 declaration 0x2279c80
    // XP2 declaration 0x2279cb0
    void Destruct();
    // XP2 declaration 0x22896a0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x22896c0
    void SetCivicReference(const GameCore::Definition::Civic * civicReference);
    // XP2 declaration 0x22b71e0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231b320
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
