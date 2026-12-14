#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class BuildingCondition : public IProperties {
public:
    bool m_UnlocksFromEffect{};

    // Linux XP2 RVA 0x2a5d250
    [[nodiscard]] bool IsUnlocksFromEffect() const { return m_UnlocksFromEffect; }

    std::uint32_t m_BuildingTypeHash{};

    // Linux XP2 RVA 0x2a5d240
    [[nodiscard]] std::uint32_t GetBuildingTypeHash() const { return m_BuildingTypeHash; }

};
}
