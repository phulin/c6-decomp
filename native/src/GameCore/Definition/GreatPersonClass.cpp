#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Optional.inl"
#include <utility>
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x20a1080
uint32 GameCore::Definition::GreatPersonClass::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x20e2d20
uint32 GameCore::Definition::GreatPersonClass::GetTypeHash() const {
    return m_GreatPersonClassTypeHash;
}

// Linux XP2 RVA 0x22377b0
void GameCore::Definition::GreatPersonClass::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x22377c0
void GameCore::Definition::GreatPersonClass::SetIsAvailableInTimeline(bool availableInTimeline) {
    this->m_AvailableInTimeline = availableInTimeline;
}

// Linux XP2 RVA 0x22377d0
void GameCore::Definition::GreatPersonClass::SetIsGenerateDuplicateIndividuals(bool generateDuplicateIndividuals) {
    this->m_GenerateDuplicateIndividuals = generateDuplicateIndividuals;
}

// Linux XP2 RVA 0x2287690
int32 GameCore::Definition::GreatPersonClass::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22d7810
void GameCore::Definition::GreatPersonClass::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x2429d60
uint32 GameCore::Definition::GreatPersonClass::GetUnitTypeHash() const {
    return m_UnitTypeHash;
}

// Linux XP2 RVA 0x27581d0
bool GameCore::Definition::GreatPersonClass::IsAvailableInTimeline() const {
    return m_AvailableInTimeline;
}

// Linux XP2 RVA 0x29393b0
uint32 GameCore::Definition::GreatPersonClass::GetGreatPersonClassTypeHash() const {
    return m_GreatPersonClassTypeHash;
}

// Linux XP2 RVA 0x29d41b0
bool GameCore::Definition::GreatPersonClass::IsGenerateDuplicateIndividuals() const {
    return m_GenerateDuplicateIndividuals;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x20ddcd0
const GameCore::Definition::PseudoYield * GreatPersonClass::GetPseudoYieldReference() const { return m_PseudoYieldReference; }

// Linux XP2 RVA 0x20e2c60
const char * GreatPersonClass::GetTypeName() const { return m_GreatPersonClassType.c_str(); }

// Linux XP2 RVA 0x21fc200
void GreatPersonClass::SetActionIcon(const char * actionIcon) {
    if (actionIcon) m_ActionIcon = actionIcon;
    else m_ActionIcon.Empty();
}

// Linux XP2 RVA 0x21fc220
void GreatPersonClass::SetDistrictType(const char * districtType) {
    if (districtType) m_DistrictType = districtType;
    else m_DistrictType.Empty();
}

// Linux XP2 RVA 0x21fc240
void GreatPersonClass::SetGreatPersonClassType(const char * greatPersonClassType) {
    if (greatPersonClassType) {
        m_GreatPersonClassType = greatPersonClassType;
        m_GreatPersonClassTypeHash = GameCore::Utilities::MakeHash(greatPersonClassType);
    } else {
        m_GreatPersonClassType.Empty();
        m_GreatPersonClassTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21fc280
void GreatPersonClass::SetIconString(const char * iconString) {
    if (iconString) m_IconString = iconString;
    else m_IconString.Empty();
}

// Linux XP2 RVA 0x21fc2a0
void GreatPersonClass::SetName(const char * name) {
    if (name) m_Name = name;
    else m_Name.Empty();
}

// Linux XP2 RVA 0x21fc2c0
void GreatPersonClass::SetPseudoYieldType(const char * pseudoYieldType) {
    if (pseudoYieldType) m_PseudoYieldType = pseudoYieldType;
    else m_PseudoYieldType.Clear();
}

// Linux XP2 RVA 0x21fc320
void GreatPersonClass::SetUnitType(const char * unitType) {
    if (unitType) {
        m_UnitType = unitType;
        m_UnitTypeHash = GameCore::Utilities::MakeHash(unitType);
    } else {
        m_UnitType.Empty();
        m_UnitTypeHash = 0;
    }
}

// Linux XP2 RVA 0x2295b80
void GreatPersonClass::SetDistrictReference(const GameCore::Definition::District * districtReference) { m_DistrictReference = districtReference; }

// Linux XP2 RVA 0x2295f20
void GreatPersonClass::SetPseudoYieldReference(const GameCore::Definition::PseudoYield * pseudoYieldReference) { m_PseudoYieldReference = pseudoYieldReference; }

// Linux XP2 RVA 0x2295f50
void GreatPersonClass::SetUnitReference(const GameCore::Definition::Unit * unitReference) { m_UnitReference = unitReference; }

// Linux XP2 RVA 0x231c6d0
void GreatPersonClass::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x26d76d0
const char * GreatPersonClass::GetGreatPersonClassType() const { return m_GreatPersonClassType.c_str(); }

// Linux XP2 RVA 0x28e11b0
const char * GreatPersonClass::GetName() const { return m_Name.c_str(); }

// Linux XP2 RVA 0x29d3d30
const GameCore::Definition::Unit * GreatPersonClass::GetUnitReference() const { return m_UnitReference; }

// Linux XP2 RVA 0x29d4110
const GameCore::Definition::District * GreatPersonClass::GetDistrictReference() const { return m_DistrictReference; }

// Linux XP2 RVA 0x2c970d0
const char * GreatPersonClass::GetIconString() const {
    return m_IconString.c_str();
}

// Linux XP2 RVA 0x22376a0
GreatPersonClass::GreatPersonClass() = default;

// Linux XP2 RVA 0x227cb90
// Linux XP2 RVA 0x227cc00
GreatPersonClass::~GreatPersonClass() = default;

// Linux XP2 RVA 0x2127c60
GameCore::Optional<int> GreatPersonClass::GetMaxPlayerInstances() const {
    return m_MaxPlayerInstances;
}

// Linux XP2 RVA 0x22377e0
void GreatPersonClass::SetMaxPlayerInstances(const GameCore::Optional<int> & maxPlayerInstances) {
    m_MaxPlayerInstances = maxPlayerInstances;
}

// Linux XP2 RVA 0x29d3cc0
const ExcludedGreatPersonClassReferenceCollection & GreatPersonClass::GetExclusionReference() const {
    return m_ExclusionReference;
}

// Linux XP2 RVA 0x2295e60
void GreatPersonClass::SetExclusionReference(ExcludedGreatPersonClassReferenceCollection && exclusionReference) {
    m_ExclusionReference = std::move(exclusionReference);
}

} // namespace GameCore::Definition
