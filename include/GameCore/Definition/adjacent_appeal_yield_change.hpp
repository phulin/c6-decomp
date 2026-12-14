#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Adjacent_AppealYieldChange : public IProperties {
public:
    bool m_Unimproved{};
    const Yield* m_YieldReference{};

    // Linux XP2 RVA 0x2bf6b10
    [[nodiscard]] const Yield* GetYieldReference() const { return m_YieldReference; }
    // Linux XP2 RVA 0x2bf6b20
    [[nodiscard]] bool IsUnimproved() const { return m_Unimproved; }

    std::uint32_t m_BuildingTypeHash{};
    std::int32_t m_MaximumValue{};
    std::int32_t m_MinimumValue{};
    std::int32_t m_YieldChange{};

    // Linux XP2 RVA 0x2bf6b30
    [[nodiscard]] std::uint32_t GetBuildingTypeHash() const { return m_BuildingTypeHash; }
    // Linux XP2 RVA 0x2bf6b50
    [[nodiscard]] std::int32_t GetMaximumValue() const { return m_MaximumValue; }
    // Linux XP2 RVA 0x2bf6b40
    [[nodiscard]] std::int32_t GetMinimumValue() const { return m_MinimumValue; }
    // Linux XP2 RVA 0x2bf6b60
    [[nodiscard]] std::int32_t GetYieldChange() const { return m_YieldChange; }

};
}
