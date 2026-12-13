#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class UnitPromotionClass : public IProperties {
public:
    std::string m_PromotionClassType{};

    // Linux XP2 RVA 0x2c5fc20
    [[nodiscard]] const char* GetPromotionClassType() const { return m_PromotionClassType.c_str(); }
    // Linux XP2 RVA 0x20e3200
    [[nodiscard]] const char* GetTypeName() const { return m_PromotionClassType.c_str(); }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_PromotionClassTypeHash{};

    // Linux XP2 RVA 0x20a1160
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x2c5fcb0
    [[nodiscard]] std::uint32_t GetPromotionClassTypeHash() const { return m_PromotionClassTypeHash; }
    // Linux XP2 RVA 0x20e9c50
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_PromotionClassTypeHash; }

#if 0 // XP2 scaffold
// GameCore::Definition::UnitPromotionClass
    // XP2 declaration 0x22764e0
    UnitPromotionClass();
    // XP2 declaration 0x22818b0
    // XP2 declaration 0x22818f0
    virtual ~UnitPromotionClass();  // virtual slot 0
    // No separate body
    UnitPromotionClass(const GameCore::Definition::UnitPromotionClass &);
    // No separate body
    UnitPromotionClass(GameCore::Definition::UnitPromotionClass &&);
    // No separate body
    GameCore::Definition::UnitPromotionClass & operator=(const GameCore::Definition::UnitPromotionClass &);
    // No separate body
    GameCore::Definition::UnitPromotionClass & operator=(GameCore::Definition::UnitPromotionClass &&);
    // XP2 declaration 0x2110820
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2276550
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x2315740
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x295e360
    const char * GetName() const;
    // XP2 declaration 0x221dc40
    void SetName(const char * name);
    // XP2 declaration 0x221dc60
    void SetPromotionClassType(const char * promotionClassType);
    // No separate body
    const GameCore::Definition::UnitPromotionReferenceCollection & GetPromotionCollection() const;
    // XP2 declaration 0x2325570
    void SetPromotionCollection(GameCore::Definition::UnitPromotionReferenceCollection && promotionCollection);
    // No separate body
    const GameCore::Definition::UnitReferenceCollection & GetUnitCollection() const;
    // XP2 declaration 0x2325630
    void SetUnitCollection(GameCore::Definition::UnitReferenceCollection && unitCollection);
    // XP2 declaration 0x231f120
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    String::Basic m_Name;  // offset 0x28
    GameCore::Definition::UnitPromotionReferenceCollection m_PromotionCollection;  // offset 0x30
    GameCore::Definition::UnitReferenceCollection m_UnitCollection;  // offset 0x48
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::UnitPromotionClassCollectionBuilder
namespace GameCore::Definition {
class UnitPromotionClassCollectionBuilder {
public:
    // XP2 declaration 0x221dca0
    static GameCore::Definition::UnitPromotionClass * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x221dd50
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x221dd60
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::UnitPromotionClassPromotionCollectionPropertyBuilder
namespace GameCore::Definition {
class UnitPromotionClassPromotionCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::UnitPromotionClassPromotionCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitPromotion> > {
public:
    // XP2 declaration 0x23252a0
    static const char * GetPropertySql();
    // XP2 declaration 0x2325330
    static void AssignProperty(GameCore::Definition::UnitPromotionClass * unitPromotionClass, GameCore::Definition::UnitPromotionReferenceCollection && promotionCollection);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::UnitPromotionClassUnitCollectionPropertyBuilder
namespace GameCore::Definition {
class UnitPromotionClassUnitCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::UnitPromotionClassUnitCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit> > {
public:
    // XP2 declaration 0x2325610
    static const char * GetPropertySql();
    // XP2 declaration 0x2325620
    static void AssignProperty(GameCore::Definition::UnitPromotionClass * unitPromotionClass, GameCore::Definition::UnitReferenceCollection && unitCollection);
};
}
#endif // XP2 scaffold
