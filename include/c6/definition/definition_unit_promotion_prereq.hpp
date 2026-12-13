#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class UnitPromotionPrereq : public IProperties {
public:
    const UnitPromotion* m_PrereqUnitPromotionReference{};

    // Linux XP2 RVA 0x2c190e0
    [[nodiscard]] const UnitPromotion* GetPrereqUnitPromotionReference() const { return m_PrereqUnitPromotionReference; }

#if 0 // XP2 scaffold
// GameCore::Definition::UnitPromotionPrereq
    // XP2 declaration 0x22767c0
    UnitPromotionPrereq();
    // XP2 declaration 0x2281940
    // XP2 declaration 0x2281970
    virtual ~UnitPromotionPrereq();  // virtual slot 0
    // No separate body
    UnitPromotionPrereq(const GameCore::Definition::UnitPromotionPrereq &);
    // No separate body
    UnitPromotionPrereq(GameCore::Definition::UnitPromotionPrereq &&);
    // No separate body
    GameCore::Definition::UnitPromotionPrereq & operator=(const GameCore::Definition::UnitPromotionPrereq &);
    // No separate body
    GameCore::Definition::UnitPromotionPrereq & operator=(GameCore::Definition::UnitPromotionPrereq &&);
    // XP2 declaration 0x2324f90
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2276820
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x2315f30
    void SetCollectionIndex(uint32 index);
    // No separate body
    const char * GetPrereqUnitPromotion() const;
    // XP2 declaration 0x221dd70
    void SetPrereqUnitPromotion(const char * prereqUnitPromotion);
    // No separate body
    const char * GetUnitPromotion() const;
    // XP2 declaration 0x221dd90
    void SetUnitPromotion(const char * unitPromotion);
    // XP2 declaration 0x2325660
    void SetPrereqUnitPromotionReference(const GameCore::Definition::UnitPromotion * prereqUnitPromotionReference);
    // No separate body
    const GameCore::Definition::UnitPromotion * GetUnitPromotionReference() const;
    // XP2 declaration 0x2325690
    void SetUnitPromotionReference(const GameCore::Definition::UnitPromotion * unitPromotionReference);
    // XP2 declaration 0x231f170
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    String::Basic m_PrereqUnitPromotion;  // offset 0x18
    String::Basic m_UnitPromotion;  // offset 0x20
    const GameCore::Definition::UnitPromotion * m_UnitPromotionReference;  // offset 0x30
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::UnitPromotionPrereqCollectionBuilder
namespace GameCore::Definition {
class UnitPromotionPrereqCollectionBuilder {
public:
    // XP2 declaration 0x221ddb0
    static GameCore::Definition::UnitPromotionPrereq * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x221de50
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x221de60
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::UnitPromotionPrereqPrereqUnitPromotionReferencePropertyBuilder
namespace GameCore::Definition {
class UnitPromotionPrereqPrereqUnitPromotionReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitPromotionPrereqPrereqUnitPromotionReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2325640
    static const char * GetPropertySql();
    // XP2 declaration 0x2325650
    static void AssignProperty(GameCore::Definition::UnitPromotionPrereq * unitPromotionPrereq, const GameCore::Definition::UnitPromotion * prereqUnitPromotionReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::UnitPromotionPrereqUnitPromotionReferencePropertyBuilder
namespace GameCore::Definition {
class UnitPromotionPrereqUnitPromotionReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitPromotionPrereqUnitPromotionReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2325670
    static const char * GetPropertySql();
    // XP2 declaration 0x2325680
    static void AssignProperty(GameCore::Definition::UnitPromotionPrereq * unitPromotionPrereq, const GameCore::Definition::UnitPromotion * unitPromotionReference);
};
}
#endif // XP2 scaffold
