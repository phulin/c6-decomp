#pragma once

#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class DiplomaticVisibilitySource : public IProperties {
public:
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_VisibilitySourceTypeHash{};
    std::int32_t m_LevelRequired{};

    // Linux XP2 RVA 0x21b6fa0
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x2ab76b0
    [[nodiscard]] std::int32_t GetLevelRequired() const { return m_LevelRequired; }
    // Linux XP2 RVA 0x21b6f80
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_VisibilitySourceTypeHash; }

#if 0 // XP2 scaffold
// GameCore::Definition::DiplomaticVisibilitySource
    // XP2 declaration 0x222db90
    DiplomaticVisibilitySource();
    // XP2 declaration 0x227aae0
    // XP2 declaration 0x227ab40
    virtual ~DiplomaticVisibilitySource();  // virtual slot 0
    // No separate body
    DiplomaticVisibilitySource(const GameCore::Definition::DiplomaticVisibilitySource &);
    // No separate body
    DiplomaticVisibilitySource(GameCore::Definition::DiplomaticVisibilitySource &&);
    // No separate body
    GameCore::Definition::DiplomaticVisibilitySource & operator=(const GameCore::Definition::DiplomaticVisibilitySource &);
    // No separate body
    GameCore::Definition::DiplomaticVisibilitySource & operator=(GameCore::Definition::DiplomaticVisibilitySource &&);
    // XP2 declaration 0x228cc70
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x222dc90
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x22c1310
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x231b9a0  stock catalog-id
    const char * GetTypeName() const;
    // No separate body
    const char * GetActionDescription() const;
    // XP2 declaration 0x21f3fc0
    void SetActionDescription(const char * actionDescription);
    // XP2 declaration 0x2ab76a0  stock definition
    bool IsAlly() const;
    // XP2 declaration 0x222dca0
    void SetIsAlly(bool ally);
    // XP2 declaration 0x2ab7690  stock definition
    bool IsDelegate() const;
    // XP2 declaration 0x222dcb0
    void SetIsDelegate(bool delegate);
    // No separate body
    const char * GetDescription() const;
    // XP2 declaration 0x21f3fe0
    void SetDescription(const char * description);
    // XP2 declaration 0x29b36d0
    bool IsFromCitizen() const;
    // XP2 declaration 0x222dcc0
    void SetIsFromCitizen(bool fromCitizen);
    // XP2 declaration 0x29b36c0
    const char * GetGossipString() const;
    // XP2 declaration 0x21f4000
    void SetGossipString(const char * gossipString);
    // No separate body
    const char * GetGreatPersonIndividualType() const;
    // XP2 declaration 0x21f4020
    void SetGreatPersonIndividualType(const char * greatPersonIndividualType);
    // XP2 declaration 0x222dcd0
    void SetLevelRequired(int32 levelRequired);
    // No separate body
    const char * GetPrereqTech() const;
    // XP2 declaration 0x21f4080
    void SetPrereqTech(const char * prereqTech);
    // XP2 declaration 0x29b34a0  stock definition
    bool IsSpy() const;
    // XP2 declaration 0x222dce0
    void SetIsSpy(bool spy);
    // XP2 declaration 0x2ab7680  stock definition
    bool IsTrader() const;
    // XP2 declaration 0x222dcf0
    void SetIsTrader(bool trader);
    // No separate body
    const char * GetTraitType() const;
    // XP2 declaration 0x21f40e0
    void SetTraitType(const char * traitType);
    // No separate body
    const char * GetVisibilitySourceType() const;
    // No separate body
    uint32 GetVisibilitySourceTypeHash() const;
    // XP2 declaration 0x21f4140
    void SetVisibilitySourceType(const char * visibilitySourceType);
    // XP2 declaration 0x2ab76c0  stock definition
    const GameCore::Definition::GreatPersonIndividual * GetGreatPersonIndividualReference() const;
    // XP2 declaration 0x228ccf0
    void SetGreatPersonIndividualReference(const GameCore::Definition::GreatPersonIndividual * greatPersonIndividualReference);
    // XP2 declaration 0x29b34b0  stock definition
    const GameCore::Definition::Technology * GetPrereqTechReference() const;
    // XP2 declaration 0x228cd20
    void SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference);
    // XP2 declaration 0x29b34c0  stock definition
    const GameCore::Definition::Trait * GetTraitReference() const;
    // XP2 declaration 0x228cd50
    void SetTraitReference(const GameCore::Definition::Trait * traitReference);
    // XP2 declaration 0x231b970
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    String::Basic m_ActionDescription;  // offset 0x20
    String::Basic m_Description;  // offset 0x28
    String::Basic m_GossipString;  // offset 0x30
    String::Basic m_VisibilitySourceType;  // offset 0x38
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_GreatPersonIndividualType;  // offset 0x40
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_PrereqTech;  // offset 0x50
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_TraitType;  // offset 0x60
    bool m_Ally : 1;  // offset 0x70
    bool m_Delegate : 1;  // offset 0x70
    bool m_FromCitizen : 1;  // offset 0x70
    bool m_Spy : 1;  // offset 0x70
    bool m_Trader : 1;  // offset 0x70
    const GameCore::Definition::GreatPersonIndividual * m_GreatPersonIndividualReference;  // offset 0x78
    const GameCore::Definition::Technology * m_PrereqTechReference;  // offset 0x80
    const GameCore::Definition::Trait * m_TraitReference;  // offset 0x88
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::DiplomaticVisibilitySourceCollectionBuilder
namespace GameCore::Definition {
class DiplomaticVisibilitySourceCollectionBuilder {
public:
    // XP2 declaration 0x21f4180
    static GameCore::Definition::DiplomaticVisibilitySource * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f43d0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f43e0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DiplomaticVisibilitySourceGreatPersonIndividualReferencePropertyBuilder
namespace GameCore::Definition {
class DiplomaticVisibilitySourceGreatPersonIndividualReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DiplomaticVisibilitySourceGreatPersonIndividualReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228cc40
    static const char * GetPropertySql();
    // XP2 declaration 0x228ccd0
    static void AssignProperty(GameCore::Definition::DiplomaticVisibilitySource * diplomaticVisibilitySource, const GameCore::Definition::GreatPersonIndividual * greatPersonIndividualReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DiplomaticVisibilitySourcePrereqTechReferencePropertyBuilder
namespace GameCore::Definition {
class DiplomaticVisibilitySourcePrereqTechReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DiplomaticVisibilitySourcePrereqTechReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228cd00
    static const char * GetPropertySql();
    // XP2 declaration 0x228cd10
    static void AssignProperty(GameCore::Definition::DiplomaticVisibilitySource * diplomaticVisibilitySource, const GameCore::Definition::Technology * prereqTechReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DiplomaticVisibilitySourceTraitReferencePropertyBuilder
namespace GameCore::Definition {
class DiplomaticVisibilitySourceTraitReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DiplomaticVisibilitySourceTraitReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228cd30
    static const char * GetPropertySql();
    // XP2 declaration 0x228cd40
    static void AssignProperty(GameCore::Definition::DiplomaticVisibilitySource * diplomaticVisibilitySource, const GameCore::Definition::Trait * traitReference);
};
}
#endif // XP2 scaffold
