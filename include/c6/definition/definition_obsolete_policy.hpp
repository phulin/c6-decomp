#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class ObsoletePolicy : public IProperties {
public:
    std::optional<std::string> m_ObsoletePolicy{};
    std::optional<std::string> m_RequiresAvailableGreatPersonClass{};
    const Policy* m_ObsoletePolicyReference{};
    const Policy* m_PolicyReference{};
    const GreatPersonClass* m_RequiresAvailableGreatPersonClassReference{};

    // Linux XP2 RVA 0x2a80fd0
    [[nodiscard]] const char* GetObsoletePolicy() const { return m_ObsoletePolicy ? m_ObsoletePolicy->c_str() : nullptr; }
    // Linux XP2 RVA 0x2a81000
    [[nodiscard]] const Policy* GetObsoletePolicyReference() const { return m_ObsoletePolicyReference; }
    // Linux XP2 RVA 0x2a80fc0
    [[nodiscard]] const Policy* GetPolicyReference() const { return m_PolicyReference; }
    // Linux XP2 RVA 0x2a81010
    [[nodiscard]] const char* GetRequiresAvailableGreatPersonClass() const { return m_RequiresAvailableGreatPersonClass ? m_RequiresAvailableGreatPersonClass->c_str() : nullptr; }
    // Linux XP2 RVA 0x2a81040
    [[nodiscard]] const GreatPersonClass* GetRequiresAvailableGreatPersonClassReference() const { return m_RequiresAvailableGreatPersonClassReference; }

#if 0 // XP2 scaffold
// GameCore::Definition::ObsoletePolicy
    // XP2 declaration 0x2241210
    ObsoletePolicy();
    // XP2 declaration 0x227e7c0
    // XP2 declaration 0x227e800
    virtual ~ObsoletePolicy();  // virtual slot 0
    // No separate body
    ObsoletePolicy(const GameCore::Definition::ObsoletePolicy &);
    // No separate body
    ObsoletePolicy(GameCore::Definition::ObsoletePolicy &&);
    // No separate body
    GameCore::Definition::ObsoletePolicy & operator=(const GameCore::Definition::ObsoletePolicy &);
    // No separate body
    GameCore::Definition::ObsoletePolicy & operator=(GameCore::Definition::ObsoletePolicy &&);
    // XP2 declaration 0x229a690
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2241290
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22eece0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2204e80
    void SetObsoletePolicy(const char * obsoletePolicy);
    // No separate body
    const char * GetPolicyType() const;
    // XP2 declaration 0x2204ee0
    void SetPolicyType(const char * policyType);
    // XP2 declaration 0x2204f00
    void SetRequiresAvailableGreatPersonClass(const char * requiresAvailableGreatPersonClass);
    // XP2 declaration 0x229a6b0
    void SetObsoletePolicyReference(const GameCore::Definition::Policy * obsoletePolicyReference);
    // XP2 declaration 0x229a6e0
    void SetPolicyReference(const GameCore::Definition::Policy * policyReference);
    // XP2 declaration 0x229a710
    void SetRequiresAvailableGreatPersonClassReference(const GameCore::Definition::GreatPersonClass * requiresAvailableGreatPersonClassReference);
    // XP2 declaration 0x231d3e0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    String::Basic m_PolicyType;  // offset 0x18
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::ObsoletePolicyCollectionBuilder
namespace GameCore::Definition {
class ObsoletePolicyCollectionBuilder {
public:
    // XP2 declaration 0x2204f60
    static GameCore::Definition::ObsoletePolicy * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2205060
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2205070
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ObsoletePolicyObsoletePolicyReferencePropertyBuilder
namespace GameCore::Definition {
class ObsoletePolicyObsoletePolicyReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::ObsoletePolicyObsoletePolicyReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229a660
    static const char * GetPropertySql();
    // XP2 declaration 0x229a6a0
    static void AssignProperty(GameCore::Definition::ObsoletePolicy * obsoletePolicy, const GameCore::Definition::Policy * obsoletePolicyReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ObsoletePolicyPolicyReferencePropertyBuilder
namespace GameCore::Definition {
class ObsoletePolicyPolicyReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::ObsoletePolicyPolicyReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229a6c0
    static const char * GetPropertySql();
    // XP2 declaration 0x229a6d0
    static void AssignProperty(GameCore::Definition::ObsoletePolicy * obsoletePolicy, const GameCore::Definition::Policy * policyReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ObsoletePolicyRequiresAvailableGreatPersonClassReferencePropertyBuilder
namespace GameCore::Definition {
class ObsoletePolicyRequiresAvailableGreatPersonClassReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::ObsoletePolicyRequiresAvailableGreatPersonClassReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229a6f0
    static const char * GetPropertySql();
    // XP2 declaration 0x229a700
    static void AssignProperty(GameCore::Definition::ObsoletePolicy * obsoletePolicy, const GameCore::Definition::GreatPersonClass * requiresAvailableGreatPersonClassReference);
};
}
#endif // XP2 scaffold
