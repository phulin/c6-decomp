#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Building_GreatWork : public IProperties {
public:
    bool m_ThemingUniquePerson{};
    bool m_ThemingSameEras{};
    bool m_ThemingUniqueCivs{};
    bool m_ThemingSameObjectType{};

    // Linux XP2 RVA 0x2059010
    [[nodiscard]] bool IsThemingSameEras() const { return m_ThemingSameEras; }
    // Linux XP2 RVA 0x2869cd0
    [[nodiscard]] bool IsThemingSameObjectType() const { return m_ThemingSameObjectType; }
    // Linux XP2 RVA 0x2869cc0
    [[nodiscard]] bool IsThemingUniqueCivs() const { return m_ThemingUniqueCivs; }
    // Linux XP2 RVA 0x2059000
    [[nodiscard]] bool IsThemingUniquePerson() const { return m_ThemingUniquePerson; }

    std::uint32_t m_GreatWorkSlotTypeHash{};
    std::int32_t m_NonUniquePersonTourism{};
    std::int32_t m_NonUniquePersonYield{};
    std::int32_t m_NumSlots{};
    std::int32_t m_ThemingTourismMultiplier{};
    std::int32_t m_ThemingYieldMultiplier{};

    // Linux XP2 RVA 0x2058ff0
    [[nodiscard]] std::uint32_t GetGreatWorkSlotTypeHash() const { return m_GreatWorkSlotTypeHash; }
    // Linux XP2 RVA 0x2059030
    [[nodiscard]] std::int32_t GetNonUniquePersonTourism() const { return m_NonUniquePersonTourism; }
    // Linux XP2 RVA 0x2059020
    [[nodiscard]] std::int32_t GetNonUniquePersonYield() const { return m_NonUniquePersonYield; }
    // Linux XP2 RVA 0x2058fe0
    [[nodiscard]] std::int32_t GetNumSlots() const { return m_NumSlots; }
    // Linux XP2 RVA 0x2059050
    [[nodiscard]] std::int32_t GetThemingTourismMultiplier() const { return m_ThemingTourismMultiplier; }
    // Linux XP2 RVA 0x2059040
    [[nodiscard]] std::int32_t GetThemingYieldMultiplier() const { return m_ThemingYieldMultiplier; }

};
}
