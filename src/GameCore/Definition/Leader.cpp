#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Optional.inl"
#include <utility>
#include "GameCore/Definition/Leader.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/Leader.cpp.h"





















namespace GameCore::Definition {







// Linux XP2 RVA 0x2201350
void Leader::SetInheritFrom(const char * inheritFrom) {
    if (inheritFrom) m_InheritFrom = inheritFrom;
    else m_InheritFrom.Clear();
}

// Linux XP2 RVA 0x22013b0
void Leader::SetLeaderType(const char * leaderType) {
    if (leaderType) {
        m_LeaderType = leaderType;
        m_LeaderTypeHash = GameCore::Utilities::MakeHash(leaderType);
    } else {
        m_LeaderType.Empty();
        m_LeaderTypeHash = 0;
    }
}



// Linux XP2 RVA 0x2201410
void Leader::SetOperationList(const char * operationList) {
    if (operationList) m_OperationList = operationList;
    else m_OperationList.Clear();
}













// Linux XP2 RVA 0x227db30
// Linux XP2 RVA 0x227dbb0
Leader::~Leader() = default;











} // namespace GameCore::Definition
