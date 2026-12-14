#pragma once

#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Government_XP2 : public IProperties {
public:
    std::uint32_t m_GovernmentTypeHash{};
    std::int32_t m_Favor{};

    // Linux XP2 RVA 0x21d5bf0
    [[nodiscard]] std::int32_t GetFavor() const { return m_Favor; }
    // Linux XP2 RVA 0x21d6fc0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_GovernmentTypeHash; }

};
}
