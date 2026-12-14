#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class ObsoletePolicy : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2204e80
    void SetObsoletePolicy(const char * obsoletePolicy);
    // XP2 declaration 0x2204ee0
    void SetPolicyType(const char * policyType);
    // XP2 declaration 0x2204f00
    void SetRequiresAvailableGreatPersonClass(const char * requiresAvailableGreatPersonClass);
    // XP2 declaration 0x2241210
    ObsoletePolicy();
    // XP2 declaration 0x2241290
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227e7c0
    // XP2 declaration 0x227e800
    virtual ~ObsoletePolicy();
    // XP2 declaration 0x229a690
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x229a6b0
    void SetObsoletePolicyReference(const GameCore::Definition::Policy * obsoletePolicyReference);
    // XP2 declaration 0x229a6e0
    void SetPolicyReference(const GameCore::Definition::Policy * policyReference);
    // XP2 declaration 0x229a710
    void SetRequiresAvailableGreatPersonClassReference(const GameCore::Definition::GreatPersonClass * requiresAvailableGreatPersonClassReference);
    // XP2 declaration 0x22eece0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231d3e0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    String::Basic m_PolicyType;  // 0x18
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_ObsoletePolicy;  // 0x20
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_RequiresAvailableGreatPersonClass;  // 0x30
    const GameCore::Definition::Policy * m_ObsoletePolicyReference;  // 0x40
    const GameCore::Definition::Policy * m_PolicyReference;  // 0x48
    const GameCore::Definition::GreatPersonClass * m_RequiresAvailableGreatPersonClassReference;  // 0x50
};

} // namespace xp2::GameCore::Definition
