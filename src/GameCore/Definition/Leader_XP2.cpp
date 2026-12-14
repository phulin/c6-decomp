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
