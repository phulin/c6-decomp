#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Building_YieldChangeBonusWithPower : public IProperties {
public:
    const Yield* m_YieldReference{};

    // Linux XP2 RVA 0x289c320
    [[nodiscard]] const Yield* GetYieldReference() const { return m_YieldReference; }

    std::uint32_t m_BuildingTypeHash{};
    std::int32_t m_YieldChange{};

    // Linux XP2 RVA 0x289c310
    [[nodiscard]] std::uint32_t GetBuildingTypeHash() const { return m_BuildingTypeHash; }
    // Linux XP2 RVA 0x289c330
    [[nodiscard]] std::int32_t GetYieldChange() const { return m_YieldChange; }

};
}
