#pragma once

#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class Policy_XP1 : public IProperties {
public:
    std::uint32_t m_PolicyTypeHash{};

    // Linux XP2 RVA 0x203ec10
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_PolicyTypeHash; }

#if 0 // XP2 scaffold
// GameCore::Definition::Policy_XP1
    // XP2 declaration 0x2241c90
    Policy_XP1();
    // XP2 declaration 0x227e9e0
    // XP2 declaration 0x227ea20
    virtual ~Policy_XP1();  // virtual slot 0
    // No separate body
    Policy_XP1(const GameCore::Definition::Policy_XP1 &);
    // No separate body
    Policy_XP1(GameCore::Definition::Policy_XP1 &&);
    // No separate body
    GameCore::Definition::Policy_XP1 & operator=(const GameCore::Definition::Policy_XP1 &);
    // No separate body
    GameCore::Definition::Policy_XP1 & operator=(GameCore::Definition::Policy_XP1 &&);
    // XP2 declaration 0x229ab80
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2241d10
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22f0330
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x231d4f0
    const char * GetTypeName() const;
    // XP2 declaration 0x2a80eb0  stock definition
    const char * GetMaximumGameEra() const;
    // XP2 declaration 0x22059f0
    void SetMaximumGameEra(const char * maximumGameEra);
    // XP2 declaration 0x2a80e80  stock definition
    const char * GetMinimumGameEra() const;
    // XP2 declaration 0x2205a50
    void SetMinimumGameEra(const char * minimumGameEra);
    // No separate body
    const char * GetPolicyType() const;
    // No separate body
    uint32 GetPolicyTypeHash() const;
    // XP2 declaration 0x2205ab0
    void SetPolicyType(const char * policyType);
    // XP2 declaration 0x20368a0  stock definition
    bool IsRequiresDarkAge() const;
    // XP2 declaration 0x2241d20
    void SetIsRequiresDarkAge(bool requiresDarkAge);
    // XP2 declaration 0x20368b0  stock definition
    bool IsRequiresGoldenAge() const;
    // XP2 declaration 0x2241d30
    void SetIsRequiresGoldenAge(bool requiresGoldenAge);
    // XP2 declaration 0x20368e0  stock definition
    const GameCore::Definition::Era * GetMaximumGameEraReference() const;
    // XP2 declaration 0x229aba0
    void SetMaximumGameEraReference(const GameCore::Definition::Era * maximumGameEraReference);
    // XP2 declaration 0x20368c0  stock definition
    const GameCore::Definition::Era * GetMinimumGameEraReference() const;
    // XP2 declaration 0x229abd0
    void SetMinimumGameEraReference(const GameCore::Definition::Era * minimumGameEraReference);
    // XP2 declaration 0x231d4c0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    String::Basic m_PolicyType;  // offset 0x20
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_MaximumGameEra;  // offset 0x28
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_MinimumGameEra;  // offset 0x38
    bool m_RequiresDarkAge : 1;  // offset 0x48
    bool m_RequiresGoldenAge : 1;  // offset 0x48
    const GameCore::Definition::Era * m_MaximumGameEraReference;  // offset 0x50
    const GameCore::Definition::Era * m_MinimumGameEraReference;  // offset 0x58
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::Policy_XP1CollectionBuilder
namespace GameCore::Definition {
class Policy_XP1CollectionBuilder {
public:
    // XP2 declaration 0x2205af0
    static GameCore::Definition::Policy_XP1 * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2205c30
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2205c40
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Policy_XP1MaximumGameEraReferencePropertyBuilder
namespace GameCore::Definition {
class Policy_XP1MaximumGameEraReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Policy_XP1MaximumGameEraReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229ab50
    static const char * GetPropertySql();
    // XP2 declaration 0x229ab90
    static void AssignProperty(GameCore::Definition::Policy_XP1 * policy_XP1, const GameCore::Definition::Era * maximumGameEraReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Policy_XP1MinimumGameEraReferencePropertyBuilder
namespace GameCore::Definition {
class Policy_XP1MinimumGameEraReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Policy_XP1MinimumGameEraReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229abb0
    static const char * GetPropertySql();
    // XP2 declaration 0x229abc0
    static void AssignProperty(GameCore::Definition::Policy_XP1 * policy_XP1, const GameCore::Definition::Era * minimumGameEraReference);
};
}
#endif // XP2 scaffold
