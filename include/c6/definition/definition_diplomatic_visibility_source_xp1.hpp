#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class DiplomaticVisibilitySource_XP1 : public IProperties {
public:
    const Trait* m_TradePostTraitReference{};

    // Linux XP2 RVA 0x21b6f90
    [[nodiscard]] const Trait* GetTradePostTraitReference() const { return m_TradePostTraitReference; }

    std::uint32_t m_VisibilitySourceTypeHash{};

    // Linux XP2 RVA 0x21b7320
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_VisibilitySourceTypeHash; }

#if 0 // XP2 scaffold
// GameCore::Definition::DiplomaticVisibilitySource_XP1
    // XP2 declaration 0x222e000
    DiplomaticVisibilitySource_XP1();
    // XP2 declaration 0x227ab60
    // XP2 declaration 0x227ab90
    virtual ~DiplomaticVisibilitySource_XP1();  // virtual slot 0
    // No separate body
    DiplomaticVisibilitySource_XP1(const GameCore::Definition::DiplomaticVisibilitySource_XP1 &);
    // No separate body
    DiplomaticVisibilitySource_XP1(GameCore::Definition::DiplomaticVisibilitySource_XP1 &&);
    // No separate body
    GameCore::Definition::DiplomaticVisibilitySource_XP1 & operator=(const GameCore::Definition::DiplomaticVisibilitySource_XP1 &);
    // No separate body
    GameCore::Definition::DiplomaticVisibilitySource_XP1 & operator=(GameCore::Definition::DiplomaticVisibilitySource_XP1 &&);
    // XP2 declaration 0x228cd90
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x222e060
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22c1b30
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x231b9e0
    const char * GetTypeName() const;
    // No separate body
    const char * GetTradePostTrait() const;
    // XP2 declaration 0x21f4420
    void SetTradePostTrait(const char * tradePostTrait);
    // No separate body
    const char * GetVisibilitySourceType() const;
    // No separate body
    uint32 GetVisibilitySourceTypeHash() const;
    // XP2 declaration 0x21f4480
    void SetVisibilitySourceType(const char * visibilitySourceType);
    // XP2 declaration 0x228cdb0
    void SetTradePostTraitReference(const GameCore::Definition::Trait * tradePostTraitReference);
    // XP2 declaration 0x231b9b0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    String::Basic m_VisibilitySourceType;  // offset 0x20
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_TradePostTrait;  // offset 0x28
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::DiplomaticVisibilitySource_XP1CollectionBuilder
namespace GameCore::Definition {
class DiplomaticVisibilitySource_XP1CollectionBuilder {
public:
    // XP2 declaration 0x21f44c0
    static GameCore::Definition::DiplomaticVisibilitySource_XP1 * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f4580
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f4590
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DiplomaticVisibilitySource_XP1TradePostTraitReferencePropertyBuilder
namespace GameCore::Definition {
class DiplomaticVisibilitySource_XP1TradePostTraitReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DiplomaticVisibilitySource_XP1TradePostTraitReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228cd60
    static const char * GetPropertySql();
    // XP2 declaration 0x228cda0
    static void AssignProperty(GameCore::Definition::DiplomaticVisibilitySource_XP1 * diplomaticVisibilitySource_XP1, const GameCore::Definition::Trait * tradePostTraitReference);
};
}
#endif // XP2 scaffold
