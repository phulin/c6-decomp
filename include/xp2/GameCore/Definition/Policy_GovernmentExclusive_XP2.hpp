#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class Policy_GovernmentExclusive_XP2 : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2205830
    void SetGovernmentType(const char * governmentType);
    // XP2 declaration 0x2205890
    void SetPolicyType(const char * policyType);
    // XP2 declaration 0x2241c20
    Policy_GovernmentExclusive_XP2();
    // XP2 declaration 0x2241c80
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227e990
    // XP2 declaration 0x227e9c0
    virtual ~Policy_GovernmentExclusive_XP2();
    // XP2 declaration 0x22f0010
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231d4b0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_GovernmentType;  // 0x18
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_PolicyType;  // 0x28
};

} // namespace xp2::GameCore::Definition
