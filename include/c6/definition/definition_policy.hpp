#pragma once

#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class Policy : public IProperties {
public:
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_PolicyTypeHash{};

    // Linux XP2 RVA 0x20364d0
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x21d5fb0
    [[nodiscard]] std::uint32_t GetPolicyTypeHash() const { return m_PolicyTypeHash; }
    // Linux XP2 RVA 0x2036890
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_PolicyTypeHash; }

#if 0 // XP2 scaffold
// GameCore::Definition::Policy
    // XP2 declaration 0x2241660
    Policy();
    // XP2 declaration 0x227e890
    // XP2 declaration 0x227e8f0
    virtual ~Policy();  // virtual slot 0
    // No separate body
    Policy(const GameCore::Definition::Policy &);
    // No separate body
    Policy(GameCore::Definition::Policy &&);
    // No separate body
    GameCore::Definition::Policy & operator=(const GameCore::Definition::Policy &);
    // No separate body
    GameCore::Definition::Policy & operator=(GameCore::Definition::Policy &&);
    // XP2 declaration 0x210c7d0
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2241750
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x22ef820
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x231d480
    const char * GetTypeName() const;
    // No separate body
    const char * GetDescription() const;
    // XP2 declaration 0x2205320
    void SetDescription(const char * description);
    // XP2 declaration 0x2a80e50  stock definition
    bool IsExplicitUnlock() const;
    // XP2 declaration 0x2241760
    void SetIsExplicitUnlock(bool explicitUnlock);
    // XP2 declaration 0x2849c90
    const char * GetGovernmentSlotType() const;
    // XP2 declaration 0x2205380
    void SetGovernmentSlotType(const char * governmentSlotType);
    // XP2 declaration 0x295ba60
    const char * GetName() const;
    // XP2 declaration 0x22053a0
    void SetName(const char * name);
    // XP2 declaration 0x203b140  stock definition
    const char * GetPolicyType() const;
    // XP2 declaration 0x22053c0
    void SetPolicyType(const char * policyType);
    // No separate body
    const char * GetPrereqCivic() const;
    // XP2 declaration 0x2205400
    void SetPrereqCivic(const char * prereqCivic);
    // No separate body
    const char * GetPrereqTech() const;
    // XP2 declaration 0x2205460
    void SetPrereqTech(const char * prereqTech);
    // XP2 declaration 0x2a80e60  stock definition
    GameCore::Optional<bool> IsRequiresGovernmentUnlock() const;
    // XP2 declaration 0x2241770
    void SetIsRequiresGovernmentUnlock(const GameCore::Optional<bool> & requiresGovernmentUnlock);
    // No separate body
    const GameCore::Definition::PolicyModifierReferenceCollection & GetPolicyModifiers() const;
    // XP2 declaration 0x229aa20
    void SetPolicyModifiers(GameCore::Definition::PolicyModifierReferenceCollection && policyModifiers);
    // XP2 declaration 0x20368f0  stock definition
    const GameCore::Definition::Civic * GetPrereqCivicReference() const;
    // XP2 declaration 0x229aae0
    void SetPrereqCivicReference(const GameCore::Definition::Civic * prereqCivicReference);
    // XP2 declaration 0x26ae220  stock definition
    const GameCore::Definition::Technology * GetPrereqTechReference() const;
    // XP2 declaration 0x229ab10
    void SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference);
    // XP2 declaration 0x2036800  stock definition
    const GameCore::Definition::GovernmentSlot * GetSlotReference() const;
    // XP2 declaration 0x229ab40
    void SetSlotReference(const GameCore::Definition::GovernmentSlot * slotReference);
    // XP2 declaration 0x231d450
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    String::Basic m_GovernmentSlotType;  // offset 0x20
    String::Basic m_Name;  // offset 0x28
    String::Basic m_PolicyType;  // offset 0x30
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_Description;  // offset 0x38
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_PrereqCivic;  // offset 0x48
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_PrereqTech;  // offset 0x58
    bool m_ExplicitUnlock : 1;  // offset 0x68
    GameCore::Optional<bool> m_RequiresGovernmentUnlock;  // offset 0x69
    GameCore::Definition::PolicyModifierReferenceCollection m_PolicyModifiers;  // offset 0x70
    const GameCore::Definition::Civic * m_PrereqCivicReference;  // offset 0x88
    const GameCore::Definition::Technology * m_PrereqTechReference;  // offset 0x90
    const GameCore::Definition::GovernmentSlot * m_SlotReference;  // offset 0x98
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::PolicyCollectionBuilder
namespace GameCore::Definition {
class PolicyCollectionBuilder {
public:
    // XP2 declaration 0x22054c0
    static GameCore::Definition::Policy * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x22056d0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x22056e0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::PolicyPolicyModifiersPropertyBuilder
namespace GameCore::Definition {
class PolicyPolicyModifiersPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::PolicyPolicyModifiersPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::PolicyModifier> > {
public:
    // XP2 declaration 0x229a720
    static const char * GetPropertySql();
    // XP2 declaration 0x229a7d0
    static void AssignProperty(GameCore::Definition::Policy * policy, GameCore::Definition::PolicyModifierReferenceCollection && policyModifiers);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::PolicyPrereqCivicReferencePropertyBuilder
namespace GameCore::Definition {
class PolicyPrereqCivicReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::PolicyPrereqCivicReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229aac0
    static const char * GetPropertySql();
    // XP2 declaration 0x229aad0
    static void AssignProperty(GameCore::Definition::Policy * policy, const GameCore::Definition::Civic * prereqCivicReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::PolicyPrereqTechReferencePropertyBuilder
namespace GameCore::Definition {
class PolicyPrereqTechReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::PolicyPrereqTechReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229aaf0
    static const char * GetPropertySql();
    // XP2 declaration 0x229ab00
    static void AssignProperty(GameCore::Definition::Policy * policy, const GameCore::Definition::Technology * prereqTechReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::PolicySlotReferencePropertyBuilder
namespace GameCore::Definition {
class PolicySlotReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::PolicySlotReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229ab20
    static const char * GetPropertySql();
    // XP2 declaration 0x229ab30
    static void AssignProperty(GameCore::Definition::Policy * policy, const GameCore::Definition::GovernmentSlot * slotReference);
};
}
#endif // XP2 scaffold
