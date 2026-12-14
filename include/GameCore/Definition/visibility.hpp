#pragma once

#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Visibility : public IProperties {
public:
    std::uint32_t m_CollectionIndex{};

    // Linux XP2 RVA 0x29fba50
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }

};
}
