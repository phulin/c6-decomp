#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.parts/GreatPersonClass.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.parts/GreatPersonClassDistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.parts/GreatPersonClassName.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PseudoYield.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline uint32 GameCore::Definition::GreatPersonClass::GetTypeHash() const {
    return m_GreatPersonClassTypeHash;
}
inline void GameCore::Definition::GreatPersonClass::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::GreatPersonClass::SetIsAvailableInTimeline(bool availableInTimeline) {
    this->m_AvailableInTimeline = availableInTimeline;
}
inline void GameCore::Definition::GreatPersonClass::SetIsGenerateDuplicateIndividuals(bool generateDuplicateIndividuals) {
    this->m_GenerateDuplicateIndividuals = generateDuplicateIndividuals;
}
inline int32 GameCore::Definition::GreatPersonClass::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::GreatPersonClass::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::GreatPersonClass::GetUnitTypeHash() const {
    return m_UnitTypeHash;
}
inline bool GameCore::Definition::GreatPersonClass::IsAvailableInTimeline() const {
    return m_AvailableInTimeline;
}
inline uint32 GameCore::Definition::GreatPersonClass::GetGreatPersonClassTypeHash() const {
    return m_GreatPersonClassTypeHash;
}
inline bool GameCore::Definition::GreatPersonClass::IsGenerateDuplicateIndividuals() const {
    return m_GenerateDuplicateIndividuals;
}
namespace GameCore::Definition {
inline const char * GreatPersonClass::GetTypeName() const { return m_GreatPersonClassType.c_str(); }
}
namespace GameCore::Definition {
inline void GreatPersonClass::SetActionIcon(const char * actionIcon) {
    if (actionIcon) m_ActionIcon = actionIcon;
    else m_ActionIcon.Empty();
}
}
namespace GameCore::Definition {
inline void GreatPersonClass::SetDistrictType(const char * districtType) {
    if (districtType) m_DistrictType = districtType;
    else m_DistrictType.Empty();
}
}
namespace GameCore::Definition {
inline void GreatPersonClass::SetGreatPersonClassType(const char * greatPersonClassType) {
    if (greatPersonClassType) {
        m_GreatPersonClassType = greatPersonClassType;
        m_GreatPersonClassTypeHash = GameCore::Utilities::MakeHash(greatPersonClassType);
    } else {
        m_GreatPersonClassType.Empty();
        m_GreatPersonClassTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void GreatPersonClass::SetIconString(const char * iconString) {
    if (iconString) m_IconString = iconString;
    else m_IconString.Empty();
}
}
namespace GameCore::Definition {
inline void GreatPersonClass::SetName(const char * name) {
    if (name) m_Name = name;
    else m_Name.Empty();
}
}
namespace GameCore::Definition {
inline void GreatPersonClass::SetUnitType(const char * unitType) {
    if (unitType) {
        m_UnitType = unitType;
        m_UnitTypeHash = GameCore::Utilities::MakeHash(unitType);
    } else {
        m_UnitType.Empty();
        m_UnitTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void GreatPersonClass::SetDistrictReference(const GameCore::Definition::District * districtReference) { m_DistrictReference = districtReference; }
}
namespace GameCore::Definition {
inline void GreatPersonClass::SetPseudoYieldReference(const GameCore::Definition::PseudoYield * pseudoYieldReference) { m_PseudoYieldReference = pseudoYieldReference; }
}
namespace GameCore::Definition {
inline void GreatPersonClass::SetUnitReference(const GameCore::Definition::Unit * unitReference) { m_UnitReference = unitReference; }
}
namespace GameCore::Definition {
inline void GreatPersonClass::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * GreatPersonClass::GetGreatPersonClassType() const { return m_GreatPersonClassType.c_str(); }
}
namespace GameCore::Definition {
inline const GameCore::Definition::District * GreatPersonClass::GetDistrictReference() const { return m_DistrictReference; }
}
namespace GameCore::Definition {
inline const char * GreatPersonClass::GetIconString() const {
    return m_IconString.c_str();
}
}
namespace GameCore::Definition {
}
namespace GameCore::Definition {
inline GameCore::Optional<int> GreatPersonClass::GetMaxPlayerInstances() const {
    return m_MaxPlayerInstances;
}
}
namespace GameCore::Definition {
inline void GreatPersonClass::SetMaxPlayerInstances(const GameCore::Optional<int> & maxPlayerInstances) {
    m_MaxPlayerInstances = maxPlayerInstances;
}
}
namespace GameCore::Definition {
inline const ExcludedGreatPersonClassReferenceCollection & GreatPersonClass::GetExclusionReference() const {
    return m_ExclusionReference;
}
}
namespace GameCore::Definition {
inline void GreatPersonClass::SetExclusionReference(ExcludedGreatPersonClassReferenceCollection && exclusionReference) {
    m_ExclusionReference = std::move(exclusionReference);
}
}
