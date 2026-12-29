#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ObsoletePolicy.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::ObsoletePolicy::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline int32 GameCore::Definition::ObsoletePolicy::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::ObsoletePolicy::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline void ObsoletePolicy::SetPolicyType(const char * policyType) {
    if (policyType) {
        m_PolicyType = policyType;
    } else {
        m_PolicyType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void ObsoletePolicy::SetObsoletePolicyReference(const GameCore::Definition::Policy * obsoletePolicyReference) { m_ObsoletePolicyReference = obsoletePolicyReference; }
}
namespace GameCore::Definition {
inline void ObsoletePolicy::SetPolicyReference(const GameCore::Definition::Policy * policyReference) { m_PolicyReference = policyReference; }
}
namespace GameCore::Definition {
inline void ObsoletePolicy::SetRequiresAvailableGreatPersonClassReference(const GameCore::Definition::GreatPersonClass * requiresAvailableGreatPersonClassReference) { m_RequiresAvailableGreatPersonClassReference = requiresAvailableGreatPersonClassReference; }
}
namespace GameCore::Definition {
inline void ObsoletePolicy::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline const GameCore::Definition::Policy * ObsoletePolicy::GetPolicyReference() const { return m_PolicyReference; }
}
namespace GameCore::Definition {
inline const char * ObsoletePolicy::GetObsoletePolicy() const { return m_ObsoletePolicy.IsValid() ? m_ObsoletePolicy.Get().c_str() : nullptr; }
}
namespace GameCore::Definition {
inline const GameCore::Definition::Policy * ObsoletePolicy::GetObsoletePolicyReference() const { return m_ObsoletePolicyReference; }
}
namespace GameCore::Definition {
inline const char * ObsoletePolicy::GetRequiresAvailableGreatPersonClass() const { return m_RequiresAvailableGreatPersonClass.IsValid() ? m_RequiresAvailableGreatPersonClass.Get().c_str() : nullptr; }
}
namespace GameCore::Definition {
inline const GameCore::Definition::GreatPersonClass * ObsoletePolicy::GetRequiresAvailableGreatPersonClassReference() const { return m_RequiresAvailableGreatPersonClassReference; }
}
namespace GameCore::Definition {
}
