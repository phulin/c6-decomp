#pragma once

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

};
}
