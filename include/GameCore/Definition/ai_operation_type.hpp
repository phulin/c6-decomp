#pragma once

#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class AiOperationType : public IProperties {
public:
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_OperationTypeHash{};

    // Linux XP2 RVA 0x21143a0
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x20801f0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_OperationTypeHash; }

};
}
