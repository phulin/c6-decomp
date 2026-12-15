#include "GameCore/Definition/Leader_XP2.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22017b0
void Leader_XP2::SetLeaderType(const char* leaderType) {
    m_LeaderType = leaderType ? leaderType : "";
    m_LeaderTypeHash = leaderType ? GameCore::Utilities::MakeHash(leaderType) : 0;
}

// Linux XP2 RVA 0x22017f0
void Leader_XP2::SetMinorCivBonusType(const char* minorCivBonusType) {
    if (minorCivBonusType) m_MinorCivBonusType = minorCivBonusType;
    else m_MinorCivBonusType.reset();
}

// Linux XP2 RVA 0x223e0b0
Leader_XP2::Leader_XP2() = default;

// Linux XP2 RVA 0x227dc80
// Linux XP2 RVA 0x227dcb0
Leader_XP2::~Leader_XP2() = default;

// Linux XP2 RVA 0x231ccf0
void Leader_XP2::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231cd20
const char* Leader_XP2::GetTypeName() const {
    return m_LeaderType.c_str();
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x223e110
    void Leader_XP2::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22e2a90
    void Leader_XP2::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x223e120
    void Leader_XP2::SetIsOceanStart(bool oceanStart) { m_OceanStart = oceanStart; }

    // Linux XP2 RVA 0x2b35350
    [[nodiscard]] const char* Leader_XP2::GetMinorCivBonusType() const { return m_MinorCivBonusType ? m_MinorCivBonusType->c_str() : nullptr; }

    // Linux XP2 RVA 0x22e2fc0
    [[nodiscard]] std::uint32_t Leader_XP2::GetTypeHash() const { return m_LeaderTypeHash; }

}
