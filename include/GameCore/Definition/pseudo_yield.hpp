#pragma once

#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class PseudoYield : public IProperties {
public:
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_PseudoYieldTypeHash{};

    // Linux XP2 RVA 0x1fe4ca0
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x1ff8340
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_PseudoYieldTypeHash; }

};
}
