#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_GreatWork.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_GreatWork.parts/Building_GreatWork.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::Building_GreatWork::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Building_GreatWork::SetNonUniquePersonTourism(int32 nonUniquePersonTourism) {
    this->m_NonUniquePersonTourism = nonUniquePersonTourism;
}
inline void GameCore::Definition::Building_GreatWork::SetNonUniquePersonYield(int32 nonUniquePersonYield) {
    this->m_NonUniquePersonYield = nonUniquePersonYield;
}
inline void GameCore::Definition::Building_GreatWork::SetNumSlots(int32 numSlots) {
    this->m_NumSlots = numSlots;
}
inline void GameCore::Definition::Building_GreatWork::SetIsThemingSameEras(bool themingSameEras) {
    this->m_ThemingSameEras = themingSameEras;
}
inline void GameCore::Definition::Building_GreatWork::SetIsThemingSameObjectType(bool themingSameObjectType) {
    this->m_ThemingSameObjectType = themingSameObjectType;
}
inline void GameCore::Definition::Building_GreatWork::SetThemingTourismMultiplier(int32 themingTourismMultiplier) {
    this->m_ThemingTourismMultiplier = themingTourismMultiplier;
}
inline void GameCore::Definition::Building_GreatWork::SetIsThemingUniqueCivs(bool themingUniqueCivs) {
    this->m_ThemingUniqueCivs = themingUniqueCivs;
}
inline void GameCore::Definition::Building_GreatWork::SetIsThemingUniquePerson(bool themingUniquePerson) {
    this->m_ThemingUniquePerson = themingUniquePerson;
}
inline void GameCore::Definition::Building_GreatWork::SetThemingYieldMultiplier(int32 themingYieldMultiplier) {
    this->m_ThemingYieldMultiplier = themingYieldMultiplier;
}
inline int32 GameCore::Definition::Building_GreatWork::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::Building_GreatWork::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline void Building_GreatWork::SetBuildingType(const char * buildingType) {
    if (buildingType) {
        m_BuildingType = buildingType;
    } else {
        m_BuildingType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void Building_GreatWork::SetGreatWorkSlotType(const char * greatWorkSlotType) {
    if (greatWorkSlotType) {
        m_GreatWorkSlotType = greatWorkSlotType;
        m_GreatWorkSlotTypeHash = GameCore::Utilities::MakeHash(greatWorkSlotType);
    } else {
        m_GreatWorkSlotType.Empty();
        m_GreatWorkSlotTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void Building_GreatWork::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
}
namespace GameCore::Definition {
inline const GreatWorkObjectTypeReferenceCollection & Building_GreatWork::GetValidObjectTypes() const {
    return m_ValidObjectTypes;
}
}
namespace GameCore::Definition {
inline void Building_GreatWork::SetValidObjectTypes(GreatWorkObjectTypeReferenceCollection && validObjectTypes) {
    m_ValidObjectTypes = std::move(validObjectTypes);
}
}
