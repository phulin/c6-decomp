#pragma once

#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Building_TourismBomb_XP2 : public IProperties {
public:
    std::uint32_t m_BuildingTypeHash{};
    std::int32_t m_TourismBombValue{};

    // Linux XP2 RVA 0x2bf3c50
    [[nodiscard]] std::int32_t GetTourismBombValue() const { return m_TourismBombValue; }
    // Linux XP2 RVA 0x22b2620
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_BuildingTypeHash; }

};
}
