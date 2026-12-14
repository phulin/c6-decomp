#pragma once

#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class TargetType : public IProperties {
public:
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_TargetTypeHash{};

    // Linux XP2 RVA 0x2169a20
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x2169c40
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_TargetTypeHash; }

};
}
