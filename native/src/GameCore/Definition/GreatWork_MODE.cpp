#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/GreatWork_MODE.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x22393c0
void GameCore::Definition::GreatWork_MODE::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x22d98a0
void GameCore::Definition::GreatWork_MODE::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x22d9dd0
uint32 GameCore::Definition::GreatWork_MODE::GetTypeHash() const {
    return m_GreatWorkTypeHash;
}

// Linux XP2 RVA 0x297aa40
uint32 GameCore::Definition::GreatWork_MODE::GetRequiredGovernorHash() const {
    return m_RequiredGovernorHash;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fdf80
void GreatWork_MODE::SetGreatWorkType(const char * greatWorkType) {
    if (greatWorkType) {
        m_GreatWorkType = greatWorkType;
        m_GreatWorkTypeHash = GameCore::Utilities::MakeHash(greatWorkType);
    } else {
        m_GreatWorkType.Empty();
        m_GreatWorkTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21fdfc0
void GreatWork_MODE::SetRequiredGovernor(const char * requiredGovernor) {
    if (requiredGovernor) m_RequiredGovernor = requiredGovernor;
    else m_RequiredGovernor.Clear();
    m_RequiredGovernorHash = requiredGovernor ? GameCore::Utilities::MakeHash(requiredGovernor) : 0;
}

// Linux XP2 RVA 0x231c800
void GreatWork_MODE::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231c830
const char * GreatWork_MODE::GetTypeName() const {
    return m_GreatWorkType.c_str();
}

// Linux XP2 RVA 0x2239360
GreatWork_MODE::GreatWork_MODE() = default;

// Linux XP2 RVA 0x227cff0
// Linux XP2 RVA 0x227d020
GreatWork_MODE::~GreatWork_MODE() = default;

} // namespace GameCore::Definition
