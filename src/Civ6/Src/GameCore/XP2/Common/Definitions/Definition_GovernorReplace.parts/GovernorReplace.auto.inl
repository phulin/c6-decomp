#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorReplace.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::GovernorReplace::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline int32 GameCore::Definition::GovernorReplace::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::GovernorReplace::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::GovernorReplace::GetCollectionIndex() const {
    return m_CollectionIndex;
}
namespace GameCore::Definition {
inline void GovernorReplace::SetReplacesGovernorType(const char * replacesGovernorType) {
    if (replacesGovernorType) {
        m_ReplacesGovernorType = replacesGovernorType;
    } else {
        m_ReplacesGovernorType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void GovernorReplace::SetUniqueGovernorType(const char * uniqueGovernorType) {
    if (uniqueGovernorType) {
        m_UniqueGovernorType = uniqueGovernorType;
    } else {
        m_UniqueGovernorType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void GovernorReplace::SetBaseGovernorReference(const GameCore::Definition::Governor * baseGovernorReference) { m_BaseGovernorReference = baseGovernorReference; }
}
namespace GameCore::Definition {
inline void GovernorReplace::SetReplacementGovernorReference(const GameCore::Definition::Governor * replacementGovernorReference) { m_ReplacementGovernorReference = replacementGovernorReference; }
}
namespace GameCore::Definition {
inline void GovernorReplace::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline const GameCore::Definition::Governor * GovernorReplace::GetBaseGovernorReference() const { return m_BaseGovernorReference; }
}
namespace GameCore::Definition {
}
