#pragma once
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definition/Technology.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/TechnologyCosts.inl"
#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/Definition/TechnologyReferences.inl"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Boost/Manager.hpp"
#include "GameCore/Definition/BoostName.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/GovernmentTier.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Improvement_Tourism.hpp"
#include "GameCore/Definition/Policy.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Resource/Builder.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Utilities/Queue.hpp"
inline int32 GameCore::Definition::Technology::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::Technology::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Technology::SetCost(int32 cost) {
    this->m_Cost = cost;
}
inline void GameCore::Definition::Technology::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline const GameCore::Definition::UnitReferenceCollection & Technology::GetUnitCollection() const {
    return m_UnitCollection;
}
}
namespace GameCore::Definition {
inline const GameCore::Definition::Improvement_TourismReferenceCollection & Technology::GetImprovementTourismCollection() const {
    return m_ImprovementTourismCollection;
}
}
namespace GameCore::Definition {
inline const GameCore::Definition::BuildingReferenceCollection & Technology::GetBuildingCollectionReference() const {
    return m_BuildingCollectionReference;
}
}
namespace GameCore::Definition {
inline const GameCore::Definition::DistrictReferenceCollection & Technology::GetDistrictCollectionReference() const {
    return m_DistrictCollectionReference;
}
}
namespace GameCore::Definition {
inline const GameCore::Definition::ProjectReferenceCollection & Technology::GetProjectCollection() const {
    return m_ProjectCollection;
}
}
namespace GameCore::Definition {
inline const GameCore::Definition::ImprovementReferenceCollection & Technology::GetImprovementCollection() const {
    return m_ImprovementCollection;
}
}
namespace GameCore::Definition {
inline const GameCore::Definition::PolicyReferenceCollection & Technology::GetPolicyCollection() const {
    return m_PolicyCollection;
}
}
namespace GameCore::Definition {
inline void Technology::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * Technology::GetTypeName() const {
    return m_TechnologyType.c_str();
}
}
namespace GameCore::Definition {
inline bool Technology::IsBarbarianFree() const {
    return m_BarbarianFree;
}
}
namespace GameCore::Definition {
inline void Technology::SetIsBarbarianFree(bool barbarianFree) {
    m_BarbarianFree = barbarianFree;
}
}
namespace GameCore::Definition {
inline void Technology::SetIsCritical(bool critical) {
    m_Critical = critical;
}
}
namespace GameCore::Definition {
inline bool Technology::IsEmbarkAll() const {
    return m_EmbarkAll;
}
}
namespace GameCore::Definition {
inline void Technology::SetIsEmbarkAll(bool embarkAll) {
    m_EmbarkAll = embarkAll;
}
}
namespace GameCore::Definition {
inline const char * Technology::GetEmbarkUnitType() const {
    return m_EmbarkUnitType.IsValid() ? m_EmbarkUnitType.Get().c_str() : nullptr;
}
}
namespace GameCore::Definition {
inline const char * Technology::GetEraType() const {
    return m_EraType.c_str();
}
}
namespace GameCore::Definition {
inline void Technology::SetEraType(const char * eraType) {
    if (eraType) m_EraType = eraType;
    else m_EraType.Empty();
}
}
namespace GameCore::Definition {
inline const char * Technology::GetName() const {
    return m_Name.c_str();
}
}
namespace GameCore::Definition {
inline void Technology::SetName(const char * name) {
    if (name) m_Name = name;
    else m_Name.Empty();
}
}
namespace GameCore::Definition {
inline bool Technology::IsRepeatable() const {
    return m_Repeatable;
}
}
namespace GameCore::Definition {
inline void Technology::SetIsRepeatable(bool repeatable) {
    m_Repeatable = repeatable;
}
}
namespace GameCore::Definition {
inline const char * Technology::GetTechnologyType() const {
    return m_TechnologyType.c_str();
}
}
namespace GameCore::Definition {
inline void Technology::SetTechnologyType(const char * technologyType) {
    if (technologyType) {
        m_TechnologyType = technologyType;
        m_TechnologyTypeHash = GameCore::Utilities::MakeHash(technologyType);
    } else {
        m_TechnologyType.Empty();
        m_TechnologyTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void Technology::SetUITreeRow(const GameCore::Optional<int> & uITreeRow) {
    m_UITreeRow = uITreeRow;
}
}
namespace GameCore::Definition {
inline void Technology::SetBoostCollectionReference(BoostReferenceCollection && boostCollectionReference) {
    m_BoostCollectionReference = std::move(boostCollectionReference);
}
}
namespace GameCore::Definition {
inline void Technology::SetBuildingCollectionReference(BuildingReferenceCollection && buildingCollectionReference) {
    m_BuildingCollectionReference = std::move(buildingCollectionReference);
}
}
namespace GameCore::Definition {
inline void Technology::SetDistrictCollectionReference(DistrictReferenceCollection && districtCollectionReference) {
    m_DistrictCollectionReference = std::move(districtCollectionReference);
}
}
namespace GameCore::Definition {
inline const Unit * Technology::GetEmbarkUnitReference() const {
    return m_EmbarkUnitReference;
}
}
namespace GameCore::Definition {
inline void Technology::SetEmbarkUnitReference(const Unit * embarkUnitReference) {
    m_EmbarkUnitReference = embarkUnitReference;
}
}
namespace GameCore::Definition {
inline void Technology::SetEraReference(const Era * eraReference) {
    m_EraReference = eraReference;
}
}
namespace GameCore::Definition {
inline void Technology::SetImprovementCollection(ImprovementReferenceCollection && improvementCollection) {
    m_ImprovementCollection = std::move(improvementCollection);
}
}
namespace GameCore::Definition {
inline void Technology::SetImprovementTourismCollection(Improvement_TourismReferenceCollection && improvementTourismCollection) {
    m_ImprovementTourismCollection = std::move(improvementTourismCollection);
}
}
namespace GameCore::Definition {
inline void Technology::SetMandatoryObsoleteTechCollection(UnitReferenceCollection && mandatoryObsoleteTechCollection) {
    m_MandatoryObsoleteTechCollection = std::move(mandatoryObsoleteTechCollection);
}
}
namespace GameCore::Definition {
inline void Technology::SetObsoleteTechCollection(UnitReferenceCollection && obsoleteTechCollection) {
    m_ObsoleteTechCollection = std::move(obsoleteTechCollection);
}
}
namespace GameCore::Definition {
inline void Technology::SetPolicyCollection(PolicyReferenceCollection && policyCollection) {
    m_PolicyCollection = std::move(policyCollection);
}
}
namespace GameCore::Definition {
inline void Technology::SetPrereqTechCollection(TechnologyPrereqReferenceCollection && prereqTechCollection) {
    m_PrereqTechCollection = std::move(prereqTechCollection);
}
}
namespace GameCore::Definition {
inline void Technology::SetProjectCollection(ProjectReferenceCollection && projectCollection) {
    m_ProjectCollection = std::move(projectCollection);
}
}
namespace GameCore::Definition {
inline void Technology::SetUnitCollection(UnitReferenceCollection && unitCollection) {
    m_UnitCollection = std::move(unitCollection);
}
}
