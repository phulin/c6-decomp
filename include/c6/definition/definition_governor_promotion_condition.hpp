#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class GovernorPromotionCondition : public IProperties {
public:
    const Era* m_EarliestGameEraReference{};

    // Linux XP2 RVA 0x2b0d950
    [[nodiscard]] const Era* GetEarliestGameEraReference() const { return m_EarliestGameEraReference; }

    std::uint32_t m_GovernorPromotionTypeHash{};

    // Linux XP2 RVA 0x2b0d940
    [[nodiscard]] std::uint32_t GetGovernorPromotionTypeHash() const { return m_GovernorPromotionTypeHash; }

#if 0 // XP2 scaffold
// GameCore::Definition::GovernorPromotionCondition
    // XP2 declaration 0x2237000
    GovernorPromotionCondition();
    // XP2 declaration 0x227c9a0
    // XP2 declaration 0x227c9d0
    virtual ~GovernorPromotionCondition();  // virtual slot 0
    // No separate body
    GovernorPromotionCondition(const GameCore::Definition::GovernorPromotionCondition &);
    // No separate body
    GovernorPromotionCondition(GameCore::Definition::GovernorPromotionCondition &&);
    // No separate body
    GameCore::Definition::GovernorPromotionCondition & operator=(const GameCore::Definition::GovernorPromotionCondition &);
    // No separate body
    GameCore::Definition::GovernorPromotionCondition & operator=(GameCore::Definition::GovernorPromotionCondition &&);
    // XP2 declaration 0x2295a20
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2237060
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22d63e0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22d6910
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231c640
    const char * GetTypeName() const;
    // No separate body
    const char * GetEarliestGameEra() const;
    // XP2 declaration 0x21fbb20
    void SetEarliestGameEra(const char * earliestGameEra);
    // No separate body
    const char * GetGovernorPromotionType() const;
    // XP2 declaration 0x21fbb80
    void SetGovernorPromotionType(const char * governorPromotionType);
    // No separate body
    bool IsHiddenWithoutPrereqs() const;
    // XP2 declaration 0x2237070
    void SetIsHiddenWithoutPrereqs(bool hiddenWithoutPrereqs);
    // XP2 declaration 0x2295a40
    void SetEarliestGameEraReference(const GameCore::Definition::Era * earliestGameEraReference);
    // XP2 declaration 0x231c610
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    String::Basic m_GovernorPromotionType;  // offset 0x20
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_EarliestGameEra;  // offset 0x28
    bool m_HiddenWithoutPrereqs : 1;  // offset 0x38
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::GovernorPromotionConditionCollectionBuilder
namespace GameCore::Definition {
class GovernorPromotionConditionCollectionBuilder {
public:
    // XP2 declaration 0x21fbbc0
    static GameCore::Definition::GovernorPromotionCondition * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21fbca0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21fbcb0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::GovernorPromotionConditionEarliestGameEraReferencePropertyBuilder
namespace GameCore::Definition {
class GovernorPromotionConditionEarliestGameEraReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::GovernorPromotionConditionEarliestGameEraReferencePropertyBuilder> {
public:
    // XP2 declaration 0x22959f0
    static const char * GetPropertySql();
    // XP2 declaration 0x2295a30
    static void AssignProperty(GameCore::Definition::GovernorPromotionCondition * governorPromotionCondition, const GameCore::Definition::Era * earliestGameEraReference);
};
}
#endif // XP2 scaffold
