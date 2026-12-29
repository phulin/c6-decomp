#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Alliance.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2082e90
inline uint32 Alliance::GetTypeHash() const {
    return m_AllianceTypeHash;
}

// Linux XP2 RVA 0x208ed30
inline uint32 Alliance::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x208ebd0
inline uint32 Alliance::GetAllianceTypeHash() const {
    return m_AllianceTypeHash;
}

// Linux XP2 RVA 0x206de60
inline const DiplomaticActionReferenceCollection & Alliance::GetActionCollection() const {
    return m_ActionCollection;
}

} // namespace GameCore::Definition
