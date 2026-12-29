#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class GreatPersonClass; }
namespace GameCore::Definition { class Policy; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class ObsoletePolicy final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    ::String::Basic m_PolicyType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_ObsoletePolicy;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_RequiresAvailableGreatPersonClass;
    const GameCore::Definition::Policy * m_ObsoletePolicyReference;
    const GameCore::Definition::Policy * m_PolicyReference;
    const GameCore::Definition::GreatPersonClass * m_RequiresAvailableGreatPersonClassReference;
public:
    // XP2 declaration 0x2241210
    ObsoletePolicy() = default;
    // XP2 declaration 0x227e7c0
    // XP2 declaration 0x227e800
    ObsoletePolicy(const GameCore::Definition::ObsoletePolicy &);
    ObsoletePolicy(GameCore::Definition::ObsoletePolicy &&);
    GameCore::Definition::ObsoletePolicy & operator=(const GameCore::Definition::ObsoletePolicy &);
    GameCore::Definition::ObsoletePolicy & operator=(GameCore::Definition::ObsoletePolicy &&);
    // XP2 declaration 0x229a690
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2241290
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22eece0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2a80fd0
    const char * GetObsoletePolicy() const;
    // XP2 declaration 0x2204e80
    void SetObsoletePolicy(const char * obsoletePolicy);
    const char * GetPolicyType() const;
    // XP2 declaration 0x2204ee0
    void SetPolicyType(const char * policyType);
    // XP2 declaration 0x2a81010
    const char * GetRequiresAvailableGreatPersonClass() const;
    // XP2 declaration 0x2204f00
    void SetRequiresAvailableGreatPersonClass(const char * requiresAvailableGreatPersonClass);
    // XP2 declaration 0x2a81000
    const GameCore::Definition::Policy * GetObsoletePolicyReference() const;
    // XP2 declaration 0x229a6b0
    void SetObsoletePolicyReference(const GameCore::Definition::Policy * obsoletePolicyReference);
    // XP2 declaration 0x2a80fc0
    const GameCore::Definition::Policy * GetPolicyReference() const;
    // XP2 declaration 0x229a6e0
    void SetPolicyReference(const GameCore::Definition::Policy * policyReference);
    // XP2 declaration 0x2a81040
    const GameCore::Definition::GreatPersonClass * GetRequiresAvailableGreatPersonClassReference() const;
    // XP2 declaration 0x229a710
    void SetRequiresAvailableGreatPersonClassReference(const GameCore::Definition::GreatPersonClass * requiresAvailableGreatPersonClassReference);
    // XP2 declaration 0x231d3e0
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class ObsoletePolicy; }

namespace GameCore::Definition {

class ObsoletePolicyCollectionBuilder {
public:
    // XP2 declaration 0x2204f60
    static GameCore::Definition::ObsoletePolicy * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2205060
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2205070
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.h"
#include "CivTech/Libs/Database/include/Database_Interfaces.h"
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

namespace Database { class IDatabaseConnection1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

// XP2 declaration 0x2205080
void ResolveReferences_ObsoletePolicyObsoletePolicyReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::ObsoletePolicyCollection & obsoletePolicy, const GameCore::Definition::PolicyCollection & policyDefinitions);
// XP2 declaration 0x2205090
void ResolveReferences_ObsoletePolicyPolicyReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::ObsoletePolicyCollection & obsoletePolicy, const GameCore::Definition::PolicyCollection & policyDefinitions);
// XP2 declaration 0x22050a0
void ResolveReferences_ObsoletePolicyRequiresAvailableGreatPersonClassReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::ObsoletePolicyCollection & obsoletePolicy, const GameCore::Definition::GreatPersonClassCollection & greatPersonClassDefinitions);

} // namespace GameCore::Definition
