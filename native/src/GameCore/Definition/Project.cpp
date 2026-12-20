#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Utilities/Functions.hpp"
#include <utility>
#include "GameCore/Definition/Project.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "FAutoVariable.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/City/Citizens.hpp"
#include "GameCore/City/Growth.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Power.hpp"
#include "GameCore/Definition/Building.hpp"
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

// Linux XP2 RVA 0x1fe2770
uint32 GameCore::Definition::Project::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x1fe2840
uint32 GameCore::Definition::Project::GetTypeHash() const {
    return m_ProjectTypeHash;
}

// Linux XP2 RVA 0x20a0f90
int32 GameCore::Definition::Project::GetCost() const {
    return m_Cost;
}

// Linux XP2 RVA 0x210e3b0
int32 GameCore::Definition::Project::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x21d5fc0
uint32 GameCore::Definition::Project::GetProjectTypeHash() const {
    return m_ProjectTypeHash;
}

// Linux XP2 RVA 0x22421d0
void GameCore::Definition::Project::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x22421f0
void GameCore::Definition::Project::SetCost(int32 cost) {
    this->m_Cost = cost;
}

// Linux XP2 RVA 0x2242200
void GameCore::Definition::Project::SetCostProgressionParam1(int32 costProgressionParam1) {
    this->m_CostProgressionParam1 = costProgressionParam1;
}

// Linux XP2 RVA 0x22f1150
void GameCore::Definition::Project::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x285f860
uint32 GameCore::Definition::Project::GetCostProgressionModelHash() const {
    return m_CostProgressionModelHash;
}

