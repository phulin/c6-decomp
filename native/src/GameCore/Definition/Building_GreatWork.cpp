#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Optional.inl"
#include <utility>
#include "GameCore/Definition/Building_GreatWork.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x2058fe0
int32 GameCore::Definition::Building_GreatWork::GetNumSlots() const {
    return m_NumSlots;
}

// Linux XP2 RVA 0x2058ff0
uint32 GameCore::Definition::Building_GreatWork::GetGreatWorkSlotTypeHash() const {
    return m_GreatWorkSlotTypeHash;
}

// Linux XP2 RVA 0x2059000
bool GameCore::Definition::Building_GreatWork::IsThemingUniquePerson() const {
    return m_ThemingUniquePerson;
}

// Linux XP2 RVA 0x2059010
bool GameCore::Definition::Building_GreatWork::IsThemingSameEras() const {
    return m_ThemingSameEras;
}

// Linux XP2 RVA 0x2059020
int32 GameCore::Definition::Building_GreatWork::GetNonUniquePersonYield() const {
    return m_NonUniquePersonYield;
}

// Linux XP2 RVA 0x2059030
int32 GameCore::Definition::Building_GreatWork::GetNonUniquePersonTourism() const {
    return m_NonUniquePersonTourism;
}

// Linux XP2 RVA 0x2059040
int32 GameCore::Definition::Building_GreatWork::GetThemingYieldMultiplier() const {
    return m_ThemingYieldMultiplier;
}

// Linux XP2 RVA 0x2059050
int32 GameCore::Definition::Building_GreatWork::GetThemingTourismMultiplier() const {
    return m_ThemingTourismMultiplier;
}

// Linux XP2 RVA 0x22273c0
void GameCore::Definition::Building_GreatWork::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x22273d0
void GameCore::Definition::Building_GreatWork::SetNonUniquePersonTourism(int32 nonUniquePersonTourism) {
    this->m_NonUniquePersonTourism = nonUniquePersonTourism;
}

// Linux XP2 RVA 0x22273e0
void GameCore::Definition::Building_GreatWork::SetNonUniquePersonYield(int32 nonUniquePersonYield) {
    this->m_NonUniquePersonYield = nonUniquePersonYield;
}

// Linux XP2 RVA 0x22273f0
void GameCore::Definition::Building_GreatWork::SetNumSlots(int32 numSlots) {
    this->m_NumSlots = numSlots;
}

// Linux XP2 RVA 0x2227400
void GameCore::Definition::Building_GreatWork::SetIsThemingSameEras(bool themingSameEras) {
    this->m_ThemingSameEras = themingSameEras;
}

// Linux XP2 RVA 0x2227410
void GameCore::Definition::Building_GreatWork::SetIsThemingSameObjectType(bool themingSameObjectType) {
    this->m_ThemingSameObjectType = themingSameObjectType;
}

// Linux XP2 RVA 0x2227420
void GameCore::Definition::Building_GreatWork::SetThemingTourismMultiplier(int32 themingTourismMultiplier) {
    this->m_ThemingTourismMultiplier = themingTourismMultiplier;
}

// Linux XP2 RVA 0x2227430
void GameCore::Definition::Building_GreatWork::SetIsThemingUniqueCivs(bool themingUniqueCivs) {
    this->m_ThemingUniqueCivs = themingUniqueCivs;
}

// Linux XP2 RVA 0x2227440
void GameCore::Definition::Building_GreatWork::SetIsThemingUniquePerson(bool themingUniquePerson) {
    this->m_ThemingUniquePerson = themingUniquePerson;
}

// Linux XP2 RVA 0x2227450
void GameCore::Definition::Building_GreatWork::SetThemingYieldMultiplier(int32 themingYieldMultiplier) {
    this->m_ThemingYieldMultiplier = themingYieldMultiplier;
}

// Linux XP2 RVA 0x2285150
int32 GameCore::Definition::Building_GreatWork::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22b1ad0
void GameCore::Definition::Building_GreatWork::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x2869cc0
bool GameCore::Definition::Building_GreatWork::IsThemingUniqueCivs() const {
    return m_ThemingUniqueCivs;
}

// Linux XP2 RVA 0x2869cd0
bool GameCore::Definition::Building_GreatWork::IsThemingSameObjectType() const {
    return m_ThemingSameObjectType;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ede30
void Building_GreatWork::SetBuildingType(const char * buildingType) {
    if (buildingType) {
        m_BuildingType = buildingType;
    } else {
        m_BuildingType.Empty();
    }
}

// Linux XP2 RVA 0x21ede50
void Building_GreatWork::SetGreatWorkSlotType(const char * greatWorkSlotType) {
    if (greatWorkSlotType) {
        m_GreatWorkSlotType = greatWorkSlotType;
        m_GreatWorkSlotTypeHash = GameCore::Utilities::MakeHash(greatWorkSlotType);
    } else {
        m_GreatWorkSlotType.Empty();
        m_GreatWorkSlotTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21ede90
void Building_GreatWork::SetThemingBonusDescription(const char * themingBonusDescription) {
    if (themingBonusDescription) m_ThemingBonusDescription = themingBonusDescription;
    else m_ThemingBonusDescription.Clear();
}

// Linux XP2 RVA 0x231b020
void Building_GreatWork::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x2227330
Building_GreatWork::Building_GreatWork() = default;

// Linux XP2 RVA 0x22795a0
// Linux XP2 RVA 0x22795e0
Building_GreatWork::~Building_GreatWork() = default;

// Linux XP2 RVA 0x21d5300
const GreatWorkObjectTypeReferenceCollection & Building_GreatWork::GetValidObjectTypes() const {
    return m_ValidObjectTypes;
}

// Linux XP2 RVA 0x22879b0
void Building_GreatWork::SetValidObjectTypes(GreatWorkObjectTypeReferenceCollection && validObjectTypes) {
    m_ValidObjectTypes = std::move(validObjectTypes);
}

} // namespace GameCore::Definition
