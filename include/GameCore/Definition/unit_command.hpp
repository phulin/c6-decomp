#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class UnitCommand : public IProperties {
public:
    std::optional<std::string> m_Help{};
    bool m_HoldCycling{};
    const Civic* m_PrereqCivicReference{};
    const Technology* m_PrereqTechReference{};

    // Linux XP2 RVA 0x2d7e910
    [[nodiscard]] const char* GetHelp() const { return m_Help ? m_Help->c_str() : nullptr; }
    // Linux XP2 RVA 0x2baa450
    [[nodiscard]] const Civic* GetPrereqCivicReference() const { return m_PrereqCivicReference; }
    // Linux XP2 RVA 0x2baa460
    [[nodiscard]] const Technology* GetPrereqTechReference() const { return m_PrereqTechReference; }
    // Linux XP2 RVA 0x2d8bed0
    [[nodiscard]] bool IsHoldCycling() const { return m_HoldCycling; }

    std::uint32_t m_CommandTypeHash{};
    std::int32_t m_MaxEra{};

    // Linux XP2 RVA 0x2d92740
    [[nodiscard]] std::int32_t GetMaxEra() const { return m_MaxEra; }
    // Linux XP2 RVA 0x2313bd0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_CommandTypeHash; }

};
}
