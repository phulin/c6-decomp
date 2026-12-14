#pragma once

#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class DeforestationLevel : public IProperties {
public:
    std::uint32_t m_CollectionIndex{};
    std::int32_t m_DeforestationPointsPerTurn{};
    std::int32_t m_MaxDeforestationPercent{};

    // Linux XP2 RVA 0x295e420
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x2974510
    [[nodiscard]] std::int32_t GetDeforestationPointsPerTurn() const { return m_DeforestationPointsPerTurn; }
    // Linux XP2 RVA 0x2974500
    [[nodiscard]] std::int32_t GetMaxDeforestationPercent() const { return m_MaxDeforestationPercent; }

};
}
