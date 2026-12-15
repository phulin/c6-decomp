#include "GameCore/Definition/Building_GreatWork.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ede30
void Building_GreatWork::SetBuildingType(const char* buildingType) {
    m_BuildingType = buildingType ? buildingType : "";
}

// Linux XP2 RVA 0x21ede50
void Building_GreatWork::SetGreatWorkSlotType(const char* greatWorkSlotType) {
    m_GreatWorkSlotType = greatWorkSlotType ? greatWorkSlotType : "";
    m_GreatWorkSlotTypeHash = greatWorkSlotType ? GameCore::Utilities::MakeHash(greatWorkSlotType) : 0;
}

// Linux XP2 RVA 0x21ede90
void Building_GreatWork::SetThemingBonusDescription(const char* themingBonusDescription) {
    if (themingBonusDescription) m_ThemingBonusDescription = themingBonusDescription;
    else m_ThemingBonusDescription.reset();
}

// Linux XP2 RVA 0x2227330
Building_GreatWork::Building_GreatWork() = default;

// Linux XP2 RVA 0x22795a0
// Linux XP2 RVA 0x22795e0
Building_GreatWork::~Building_GreatWork() = default;

// Linux XP2 RVA 0x231b020
void Building_GreatWork::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2285150
    [[nodiscard]] std::int32_t Building_GreatWork::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x22273c0
    void Building_GreatWork::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22b1ad0
    void Building_GreatWork::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x22273d0
    void Building_GreatWork::SetNonUniquePersonTourism(std::int32_t nonUniquePersonTourism) { m_NonUniquePersonTourism = nonUniquePersonTourism; }

    // Linux XP2 RVA 0x22273e0
    void Building_GreatWork::SetNonUniquePersonYield(std::int32_t nonUniquePersonYield) { m_NonUniquePersonYield = nonUniquePersonYield; }

    // Linux XP2 RVA 0x22273f0
    void Building_GreatWork::SetNumSlots(std::int32_t numSlots) { m_NumSlots = numSlots; }

    // Linux XP2 RVA 0x2227400
    void Building_GreatWork::SetIsThemingSameEras(bool themingSameEras) { m_ThemingSameEras = themingSameEras; }

    // Linux XP2 RVA 0x2227410
    void Building_GreatWork::SetIsThemingSameObjectType(bool themingSameObjectType) { m_ThemingSameObjectType = themingSameObjectType; }

    // Linux XP2 RVA 0x2227420
    void Building_GreatWork::SetThemingTourismMultiplier(std::int32_t themingTourismMultiplier) { m_ThemingTourismMultiplier = themingTourismMultiplier; }

    // Linux XP2 RVA 0x2227430
    void Building_GreatWork::SetIsThemingUniqueCivs(bool themingUniqueCivs) { m_ThemingUniqueCivs = themingUniqueCivs; }

    // Linux XP2 RVA 0x2227440
    void Building_GreatWork::SetIsThemingUniquePerson(bool themingUniquePerson) { m_ThemingUniquePerson = themingUniquePerson; }

    // Linux XP2 RVA 0x2227450
    void Building_GreatWork::SetThemingYieldMultiplier(std::int32_t themingYieldMultiplier) { m_ThemingYieldMultiplier = themingYieldMultiplier; }

    // Linux XP2 RVA 0x21d5300
    [[nodiscard]] const GreatWorkObjectTypeReferenceCollection& Building_GreatWork::GetValidObjectTypes() const { return m_ValidObjectTypes; }

    // Linux XP2 RVA 0x22879b0
    void Building_GreatWork::SetValidObjectTypes(GreatWorkObjectTypeReferenceCollection&& validObjectTypes) { m_ValidObjectTypes = std::move(validObjectTypes); }

    // Linux XP2 RVA 0x2059010
    [[nodiscard]] bool Building_GreatWork::IsThemingSameEras() const { return m_ThemingSameEras; }

    // Linux XP2 RVA 0x2869cd0
    [[nodiscard]] bool Building_GreatWork::IsThemingSameObjectType() const { return m_ThemingSameObjectType; }

    // Linux XP2 RVA 0x2869cc0
    [[nodiscard]] bool Building_GreatWork::IsThemingUniqueCivs() const { return m_ThemingUniqueCivs; }

    // Linux XP2 RVA 0x2059000
    [[nodiscard]] bool Building_GreatWork::IsThemingUniquePerson() const { return m_ThemingUniquePerson; }

    // Linux XP2 RVA 0x2058ff0
    [[nodiscard]] std::uint32_t Building_GreatWork::GetGreatWorkSlotTypeHash() const { return m_GreatWorkSlotTypeHash; }

    // Linux XP2 RVA 0x2059030
    [[nodiscard]] std::int32_t Building_GreatWork::GetNonUniquePersonTourism() const { return m_NonUniquePersonTourism; }

    // Linux XP2 RVA 0x2059020
    [[nodiscard]] std::int32_t Building_GreatWork::GetNonUniquePersonYield() const { return m_NonUniquePersonYield; }

    // Linux XP2 RVA 0x2058fe0
    [[nodiscard]] std::int32_t Building_GreatWork::GetNumSlots() const { return m_NumSlots; }

    // Linux XP2 RVA 0x2059050
    [[nodiscard]] std::int32_t Building_GreatWork::GetThemingTourismMultiplier() const { return m_ThemingTourismMultiplier; }

    // Linux XP2 RVA 0x2059040
    [[nodiscard]] std::int32_t Building_GreatWork::GetThemingYieldMultiplier() const { return m_ThemingYieldMultiplier; }

}
