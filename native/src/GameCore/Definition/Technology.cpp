#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Utilities/Functions.hpp"
#include <utility>
#include "GameCore/Definition/Technology.hpp"
#include "Database/IDatabaseQuery1.hpp"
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

// Linux XP2 RVA 0x1fccd30
uint32 GameCore::Definition::Technology::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x20165d0
uint32 GameCore::Definition::Technology::GetTypeHash() const {
    return m_TechnologyTypeHash;
}

// Linux XP2 RVA 0x210ce20
int32 GameCore::Definition::Technology::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x2270b20
void GameCore::Definition::Technology::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2270b40
void GameCore::Definition::Technology::SetCost(int32 cost) {
    this->m_Cost = cost;
}

// Linux XP2 RVA 0x2309e70
void GameCore::Definition::Technology::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x2a2e560
uint32 GameCore::Definition::Technology::GetTechnologyTypeHash() const {
    return m_TechnologyTypeHash;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21d6270
const GameCore::Definition::UnitReferenceCollection & Technology::GetUnitCollection() const {
    return m_UnitCollection;
}

// Linux XP2 RVA 0x21d6280
const GameCore::Definition::Improvement_TourismReferenceCollection & Technology::GetImprovementTourismCollection() const {
    return m_ImprovementTourismCollection;
}

// Linux XP2 RVA 0x21d62a0
const GameCore::Definition::BuildingReferenceCollection & Technology::GetBuildingCollectionReference() const {
    return m_BuildingCollectionReference;
}

// Linux XP2 RVA 0x21d62b0
const GameCore::Definition::DistrictReferenceCollection & Technology::GetDistrictCollectionReference() const {
    return m_DistrictCollectionReference;
}

// Linux XP2 RVA 0x21d62c0
const GameCore::Definition::ProjectReferenceCollection & Technology::GetProjectCollection() const {
    return m_ProjectCollection;
}

// Linux XP2 RVA 0x21d62d0
const GameCore::Definition::ImprovementReferenceCollection & Technology::GetImprovementCollection() const {
    return m_ImprovementCollection;
}

// Linux XP2 RVA 0x21d6300
const GameCore::Definition::PolicyReferenceCollection & Technology::GetPolicyCollection() const {
    return m_PolicyCollection;
}

// Linux XP2 RVA 0x231e860
void Technology::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x22709c0
Technology::Technology() = default;

// Linux XP2 RVA 0x2280a80
// Linux XP2 RVA 0x2280b60
Technology::~Technology() = default;

// Linux XP2 RVA 0x231e890
const char * Technology::GetTypeName() const {
    return m_TechnologyType.c_str();
}

// Linux XP2 RVA 0x22194c0
void Technology::SetAdvisorType(const char * advisorType) {
    if (advisorType) m_AdvisorType = ::String::Basic(advisorType);
    else m_AdvisorType.Clear();
}

// Linux XP2 RVA 0x2832d30
bool Technology::IsBarbarianFree() const {
    return m_BarbarianFree;
}

// Linux XP2 RVA 0x2270b30
void Technology::SetIsBarbarianFree(bool barbarianFree) {
    m_BarbarianFree = barbarianFree;
}

// Linux XP2 RVA 0x2a2e470
int32 Technology::GetCost() const {
    return m_Cost;
}

// Linux XP2 RVA 0x263d620
bool Technology::IsCritical() const {
    return m_Critical;
}

// Linux XP2 RVA 0x2270b50
void Technology::SetIsCritical(bool critical) {
    m_Critical = critical;
}

// Linux XP2 RVA 0x2219520
void Technology::SetDescription(const char * description) {
    if (description) m_Description = ::String::Basic(description);
    else m_Description.Clear();
}

// Linux XP2 RVA 0x21d6240
bool Technology::IsEmbarkAll() const {
    return m_EmbarkAll;
}

// Linux XP2 RVA 0x2270b60
void Technology::SetIsEmbarkAll(bool embarkAll) {
    m_EmbarkAll = embarkAll;
}

// Linux XP2 RVA 0x2baaa60
const char * Technology::GetEmbarkUnitType() const {
    return m_EmbarkUnitType.IsValid() ? m_EmbarkUnitType.Get().c_str() : nullptr;
}

// Linux XP2 RVA 0x2219580
void Technology::SetEmbarkUnitType(const char * embarkUnitType) {
    if (embarkUnitType) m_EmbarkUnitType = ::String::Basic(embarkUnitType);
    else m_EmbarkUnitType.Clear();
}

// Linux XP2 RVA 0x21e3a00
const char * Technology::GetEraType() const {
    return m_EraType.c_str();
}

// Linux XP2 RVA 0x22195e0
void Technology::SetEraType(const char * eraType) {
    if (eraType) m_EraType = eraType;
    else m_EraType.Empty();
}

// Linux XP2 RVA 0x21e39f0
const char * Technology::GetName() const {
    return m_Name.c_str();
}

// Linux XP2 RVA 0x2219600
void Technology::SetName(const char * name) {
    if (name) m_Name = name;
    else m_Name.Empty();
}

// Linux XP2 RVA 0x2189420
bool Technology::IsRepeatable() const {
    return m_Repeatable;
}

// Linux XP2 RVA 0x2270b70
void Technology::SetIsRepeatable(bool repeatable) {
    m_Repeatable = repeatable;
}

// Linux XP2 RVA 0x1fcec00
const char * Technology::GetTechnologyType() const {
    return m_TechnologyType.c_str();
}

// Linux XP2 RVA 0x2219620
void Technology::SetTechnologyType(const char * technologyType) {
    if (technologyType) m_TechnologyType = technologyType;
    else m_TechnologyType.Empty();
    m_TechnologyTypeHash = technologyType ? GameCore::Utilities::MakeHash(technologyType) : 0;
}

// Linux XP2 RVA 0x2270b80
void Technology::SetUITreeRow(const GameCore::Optional<int> & uITreeRow) {
    m_UITreeRow = uITreeRow;
}

// Linux XP2 RVA 0x1fcca50
const BoostReferenceCollection & Technology::GetBoostCollectionReference() const {
    return m_BoostCollectionReference;
}

// Linux XP2 RVA 0x2321ef0
void Technology::SetBoostCollectionReference(BoostReferenceCollection && boostCollectionReference) {
    m_BoostCollectionReference = std::move(boostCollectionReference);
}

// Linux XP2 RVA 0x2321f20
void Technology::SetBuildingCollectionReference(BuildingReferenceCollection && buildingCollectionReference) {
    m_BuildingCollectionReference = std::move(buildingCollectionReference);
}

// Linux XP2 RVA 0x2321f50
void Technology::SetDistrictCollectionReference(DistrictReferenceCollection && districtCollectionReference) {
    m_DistrictCollectionReference = std::move(districtCollectionReference);
}

// Linux XP2 RVA 0x21d6230
const Unit * Technology::GetEmbarkUnitReference() const {
    return m_EmbarkUnitReference;
}

// Linux XP2 RVA 0x2321f80
void Technology::SetEmbarkUnitReference(const Unit * embarkUnitReference) {
    m_EmbarkUnitReference = embarkUnitReference;
}

// Linux XP2 RVA 0x20de450
const Era * Technology::GetEraReference() const {
    return m_EraReference;
}

// Linux XP2 RVA 0x2321fb0
void Technology::SetEraReference(const Era * eraReference) {
    m_EraReference = eraReference;
}

// Linux XP2 RVA 0x2322240
void Technology::SetImprovementCollection(ImprovementReferenceCollection && improvementCollection) {
    m_ImprovementCollection = std::move(improvementCollection);
}

// Linux XP2 RVA 0x2322300
void Technology::SetImprovementTourismCollection(Improvement_TourismReferenceCollection && improvementTourismCollection) {
    m_ImprovementTourismCollection = std::move(improvementTourismCollection);
}

// Linux XP2 RVA 0x2322330
void Technology::SetMandatoryObsoleteTechCollection(UnitReferenceCollection && mandatoryObsoleteTechCollection) {
    m_MandatoryObsoleteTechCollection = std::move(mandatoryObsoleteTechCollection);
}

// Linux XP2 RVA 0x2322360
void Technology::SetObsoleteTechCollection(UnitReferenceCollection && obsoleteTechCollection) {
    m_ObsoleteTechCollection = std::move(obsoleteTechCollection);
}

// Linux XP2 RVA 0x2322390
void Technology::SetPolicyCollection(PolicyReferenceCollection && policyCollection) {
    m_PolicyCollection = std::move(policyCollection);
}

// Linux XP2 RVA 0x252ad20
const TechnologyPrereqReferenceCollection & Technology::GetPrereqTechCollection() const {
    return m_PrereqTechCollection;
}

// Linux XP2 RVA 0x2322680
void Technology::SetPrereqTechCollection(TechnologyPrereqReferenceCollection && prereqTechCollection) {
    m_PrereqTechCollection = std::move(prereqTechCollection);
}

// Linux XP2 RVA 0x2322740
void Technology::SetProjectCollection(ProjectReferenceCollection && projectCollection) {
    m_ProjectCollection = std::move(projectCollection);
}

// Linux XP2 RVA 0x2322770
void Technology::SetUnitCollection(UnitReferenceCollection && unitCollection) {
    m_UnitCollection = std::move(unitCollection);
}

} // namespace GameCore::Definition
