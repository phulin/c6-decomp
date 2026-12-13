#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class ScoringCategory : public IProperties {
public:
    float m_Multiplier{};
    std::string m_CategoryType{};
    DefinitionReferenceCollection<ScoringLineItem> m_ScoringLineItemCollection{};

    // Linux XP2 RVA 0x2b7c560
    [[nodiscard]] const char* GetCategoryType() const { return m_CategoryType.c_str(); }
    // Linux XP2 RVA 0x2b7c580
    [[nodiscard]] float GetMultiplier() const { return m_Multiplier; }
    // Linux XP2 RVA 0x2b7c590
    [[nodiscard]] const DefinitionReferenceCollection<ScoringLineItem>& GetScoringLineItemCollection() const { return m_ScoringLineItemCollection; }

    std::uint32_t m_CollectionIndex{};

    // Linux XP2 RVA 0x2b7c570
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }

#if 0 // XP2 scaffold
// GameCore::Definition::ScoringCategory
    // XP2 declaration 0x226dca0
    ScoringCategory();
    // XP2 declaration 0x2280230
    // XP2 declaration 0x2280270
    virtual ~ScoringCategory();  // virtual slot 0
    // No separate body
    ScoringCategory(const GameCore::Definition::ScoringCategory &);
    // No separate body
    ScoringCategory(GameCore::Definition::ScoringCategory &&);
    // No separate body
    GameCore::Definition::ScoringCategory & operator=(const GameCore::Definition::ScoringCategory &);
    // No separate body
    GameCore::Definition::ScoringCategory & operator=(GameCore::Definition::ScoringCategory &&);
    // XP2 declaration 0x2320b40
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x226dd10
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x2302bf0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2303120
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231e280
    const char * GetTypeName() const;
    // No separate body
    uint32 GetCategoryTypeHash() const;
    // XP2 declaration 0x2217160
    void SetCategoryType(const char * categoryType);
    // XP2 declaration 0x226dd20
    void SetMultiplier(float multiplier);
    // No separate body
    const char * GetName() const;
    // XP2 declaration 0x22171a0
    void SetName(const char * name);
    // XP2 declaration 0x2320e20
    void SetScoringLineItemCollection(GameCore::Definition::ScoringLineItemReferenceCollection && scoringLineItemCollection);
    // XP2 declaration 0x231e250
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CategoryTypeHash;  // offset 0x18
    String::Basic m_Name;  // offset 0x28
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::ScoringCategoryCollectionBuilder
namespace GameCore::Definition {
class ScoringCategoryCollectionBuilder {
public:
    // XP2 declaration 0x22171c0
    static GameCore::Definition::ScoringCategory * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2217280
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2217290
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScoringCategoryScoringLineItemCollectionPropertyBuilder
namespace GameCore::Definition {
class ScoringCategoryScoringLineItemCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ScoringCategoryScoringLineItemCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ScoringLineItem> > {
public:
    // XP2 declaration 0x2320b30
    static const char * GetPropertySql();
    // XP2 declaration 0x2320bd0
    static void AssignProperty(GameCore::Definition::ScoringCategory * scoringCategory, GameCore::Definition::ScoringLineItemReferenceCollection && scoringLineItemCollection);
};
}
#endif // XP2 scaffold