// Linux XP2 RVA 0x285f870
int32 GameCore::Definition::Project::GetCostProgressionParam1() const {
    return m_CostProgressionParam1;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x231d560
void Project::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x285f7a0
const GameCore::Definition::Building * Project::GetVisualBuildingReference() const {
    return m_VisualBuildingReference;
}

// Linux XP2 RVA 0x2241fc0
Project::Project() = default;

// Linux XP2 RVA 0x227eac0
// Linux XP2 RVA 0x227eba0
Project::~Project() = default;

// Linux XP2 RVA 0x20e2c50
const char * Project::GetTypeName() const {
    return m_ProjectType.c_str();
}

// Linux XP2 RVA 0x2205d80
void Project::SetAdvisorType(const char * advisorType) {
    if (advisorType) m_AdvisorType = ::String::Basic(advisorType);
    else m_AdvisorType.Clear();
}

// Linux XP2 RVA 0x288c780
GameCore::Optional<int> Project::GetAmenitiesWhileActive() const {
    return m_AmenitiesWhileActive;
}

// Linux XP2 RVA 0x22421e0
void Project::SetAmenitiesWhileActive(const GameCore::Optional<int> & amenitiesWhileActive) {
    m_AmenitiesWhileActive = amenitiesWhileActive;
}

// Linux XP2 RVA 0x2205de0
void Project::SetCostProgressionModel(const char * costProgressionModel) {
    if (costProgressionModel) m_CostProgressionModel = costProgressionModel;
    else m_CostProgressionModel.Empty();
    m_CostProgressionModelHash = costProgressionModel ? GameCore::Utilities::MakeHash(costProgressionModel) : 0;
}

// Linux XP2 RVA 0x2205e20
void Project::SetDescription(const char * description) {
    if (description) m_Description = ::String::Basic(description);
    else m_Description.Clear();
}

// Linux XP2 RVA 0x1fe2780
GameCore::Optional<int> Project::GetMaxPlayerInstances() const {
    return m_MaxPlayerInstances;
}

// Linux XP2 RVA 0x2242210
void Project::SetMaxPlayerInstances(const GameCore::Optional<int> & maxPlayerInstances) {
    m_MaxPlayerInstances = maxPlayerInstances;
}

// Linux XP2 RVA 0x277ea20
const char * Project::GetName() const {
    return m_Name.c_str();
}

// Linux XP2 RVA 0x2205e80
void Project::SetName(const char * name) {
    if (name) m_Name = name;
    else m_Name.Empty();
}

// Linux XP2 RVA 0x21d60e0
bool Project::IsOuterDefenseRepair() const {
    return m_OuterDefenseRepair;
}

// Linux XP2 RVA 0x2242220
void Project::SetIsOuterDefenseRepair(bool outerDefenseRepair) {
    m_OuterDefenseRepair = outerDefenseRepair;
}

// Linux XP2 RVA 0x2205ea0
void Project::SetPopupText(const char * popupText) {
    if (popupText) m_PopupText = ::String::Basic(popupText);
    else m_PopupText.Clear();
}

// Linux XP2 RVA 0x2205f00
void Project::SetPrereqCivic(const char * prereqCivic) {
    if (prereqCivic) m_PrereqCivic = ::String::Basic(prereqCivic);
    else m_PrereqCivic.Clear();
}

// Linux XP2 RVA 0x2205f70
void Project::SetPrereqDistrict(const char * prereqDistrict) {
    if (prereqDistrict) m_PrereqDistrict = ::String::Basic(prereqDistrict);
    else m_PrereqDistrict.Clear();
}

// Linux XP2 RVA 0x2205fe0
void Project::SetPrereqResource(const char * prereqResource) {
    if (prereqResource) m_PrereqResource = ::String::Basic(prereqResource);
    else m_PrereqResource.Clear();
}

// Linux XP2 RVA 0x2206050
void Project::SetPrereqTech(const char * prereqTech) {
    if (prereqTech) m_PrereqTech = ::String::Basic(prereqTech);
    else m_PrereqTech.Clear();
}

// Linux XP2 RVA 0x1fe4b30
const char * Project::GetProjectType() const {
    return m_ProjectType.c_str();
}

// Linux XP2 RVA 0x22060c0
void Project::SetProjectType(const char * projectType) {
    if (projectType) m_ProjectType = projectType;
    else m_ProjectType.Empty();
    m_ProjectTypeHash = projectType ? GameCore::Utilities::MakeHash(projectType) : 0;
}

// Linux XP2 RVA 0x2206100
void Project::SetRequiredBuilding(const char * requiredBuilding) {
    if (requiredBuilding) m_RequiredBuilding = ::String::Basic(requiredBuilding);
    else m_RequiredBuilding.Clear();
}

// Linux XP2 RVA 0x29e1310
const char * Project::GetShortName() const {
    return m_ShortName.c_str();
}

// Linux XP2 RVA 0x2206170
void Project::SetShortName(const char * shortName) {
    if (shortName) m_ShortName = shortName;
    else m_ShortName.Empty();
}

// Linux XP2 RVA 0x20a0f80
bool Project::IsSpaceRace() const {
    return m_SpaceRace;
}

// Linux XP2 RVA 0x2242240
void Project::SetIsSpaceRace(bool spaceRace) {
    m_SpaceRace = spaceRace;
}

// Linux XP2 RVA 0x1fe2850
bool Project::IsUnlocksFromEffect() const {
    return m_UnlocksFromEffect;
}

// Linux XP2 RVA 0x2242260
void Project::SetIsUnlocksFromEffect(bool unlocksFromEffect) {
    m_UnlocksFromEffect = unlocksFromEffect;
}

// Linux XP2 RVA 0x2206190
void Project::SetVisualBuildingType(const char * visualBuildingType) {
    if (visualBuildingType) m_VisualBuildingType = ::String::Basic(visualBuildingType);
    else m_VisualBuildingType.Clear();
}

// Linux XP2 RVA 0x20a0fa0
bool Project::IsWMD() const {
    return m_WMD;
}

// Linux XP2 RVA 0x2242280
void Project::SetIsWMD(bool wMD) {
    m_WMD = wMD;
}

// Linux XP2 RVA 0x21d5fd0
const ProjectPrereqReferenceCollection & Project::GetAntecedantProjectCollectionReference() const {
    return m_AntecedantProjectCollectionReference;
}

// Linux XP2 RVA 0x229aee0
void Project::SetAntecedantProjectCollectionReference(ProjectPrereqReferenceCollection && antecedantProjectCollectionReference) {
    m_AntecedantProjectCollectionReference = std::move(antecedantProjectCollectionReference);
}

// Linux XP2 RVA 0x21d6080
const Project_GreatPersonPointReferenceCollection & Project::GetGreatPersonPointsReference() const {
    return m_GreatPersonPointsReference;
}

// Linux XP2 RVA 0x229b260
void Project::SetGreatPersonPointsReference(Project_GreatPersonPointReferenceCollection && greatPersonPointsReference) {
    m_GreatPersonPointsReference = std::move(greatPersonPointsReference);
}

// Linux XP2 RVA 0x1fe28a0
const Civic * Project::GetPrereqCivicReference() const {
    return m_PrereqCivicReference;
}

// Linux XP2 RVA 0x229b320
void Project::SetPrereqCivicReference(const Civic * prereqCivicReference) {
    m_PrereqCivicReference = prereqCivicReference;
}

// Linux XP2 RVA 0x1fe28d0
const District * Project::GetPrereqDistrictReference() const {
    return m_PrereqDistrictReference;
}

// Linux XP2 RVA 0x229b350
void Project::SetPrereqDistrictReference(const District * prereqDistrictReference) {
    m_PrereqDistrictReference = prereqDistrictReference;
}

// Linux XP2 RVA 0x1fe28f0
const ProjectPrereqReferenceCollection & Project::GetPrereqProjectCollectionReference() const {
    return m_PrereqProjectCollectionReference;
}

// Linux XP2 RVA 0x229b380
void Project::SetPrereqProjectCollectionReference(ProjectPrereqReferenceCollection && prereqProjectCollectionReference) {
    m_PrereqProjectCollectionReference = std::move(prereqProjectCollectionReference);
}

// Linux XP2 RVA 0x21d5ff0
const Resource * Project::GetPrereqResourceReference() const {
    return m_PrereqResourceReference;
}

// Linux XP2 RVA 0x229b3b0
void Project::SetPrereqResourceReference(const Resource * prereqResourceReference) {
    m_PrereqResourceReference = prereqResourceReference;
}

// Linux XP2 RVA 0x1fe28c0
const Technology * Project::GetPrereqTechReference() const {
    return m_PrereqTechReference;
}

// Linux XP2 RVA 0x229b3e0
void Project::SetPrereqTechReference(const Technology * prereqTechReference) {
    m_PrereqTechReference = prereqTechReference;
}

// Linux XP2 RVA 0x1fe28e0
const Building * Project::GetRequiredBuildingReference() const {
    return m_RequiredBuildingReference;
}

// Linux XP2 RVA 0x229b410
void Project::SetRequiredBuildingReference(const Building * requiredBuildingReference) {
    m_RequiredBuildingReference = requiredBuildingReference;
}

// Linux XP2 RVA 0x229b440
void Project::SetVisualBuildingReference(const Building * visualBuildingReference) {
    m_VisualBuildingReference = visualBuildingReference;
}

// Linux XP2 RVA 0x285f750
const Project_YieldConversionReferenceCollection & Project::GetYieldConversionsCollectionReference() const {
    return m_YieldConversionsCollectionReference;
}

// Linux XP2 RVA 0x229b730
void Project::SetYieldConversionsCollectionReference(Project_YieldConversionReferenceCollection && yieldConversionsCollectionReference) {
    m_YieldConversionsCollectionReference = std::move(yieldConversionsCollectionReference);
}

} // namespace GameCore::Definition
