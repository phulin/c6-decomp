#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/SettlementPreference.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x210a490
uint32 GameCore::Definition::SettlementPreference::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x210a4a0
int32 GameCore::Definition::SettlementPreference::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x226e500
void GameCore::Definition::SettlementPreference::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2304ca0
void GameCore::Definition::SettlementPreference::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x23051c0
uint32 GameCore::Definition::SettlementPreference::GetTypeHash() const {
    return m_PreferenceTypeHash;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x2217ac0
void SettlementPreference::SetPreferenceType(const char * preferenceType) {
    if (preferenceType) m_PreferenceType = preferenceType;
    else m_PreferenceType.Clear();
    m_PreferenceTypeHash = preferenceType ? GameCore::Utilities::MakeHash(preferenceType) : 0;
}

// Linux XP2 RVA 0x231e3d0
void SettlementPreference::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231e400
const char * SettlementPreference::GetTypeName() const {
    return m_PreferenceType ? m_PreferenceType.Get().c_str() : nullptr;
}

// Linux XP2 RVA 0x226e4c0
SettlementPreference::SettlementPreference() = default;

// Linux XP2 RVA 0x2280400
// Linux XP2 RVA 0x2280430
SettlementPreference::~SettlementPreference() = default;

} // namespace GameCore::Definition
