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
    m_Adjective = adjective ? adjective : "";
}

// Linux XP2 RVA 0x21ef950
void Civilization::SetCivilizationType(const char * civilizationType) {
    m_CivilizationType = civilizationType ? civilizationType : "";
    m_CivilizationTypeHash = civilizationType ? GameCore::Utilities::MakeHash(civilizationType) : 0;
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
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x21efa70
void Civilization::SetStartingCivilizationLevelType(const char * startingCivilizationLevelType) {
    m_StartingCivilizationLevelType = startingCivilizationLevelType ? startingCivilizationLevelType : "";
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
const char * Civilization::GetDescription() const { return m_Description ? m_Description.Get().c_str() : nullptr; }

// Linux XP2 RVA 0x28e8a50
const char * Civilization::GetStartingCivilizationLevelType() const { return m_StartingCivilizationLevelType.c_str(); }

// Linux XP2 RVA 0x28e8a60
const char * Civilization::GetAdjective() const { return m_Adjective.c_str(); }

} // namespace GameCore::Definition
