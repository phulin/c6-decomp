#pragma once

#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Improvement_YieldsOutsideTerritory : public IProperties {
public:
    std::uint32_t m_ImprovementTypeHash{};

    // Linux XP2 RVA 0x289c440
    [[nodiscard]] std::uint32_t GetImprovementTypeHash() const { return m_ImprovementTypeHash; }

};
}
