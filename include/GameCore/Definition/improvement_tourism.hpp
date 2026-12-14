#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Improvement_Tourism : public IProperties {
public:
    const Civic* m_PrereqCivicReference{};
    const Technology* m_PrereqTechReference{};

    // Linux XP2 RVA 0x28831d0
    [[nodiscard]] const Civic* GetPrereqCivicReference() const { return m_PrereqCivicReference; }
    // Linux XP2 RVA 0x28831e0
    [[nodiscard]] const Technology* GetPrereqTechReference() const { return m_PrereqTechReference; }

    std::uint32_t m_ImprovementTypeHash{};
    std::uint32_t m_TourismSourceHash{};

    // Linux XP2 RVA 0x21d5e60
    [[nodiscard]] std::uint32_t GetTourismSourceHash() const { return m_TourismSourceHash; }
    // Linux XP2 RVA 0x22df710
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_ImprovementTypeHash; }

};
}
