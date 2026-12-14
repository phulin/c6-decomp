#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class BarbarianTribe_ExtraUnit : public IProperties {
public:
    std::string m_UnitType{};

    // Linux XP2 RVA 0x28298d0
    [[nodiscard]] const char* GetUnitType() const { return m_UnitType.c_str(); }

    std::uint32_t m_TribeTypeHash{};
    std::int32_t m_Number{};

    // Linux XP2 RVA 0x28298e0
    [[nodiscard]] std::int32_t GetNumber() const { return m_Number; }
    // Linux XP2 RVA 0x28298b0
    [[nodiscard]] std::uint32_t GetTribeTypeHash() const { return m_TribeTypeHash; }

};
}
