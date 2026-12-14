#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class RandomAgenda_XP2 : public IProperties {
public:
    bool m_RequiresReligion{};

    // Linux XP2 RVA 0x29fbbf0
    [[nodiscard]] bool IsRequiresReligion() const { return m_RequiresReligion; }

    std::uint32_t m_AgendaTypeHash{};

    // Linux XP2 RVA 0x22f6ed0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_AgendaTypeHash; }

};
}
