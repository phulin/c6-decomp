#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class AgendaPreferredLeader : public IProperties {
public:
    const RandomAgenda* m_RandomAgendaReference{};

    // Linux XP2 RVA 0x29fbc70
    [[nodiscard]] const RandomAgenda* GetRandomAgendaReference() const { return m_RandomAgendaReference; }

    std::int32_t m_PercentageChance{};

    // Linux XP2 RVA 0x29fbcb0
    [[nodiscard]] std::int32_t GetPercentageChance() const { return m_PercentageChance; }

};
}
