#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class GovernmentTier : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21fb070
    void SetTierType(const char * tierType);
    // XP2 declaration 0x22363d0
    GovernmentTier();
    // XP2 declaration 0x2236420
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2236430
    void SetSorting(int32_t sorting);
    // XP2 declaration 0x227c650
    // XP2 declaration 0x227c680
    virtual ~GovernmentTier();
    // XP2 declaration 0x2284450
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2294e10
    void SetGovernmentsOfTier(GameCore::Definition::GovernmentReferenceCollection && governmentsOfTier);
    // XP2 declaration 0x22d3840
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231c460
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231c490
    const char * GetTypeName() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_TierTypeHash;  // 0x18
    int32_t m_Sorting;  // 0x1c
    String::Basic m_TierType;  // 0x20
    GameCore::Definition::GovernmentReferenceCollection m_GovernmentsOfTier;  // 0x28
};

} // namespace xp2::GameCore::Definition
