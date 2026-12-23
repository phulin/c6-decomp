#pragma once

#include "GameCore/Definition/Alliance.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x208ebd0
inline uint32 Alliance::GetAllianceTypeHash() const {
    return m_AllianceTypeHash;
}

// Linux XP2 RVA 0x206de60
inline const DiplomaticActionReferenceCollection & Alliance::GetActionCollection() const {
    return m_ActionCollection;
}

} // namespace GameCore::Definition
