#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class Policy_XP1 : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x22059f0
    void SetMaximumGameEra(const char * maximumGameEra);
    // XP2 declaration 0x2205a50
    void SetMinimumGameEra(const char * minimumGameEra);
    // XP2 declaration 0x2205ab0
    void SetPolicyType(const char * policyType);
    // XP2 declaration 0x2241c90
    Policy_XP1();
    // XP2 declaration 0x2241d10
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2241d20
    void SetIsRequiresDarkAge(bool requiresDarkAge);
    // XP2 declaration 0x2241d30
    void SetIsRequiresGoldenAge(bool requiresGoldenAge);
    // XP2 declaration 0x227e9e0
    // XP2 declaration 0x227ea20
    virtual ~Policy_XP1();
    // XP2 declaration 0x229ab80
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x229aba0
    void SetMaximumGameEraReference(const GameCore::Definition::Era * maximumGameEraReference);
    // XP2 declaration 0x229abd0
    void SetMinimumGameEraReference(const GameCore::Definition::Era * minimumGameEraReference);
    // XP2 declaration 0x22f0330
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231d4c0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231d4f0
    const char * GetTypeName() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_PolicyTypeHash;  // 0x18
    String::Basic m_PolicyType;  // 0x20
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_MaximumGameEra;  // 0x28
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_MinimumGameEra;  // 0x38
    bool m_RequiresDarkAge;  // 0x48
    bool m_RequiresGoldenAge;  // 0x48
    const GameCore::Definition::Era * m_MaximumGameEraReference;  // 0x50
    const GameCore::Definition::Era * m_MinimumGameEraReference;  // 0x58
};

} // namespace xp2::GameCore::Definition
