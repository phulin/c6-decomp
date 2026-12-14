#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class Building_GreatWork : public IProperties {
public:
    std::string m_BuildingType{};
    std::string m_GreatWorkSlotType{};
    std::optional<std::string> m_ThemingBonusDescription{};

    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    GreatWorkObjectTypeReferenceCollection m_ValidObjectTypes{};

    // Linux XP2 RVA 0x2285150
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x22273c0
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22b1ad0
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x22273d0
    void SetNonUniquePersonTourism(std::int32_t nonUniquePersonTourism) { m_NonUniquePersonTourism = nonUniquePersonTourism; }
    // Linux XP2 RVA 0x22273e0
    void SetNonUniquePersonYield(std::int32_t nonUniquePersonYield) { m_NonUniquePersonYield = nonUniquePersonYield; }
    // Linux XP2 RVA 0x22273f0
    void SetNumSlots(std::int32_t numSlots) { m_NumSlots = numSlots; }
    // Linux XP2 RVA 0x2227400
    void SetIsThemingSameEras(bool themingSameEras) { m_ThemingSameEras = themingSameEras; }
    // Linux XP2 RVA 0x2227410
    void SetIsThemingSameObjectType(bool themingSameObjectType) { m_ThemingSameObjectType = themingSameObjectType; }
    // Linux XP2 RVA 0x2227420
    void SetThemingTourismMultiplier(std::int32_t themingTourismMultiplier) { m_ThemingTourismMultiplier = themingTourismMultiplier; }
    // Linux XP2 RVA 0x2227430
    void SetIsThemingUniqueCivs(bool themingUniqueCivs) { m_ThemingUniqueCivs = themingUniqueCivs; }
    // Linux XP2 RVA 0x2227440
    void SetIsThemingUniquePerson(bool themingUniquePerson) { m_ThemingUniquePerson = themingUniquePerson; }
    // Linux XP2 RVA 0x2227450
    void SetThemingYieldMultiplier(std::int32_t themingYieldMultiplier) { m_ThemingYieldMultiplier = themingYieldMultiplier; }
    // Linux XP2 RVA 0x21d5300
    [[nodiscard]] const GreatWorkObjectTypeReferenceCollection& GetValidObjectTypes() const { return m_ValidObjectTypes; }
    // Linux XP2 RVA 0x22879b0
    void SetValidObjectTypes(GreatWorkObjectTypeReferenceCollection&& validObjectTypes) { m_ValidObjectTypes = std::move(validObjectTypes); }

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

    void SetBuildingType(const char * buildingType);
    void SetGreatWorkSlotType(const char * greatWorkSlotType);
    void SetThemingBonusDescription(const char * themingBonusDescription);
    // XP2 declaration 0x2227330
    static void Construct();
    // XP2 declaration 0x22795a0
    // XP2 declaration 0x22795e0
    void Destruct();
    // XP2 declaration 0x231b020
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
