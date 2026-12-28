#pragma once
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/Project.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/ProjectTypeHash.inl"
#include "GameCore/Definition/ProjectSpaceRace.inl"
#include "GameCore/Definition/ProjectDistrict.inl"
#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Utilities/Functions.hpp"
#include "FAutoVariable.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/City/Citizens.hpp"
#include "GameCore/City/Growth.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Power.hpp"
#include "GameCore/Definition/Building_XP2.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameCore/Player/Treasury.hpp"
#include "GameCore/Rules/Appeal/Instance.hpp"
inline int32 GameCore::Definition::Project::GetCost() const {
    return m_Cost;
}
inline int32 GameCore::Definition::Project::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline uint32 GameCore::Definition::Project::GetProjectTypeHash() const {
    return m_ProjectTypeHash;
}
inline void GameCore::Definition::Project::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Project::SetCost(int32 cost) {
    this->m_Cost = cost;
}
inline void GameCore::Definition::Project::SetCostProgressionParam1(int32 costProgressionParam1) {
    this->m_CostProgressionParam1 = costProgressionParam1;
}
inline void GameCore::Definition::Project::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::Project::GetCostProgressionModelHash() const {
    return m_CostProgressionModelHash;
}
inline int32 GameCore::Definition::Project::GetCostProgressionParam1() const {
    return m_CostProgressionParam1;
}
namespace GameCore::Definition {
inline void Project::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const GameCore::Definition::Building * Project::GetVisualBuildingReference() const {
    return m_VisualBuildingReference;
}
}
namespace GameCore::Definition {
inline const char * Project::GetTypeName() const {
    return m_ProjectType.c_str();
}
}
namespace GameCore::Definition {
inline GameCore::Optional<int> Project::GetAmenitiesWhileActive() const {
    return m_AmenitiesWhileActive;
}
}
namespace GameCore::Definition {
inline void Project::SetAmenitiesWhileActive(const GameCore::Optional<int> & amenitiesWhileActive) {
    m_AmenitiesWhileActive = amenitiesWhileActive;
}
}
namespace GameCore::Definition {
inline void Project::SetCostProgressionModel(const char * costProgressionModel) {
    if (costProgressionModel) {
        m_CostProgressionModel = costProgressionModel;
        m_CostProgressionModelHash = GameCore::Utilities::MakeHash(costProgressionModel);
    } else {
        m_CostProgressionModel.Empty();
        m_CostProgressionModelHash = 0;
    }
}
}
namespace GameCore::Definition {
inline GameCore::Optional<int> Project::GetMaxPlayerInstances() const {
    return m_MaxPlayerInstances;
}
}
namespace GameCore::Definition {
inline void Project::SetMaxPlayerInstances(const GameCore::Optional<int> & maxPlayerInstances) {
    m_MaxPlayerInstances = maxPlayerInstances;
}
}
namespace GameCore::Definition {
inline const char * Project::GetName() const {
    return m_Name.c_str();
}
}
namespace GameCore::Definition {
inline void Project::SetName(const char * name) {
    if (name) m_Name = name;
    else m_Name.Empty();
}
}
namespace GameCore::Definition {
inline bool Project::IsOuterDefenseRepair() const {
    return m_OuterDefenseRepair;
}
}
namespace GameCore::Definition {
inline void Project::SetIsOuterDefenseRepair(bool outerDefenseRepair) {
    m_OuterDefenseRepair = outerDefenseRepair;
}
}
namespace GameCore::Definition {
inline const char * Project::GetProjectType() const {
    return m_ProjectType.c_str();
}
}
namespace GameCore::Definition {
inline void Project::SetProjectType(const char * projectType) {
    if (projectType) {
        m_ProjectType = projectType;
        m_ProjectTypeHash = GameCore::Utilities::MakeHash(projectType);
    } else {
        m_ProjectType.Empty();
        m_ProjectTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void Project::SetRequiredBuilding(const char * requiredBuilding) {
    if (requiredBuilding) m_RequiredBuilding = ::String::Basic(requiredBuilding);
    else m_RequiredBuilding.Clear();
}
}
namespace GameCore::Definition {
inline const char * Project::GetShortName() const {
    return m_ShortName.c_str();
}
}
namespace GameCore::Definition {
inline void Project::SetShortName(const char * shortName) {
    if (shortName) m_ShortName = shortName;
    else m_ShortName.Empty();
}
}
namespace GameCore::Definition {
inline void Project::SetIsSpaceRace(bool spaceRace) {
    m_SpaceRace = spaceRace;
}
}
namespace GameCore::Definition {
inline bool Project::IsUnlocksFromEffect() const {
    return m_UnlocksFromEffect;
}
}
namespace GameCore::Definition {
inline void Project::SetIsUnlocksFromEffect(bool unlocksFromEffect) {
    m_UnlocksFromEffect = unlocksFromEffect;
}
}
namespace GameCore::Definition {
inline bool Project::IsWMD() const {
    return m_WMD;
}
}
namespace GameCore::Definition {
inline void Project::SetIsWMD(bool wMD) {
    m_WMD = wMD;
}
}
namespace GameCore::Definition {
inline const ProjectPrereqReferenceCollection & Project::GetAntecedantProjectCollectionReference() const {
    return m_AntecedantProjectCollectionReference;
}
}
namespace GameCore::Definition {
inline void Project::SetAntecedantProjectCollectionReference(ProjectPrereqReferenceCollection && antecedantProjectCollectionReference) {
    m_AntecedantProjectCollectionReference = std::move(antecedantProjectCollectionReference);
}
}
namespace GameCore::Definition {
inline const Project_GreatPersonPointReferenceCollection & Project::GetGreatPersonPointsReference() const {
    return m_GreatPersonPointsReference;
}
}
namespace GameCore::Definition {
inline void Project::SetGreatPersonPointsReference(Project_GreatPersonPointReferenceCollection && greatPersonPointsReference) {
    m_GreatPersonPointsReference = std::move(greatPersonPointsReference);
}
}
namespace GameCore::Definition {
inline const Civic * Project::GetPrereqCivicReference() const {
    return m_PrereqCivicReference;
}
}
namespace GameCore::Definition {
inline void Project::SetPrereqCivicReference(const Civic * prereqCivicReference) {
    m_PrereqCivicReference = prereqCivicReference;
}
}
namespace GameCore::Definition {
inline void Project::SetPrereqDistrictReference(const District * prereqDistrictReference) {
    m_PrereqDistrictReference = prereqDistrictReference;
}
}
namespace GameCore::Definition {
inline const ProjectPrereqReferenceCollection & Project::GetPrereqProjectCollectionReference() const {
    return m_PrereqProjectCollectionReference;
}
}
namespace GameCore::Definition {
inline void Project::SetPrereqProjectCollectionReference(ProjectPrereqReferenceCollection && prereqProjectCollectionReference) {
    m_PrereqProjectCollectionReference = std::move(prereqProjectCollectionReference);
}
}
namespace GameCore::Definition {
inline const Resource * Project::GetPrereqResourceReference() const {
    return m_PrereqResourceReference;
}
}
namespace GameCore::Definition {
inline void Project::SetPrereqResourceReference(const Resource * prereqResourceReference) {
    m_PrereqResourceReference = prereqResourceReference;
}
}
namespace GameCore::Definition {
inline const Technology * Project::GetPrereqTechReference() const {
    return m_PrereqTechReference;
}
}
namespace GameCore::Definition {
inline void Project::SetPrereqTechReference(const Technology * prereqTechReference) {
    m_PrereqTechReference = prereqTechReference;
}
}
namespace GameCore::Definition {
inline const Building * Project::GetRequiredBuildingReference() const {
    return m_RequiredBuildingReference;
}
}
namespace GameCore::Definition {
inline void Project::SetRequiredBuildingReference(const Building * requiredBuildingReference) {
    m_RequiredBuildingReference = requiredBuildingReference;
}
}
namespace GameCore::Definition {
inline void Project::SetVisualBuildingReference(const Building * visualBuildingReference) {
    m_VisualBuildingReference = visualBuildingReference;
}
}
namespace GameCore::Definition {
inline const Project_YieldConversionReferenceCollection & Project::GetYieldConversionsCollectionReference() const {
    return m_YieldConversionsCollectionReference;
}
}
namespace GameCore::Definition {
inline void Project::SetYieldConversionsCollectionReference(Project_YieldConversionReferenceCollection && yieldConversionsCollectionReference) {
    m_YieldConversionsCollectionReference = std::move(yieldConversionsCollectionReference);
}
}
