#include "String/BasicT.inl"
#include "GameCore/Definition/Happiness_XP1.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x2239900
void GameCore::Definition::Happiness_XP1::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2239910
void GameCore::Definition::Happiness_XP1::SetIdentityPerTurnChange(int32 identityPerTurnChange) {
    this->m_IdentityPerTurnChange = identityPerTurnChange;
}

// Linux XP2 RVA 0x22dc240
void GameCore::Definition::Happiness_XP1::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x22dc770
uint32 GameCore::Definition::Happiness_XP1::GetTypeHash() const {
    return m_HappinessTypeHash;
}

// Linux XP2 RVA 0x2be5940
int32 GameCore::Definition::Happiness_XP1::GetIdentityPerTurnChange() const {
    return m_IdentityPerTurnChange;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fe680
void Happiness_XP1::SetHappinessType(const char * happinessType) {
    if (happinessType) {
        m_HappinessType = happinessType;
        m_HappinessTypeHash = GameCore::Utilities::MakeHash(happinessType);
    } else {
        m_HappinessType.Empty();
        m_HappinessTypeHash = 0;
    }
}

// Linux XP2 RVA 0x231c9a0
void Happiness_XP1::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231c9d0
const char * Happiness_XP1::GetTypeName() const {
    return m_HappinessType.c_str();
}

// Linux XP2 RVA 0x22398c0
Happiness_XP1::Happiness_XP1() = default;

// Linux XP2 RVA 0x227d150
// Linux XP2 RVA 0x227d180
Happiness_XP1::~Happiness_XP1() = default;

} // namespace GameCore::Definition
