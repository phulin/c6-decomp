#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class UnitPromotion : public IProperties {
public:
    std::string m_UnitPromotionType{};
    std::optional<std::string> m_PromotionClass{};
    DefinitionReferenceCollection<UnitPromotionPrereq> m_PrereqUnitPromotionCollection{};

    // Linux XP2 RVA 0x2c190b0
    [[nodiscard]] const DefinitionReferenceCollection<UnitPromotionPrereq>& GetPrereqUnitPromotionCollection() const { return m_PrereqUnitPromotionCollection; }
    // Linux XP2 RVA 0x2baa490
    [[nodiscard]] const char* GetPromotionClass() const { return m_PromotionClass ? m_PromotionClass->c_str() : nullptr; }
    // Linux XP2 RVA 0x231f0f0
    [[nodiscard]] const char* GetTypeName() const { return m_UnitPromotionType.c_str(); }
    // Linux XP2 RVA 0x20b44d0
    [[nodiscard]] const char* GetUnitPromotionType() const { return m_UnitPromotionType.c_str(); }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_UnitPromotionTypeHash{};
    std::uint32_t m_PromotionClassHash{};

    // Linux XP2 RVA 0x20b44c0
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x2bab250
    [[nodiscard]] std::uint32_t GetPromotionClassHash() const { return m_PromotionClassHash; }
    // Linux XP2 RVA 0x2315440
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_UnitPromotionTypeHash; }

#if 0 // XP2 scaffold
// GameCore::Definition::UnitPromotion
    // XP2 declaration 0x22761c0
    UnitPromotion();
    // XP2 declaration 0x22817f0
    // XP2 declaration 0x2281850
    virtual ~UnitPromotion();  // virtual slot 0
    // No separate body
    UnitPromotion(const GameCore::Definition::UnitPromotion &);
    // No separate body
    UnitPromotion(GameCore::Definition::UnitPromotion &&);
    // No separate body
    GameCore::Definition::UnitPromotion & operator=(const GameCore::Definition::UnitPromotion &);
    // No separate body
    GameCore::Definition::UnitPromotion & operator=(GameCore::Definition::UnitPromotion &&);
    // XP2 declaration 0x2324ef0
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2276280
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x2314f10
    void SetCollectionIndex(uint32 index);
    // No separate body
    int32 GetColumn() const;
    // XP2 declaration 0x2276290
    void SetColumn(int32 column);
    // No separate body
    const char * GetDescription() const;
    // XP2 declaration 0x221d940
    void SetDescription(const char * description);
    // XP2 declaration 0x21d6360
    int32 GetLevel() const;
    // XP2 declaration 0x22762a0
    void SetLevel(int32 level);
    // XP2 declaration 0x295bde0
    const char * GetName() const;
    // XP2 declaration 0x221d960
    void SetName(const char * name);
    // XP2 declaration 0x221d980
    void SetPromotionClass(const char * promotionClass);
    // No separate body
    const char * GetSpecialization() const;
    // XP2 declaration 0x221da00
    void SetSpecialization(const char * specialization);
    // No separate body
    uint32 GetUnitPromotionTypeHash() const;
    // XP2 declaration 0x221da60
    void SetUnitPromotionType(const char * unitPromotionType);
    // XP2 declaration 0x23251d0
    void SetPrereqUnitPromotionCollection(GameCore::Definition::UnitPromotionPrereqReferenceCollection && prereqUnitPromotionCollection);
    // No separate body
    const GameCore::Definition::UnitPromotionClass * GetPromotionClassReference() const;
    // XP2 declaration 0x2325290
    void SetPromotionClassReference(const GameCore::Definition::UnitPromotionClass * promotionClassReference);
    // XP2 declaration 0x231f0c0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    int32 m_Column;  // offset 0x20
    int32 m_Level;  // offset 0x24
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_Specialization;  // offset 0x40
    String::Basic m_Description;  // offset 0x50
    String::Basic m_Name;  // offset 0x58
    const GameCore::Definition::UnitPromotionClass * m_PromotionClassReference;  // offset 0x78
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::UnitPromotionCollectionBuilder
namespace GameCore::Definition {
class UnitPromotionCollectionBuilder {
public:
    // XP2 declaration 0x221daa0
    static GameCore::Definition::UnitPromotion * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x221dc20
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x221dc30
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::UnitPromotionPrereqUnitPromotionCollectionPropertyBuilder
namespace GameCore::Definition {
class UnitPromotionPrereqUnitPromotionCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::UnitPromotionPrereqUnitPromotionCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitPromotionPrereq> > {
public:
    // XP2 declaration 0x2324ee0
    static const char * GetPropertySql();
    // XP2 declaration 0x2324f80
    static void AssignProperty(GameCore::Definition::UnitPromotion * unitPromotion, GameCore::Definition::UnitPromotionPrereqReferenceCollection && prereqUnitPromotionCollection);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::UnitPromotionPromotionClassReferencePropertyBuilder
namespace GameCore::Definition {
class UnitPromotionPromotionClassReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitPromotionPromotionClassReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2325270
    static const char * GetPropertySql();
    // XP2 declaration 0x2325280
    static void AssignProperty(GameCore::Definition::UnitPromotion * unitPromotion, const GameCore::Definition::UnitPromotionClass * promotionClassReference);
};
}
#endif // XP2 scaffold
