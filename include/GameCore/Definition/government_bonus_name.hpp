#pragma once

#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class GovernmentBonusName : public IProperties {
public:
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_GovernmentBonusTypeHash{};

    // Linux XP2 RVA 0x295c9c0
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x22d2d30
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_GovernmentBonusTypeHash; }

};
}
