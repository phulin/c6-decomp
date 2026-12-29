#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/Civic.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicCosts.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Boost_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_Tourism.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartingCivic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Resource_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
inline int32 GameCore::Definition::Civic::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::Civic::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Civic::SetCost(int32 cost) {
    this->m_Cost = cost;
}
inline void GameCore::Definition::Civic::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline const GameCore::Definition::GovernmentReferenceCollection & Civic::GetGovernmentCollection() const {
    return m_GovernmentCollection;
}
}
namespace GameCore::Definition {
inline const GameCore::Definition::PolicyReferenceCollection & Civic::GetPolicyCollection() const {
    return m_PolicyCollection;
}
}
namespace GameCore::Definition {
inline const GameCore::Definition::UnitReferenceCollection & Civic::GetUnitCollection() const {
    return m_UnitCollection;
}
}
namespace GameCore::Definition {
inline const GameCore::Definition::BuildingReferenceCollection & Civic::GetBuildingCollectionReference() const {
    return m_BuildingCollectionReference;
}
}
namespace GameCore::Definition {
inline const GameCore::Definition::DistrictReferenceCollection & Civic::GetDistrictCollectionReference() const {
    return m_DistrictCollectionReference;
}
}
namespace GameCore::Definition {
inline void Civic::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * Civic::GetTypeName() const {
    return m_CivicType.c_str();
}
}
namespace GameCore::Definition {
inline bool Civic::IsBarbarianFree() const {
    return m_BarbarianFree;
}
}
namespace GameCore::Definition {
inline void Civic::SetIsBarbarianFree(bool barbarianFree) {
    m_BarbarianFree = barbarianFree;
}
}
namespace GameCore::Definition {
inline const char * Civic::GetCivicType() const {
    return m_CivicType.c_str();
}
}
namespace GameCore::Definition {
inline void Civic::SetCivicType(const char * civicType) {
    if (civicType) {
        m_CivicType = civicType;
        m_CivicTypeHash = GameCore::Utilities::MakeHash(civicType);
    } else {
        m_CivicType.Empty();
        m_CivicTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline bool Civic::IsEmbarkAll() const {
    return m_EmbarkAll;
}
}
namespace GameCore::Definition {
inline void Civic::SetIsEmbarkAll(bool embarkAll) {
    m_EmbarkAll = embarkAll;
}
}
namespace GameCore::Definition {
inline const char * Civic::GetEmbarkUnitType() const {
    return m_EmbarkUnitType.IsValid() ? m_EmbarkUnitType.Get().c_str() : nullptr;
}
}
namespace GameCore::Definition {
inline const char * Civic::GetEraType() const {
    return m_EraType.c_str();
}
}
namespace GameCore::Definition {
inline void Civic::SetEraType(const char * eraType) {
    if (eraType) m_EraType = eraType;
    else m_EraType.Empty();
}
}
namespace GameCore::Definition {
inline const char * Civic::GetName() const {
    return m_Name.c_str();
}
}
namespace GameCore::Definition {
inline void Civic::SetName(const char * name) {
    if (name) m_Name = name;
    else m_Name.Empty();
}
}
namespace GameCore::Definition {
inline bool Civic::IsRepeatable() const {
    return m_Repeatable;
}
}
namespace GameCore::Definition {
inline void Civic::SetIsRepeatable(bool repeatable) {
    m_Repeatable = repeatable;
}
}
namespace GameCore::Definition {
inline void Civic::SetUITreeRow(const GameCore::Optional<int> & uITreeRow) {
    m_UITreeRow = uITreeRow;
}
}
namespace GameCore::Definition {
inline void Civic::SetBoostCollectionRef(BoostReferenceCollection && boostCollectionRef) {
    m_BoostCollectionRef = std::move(boostCollectionRef);
}
}
namespace GameCore::Definition {
inline void Civic::SetBuildingCollectionReference(BuildingReferenceCollection && buildingCollectionReference) {
    m_BuildingCollectionReference = std::move(buildingCollectionReference);
}
}
namespace GameCore::Definition {
inline void Civic::SetDistrictCollectionReference(DistrictReferenceCollection && districtCollectionReference) {
    m_DistrictCollectionReference = std::move(districtCollectionReference);
}
}
namespace GameCore::Definition {
inline void Civic::SetEraReference(const Era * eraReference) {
    m_EraReference = eraReference;
}
}
namespace GameCore::Definition {
inline void Civic::SetGovernmentCollection(GovernmentReferenceCollection && governmentCollection) {
    m_GovernmentCollection = std::move(governmentCollection);
}
}
namespace GameCore::Definition {
inline void Civic::SetImprovementTourismCollection(Improvement_TourismReferenceCollection && improvementTourismCollection) {
    m_ImprovementTourismCollection = std::move(improvementTourismCollection);
}
}
namespace GameCore::Definition {
inline void Civic::SetMandatoryObsoleteCivicCollection(UnitReferenceCollection && mandatoryObsoleteCivicCollection) {
    m_MandatoryObsoleteCivicCollection = std::move(mandatoryObsoleteCivicCollection);
}
}
namespace GameCore::Definition {
inline void Civic::SetObsoleteCivicCollection(UnitReferenceCollection && obsoleteCivicCollection) {
    m_ObsoleteCivicCollection = std::move(obsoleteCivicCollection);
}
}
namespace GameCore::Definition {
inline void Civic::SetPolicyCollection(PolicyReferenceCollection && policyCollection) {
    m_PolicyCollection = std::move(policyCollection);
}
}
namespace GameCore::Definition {
inline void Civic::SetPrereqCivicCollection(CivicPrereqReferenceCollection && prereqCivicCollection) {
    m_PrereqCivicCollection = std::move(prereqCivicCollection);
}
}
namespace GameCore::Definition {
inline void Civic::SetStartingCivicCollection(StartingCivicReferenceCollection && startingCivicCollection) {
    m_StartingCivicCollection = std::move(startingCivicCollection);
}
}
namespace GameCore::Definition {
inline void Civic::SetUnitCollection(UnitReferenceCollection && unitCollection) {
    m_UnitCollection = std::move(unitCollection);
}
}
