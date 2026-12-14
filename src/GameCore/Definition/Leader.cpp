#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x214f660
const char* Leader::GetOperationList() const {
    return m_OperationList ? m_OperationList->c_str() : nullptr;
}

// Linux XP2 RVA 0x2201350
void Leader::SetInheritFrom(const char* inheritFrom) {
    if (inheritFrom) m_InheritFrom = inheritFrom;
    else m_InheritFrom.reset();
}

// Linux XP2 RVA 0x22013b0
void Leader::SetLeaderType(const char* leaderType) {
    m_LeaderType = leaderType ? leaderType : "";
    m_LeaderTypeHash = leaderType ? GameCore::Utilities::MakeHash(leaderType) : 0;
}

// Linux XP2 RVA 0x22013f0
void Leader::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x2201410
void Leader::SetOperationList(const char* operationList) {
    if (operationList) m_OperationList = operationList;
    else m_OperationList.reset();
}

// Linux XP2 RVA 0x2201470
void Leader::SetSex(const char* sex) {
    m_Sex = sex ? sex : "";
}

// Linux XP2 RVA 0x223d960
Leader::Leader() = default;

// Linux XP2 RVA 0x227db30
// Linux XP2 RVA 0x227dbb0
Leader::~Leader() = default;

// Linux XP2 RVA 0x231cc90
void Leader::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

} // namespace GameCore::Definition
