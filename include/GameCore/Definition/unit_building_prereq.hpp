#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Unit_BuildingPrereq : public IProperties {
public:
    const Building* m_PrereqBuildingReference{};

    // Linux XP2 RVA 0x2869280
    [[nodiscard]] const Building* GetPrereqBuildingReference() const { return m_PrereqBuildingReference; }

    std::int32_t m_NumSupported{};

    // Linux XP2 RVA 0x2869270
    [[nodiscard]] std::int32_t GetNumSupported() const { return m_NumSupported; }

};
}
