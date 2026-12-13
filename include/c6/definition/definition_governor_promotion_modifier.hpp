#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class GovernorPromotionModifier : public IProperties {
public:
    std::string m_ModifierId{};
    const GovernorPromotion* m_GovernorPromotionReference{};

    // Linux XP2 RVA 0x242fa80
    [[nodiscard]] const GovernorPromotion* GetGovernorPromotionReference() const { return m_GovernorPromotionReference; }
    // Linux XP2 RVA 0x242fa90
    [[nodiscard]] const char* GetModifierId() const { return m_ModifierId.c_str(); }

#if 0 // XP2 scaffold
// GameCore::Definition::GovernorPromotionModifier
    // XP2 declaration 0x2237180
    GovernorPromotionModifier();
    // XP2 declaration 0x227c9f0
    // XP2 declaration 0x227ca20
    virtual ~GovernorPromotionModifier();  // virtual slot 0
    // No separate body
    GovernorPromotionModifier(const GameCore::Definition::GovernorPromotionModifier &);
    // No separate body
    GovernorPromotionModifier(GameCore::Definition::GovernorPromotionModifier &&);
    // No separate body
    GameCore::Definition::GovernorPromotionModifier & operator=(const GameCore::Definition::GovernorPromotionModifier &);
    // No separate body
    GameCore::Definition::GovernorPromotionModifier & operator=(GameCore::Definition::GovernorPromotionModifier &&);
    // XP2 declaration 0x2295a80
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x22371e0
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22d6bf0
    void SetCollectionIndex(uint32 index);
    // No separate body
    const char * GetGovernorPromotionType() const;
    // XP2 declaration 0x21fbcd0
    void SetGovernorPromotionType(const char * governorPromotionType);
    // XP2 declaration 0x21fbcf0
    void SetModifierId(const char * modifierId);
    // XP2 declaration 0x2295aa0
    void SetGovernorPromotionReference(const GameCore::Definition::GovernorPromotion * governorPromotionReference);
    // XP2 declaration 0x231c650
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    String::Basic m_GovernorPromotionType;  // offset 0x18
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::GovernorPromotionModifierCollectionBuilder
namespace GameCore::Definition {
class GovernorPromotionModifierCollectionBuilder {
public:
    // XP2 declaration 0x21fbd10
    static GameCore::Definition::GovernorPromotionModifier * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21fbdb0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21fbdc0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::GovernorPromotionModifierGovernorPromotionReferencePropertyBuilder
namespace GameCore::Definition {
class GovernorPromotionModifierGovernorPromotionReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::GovernorPromotionModifierGovernorPromotionReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2295a50
    static const char * GetPropertySql();
    // XP2 declaration 0x2295a90
    static void AssignProperty(GameCore::Definition::GovernorPromotionModifier * governorPromotionModifier, const GameCore::Definition::GovernorPromotion * governorPromotionReference);
};
}
#endif // XP2 scaffold
