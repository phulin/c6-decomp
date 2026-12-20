#include "GameCore/Definition/Era.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x20368d0
int32 GameCore::Definition::Era::GetChronologyIndex() const {
    return m_ChronologyIndex;
}

// Linux XP2 RVA 0x2059240
uint32 GameCore::Definition::Era::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x21df1a0
uint32 GameCore::Definition::Era::GetTypeHash() const {
    return m_EraTypeHash;
}

// Linux XP2 RVA 0x2232220
void GameCore::Definition::Era::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2232230
void GameCore::Definition::Era::SetChronologyIndex(int32 chronologyIndex) {
    this->m_ChronologyIndex = chronologyIndex;
}

// Linux XP2 RVA 0x2232240
void GameCore::Definition::Era::SetEmbarkedUnitStrength(int32 embarkedUnitStrength) {
    this->m_EmbarkedUnitStrength = embarkedUnitStrength;
}

// Linux XP2 RVA 0x2232250
void GameCore::Definition::Era::SetEraCivicBackgroundTextureOffsetX(int32 eraCivicBackgroundTextureOffsetX) {
    this->m_EraCivicBackgroundTextureOffsetX = eraCivicBackgroundTextureOffsetX;
}

// Linux XP2 RVA 0x2232260
void GameCore::Definition::Era::SetEraTechBackgroundTextureOffsetX(int32 eraTechBackgroundTextureOffsetX) {
    this->m_EraTechBackgroundTextureOffsetX = eraTechBackgroundTextureOffsetX;
}

// Linux XP2 RVA 0x2232270
void GameCore::Definition::Era::SetGreatPersonBaseCost(int32 greatPersonBaseCost) {
    this->m_GreatPersonBaseCost = greatPersonBaseCost;
}

// Linux XP2 RVA 0x2232290
void GameCore::Definition::Era::SetWarmongerPoints(int32 warmongerPoints) {
    this->m_WarmongerPoints = warmongerPoints;
}

// Linux XP2 RVA 0x22841e0
int32 GameCore::Definition::Era::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22c8490
void GameCore::Definition::Era::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x24226e0
uint32 GameCore::Definition::Era::GetEraTypeHash() const {
    return m_EraTypeHash;
}

// Linux XP2 RVA 0x28e1270
int32 GameCore::Definition::Era::GetWarmongerPoints() const {
    return m_WarmongerPoints;
}

// Linux XP2 RVA 0x29d4280
int32 GameCore::Definition::Era::GetGreatPersonBaseCost() const {
    return m_GreatPersonBaseCost;
}

// Linux XP2 RVA 0x2c2c4c0
int32 GameCore::Definition::Era::GetEmbarkedUnitStrength() const {
    return m_EmbarkedUnitStrength;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x20e2c20
const char * Era::GetTypeName() const { return m_EraType.c_str(); }

// Linux XP2 RVA 0x21e3c50
const char * Era::GetEraType() const {
    return m_EraType.c_str();
}

// Linux XP2 RVA 0x21f7a10
void Era::SetDescription(const char * description) {
    if (description) m_Description = description;
    else m_Description.Clear();
}

// Linux XP2 RVA 0x21f7a70
void Era::SetEraCivicBackgroundTexture(const char * eraCivicBackgroundTexture) {
    if (eraCivicBackgroundTexture) m_EraCivicBackgroundTexture = eraCivicBackgroundTexture;
    else m_EraCivicBackgroundTexture.Clear();
}

// Linux XP2 RVA 0x21f7ad0
void Era::SetEraTechBackgroundTexture(const char * eraTechBackgroundTexture) {
    if (eraTechBackgroundTexture) m_EraTechBackgroundTexture = eraTechBackgroundTexture;
    else m_EraTechBackgroundTexture.Clear();
}

// Linux XP2 RVA 0x21f7b30
void Era::SetEraType(const char * eraType) {
    m_EraType = eraType ? eraType : "";
    m_EraTypeHash = eraType ? GameCore::Utilities::MakeHash(eraType) : 0;
}

// Linux XP2 RVA 0x21f7b70
void Era::SetName(const char * name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x21f7b90
void Era::SetWarmongerLevelDescription(const char * warmongerLevelDescription) {
    if (warmongerLevelDescription) m_WarmongerLevelDescription = warmongerLevelDescription;
    else m_WarmongerLevelDescription.Clear();
}

// Linux XP2 RVA 0x231bda0
void Era::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x278e9d0
const char * Era::GetName() const { return m_Name.c_str(); }

// Linux XP2 RVA 0x2bf1ea0
const char * Era::GetWarmongerLevelDescription() const {
    return m_WarmongerLevelDescription ? m_WarmongerLevelDescription.Get().c_str() : nullptr;
}

} // namespace GameCore::Definition
