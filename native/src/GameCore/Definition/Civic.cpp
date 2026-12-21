#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Utilities/Functions.hpp"
#include <utility>
#include "GameCore/Definition/Civic.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Boost/Manager.hpp"
#include "GameCore/City/Culture.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Definition/Improvement_Tourism.hpp"
#include "GameCore/Definition/Policy.hpp"
#include "GameCore/Definition/StartingCivic.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Resource/Builder.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "GameCore/Utilities/Queue.hpp"

// Linux XP2 RVA 0x1fccdd0
uint32 GameCore::Definition::Civic::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x20172a0
uint32 GameCore::Definition::Civic::GetTypeHash() const {
    return m_CivicTypeHash;
}

// Linux XP2 RVA 0x20a0e60
int32 GameCore::Definition::Civic::GetCost() const {
    return m_Cost;
}

// Linux XP2 RVA 0x210bf90
int32 GameCore::Definition::Civic::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22286a0
void GameCore::Definition::Civic::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x22286c0
void GameCore::Definition::Civic::SetCost(int32 cost) {
    this->m_Cost = cost;
}

// Linux XP2 RVA 0x22b5ec0
void GameCore::Definition::Civic::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x297acd0
uint32 GameCore::Definition::Civic::GetCivicTypeHash() const {
    return m_CivicTypeHash;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x20363d0
const GameCore::Definition::GovernmentReferenceCollection & Civic::GetGovernmentCollection() const {
    return m_GovernmentCollection;
}

// Linux XP2 RVA 0x2036490
const GameCore::Definition::PolicyReferenceCollection & Civic::GetPolicyCollection() const {
    return m_PolicyCollection;
}

// Linux XP2 RVA 0x21d55d0
const GameCore::Definition::UnitReferenceCollection & Civic::GetUnitCollection() const {
    return m_UnitCollection;
}

// Linux XP2 RVA 0x21d5620
const GameCore::Definition::BuildingReferenceCollection & Civic::GetBuildingCollectionReference() const {
    return m_BuildingCollectionReference;
}

// Linux XP2 RVA 0x21d5630
const GameCore::Definition::DistrictReferenceCollection & Civic::GetDistrictCollectionReference() const {
    return m_DistrictCollectionReference;
}

// Linux XP2 RVA 0x231b270
void Civic::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x2228540
Civic::Civic() = default;

// Linux XP2 RVA 0x22799e0
// Linux XP2 RVA 0x2279ac0
Civic::~Civic() = default;

// Linux XP2 RVA 0x231b2a0
const char * Civic::GetTypeName() const {
    return m_CivicType.c_str();
}

// Linux XP2 RVA 0x21ef140
void Civic::SetAdvisorType(const char * advisorType) {
    if (advisorType) m_AdvisorType = ::String::Basic(advisorType);
    else m_AdvisorType.Clear();
}

// Linux XP2 RVA 0x2832d40
bool Civic::IsBarbarianFree() const {
    return m_BarbarianFree;
}

// Linux XP2 RVA 0x22286b0
void Civic::SetIsBarbarianFree(bool barbarianFree) {
    m_BarbarianFree = barbarianFree;
}

// Linux XP2 RVA 0x1fcebc0
const char * Civic::GetCivicType() const {
    return m_CivicType.c_str();
}

// Linux XP2 RVA 0x21ef1a0
void Civic::SetCivicType(const char * civicType) {
    if (civicType) m_CivicType = civicType;
    else m_CivicType.Empty();
    m_CivicTypeHash = civicType ? GameCore::Utilities::MakeHash(civicType) : 0;
}

// Linux XP2 RVA 0x21ef1e0
void Civic::SetDescription(const char * description) {
    if (description) m_Description = ::String::Basic(description);
    else m_Description.Clear();
}

// Linux XP2 RVA 0x2baaa90
bool Civic::IsEmbarkAll() const {
    return m_EmbarkAll;
}

// Linux XP2 RVA 0x22286d0
void Civic::SetIsEmbarkAll(bool embarkAll) {
    m_EmbarkAll = embarkAll;
}

// Linux XP2 RVA 0x2baaaa0
const char * Civic::GetEmbarkUnitType() const {
    return m_EmbarkUnitType.IsValid() ? m_EmbarkUnitType.Get().c_str() : nullptr;
}

// Linux XP2 RVA 0x21ef240
void Civic::SetEmbarkUnitType(const char * embarkUnitType) {
    if (embarkUnitType) m_EmbarkUnitType = ::String::Basic(embarkUnitType);
    else m_EmbarkUnitType.Clear();
}

// Linux XP2 RVA 0x21e3a60
const char * Civic::GetEraType() const {
    return m_EraType.c_str();
}

// Linux XP2 RVA 0x21ef2a0
void Civic::SetEraType(const char * eraType) {
    if (eraType) m_EraType = eraType;
    else m_EraType.Empty();
}

// Linux XP2 RVA 0x21e3a50
const char * Civic::GetName() const {
    return m_Name.c_str();
}

// Linux XP2 RVA 0x21ef2c0
void Civic::SetName(const char * name) {
    if (name) m_Name = name;
    else m_Name.Empty();
}

// Linux XP2 RVA 0x2035480
bool Civic::IsRepeatable() const {
    return m_Repeatable;
}

// Linux XP2 RVA 0x22286e0
void Civic::SetIsRepeatable(bool repeatable) {
    m_Repeatable = repeatable;
}

// Linux XP2 RVA 0x22286f0
void Civic::SetUITreeRow(const GameCore::Optional<int> & uITreeRow) {
    m_UITreeRow = uITreeRow;
}

// Linux XP2 RVA 0x1fcc9f0
const BoostReferenceCollection & Civic::GetBoostCollectionRef() const {
    return m_BoostCollectionRef;
}

// Linux XP2 RVA 0x2288020
void Civic::SetBoostCollectionRef(BoostReferenceCollection && boostCollectionRef) {
    m_BoostCollectionRef = std::move(boostCollectionRef);
}

// Linux XP2 RVA 0x22880e0
void Civic::SetBuildingCollectionReference(BuildingReferenceCollection && buildingCollectionReference) {
    m_BuildingCollectionReference = std::move(buildingCollectionReference);
}

// Linux XP2 RVA 0x2288370
void Civic::SetDistrictCollectionReference(DistrictReferenceCollection && districtCollectionReference) {
    m_DistrictCollectionReference = std::move(districtCollectionReference);
}

// Linux XP2 RVA 0x20de400
const Era * Civic::GetEraReference() const {
    return m_EraReference;
}

// Linux XP2 RVA 0x2288430
void Civic::SetEraReference(const Era * eraReference) {
    m_EraReference = eraReference;
}

// Linux XP2 RVA 0x2288720
void Civic::SetGovernmentCollection(GovernmentReferenceCollection && governmentCollection) {
    m_GovernmentCollection = std::move(governmentCollection);
}

// Linux XP2 RVA 0x2288aa0
void Civic::SetImprovementTourismCollection(Improvement_TourismReferenceCollection && improvementTourismCollection) {
    m_ImprovementTourismCollection = std::move(improvementTourismCollection);
}

// Linux XP2 RVA 0x2288b60
void Civic::SetMandatoryObsoleteCivicCollection(UnitReferenceCollection && mandatoryObsoleteCivicCollection) {
    m_MandatoryObsoleteCivicCollection = std::move(mandatoryObsoleteCivicCollection);
}

// Linux XP2 RVA 0x2288b90
void Civic::SetObsoleteCivicCollection(UnitReferenceCollection && obsoleteCivicCollection) {
    m_ObsoleteCivicCollection = std::move(obsoleteCivicCollection);
}

// Linux XP2 RVA 0x2288e20
void Civic::SetPolicyCollection(PolicyReferenceCollection && policyCollection) {
    m_PolicyCollection = std::move(policyCollection);
}

// Linux XP2 RVA 0x25200d0
const CivicPrereqReferenceCollection & Civic::GetPrereqCivicCollection() const {
    return m_PrereqCivicCollection;
}

// Linux XP2 RVA 0x22891a0
void Civic::SetPrereqCivicCollection(CivicPrereqReferenceCollection && prereqCivicCollection) {
    m_PrereqCivicCollection = std::move(prereqCivicCollection);
}

// Linux XP2 RVA 0x2289520
void Civic::SetStartingCivicCollection(StartingCivicReferenceCollection && startingCivicCollection) {
    m_StartingCivicCollection = std::move(startingCivicCollection);
}

// Linux XP2 RVA 0x22895e0
void Civic::SetUnitCollection(UnitReferenceCollection && unitCollection) {
    m_UnitCollection = std::move(unitCollection);
}

} // namespace GameCore::Definition
