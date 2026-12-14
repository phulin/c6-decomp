#pragma once

#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class AiScoutUse : public IProperties {
public:
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_ScoutUseTypeHash{};

    // Linux XP2 RVA 0x210f9b0
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x2151410
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_ScoutUseTypeHash; }

};
}
