#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/HeroClass.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x20e32f0
uint32 GameCore::Definition::HeroClass::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x2239a40
void GameCore::Definition::HeroClass::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2296a70
int32 GameCore::Definition::HeroClass::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22dca70
void GameCore::Definition::HeroClass::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x22dcfa0
uint32 GameCore::Definition::HeroClass::GetTypeHash() const {
    return m_HeroClassTypeHash;
}

// Linux XP2 RVA 0x265b000
uint32 GameCore::Definition::HeroClass::GetArtifactGreatWorkTypeHash() const {
    return m_ArtifactGreatWorkTypeHash;
}

// Linux XP2 RVA 0x265b140
uint32 GameCore::Definition::HeroClass::GetCreationProjectTypeHash() const {
    return m_CreationProjectTypeHash;
}

// Linux XP2 RVA 0x265b280
uint32 GameCore::Definition::HeroClass::GetEpicGreatWorkTypeHash() const {
    return m_EpicGreatWorkTypeHash;
}

// Linux XP2 RVA 0x2c2c140
uint32 GameCore::Definition::HeroClass::GetUnitTypeHash() const {
    return m_UnitTypeHash;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x20e32e0
const char * HeroClass::GetTypeName() const {
    return m_HeroClassType.c_str();
}

// Linux XP2 RVA 0x21fe780
void HeroClass::SetArtifactGreatWorkType(const char * artifactGreatWorkType) {
    if (artifactGreatWorkType) m_ArtifactGreatWorkType = artifactGreatWorkType;
    else m_ArtifactGreatWorkType.Clear();
    m_ArtifactGreatWorkTypeHash = artifactGreatWorkType ? GameCore::Utilities::MakeHash(artifactGreatWorkType) : 0;
}

// Linux XP2 RVA 0x21fe800
void HeroClass::SetCreationProjectType(const char * creationProjectType) {
    if (creationProjectType) {
        m_CreationProjectType = creationProjectType;
        m_CreationProjectTypeHash = GameCore::Utilities::MakeHash(creationProjectType);
    } else {
        m_CreationProjectType.Empty();
        m_CreationProjectTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21fe840
void HeroClass::SetDescription(const char * description) {
    if (description) m_Description = description;
    else m_Description.Empty();
}

// Linux XP2 RVA 0x21fe860
void HeroClass::SetDiscoveryMinEraType(const char * discoveryMinEraType) {
    if (discoveryMinEraType) m_DiscoveryMinEraType = discoveryMinEraType;
    else m_DiscoveryMinEraType.Clear();
    m_DiscoveryMinEraTypeHash = discoveryMinEraType ? GameCore::Utilities::MakeHash(discoveryMinEraType) : 0;
}

// Linux XP2 RVA 0x21fe8e0
void HeroClass::SetEpicGreatWorkType(const char * epicGreatWorkType) {
    if (epicGreatWorkType) m_EpicGreatWorkType = epicGreatWorkType;
    else m_EpicGreatWorkType.Clear();
    m_EpicGreatWorkTypeHash = epicGreatWorkType ? GameCore::Utilities::MakeHash(epicGreatWorkType) : 0;
}

// Linux XP2 RVA 0x21fe960
void HeroClass::SetHeroClassType(const char * heroClassType) {
    if (heroClassType) {
        m_HeroClassType = heroClassType;
        m_HeroClassTypeHash = GameCore::Utilities::MakeHash(heroClassType);
    } else {
        m_HeroClassType.Empty();
        m_HeroClassTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21fe9a0
void HeroClass::SetName(const char * name) {
    if (name) m_Name = name;
    else m_Name.Empty();
}

// Linux XP2 RVA 0x21fe9c0
void HeroClass::SetUnitType(const char * unitType) {
    if (unitType) {
        m_UnitType = unitType;
        m_UnitTypeHash = GameCore::Utilities::MakeHash(unitType);
    } else {
        m_UnitType.Empty();
        m_UnitTypeHash = 0;
    }
}

// Linux XP2 RVA 0x2296a90
void HeroClass::SetDiscoveryMinEraReference(const GameCore::Definition::Era * discoveryMinEraReference) { m_DiscoveryMinEraReference = discoveryMinEraReference; }

// Linux XP2 RVA 0x2296ac0
void HeroClass::SetUnitReference(const GameCore::Definition::Unit * unitReference) { m_UnitReference = unitReference; }

// Linux XP2 RVA 0x231c9e0
void HeroClass::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x265a6a0
const GameCore::Definition::Unit * HeroClass::GetUnitReference() const { return m_UnitReference; }

// Linux XP2 RVA 0x265a750
const char * HeroClass::GetName() const {
    return m_Name.c_str();
}

// Linux XP2 RVA 0x265b1e0
const char * HeroClass::GetEpicGreatWorkType() const {
    return m_EpicGreatWorkType.IsValid() ? m_EpicGreatWorkType.Get().c_str() : nullptr;
}

// Linux XP2 RVA 0x265b290
const char * HeroClass::GetArtifactGreatWorkType() const {
    return m_ArtifactGreatWorkType.IsValid() ? m_ArtifactGreatWorkType.Get().c_str() : nullptr;
}

// Linux XP2 RVA 0x269ed80
const GameCore::Definition::Era * HeroClass::GetDiscoveryMinEraReference() const { return m_DiscoveryMinEraReference; }

// Linux XP2 RVA 0x2239920
HeroClass::HeroClass() = default;

// Linux XP2 RVA 0x227d1a0
// Linux XP2 RVA 0x227d210
HeroClass::~HeroClass() = default;

} // namespace GameCore::Definition
