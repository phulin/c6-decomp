#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class UnitPromotion : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21d6360
    int32_t GetLevel() const;
    // XP2 declaration 0x221d940
    void SetDescription(const char * description);
    // XP2 declaration 0x221d960
    void SetName(const char * name);
    // XP2 declaration 0x221d980
    void SetPromotionClass(const char * promotionClass);
    // XP2 declaration 0x221da00
    void SetSpecialization(const char * specialization);
    // XP2 declaration 0x221da60
    void SetUnitPromotionType(const char * unitPromotionType);
    // XP2 declaration 0x22761c0
    UnitPromotion();
    // XP2 declaration 0x2276280
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2276290
    void SetColumn(int32_t column);
    // XP2 declaration 0x22762a0
    void SetLevel(int32_t level);
    // XP2 declaration 0x22817f0
    // XP2 declaration 0x2281850
    virtual ~UnitPromotion();
    // XP2 declaration 0x2314f10
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231f0c0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2324ef0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x23251d0
    void SetPrereqUnitPromotionCollection(GameCore::Definition::UnitPromotionPrereqReferenceCollection && prereqUnitPromotionCollection);
    // XP2 declaration 0x2325290
    void SetPromotionClassReference(const GameCore::Definition::UnitPromotionClass * promotionClassReference);
    // XP2 declaration 0x295bde0
    const char * GetName() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_UnitPromotionTypeHash;  // 0x18
    uint32_t m_PromotionClassHash;  // 0x1c
    int32_t m_Column;  // 0x20
    int32_t m_Level;  // 0x24
    String::Basic m_UnitPromotionType;  // 0x28
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_PromotionClass;  // 0x30
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_Specialization;  // 0x40
    String::Basic m_Description;  // 0x50
    String::Basic m_Name;  // 0x58
    GameCore::Definition::UnitPromotionPrereqReferenceCollection m_PrereqUnitPromotionCollection;  // 0x60
    const GameCore::Definition::UnitPromotionClass * m_PromotionClassReference;  // 0x78
};

} // namespace xp2::GameCore::Definition
