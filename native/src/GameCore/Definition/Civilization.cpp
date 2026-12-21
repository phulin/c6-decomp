#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Optional.inl"
#include <utility>
#include "GameCore/Definition/Civilization.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x1fce710
uint32 GameCore::Definition::Civilization::GetTypeHash() const {
    return m_CivilizationTypeHash;
}

// Linux XP2 RVA 0x2229a80
void GameCore::Definition::Civilization::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2229a90
void GameCore::Definition::Civilization::SetRandomCityNameDepth(int32 randomCityNameDepth) {
    this->m_RandomCityNameDepth = randomCityNameDepth;
}

// Linux XP2 RVA 0x2289700
int32 GameCore::Definition::Civilization::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22b7500
void GameCore::Definition::Civilization::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x25e6f70
uint32 GameCore::Definition::Civilization::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x263d690
uint32 GameCore::Definition::Civilization::GetCivilizationTypeHash() const {
    return m_CivilizationTypeHash;
}

// Linux XP2 RVA 0x2a02110
int32 GameCore::Definition::Civilization::GetRandomCityNameDepth() const {
    return m_RandomCityNameDepth;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x1fce2b0
const char * Civilization::GetCivilizationType() const { return m_CivilizationType.c_str(); }

// Linux XP2 RVA 0x21ef930
void Civilization::SetAdjective(const char * adjective) {
    if (adjective) {
        m_Adjective = adjective;
    } else {
        m_Adjective.Empty();
    }
}

// Linux XP2 RVA 0x21ef950
void Civilization::SetCivilizationType(const char * civilizationType) {
    if (civilizationType) {
        m_CivilizationType = civilizationType;
        m_CivilizationTypeHash = GameCore::Utilities::MakeHash(civilizationType);
    } else {
        m_CivilizationType.Empty();
        m_CivilizationTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21ef990
void Civilization::SetDescription(const char * description) {
    if (description) m_Description = description;
    else m_Description.Clear();
}

// Linux XP2 RVA 0x21ef9f0
void Civilization::SetEthnicity(const char * ethnicity) {
    if (ethnicity) m_Ethnicity = ethnicity;
    else m_Ethnicity.Clear();
}

// Linux XP2 RVA 0x21efa50
void Civilization::SetName(const char * name) {
    if (name) {
        m_Name = name;
    } else {
        m_Name.Empty();
    }
}

// Linux XP2 RVA 0x21efa70
void Civilization::SetStartingCivilizationLevelType(const char * startingCivilizationLevelType) {
    if (startingCivilizationLevelType) {
        m_StartingCivilizationLevelType = startingCivilizationLevelType;
    } else {
        m_StartingCivilizationLevelType.Empty();
    }
}

// Linux XP2 RVA 0x231b330
void Civilization::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231b360
const char * Civilization::GetTypeName() const { return m_CivilizationType.c_str(); }

// Linux XP2 RVA 0x264cfe0
const char * Civilization::GetName() const { return m_Name.c_str(); }

// Linux XP2 RVA 0x28e8a20
const char * Civilization::GetDescription() const { return m_Description.IsValid() ? m_Description.Get().c_str() : nullptr; }

// Linux XP2 RVA 0x28e8a50
const char * Civilization::GetStartingCivilizationLevelType() const { return m_StartingCivilizationLevelType.c_str(); }

// Linux XP2 RVA 0x28e8a60
const char * Civilization::GetAdjective() const { return m_Adjective.c_str(); }

// Linux XP2 RVA 0x2229950
Civilization::Civilization() = default;

// Linux XP2 RVA 0x2279d90
// Linux XP2 RVA 0x2279e40
Civilization::~Civilization() = default;

// Linux XP2 RVA 0x29b3640
const CivilizationCitizenNameReferenceCollection & Civilization::GetCitizenNameCollection() const {
    return m_CitizenNameCollection;
}

// Linux XP2 RVA 0x22899e0
void Civilization::SetCitizenNameCollection(CivilizationCitizenNameReferenceCollection && citizenNameCollection) {
    m_CitizenNameCollection = std::move(citizenNameCollection);
}

// Linux XP2 RVA 0x2289d60
void Civilization::SetCityNameCollection(CityNameReferenceCollection && cityNameCollection) {
    m_CityNameCollection = std::move(cityNameCollection);
}

// Linux XP2 RVA 0x217a4a0
const ReligionReferenceCollection & Civilization::GetReligionCollection() const {
    return m_ReligionCollection;
}

// Linux XP2 RVA 0x228a0e0
void Civilization::SetReligionCollection(ReligionReferenceCollection && religionCollection) {
    m_ReligionCollection = std::move(religionCollection);
}

// Linux XP2 RVA 0x228a460
void Civilization::SetStartBiasFeatureCollection(StartBiasFeatureReferenceCollection && startBiasFeatureCollection) {
    m_StartBiasFeatureCollection = std::move(startBiasFeatureCollection);
}

// Linux XP2 RVA 0x228a7e0
void Civilization::SetStartBiasResourceCollection(StartBiasResourceReferenceCollection && startBiasResourceCollection) {
    m_StartBiasResourceCollection = std::move(startBiasResourceCollection);
}

// Linux XP2 RVA 0x228ab60
void Civilization::SetStartBiasRiverCollection(StartBiasRiverReferenceCollection && startBiasRiverCollection) {
    m_StartBiasRiverCollection = std::move(startBiasRiverCollection);
}

// Linux XP2 RVA 0x228aee0
void Civilization::SetStartBiasTerrainCollection(StartBiasTerrainReferenceCollection && startBiasTerrainCollection) {
    m_StartBiasTerrainCollection = std::move(startBiasTerrainCollection);
}

// Linux XP2 RVA 0x2425a00
const TraitReferenceCollection & Civilization::GetTraitCollection() const {
    return m_TraitCollection;
}

// Linux XP2 RVA 0x228afa0
void Civilization::SetTraitCollection(TraitReferenceCollection && traitCollection) {
    m_TraitCollection = std::move(traitCollection);
}

} // namespace GameCore::Definition
