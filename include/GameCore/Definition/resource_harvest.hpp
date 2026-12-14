#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Resource_Harvest : public IProperties {
public:
    const Technology* m_PrereqTechReference{};

    // Linux XP2 RVA 0x26d1530
    [[nodiscard]] const Technology* GetPrereqTechReference() const { return m_PrereqTechReference; }

    std::uint32_t m_YieldTypeHash{};
    std::int32_t m_Amount{};

    // Linux XP2 RVA 0x21d6800
    [[nodiscard]] std::int32_t GetAmount() const { return m_Amount; }
    // Linux XP2 RVA 0x2bcd370
    [[nodiscard]] std::uint32_t GetYieldTypeHash() const { return m_YieldTypeHash; }

};
}
