#include "GameCore/Definition/CivilizationLeader.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21efdd0
void CivilizationLeader::SetCapitalName(const char* capitalName) {
    m_CapitalName = capitalName ? capitalName : "";
}

// Linux XP2 RVA 0x21efdf0
void CivilizationLeader::SetCivilizationType(const char* civilizationType) {
    m_CivilizationType = civilizationType ? civilizationType : "";
}

// Linux XP2 RVA 0x21efe10
void CivilizationLeader::SetLeaderType(const char* leaderType) {
    m_LeaderType = leaderType ? leaderType : "";
}

// Linux XP2 RVA 0x222a4b0
CivilizationLeader::CivilizationLeader() = default;

// Linux XP2 RVA 0x227a000
// Linux XP2 RVA 0x227a040
CivilizationLeader::~CivilizationLeader() = default;

// Linux XP2 RVA 0x231b3c0
void CivilizationLeader::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x222a530
    void CivilizationLeader::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22b8000
    void CivilizationLeader::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

}
