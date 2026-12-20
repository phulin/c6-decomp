#include "GameCore/Definition/Happiness.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x2239840
void GameCore::Definition::Happiness::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x22398b0
void GameCore::Definition::Happiness::SetRebellionPoints(int32 rebellionPoints) {
    this->m_RebellionPoints = rebellionPoints;
}

// Linux XP2 RVA 0x22dba10
void GameCore::Definition::Happiness::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x22dbf40
uint32 GameCore::Definition::Happiness::GetTypeHash() const {
    return m_HappinessTypeHash;
}

// Linux XP2 RVA 0x2473d90
uint32 GameCore::Definition::Happiness::GetCollectionIndex() const {
    return m_CollectionIndex;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fe3b0
void Happiness::SetHappinessType(const char * happinessType) {
    m_HappinessType = happinessType ? happinessType : "";
    m_HappinessTypeHash = happinessType ? GameCore::Utilities::MakeHash(happinessType) : 0;
}

// Linux XP2 RVA 0x21fe3f0
void Happiness::SetName(const char * name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x231c940
void Happiness::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231c970
const char * Happiness::GetTypeName() const { return m_HappinessType.c_str(); }

// Linux XP2 RVA 0x2907630
const char * Happiness::GetHappinessType() const {
    return m_HappinessType.c_str();
}

// Linux XP2 RVA 0x295d400
const char * Happiness::GetName() const {
    return m_Name.c_str();
}

} // namespace GameCore::Definition
