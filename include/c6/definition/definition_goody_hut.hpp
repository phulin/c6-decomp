#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class GoodyHut : public IProperties {
public:
    bool m_ShowMoment{};
    const Improvement* m_ImprovementReference{};
    DefinitionReferenceCollection<GoodyHutSubType> m_SubTypeGoodyHutCollection{};

    // Linux XP2 RVA 0x2b07a10
    [[nodiscard]] const Improvement* GetImprovementReference() const { return m_ImprovementReference; }
    // Linux XP2 RVA 0x2b07a30
    [[nodiscard]] const DefinitionReferenceCollection<GoodyHutSubType>& GetSubTypeGoodyHutCollection() const { return m_SubTypeGoodyHutCollection; }
    // Linux XP2 RVA 0x29eb690
    [[nodiscard]] bool IsShowMoment() const { return m_ShowMoment; }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_GoodyHutTypeHash{};
    std::int32_t m_Weight{};

    // Linux XP2 RVA 0x2b07e30
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x22cf940
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_GoodyHutTypeHash; }
    // Linux XP2 RVA 0x2b07a20
    [[nodiscard]] std::int32_t GetWeight() const { return m_Weight; }

#if 0 // XP2 scaffold
// GameCore::Definition::GoodyHut
    // XP2 declaration 0x22357a0
    GoodyHut();
    // XP2 declaration 0x227c320
    // XP2 declaration 0x227c360
    virtual ~GoodyHut();  // virtual slot 0
    // No separate body
    GoodyHut(const GameCore::Definition::GoodyHut &);
    // No separate body
    GoodyHut(GameCore::Definition::GoodyHut &&);
    // No separate body
    GameCore::Definition::GoodyHut & operator=(const GameCore::Definition::GoodyHut &);
    // No separate body
    GameCore::Definition::GoodyHut & operator=(GameCore::Definition::GoodyHut &&);
    // XP2 declaration 0x22945f0
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2235810
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x22cf410
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x231c1d0
    const char * GetTypeName() const;
    // No separate body
    const char * GetGoodyHutType() const;
    // No separate body
    uint32 GetGoodyHutTypeHash() const;
    // XP2 declaration 0x21fa0e0
    void SetGoodyHutType(const char * goodyHutType);
    // No separate body
    const char * GetImprovementType() const;
    // XP2 declaration 0x21fa120
    void SetImprovementType(const char * improvementType);
    // XP2 declaration 0x2235820
    void SetIsShowMoment(bool showMoment);
    // XP2 declaration 0x2235830
    void SetWeight(int32 weight);
    // XP2 declaration 0x2294610
    void SetImprovementReference(const GameCore::Definition::Improvement * improvementReference);
    // XP2 declaration 0x2294900
    void SetSubTypeGoodyHutCollection(GameCore::Definition::GoodyHutSubTypeReferenceCollection && subTypeGoodyHutCollection);
    // XP2 declaration 0x231c1a0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    String::Basic m_GoodyHutType;  // offset 0x20
    String::Basic m_ImprovementType;  // offset 0x28
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::GoodyHutCollectionBuilder
namespace GameCore::Definition {
class GoodyHutCollectionBuilder {
public:
    // XP2 declaration 0x21fa140
    static GameCore::Definition::GoodyHut * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21fa220
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21fa230
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::GoodyHutImprovementReferencePropertyBuilder
namespace GameCore::Definition {
class GoodyHutImprovementReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::GoodyHutImprovementReferencePropertyBuilder> {
public:
    // XP2 declaration 0x22945c0
    static const char * GetPropertySql();
    // XP2 declaration 0x2294600
    static void AssignProperty(GameCore::Definition::GoodyHut * goodyHut, const GameCore::Definition::Improvement * improvementReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::GoodyHutSubTypeGoodyHutCollectionPropertyBuilder
namespace GameCore::Definition {
class GoodyHutSubTypeGoodyHutCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::GoodyHutSubTypeGoodyHutCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GoodyHutSubType> > {
public:
    // XP2 declaration 0x2294620
    static const char * GetPropertySql();
    // XP2 declaration 0x22946b0
    static void AssignProperty(GameCore::Definition::GoodyHut * goodyHut, GameCore::Definition::GoodyHutSubTypeReferenceCollection && subTypeGoodyHutCollection);
};
}
#endif // XP2 scaffold
