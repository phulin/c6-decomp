#pragma once

#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Improvement_ValidAdjacentResource : public IProperties {
public:
    std::uint32_t m_CollectionIndex{};

    // Linux XP2 RVA 0x2a3e430
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }

};
}
