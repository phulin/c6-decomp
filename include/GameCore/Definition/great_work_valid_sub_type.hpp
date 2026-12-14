#pragma once

#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class GreatWork_ValidSubType : public IProperties {
public:
    std::uint32_t m_GreatWorkObjectTypeHash{};
    std::uint32_t m_GreatWorkSlotTypeHash{};

    // Linux XP2 RVA 0x297abe0
    [[nodiscard]] std::uint32_t GetGreatWorkObjectTypeHash() const { return m_GreatWorkObjectTypeHash; }
    // Linux XP2 RVA 0x297abd0
    [[nodiscard]] std::uint32_t GetGreatWorkSlotTypeHash() const { return m_GreatWorkSlotTypeHash; }

};
}
