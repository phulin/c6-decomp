#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class CommemorationType : public IProperties {
public:
    std::string m_CommemorationType{};
    const Era* m_MaximumGameEraReference{};
    const Era* m_MinimumGameEraReference{};

    // Linux XP2 RVA 0x2104300
    [[nodiscard]] const char* GetCommemorationType() const { return m_CommemorationType.c_str(); }
    // Linux XP2 RVA 0x299de90
    [[nodiscard]] const Era* GetMaximumGameEraReference() const { return m_MaximumGameEraReference; }
    // Linux XP2 RVA 0x299de80
    [[nodiscard]] const Era* GetMinimumGameEraReference() const { return m_MinimumGameEraReference; }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_CommemorationTypeHash{};

    // Linux XP2 RVA 0x2112850
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x22b9e90
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_CommemorationTypeHash; }

#if 0 // XP2 scaffold
// GameCore::Definition::CommemorationType
    // XP2 declaration 0x222a990
    CommemorationType();
    // XP2 declaration 0x227a220
    // XP2 declaration 0x227a2a0
    virtual ~CommemorationType();  // virtual slot 0
    // No separate body
    CommemorationType(const GameCore::Definition::CommemorationType &);
    // No separate body
    CommemorationType(GameCore::Definition::CommemorationType &&);
    // No separate body
    GameCore::Definition::CommemorationType & operator=(const GameCore::Definition::CommemorationType &);
    // No separate body
    GameCore::Definition::CommemorationType & operator=(GameCore::Definition::CommemorationType &&);
    // XP2 declaration 0x2112860
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x222aaa0
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x22b9970
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x231b500
    const char * GetTypeName() const;
    // No separate body
    const char * GetCategoryDescription() const;
    // XP2 declaration 0x21f0590
    void SetCategoryDescription(const char * categoryDescription);
    // No separate body
    uint32 GetCommemorationTypeHash() const;
    // XP2 declaration 0x21f05f0
    void SetCommemorationType(const char * commemorationType);
    // No separate body
    const char * GetDarkAgeBonusDescription() const;
    // XP2 declaration 0x21f0630
    void SetDarkAgeBonusDescription(const char * darkAgeBonusDescription);
    // No separate body
    const char * GetGoldenAgeBonusDescription() const;
    // XP2 declaration 0x21f0690
    void SetGoldenAgeBonusDescription(const char * goldenAgeBonusDescription);
    // No separate body
    const char * GetMaximumGameEra() const;
    // XP2 declaration 0x21f06f0
    void SetMaximumGameEra(const char * maximumGameEra);
    // No separate body
    const char * GetMinimumGameEra() const;
    // XP2 declaration 0x21f0750
    void SetMinimumGameEra(const char * minimumGameEra);
    // No separate body
    const char * GetNormalAgeBonusDescription() const;
    // XP2 declaration 0x21f07b0
    void SetNormalAgeBonusDescription(const char * normalAgeBonusDescription);
    // No separate body
    const GameCore::Definition::CommemorationModifiersReferenceCollection & GetCommemorationCollection() const;
    // XP2 declaration 0x228b660
    void SetCommemorationCollection(GameCore::Definition::CommemorationModifiersReferenceCollection && commemorationCollection);
    // No separate body
    const GameCore::Definition::ComplimentModifiersReferenceCollection & GetComplimentCollection() const;
    // XP2 declaration 0x228b9e0
    void SetComplimentCollection(GameCore::Definition::ComplimentModifiersReferenceCollection && complimentCollection);
    // XP2 declaration 0x228baa0
    void SetMaximumGameEraReference(const GameCore::Definition::Era * maximumGameEraReference);
    // XP2 declaration 0x228bad0
    void SetMinimumGameEraReference(const GameCore::Definition::Era * minimumGameEraReference);
    // XP2 declaration 0x231b4d0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_MaximumGameEra;  // offset 0x28
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_MinimumGameEra;  // offset 0x38
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_CategoryDescription;  // offset 0x48
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_DarkAgeBonusDescription;  // offset 0x58
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_GoldenAgeBonusDescription;  // offset 0x68
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_NormalAgeBonusDescription;  // offset 0x78
    GameCore::Definition::CommemorationModifiersReferenceCollection m_CommemorationCollection;  // offset 0x88
    GameCore::Definition::ComplimentModifiersReferenceCollection m_ComplimentCollection;  // offset 0xa0
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::CommemorationTypeCollectionBuilder
namespace GameCore::Definition {
class CommemorationTypeCollectionBuilder {
public:
    // XP2 declaration 0x21f0810
    static GameCore::Definition::CommemorationType * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f0a30
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f0a40
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CommemorationTypeCommemorationCollectionPropertyBuilder
namespace GameCore::Definition {
class CommemorationTypeCommemorationCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::CommemorationTypeCommemorationCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CommemorationModifiers> > {
public:
    // XP2 declaration 0x228b360
    static const char * GetPropertySql();
    // XP2 declaration 0x228b410
    static void AssignProperty(GameCore::Definition::CommemorationType * commemorationType, GameCore::Definition::CommemorationModifiersReferenceCollection && commemorationCollection);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CommemorationTypeComplimentCollectionPropertyBuilder
namespace GameCore::Definition {
class CommemorationTypeComplimentCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::CommemorationTypeComplimentCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ComplimentModifiers> > {
public:
    // XP2 declaration 0x228b700
    static const char * GetPropertySql();
    // XP2 declaration 0x228b790
    static void AssignProperty(GameCore::Definition::CommemorationType * commemorationType, GameCore::Definition::ComplimentModifiersReferenceCollection && complimentCollection);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CommemorationTypeMaximumGameEraReferencePropertyBuilder
namespace GameCore::Definition {
class CommemorationTypeMaximumGameEraReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::CommemorationTypeMaximumGameEraReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228ba80
    static const char * GetPropertySql();
    // XP2 declaration 0x228ba90
    static void AssignProperty(GameCore::Definition::CommemorationType * commemorationType, const GameCore::Definition::Era * maximumGameEraReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CommemorationTypeMinimumGameEraReferencePropertyBuilder
namespace GameCore::Definition {
class CommemorationTypeMinimumGameEraReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::CommemorationTypeMinimumGameEraReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228bab0
    static const char * GetPropertySql();
    // XP2 declaration 0x228bac0
    static void AssignProperty(GameCore::Definition::CommemorationType * commemorationType, const GameCore::Definition::Era * minimumGameEraReference);
};
}
#endif // XP2 scaffold
