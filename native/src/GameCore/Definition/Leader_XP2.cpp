#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/Leader_XP2.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x223e110
void GameCore::Definition::Leader_XP2::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x223e120
void GameCore::Definition::Leader_XP2::SetIsOceanStart(bool oceanStart) {
    this->m_OceanStart = oceanStart;
}

// Linux XP2 RVA 0x22e2a90
void GameCore::Definition::Leader_XP2::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x22e2fc0
uint32 GameCore::Definition::Leader_XP2::GetTypeHash() const {
    return m_LeaderTypeHash;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x22017b0
void Leader_XP2::SetLeaderType(const char * leaderType) {
    if (leaderType) {
        m_LeaderType = leaderType;
        m_LeaderTypeHash = GameCore::Utilities::MakeHash(leaderType);
    } else {
        m_LeaderType.Empty();
        m_LeaderTypeHash = 0;
    }
}

// Linux XP2 RVA 0x22017f0
void Leader_XP2::SetMinorCivBonusType(const char * minorCivBonusType) {
    if (minorCivBonusType) m_MinorCivBonusType = minorCivBonusType;
    else m_MinorCivBonusType.Clear();
}

// Linux XP2 RVA 0x231ccf0
void Leader_XP2::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231cd20
const char * Leader_XP2::GetTypeName() const {
    return m_LeaderType.c_str();
}

// Linux XP2 RVA 0x2b35350
const char * Leader_XP2::GetMinorCivBonusType() const { return m_MinorCivBonusType.IsValid() ? m_MinorCivBonusType.Get().c_str() : nullptr; }

// Linux XP2 RVA 0x223e0b0
Leader_XP2::Leader_XP2() = default;

// Linux XP2 RVA 0x227dc80
// Linux XP2 RVA 0x227dcb0
Leader_XP2::~Leader_XP2() = default;

} // namespace GameCore::Definition
