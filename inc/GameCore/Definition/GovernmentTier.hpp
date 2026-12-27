#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "GameCore/Definition/DefinitionReferenceCollection.hpp"
#include "GameCore/Definition/GovernmentReferenceCollection.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class GovernmentTier final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_TierTypeHash;
    int32 m_Sorting;
    ::String::Basic m_TierType;
    GameCore::Definition::GovernmentReferenceCollection m_GovernmentsOfTier;
public:
    // XP2 declaration 0x22363d0
    GovernmentTier() = default;
    // XP2 declaration 0x227c650
    // XP2 declaration 0x227c680
    virtual ~GovernmentTier();
    GovernmentTier(const GameCore::Definition::GovernmentTier &);
    GovernmentTier(GameCore::Definition::GovernmentTier &&);
    GameCore::Definition::GovernmentTier & operator=(const GameCore::Definition::GovernmentTier &);
    GameCore::Definition::GovernmentTier & operator=(GameCore::Definition::GovernmentTier &&);
    // XP2 declaration 0x2284450
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2236420
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x2a80930
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22d3840
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22d3d70
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231c490
    const char * GetTypeName() const;
    // XP2 declaration 0x285fc50
    int32 GetSorting() const;
    // XP2 declaration 0x2236430
    void SetSorting(int32 sorting);
    const char * GetTierType() const;
    // XP2 declaration 0x2849d00
    uint32 GetTierTypeHash() const;
    // XP2 declaration 0x21fb070
    void SetTierType(const char * tierType);
    // XP2 declaration 0x2a81540
    const GameCore::Definition::GovernmentReferenceCollection & GetGovernmentsOfTier() const;
    // XP2 declaration 0x2294e10
    void SetGovernmentsOfTier(GameCore::Definition::GovernmentReferenceCollection && governmentsOfTier);
    // XP2 declaration 0x231c460
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition
