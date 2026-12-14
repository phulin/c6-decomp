#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Building_GreatPersonPoint : public IProperties {
public:
    const Building* m_BuildingReference{};
    const GreatPersonClass* m_GreatPersonClassReference{};

    // Linux XP2 RVA 0x2b146a0
    [[nodiscard]] const Building* GetBuildingReference() const { return m_BuildingReference; }
    // Linux XP2 RVA 0x21d52a0
    [[nodiscard]] const GreatPersonClass* GetGreatPersonClassReference() const { return m_GreatPersonClassReference; }

    std::int32_t m_PointsPerTurn{};

    // Linux XP2 RVA 0x21d52b0
    [[nodiscard]] std::int32_t GetPointsPerTurn() const { return m_PointsPerTurn; }

};
}
