#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/Continent.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x222b490
void GameCore::Definition::Continent::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x22ba790
void GameCore::Definition::Continent::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x22bacc0
uint32 GameCore::Definition::Continent::GetTypeHash() const {
    return m_ContinentTypeHash;
}

// Linux XP2 RVA 0x295bd10
uint32 GameCore::Definition::Continent::GetCollectionIndex() const {
    return m_CollectionIndex;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f0ef0
void Continent::SetContinentType(const char * continentType) {
    if (continentType) {
        m_ContinentType = continentType;
        m_ContinentTypeHash = GameCore::Utilities::MakeHash(continentType);
    } else {
        m_ContinentType.Empty();
        m_ContinentTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21f0f30
void Continent::SetDescription(const char * description) {
    if (description) m_Description = description;
    else m_Description.Clear();
}

// Linux XP2 RVA 0x231b570
void Continent::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231b5a0
const char * Continent::GetTypeName() const {
    return m_ContinentType.c_str();
}

// Linux XP2 RVA 0x2907580
const char * Continent::GetContinentType() const { return m_ContinentType.c_str(); }

// Linux XP2 RVA 0x295bd20
const char * Continent::GetDescription() const { return m_Description.IsValid() ? m_Description.Get().c_str() : nullptr; }

// Linux XP2 RVA 0x222b430
Continent::Continent() = default;

// Linux XP2 RVA 0x227a3d0
// Linux XP2 RVA 0x227a400
Continent::~Continent() = default;

} // namespace GameCore::Definition
