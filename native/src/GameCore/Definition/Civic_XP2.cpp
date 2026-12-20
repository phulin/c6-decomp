#include "String/BasicT.inl"
#include "GameCore/Definition/Civic_XP2.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x2229920
void GameCore::Definition::Civic_XP2::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2229930
void GameCore::Definition::Civic_XP2::SetIsHiddenUntilPrereqComplete(bool hiddenUntilPrereqComplete) {
    this->m_HiddenUntilPrereqComplete = hiddenUntilPrereqComplete;
}

// Linux XP2 RVA 0x2229940
void GameCore::Definition::Civic_XP2::SetIsRandomPrereqs(bool randomPrereqs) {
    this->m_RandomPrereqs = randomPrereqs;
}

// Linux XP2 RVA 0x22b66d0
void GameCore::Definition::Civic_XP2::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x22b6c00
uint32 GameCore::Definition::Civic_XP2::GetTypeHash() const {
    return m_CivicTypeHash;
}

// Linux XP2 RVA 0x297af70
bool GameCore::Definition::Civic_XP2::IsRandomPrereqs() const {
    return m_RandomPrereqs;
}

// Linux XP2 RVA 0x2a81130
bool GameCore::Definition::Civic_XP2::IsHiddenUntilPrereqComplete() const {
    return m_HiddenUntilPrereqComplete;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ef810
void Civic_XP2::SetCivicType(const char * value) {
        m_CivicType = value ? value : "";
        m_CivicTypeHash = value ? GameCore::Utilities::MakeHash(m_CivicType.c_str()) : 0;
    }

// Linux XP2 RVA 0x231b2d0
void Civic_XP2::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231b300
const char * Civic_XP2::GetTypeName() const {
    return m_CivicType.c_str();
}

// Linux XP2 RVA 0x22298e0
Civic_XP2::Civic_XP2() = default;

// Linux XP2 RVA 0x2279cd0
// Linux XP2 RVA 0x2279d00
Civic_XP2::~Civic_XP2() = default;

} // namespace GameCore::Definition
