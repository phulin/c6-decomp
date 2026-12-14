#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class GameSpeed_Scaling : public IProperties {
public:
    DefinitionReferenceCollection<GameSpeed_Duration> m_GameSpeedDurationCollection{};

    // Linux XP2 RVA 0x2be59d0
    [[nodiscard]] const DefinitionReferenceCollection<GameSpeed_Duration>& GetGameSpeedDurationCollection() const { return m_GameSpeedDurationCollection; }

    std::uint32_t m_ScalingTypeHash{};
    std::int32_t m_DefaultCostMultiplier{};

    // Linux XP2 RVA 0x2be5a20
    [[nodiscard]] std::int32_t GetDefaultCostMultiplier() const { return m_DefaultCostMultiplier; }
    // Linux XP2 RVA 0x2be59c0
    [[nodiscard]] std::uint32_t GetScalingTypeHash() const { return m_ScalingTypeHash; }

};
}
