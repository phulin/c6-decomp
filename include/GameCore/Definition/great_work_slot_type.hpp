#pragma once

#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class GreatWorkSlotType : public IProperties {
public:
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_GreatWorkSlotTypeHash{};

    // Linux XP2 RVA 0x205ae00
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x22db710
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_GreatWorkSlotTypeHash; }

};
}
