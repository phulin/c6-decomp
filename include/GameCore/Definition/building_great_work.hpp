#pragma once

#include "xp2/types.hpp"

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

public:
    // XP2 declaration 0x21d5300
    const GameCore::Definition::GreatWorkObjectTypeReferenceCollection & GetValidObjectTypes() const;
    // XP2 declaration 0x21ede30
    void SetBuildingType(const char * buildingType);
    // XP2 declaration 0x21ede50
    void SetGreatWorkSlotType(const char * greatWorkSlotType);
    // XP2 declaration 0x21ede90
    void SetThemingBonusDescription(const char * themingBonusDescription);
    // XP2 declaration 0x2227330
    static void Construct();
    // XP2 declaration 0x22273c0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x22273d0
    void SetNonUniquePersonTourism(int32_t nonUniquePersonTourism);
    // XP2 declaration 0x22273e0
    void SetNonUniquePersonYield(int32_t nonUniquePersonYield);
    // XP2 declaration 0x22273f0
    void SetNumSlots(int32_t numSlots);
    // XP2 declaration 0x2227400
    void SetIsThemingSameEras(bool themingSameEras);
    // XP2 declaration 0x2227410
    void SetIsThemingSameObjectType(bool themingSameObjectType);
    // XP2 declaration 0x2227420
    void SetThemingTourismMultiplier(int32_t themingTourismMultiplier);
    // XP2 declaration 0x2227430
    void SetIsThemingUniqueCivs(bool themingUniqueCivs);
    // XP2 declaration 0x2227440
    void SetIsThemingUniquePerson(bool themingUniquePerson);
    // XP2 declaration 0x2227450
    void SetThemingYieldMultiplier(int32_t themingYieldMultiplier);
    // XP2 declaration 0x22795a0
    // XP2 declaration 0x22795e0
    void Destruct();
    // XP2 declaration 0x2285150
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x22879b0
    void SetValidObjectTypes(GameCore::Definition::GreatWorkObjectTypeReferenceCollection && validObjectTypes);
    // XP2 declaration 0x22b1ad0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231b020
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
